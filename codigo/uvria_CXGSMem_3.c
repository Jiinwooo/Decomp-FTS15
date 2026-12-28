/* Memória do motor: cada bloco pedido ao sistema entra numa árvore rubro-negra, ordenada pelo endereço, para o
 * Free saber de que tipo ele é. Os nós da árvore vêm de uma área própria. */
#include "uvria_CXGSMemPool_Resizing.h"
typedef struct uvria_NoMem_3 uvria_NoMem_3;
struct uvria_NoMem_3 {
    uvria_NoMem_3 *esquerda, *direita, *pai;
    void *endereco;
    int32_t cor, tipo;
    uint32_t bytes;
};
UVRIA_TAMANHO32(uvria_NoMem_3, 28);
/* A sentinela faz o papel de folha e de pai da raiz. Na original só os cinco primeiros campos existem. */
typedef struct { uvria_NoMem_3 *esquerda, *direita, *pai; void *endereco; int32_t cor; } uvria_SentinelaMem_3;
enum { UVRIA_PRETO, UVRIA_VERMELHO };
UVRIA_JOGO(dado_009322e0) extern uvria_NoMem_3 *uvria_mem_raiz;
UVRIA_JOGO(dado_009322e4) extern uvria_SentinelaMem_3 uvria_mem_sentinela;
UVRIA_JOGO(dado_009322f8) extern uvria_PoolRedimensionavel uvria_pool_alocacoes;
UVRIA_JOGO(dado_00932310) extern uint8_t uvria_memoria_automatica_ativa;
UVRIA_JOGO(dado_00932318) extern uvria_NoMem_3 *uvria_mem_reserva[2];
UVRIA_JOGO(dado_00932320) extern uint8_t uvria_mem_mutex[UINTPTR_MAX == UINT32_MAX ? 36 : 72];
UVRIA_JOGO(dado_006d00a4) extern int32_t uvria_mem_reserva_atual;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(void *este);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *este);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern uvria_NoMem_3 *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolRedimensionavel *este);
UVRIA_JOGO(_ZN14CXGSMemPrivate32Platform_GetSystemAllocAlignmentEj) extern uint32_t uvria_CXGSMemPrivate_Platform_GetSystemAllocAlignment(uint32_t bytes);
UVRIA_JOGO(_ZN14CXGSMemPrivate20Platform_SystemAllocEjiR10EAllocType) extern void *uvria_CXGSMemPrivate_Platform_SystemAlloc(uint32_t bytes, int32_t alinhamento, int32_t *tipo);
UVRIA_JOGO(_ZN14CXGSMemPrivate19Platform_SystemFreeEPv10EAllocType) extern void uvria_CXGSMemPrivate_Platform_SystemFree(void *memoria, int32_t tipo);

static inline uvria_NoMem_3 *folha(void) { return (uvria_NoMem_3 *)&uvria_mem_sentinela; }

static inline void gira_esquerda(uvria_NoMem_3 *x)
{
    uvria_NoMem_3 *y = x->direita;
    x->direita = y->esquerda;
    if (y->esquerda != folha()) y->esquerda->pai = x;
    y->pai = x->pai;
    if (x->pai == folha()) uvria_mem_raiz = y;
    else if (x->pai->esquerda == x) x->pai->esquerda = y;
    else x->pai->direita = y;
    y->esquerda = x;
    x->pai = y;
}
static inline void gira_direita(uvria_NoMem_3 *x)
{
    uvria_NoMem_3 *y = x->esquerda;
    x->esquerda = y->direita;
    if (y->direita != folha()) y->direita->pai = x;
    y->pai = x->pai;
    if (x->pai == folha()) uvria_mem_raiz = y;
    else if (x->pai->direita == x) x->pai->direita = y;
    else x->pai->esquerda = y;
    y->direita = x;
    x->pai = y;
}

/* A área de nós cresce pedindo memória por aqui mesmo. Os nós de reserva atendem esse pedido de dentro. */
static inline uvria_NoMem_3 *pega_no(void)
{
    if (uvria_mem_reserva_atual >= 0) {
        const int32_t i = uvria_mem_reserva_atual;
        uvria_NoMem_3 *no = uvria_mem_reserva[i];
        uvria_mem_reserva[i] = NULL;
        uvria_mem_reserva_atual = i + 1;
        return no;
    }
    uvria_mem_reserva_atual++;
    uvria_NoMem_3 *no = uvria_CXGSMemPool_Resizing_Allocate(&uvria_pool_alocacoes);
    if (uvria_mem_reserva_atual > 0) {
        do {
            uvria_NoMem_3 *outro = uvria_CXGSMemPool_Resizing_Allocate(&uvria_pool_alocacoes);
            uvria_mem_reserva_atual--;
            uvria_mem_reserva[uvria_mem_reserva_atual] = outro;
        } while (uvria_mem_reserva_atual > 0);
    }
    uvria_mem_reserva_atual--;
    return no;
}

