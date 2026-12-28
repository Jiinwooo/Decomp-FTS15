/* Carrega a lista de animações e os movimentos do osso raiz. */
#include "uvria_CXGSFile.h"

typedef struct { uint16_t cabecalho[4]; int16_t quadros; uint16_t cabecalho_a; uint16_t limites[12]; } uvria_InicioAnim_12;
UVRIA_TAMANHO32(uvria_InicioAnim_12, 0x24);
/* Como fica no arquivo: os dois últimos ponteiros são só "tem" ou "não tem". */
typedef struct { uvria_InicioAnim_12 inicio; uint32_t tem_posicao, tem_rotacao; uint16_t eventos[24]; uint32_t marcas; } uvria_RegistroAnim_12;
UVRIA_TAMANHO32(uvria_RegistroAnim_12, 0x60);
typedef struct { uvria_InicioAnim_12 inicio; int16_t *posicao, *rotacao; uint16_t eventos[24]; uint32_t marcas; uint8_t carregada, desconhecido_61; uint16_t numero; } uvria_EntradaAnim_12;
UVRIA_LAYOUT32(uvria_EntradaAnim_12, numero, 0x62);
UVRIA_TAMANHO32(uvria_EntradaAnim_12, 0x64);
typedef struct { int32_t total; } uvria_ContagemAnim_12;

UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN12CAnimManager14s_pAnimEntriesE) extern uvria_EntradaAnim_12 *uvria_CAnimManager_s_pAnimEntries;
UVRIA_JOGO(_ZN12CAnimManager10s_pS16PoolE) extern int16_t *uvria_CAnimManager_s_pS16Pool;
UVRIA_JOGO(_ZN12CAnimManager12s_iAnimCountE) extern int32_t uvria_CAnimManager_s_iAnimCount;

/* Os pacotes abertos do jogo. A função não os usa: é um deles que o teste devolve no lugar do arquivo. */
typedef struct { uvria_CXGSFile *arquivos[100]; } uvria_PacotesAbertos_12;
UVRIA_JOGO(g_pPakFile) extern uvria_PacotesAbertos_12 uvria_g_pPakFile;

static int32_t le_numero(uvria_CXGSFile *arquivo)
{
    uvria_ContagemAnim_12 numero = {0};
    arquivo->vt->Read(arquivo, &numero, sizeof numero);
    return numero.total;
}

/* A entrada só ganha endereço de verdade na segunda passada; até lá fica marcado se existe. */
static void le_entrada(uvria_CXGSFile *arquivo, uvria_EntradaAnim_12 *entrada, int numero, uint32_t tem[2])
{
    uvria_RegistroAnim_12 r = {0};
    arquivo->vt->Read(arquivo, &r, sizeof r);
    entrada->inicio = r.inicio;
    __builtin_memcpy(entrada->eventos, r.eventos, sizeof r.eventos);
    entrada->marcas = r.marcas;
    entrada->carregada = 0;
    entrada->numero = (uint16_t)numero;
    tem[0] = r.tem_posicao;
    tem[1] = r.tem_rotacao;
}

/* Lê o tamanho e os movimentos de uma parte. Devolve quantos valores de 16 bits ela ocupou no bloco. */
static uint32_t le_movimentos(uvria_CXGSFile *arquivo, int16_t **parte, uint32_t usados, uint32_t total)
{
    const int32_t bytes = le_numero(arquivo);
    *parte = &uvria_CAnimManager_s_pS16Pool[usados];
    if (bytes < 0 || (uint32_t)bytes > (total - usados) * sizeof(int16_t)) return 0;
    arquivo->vt->Read(arquivo, *parte, bytes);
    return (uint32_t)bytes / sizeof(int16_t);
}

/* Marca a parte que existe no arquivo até ela ganhar o endereço definitivo. */
static int16_t uvria_movimento_a_ler_12;

/* _ZN12CAnimManager10LoadAnimDBEv @002b3bfc : guarda: arquivo que não abriu, falta de memória e movimento maior que o bloco reservado
*/
void uvria_CAnimManager_LoadAnimDB(void)
{
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("PKG:data/anims/animdb.adb", "rb", 0);
    if (!arquivo) return;
    if (!arquivo->vt->aberto(arquivo)) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return;
    }
    const int32_t total = le_numero(arquivo);
    uint32_t bytes;
    if (__builtin_mul_overflow((uint32_t)total, (uint32_t)sizeof(uvria_EntradaAnim_12), &bytes)) bytes = UINT32_MAX;
    uvria_CAnimManager_s_pAnimEntries = uvria_novo_vetor(bytes, 0, 0);
    if (!uvria_CAnimManager_s_pAnimEntries) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return;
    }
    uint32_t valores = 0;
    for (int i = 0; i < total; ++i) {
        uvria_EntradaAnim_12 *entrada = &uvria_CAnimManager_s_pAnimEntries[i];
        uint32_t tem[2];
        le_entrada(arquivo, entrada, i, tem);
        entrada->posicao = tem[0] ? &uvria_movimento_a_ler_12 : 0;
        entrada->rotacao = tem[1] ? &uvria_movimento_a_ler_12 : 0;
        if (entrada->posicao) valores += (uint32_t)entrada->inicio.quadros * 2;
        if (entrada->rotacao) valores += (uint32_t)entrada->inicio.quadros;
    }
    if (__builtin_mul_overflow(valores, (uint32_t)sizeof(int16_t), &bytes)) bytes = UINT32_MAX;
    uvria_CAnimManager_s_pS16Pool = uvria_novo_vetor(bytes, 0, 0);
    uint32_t usados = 0;
    for (int i = 0; i < total && uvria_CAnimManager_s_pS16Pool; ++i) {
        uvria_EntradaAnim_12 *entrada = &uvria_CAnimManager_s_pAnimEntries[i];
        if (entrada->posicao) usados += le_movimentos(arquivo, &entrada->posicao, usados, valores);
        if (entrada->rotacao) usados += le_movimentos(arquivo, &entrada->rotacao, usados, valores);
    }
    arquivo->vt->destroi_e_apaga(arquivo);
    uvria_CAnimManager_s_iAnimCount = total;
}
