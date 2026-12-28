/* Gerenciador de texturas: carrega cada imagem uma vez só e conta quem usa. */
#include "uvria_CXGSTexture.h"
enum { UVRIA_TEX_VAZIA, UVRIA_TEX_CARREGANDO, UVRIA_TEX_PRONTA, UVRIA_TEX_FALHOU, UVRIA_TEX_ERRO_QUALQUER = 13, UVRIA_TEX_ESPERA_MS = 5 };
typedef struct {
    int32_t estado, usos;
    uvria_CXGSTexture *textura;                                         /* na que falhou, o número do erro */
    bool dona;
    uint32_t hash;
    int32_t tipo;                                                       /* 0x14: 0 = veio de um arquivo */
    char nome[128];
} uvria_EntradaTextura_3;
UVRIA_LAYOUT32(uvria_EntradaTextura_3, nome, 0x18);
UVRIA_TAMANHO32(uvria_EntradaTextura_3, 0x98);
typedef struct { uvria_EntradaTextura_3 *entradas; int32_t total, desconhecido_08, em_uso; uint8_t mutex[36 + UVRIA_PONTEIROS(9)]; } uvria_GestorTexturas_3;
UVRIA_LAYOUT32(uvria_GestorTexturas_3, mutex, 0x10);
typedef struct { int32_t desconhecido_00[2]; int32_t *erro; int32_t desconhecido_0c[5]; } uvria_OpcoesCarga_3;
UVRIA_TAMANHO32(uvria_OpcoesCarga_3, 32);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas_3 *uvria_XGS_pTex;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *mutex);
UVRIA_JOGO(_ZN9XGSThread11SleepThreadEi) extern void uvria_XGSThread_SleepThread(int32_t ms);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *nome, const uvria_OpcoesCarga_3 *opcoes, bool a, bool b);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

static inline int32_t procura(const uvria_GestorTexturas_3 *g, uint32_t hash)
{
    for (int32_t i = 0; i < g->total; i++) {
        const uvria_EntradaTextura_3 *e = &g->entradas[i];
        if (e->estado != UVRIA_TEX_VAZIA && e->hash == hash && e->tipo == 0) return i;
    }
    return -1;
}

/* Outra linha de execução está lendo a mesma imagem: solta a trava e espera. */
static inline void espera_carregar(const uvria_EntradaTextura_3 *e)
{
    while (e->estado == UVRIA_TEX_CARREGANDO) {
        uvria_XGSMutex_Unlock(uvria_XGS_pTex->mutex);
        uvria_XGSThread_SleepThread(UVRIA_TEX_ESPERA_MS);
        uvria_XGSMutex_Lock(uvria_XGS_pTex->mutex);
    }
}

/* Um uso a menos. Diz se a entrada ficou livre. */
static inline bool larga(uvria_EntradaTextura_3 *e)
{
    if (e->estado == UVRIA_TEX_VAZIA) return true;
    if (--e->usos) return false;
    if (e->estado == UVRIA_TEX_PRONTA && e->dona && e->textura) uvria_apaga(uvria_CXGSTexture_destroi(e->textura));
    e->estado = UVRIA_TEX_VAZIA;
    return true;
}

static inline int32_t usa_existente(uvria_GestorTexturas_3 *g, int32_t qual, int32_t *erro)
{
    g->entradas[qual].usos++;
    const uvria_EntradaTextura_3 *e = &g->entradas[qual];
    if (erro) {
        espera_carregar(e);
        *erro = e->estado == UVRIA_TEX_FALHOU ? (int32_t)(intptr_t)e->textura : 0;
    }
    espera_carregar(e);
    if (e->estado == UVRIA_TEX_PRONTA && e->textura) return qual;
    larga(&g->entradas[qual]);
    return -1;
}

static inline int32_t vaga_livre(uvria_GestorTexturas_3 *g)
{
    for (int32_t i = 0; i < g->total; i++)
        if (g->entradas[i].estado == UVRIA_TEX_VAZIA) return i;
    return g->total++;
}

static inline int32_t carrega(uvria_GestorTexturas_3 *g, const char *nome, uint32_t hash, const uvria_OpcoesCarga_3 *opcoes)
{
    g->em_uso++;
    const int32_t qual = vaga_livre(g);
    uvria_EntradaTextura_3 *e = &g->entradas[qual];
    e->estado = UVRIA_TEX_CARREGANDO;
    e->usos = 1;
    e->textura = NULL;
    e->hash = hash;
    e->tipo = 0;
    strncpy(e->nome, nome, sizeof e->nome);
    e->nome[sizeof e->nome - 1] = 0;
    uvria_XGSMutex_Unlock(g->mutex);
    int32_t erro = 0;
    uvria_OpcoesCarga_3 op = *opcoes;
    if (!op.erro) op.erro = &erro;
    uvria_CXGSTexture *t = uvria_CXGSTexture_LoadName(nome, &op, true, false);
    uvria_XGSMutex_Lock(g->mutex);
    e = &g->entradas[qual];
    if (t) {
        e->textura = t;
        e->dona = true;
        e->estado = UVRIA_TEX_PRONTA;
        return qual;
    }
    e->textura = (uvria_CXGSTexture *)(intptr_t)(*op.erro ? *op.erro : UVRIA_TEX_ERRO_QUALQUER);
    e->estado = UVRIA_TEX_FALHOU;
    if (larga(e)) g->em_uso--;
    return -1;
}

/* _ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions @003a78bc
 * : devolve o número da textura, ou -1.
 * : defeito da original: a entrada que falhou e perde o último uso aqui não sai da conta "em_uso".
 * : também não confere se ainda cabe entrada nova.
 * : trecho morto: entrada que acabou de falhar não está pronta, e a que existe só é largada pronta quando não tem textura.
*/
int32_t uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas_3 *este, const char *nome, const uvria_OpcoesCarga_3 *opcoes)
{
    int32_t qual = -1;
    uvria_XGSMutex_Lock(este->mutex);
    if (nome) {
        const uint32_t hash = uvria_XGSHash(nome);
        qual = procura(este, hash);
        qual = qual < 0 ? carrega(este, nome, hash, opcoes) : usa_existente(este, qual, opcoes->erro);
    }
    uvria_XGSMutex_Unlock(este->mutex);
    return qual;
}