static inline void acerta_insercao(uvria_NoMem_3 *z)
{
    while (z->pai->cor == UVRIA_VERMELHO) {
        uvria_NoMem_3 *pai = z->pai, *avo = pai->pai;
        const bool na_esquerda = avo->esquerda == pai;
        uvria_NoMem_3 *tio = na_esquerda ? avo->direita : avo->esquerda;
        if (tio->cor == UVRIA_VERMELHO) {
            pai->cor = UVRIA_PRETO;
            tio->cor = UVRIA_PRETO;
            z->pai->pai->cor = UVRIA_VERMELHO;
            z = z->pai->pai;
        } else if (na_esquerda) {
            if (z == pai->direita) {
                z = pai;
                gira_esquerda(z);
            }
            z->pai->cor = UVRIA_PRETO;
            z->pai->pai->cor = UVRIA_VERMELHO;
            gira_direita(z->pai->pai);
        } else {
            if (z == pai->esquerda) {
                z = pai;
                gira_direita(z);
            }
            z->pai->cor = UVRIA_PRETO;
            z->pai->pai->cor = UVRIA_VERMELHO;
            gira_esquerda(z->pai->pai);
        }
    }
    uvria_mem_raiz->cor = UVRIA_PRETO;
}

/* _ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode @003b45f4
 * : a original não usa "heap" nem "modo".
 * : trecho_morto: giro de um nó cujo pai é a sentinela ou está do outro lado, logo depois de comparar com ele.
 * : a prova daqui tem um nó só. A árvore de verdade foi provada à parte, com 75 formas sorteadas de 7 nós, cores
 * : sorteadas e os nós ligados entre si: 13.500 casos iguais no ARM32 e no ARM64, passando pelos giros e trocas
 * : de cor. Com a árvore vazia (0x3b4790), também iguais.
*/
void *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo)
{
    (void)heap;
    (void)modo;
    int32_t tipo;
    if (!uvria_memoria_automatica_ativa) return uvria_CXGSMemPrivate_Platform_SystemAlloc(bytes, (int32_t)alinhamento, &tipo);
    const uint32_t minimo = uvria_CXGSMemPrivate_Platform_GetSystemAllocAlignment(bytes);
    if (minimo > alinhamento) alinhamento = minimo;
    void *memoria = uvria_CXGSMemPrivate_Platform_SystemAlloc(bytes, (int32_t)alinhamento, &tipo);
    if (!tipo) return memoria;
    uvria_XGSMutex_Lock(uvria_mem_mutex);
    uvria_NoMem_3 *no = pega_no();
    no->endereco = memoria;
    no->tipo = tipo;
    no->bytes = bytes;
    if (uvria_mem_raiz == folha()) {
        no->pai = folha();
        uvria_mem_raiz = no;
    } else {
        uvria_NoMem_3 *pai, *x = uvria_mem_raiz;
        do {
            pai = x;
            x = (uintptr_t)memoria < (uintptr_t)x->endereco ? x->esquerda : x->direita;
        } while (x != folha());
        no->pai = pai;
        if ((uintptr_t)memoria < (uintptr_t)pai->endereco) pai->esquerda = no;
        else pai->direita = no;
    }
    no->cor = UVRIA_VERMELHO;
    no->esquerda = no->direita = folha();
    acerta_insercao(no);
    uvria_XGSMutex_Unlock(uvria_mem_mutex);
    return memoria;
}

/* Põe "novo" no lugar de "velho" embaixo do pai dele. */
static inline void troca_no(uvria_NoMem_3 *velho, uvria_NoMem_3 *novo)
{
    if (velho->pai == folha()) uvria_mem_raiz = novo;
    else if (velho->pai->esquerda == velho) velho->pai->esquerda = novo;
    else velho->pai->direita = novo;
    novo->pai = velho->pai;
}

static inline void acerta_retirada(uvria_NoMem_3 *x)
{
    while (x != uvria_mem_raiz && x->cor == UVRIA_PRETO) {
        if (x == x->pai->esquerda) {
            uvria_NoMem_3 *irmao = x->pai->direita;
            if (irmao->cor == UVRIA_VERMELHO) {
                irmao->cor = UVRIA_PRETO;
                x->pai->cor = UVRIA_VERMELHO;
                gira_esquerda(x->pai);
                irmao = x->pai->direita;
            }
            if (irmao->esquerda->cor == UVRIA_PRETO && irmao->direita->cor == UVRIA_PRETO) {
                irmao->cor = UVRIA_VERMELHO;
                x = x->pai;
                continue;
            }
            if (irmao->direita->cor == UVRIA_PRETO) {
                irmao->esquerda->cor = UVRIA_PRETO;
                irmao->cor = UVRIA_VERMELHO;
                gira_direita(irmao);
                irmao = x->pai->direita;
            }
            irmao->cor = x->pai->cor;
            x->pai->cor = UVRIA_PRETO;
            irmao->direita->cor = UVRIA_PRETO;
            gira_esquerda(x->pai);
        } else {
            uvria_NoMem_3 *irmao = x->pai->esquerda;
            if (irmao->cor == UVRIA_VERMELHO) {
                irmao->cor = UVRIA_PRETO;
                x->pai->cor = UVRIA_VERMELHO;
                gira_direita(x->pai);
                irmao = x->pai->esquerda;
            }
            if (irmao->direita->cor == UVRIA_PRETO && irmao->esquerda->cor == UVRIA_PRETO) {
                irmao->cor = UVRIA_VERMELHO;
                x = x->pai;
                continue;
            }
            if (irmao->esquerda->cor == UVRIA_PRETO) {
                irmao->direita->cor = UVRIA_PRETO;
                irmao->cor = UVRIA_VERMELHO;
                gira_esquerda(irmao);
                irmao = x->pai->esquerda;
            }
            irmao->cor = x->pai->cor;
            x->pai->cor = UVRIA_PRETO;
            irmao->esquerda->cor = UVRIA_PRETO;
            gira_direita(x->pai);
        }
        x = uvria_mem_raiz;
    }
    x->cor = UVRIA_PRETO;
}

static inline void tira_no(uvria_NoMem_3 *z)
{
    uvria_NoMem_3 *x;
    int32_t cor = z->cor;
    if (z->esquerda == folha()) {
        x = z->direita;
        troca_no(z, x);
    } else if (z->direita == folha()) {
        x = z->esquerda;
        troca_no(z, x);
    } else {
        uvria_NoMem_3 *y = z->direita;
        while (y->esquerda != folha()) y = y->esquerda;
        cor = y->cor;
        x = y->direita;
        if (y->pai == z) {
            x->pai = y;
        } else {
            troca_no(y, x);
            y->direita = z->direita;
            y->direita->pai = y;
        }
        troca_no(z, y);
        y->esquerda = z->esquerda;
        y->esquerda->pai = y;
        y->cor = z->cor;
    }
    if (cor == UVRIA_PRETO) acerta_retirada(x);
}

/* Devolve o nó à página de onde ele veio e solta a página que ficou vazia. */
void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
static inline void devolve_no(uvria_NoMem_3 *no)
{
    uvria_PaginaPool *anterior = NULL;
    for (uvria_PaginaPool *p = uvria_pool_alocacoes.primeira; p; anterior = p, p = p->seguinte) {
        const uintptr_t inicio = (uintptr_t)p->memoria, pos = (uintptr_t)no;
        if (inicio > pos || pos - inicio >= p->passo * p->capacidade) continue;
        uvria_CelulaPool *vaga = (uvria_CelulaPool *)no;
        vaga->seguinte = p->livre;
        p->livre = vaga;
        if (--p->usados == 0) {
            if (anterior) anterior->seguinte = p->seguinte;
            else uvria_pool_alocacoes.primeira = p->seguinte;
            if (p->propria) uvria_CXGSMem_Free_Internal(p->memoria, 0);
            uvria_CXGSMem_Free_Internal(p, 0);
        }
        return;
    }
}

/* _ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode @003b4b84
 * : a original não usa "modo".
 * : trecho_morto: o menor nó do lado direito é sempre filho da esquerda e nunca é a raiz.
 * : a árvore de verdade foi provada à parte, como no Allocate: 75 formas, 13.500 casos iguais, com todos os giros.
*/
void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo)
{
    (void)modo;
    int32_t tipo = 0;
    if (uvria_memoria_automatica_ativa) {
        uvria_XGSMutex_Lock(uvria_mem_mutex);
        uvria_NoMem_3 *no = uvria_mem_raiz;
        while (no != folha() && no->endereco != memoria) no = (uintptr_t)no->endereco <= (uintptr_t)memoria ? no->direita : no->esquerda;
        if (no != folha() && no) {
            tira_no(no);
            tipo = no->tipo;
            devolve_no(no);
        }
        uvria_XGSMutex_Unlock(uvria_mem_mutex);
    }
    uvria_CXGSMemPrivate_Platform_SystemFree(memoria, tipo);
}

/* Arranque: a original grava 28, 512 e 1 direto na imagem. Em 64 bits o nó é maior. */
void uvria_CXGSMem_prepara_reserva(void)
{
    uvria_pool_alocacoes = (uvria_PoolRedimensionavel){ .configuracao = { sizeof(uvria_NoMem_3), 512, 1 } };
}
