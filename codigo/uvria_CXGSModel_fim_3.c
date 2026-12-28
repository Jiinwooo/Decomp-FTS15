/* Modelo: fim. Solta materiais, malhas, animações e blocos extras. */
#include "uvria_CXGSModel_inteiro_3.h"
UVRIA_JOGO(_ZTV9CXGSModel) extern const void *const uvria_vt_CXGSModel[];
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CXGSModel13FreeHWBuffersEb) extern void uvria_CXGSModel_FreeHWBuffers(uvria_ModeloInteiro_3 *este, bool so_proprias);
UVRIA_JOGO(_ZN19CXGSMaterialManager9LockMutexEv) extern void uvria_CXGSMaterialManager_LockMutex(void *este);
UVRIA_JOGO(_ZN19CXGSMaterialManager11UnlockMutexEv) extern void uvria_CXGSMaterialManager_UnlockMutex(void *este);
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *este, uint16_t qual);

#define UVRIA_LARGA(ponteiro) do { \
    if (ponteiro) { \
        uvria_apaga_vetor(ponteiro); \
        (ponteiro) = NULL; \
    } \
} while (0)
/* Lista com um ponteiro por malha: solta cada um e depois a lista. */
#define UVRIA_LARGA_LISTA(lista, campo) do { \
    if (lista) { \
        for (int32_t i = 0; i < este->total; i++) UVRIA_LARGA((lista)[i] campo); \
        UVRIA_LARGA(lista); \
    } \
} while (0)

static inline void solta_materiais(uvria_ModeloInteiro_3 *este)
{
    for (int32_t i = 0; i < este->total; i++) {
        if (!este->malhas || !este->malhas[i]) continue;
        const bool por_tira = este->malhas[i]->tiras != 0;
        for (int32_t j = 0; j < (por_tira ? este->malhas[i]->tiras : este->malhas[i]->reserva_0e); j++)
            uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL, este->malhas[i]->grupos[j]);
    }
}

static inline void solta_osso(const uvria_OssoAnim_3 *osso)
{
    void *const partes[] = {
        osso->indices[0], osso->indices[1], osso->indices[2], osso->indices[3],
        osso->posicoes, osso->rotacoes, osso->escalas, osso->amostra
    };
    for (size_t i = 0; i < sizeof partes / sizeof partes[0]; i++)
        if (partes[i]) uvria_apaga_vetor(partes[i]);
}

static inline void solta_animacoes(uvria_ModeloInteiro_3 *este)
{
    if (este->animacoes) {
        for (int32_t i = 0; i < este->total; i++) {
            const uvria_AnimModelo_3 *a = este->animacoes[i];
            if (!a) continue;
            if (a->tipo == UVRIA_ANIM_OSSOS || a->tipo == UVRIA_ANIM_OSSO_UNICO) {
                const uvria_OssoAnim_3 *ossos = (const uvria_OssoAnim_3 *)a->lista;
                if (!a->ossos) solta_osso(ossos);
                for (int32_t j = 0; j < a->ossos; j++) solta_osso(&ossos[j]);
            }
            if (este->animacoes[i]->lista) uvria_apaga_vetor(este->animacoes[i]->lista);
            este->animacoes[i]->lista = NULL;
            uvria_apaga(este->animacoes[i]);
            este->animacoes[i] = NULL;
        }
        UVRIA_LARGA(este->animacoes);
    }
    if (!este->hierarquias) return;
    for (int32_t i = 0; i < este->total; i++) {
        if (!este->hierarquias[i]) continue;
        if (este->hierarquias[i]->nos) uvria_apaga_vetor(este->hierarquias[i]->nos);
        este->hierarquias[i]->nos = NULL;
        uvria_apaga(este->hierarquias[i]);
        este->hierarquias[i] = NULL;
    }
    UVRIA_LARGA(este->hierarquias);
}

/* A lista que aponta para dentro do bloco comum não é dela: só o bloco é solto. */
static inline bool dentro_do_bloco(const uvria_ModeloInteiro_3 *este, const uint32_t *lista)
{
    return este->bloco_b && (uint32_t)(((intptr_t)lista - (intptr_t)este->bloco_b) >> 2) <= este->itens_bloco_b * 4;
}

static inline void solta_extras(uvria_ModeloInteiro_3 *este)
{
    if (este->extra_a) {
        for (int32_t i = 0; i < este->n_extra_a; i++) {
            UVRIA_LARGA(este->extra_a[i].lista_a);
            UVRIA_LARGA(este->extra_a[i].lista_b);
        }
        UVRIA_LARGA(este->extra_a);
    }
    if (este->extra_b) {
        for (int32_t i = 0; i < este->n_extra_b; i++)
            for (int j = 0; j < 3; j++)
                if (este->extra_b[i].listas[j] && !dentro_do_bloco(este, este->extra_b[i].listas[j])) UVRIA_LARGA(este->extra_b[i].listas[j]);
        UVRIA_LARGA(este->extra_b);
    }
    UVRIA_LARGA(este->bloco_b);
    if (este->extra_c) {
        for (int32_t i = 0; i < este->n_extra_c; i++) UVRIA_LARGA(este->extra_c[i].lista);
        UVRIA_LARGA(este->extra_c);
    }
    if (este->extra_d) {
        for (int32_t i = 0; i < este->n_extra_d; i++) {
            if (este->extra_d[i].lista_a) uvria_apaga_vetor(este->extra_d[i].lista_a);
            if (este->extra_d[i].lista_b) uvria_apaga_vetor(este->extra_d[i].lista_b);
        }
        uvria_apaga_vetor(este->extra_d);
    }
    if (este->visibilidade) uvria_apaga_vetor(este->visibilidade);
}

/* _ZN9CXGSModelD1Ev @00383ef4
*/
uvria_ModeloInteiro_3 *uvria_CXGSModel_destroi(uvria_ModeloInteiro_3 *este)
{
    este->vt = &uvria_vt_CXGSModel[2];
    if (!este->dono) return este;
    uvria_CXGSMaterialManager_LockMutex(uvria_XGS_pMtlL);
    uvria_CXGSModel_FreeHWBuffers(este, false);
    if (!este->copia) solta_materiais(este);
    uvria_CXGSMaterialManager_UnlockMutex(uvria_XGS_pMtlL);
    UVRIA_LARGA(este->lista_16c);
    UVRIA_LARGA_LISTA(este->matrizes, );
    UVRIA_LARGA(este->pontos_colisao);
    UVRIA_LARGA(este->faces_colisao);
    /* A cópia usa as listas do modelo de onde veio: só esquece os ponteiros. */
    if (!este->copia) {
        UVRIA_LARGA_LISTA(este->malhas, );
        if (este->dono_animacoes) solta_animacoes(este);
        UVRIA_LARGA_LISTA(este->lista_ac, );
        UVRIA_LARGA(este->colisoes);
        UVRIA_LARGA(este->marcadores);
        if (este->ossos) {
            for (int32_t i = 0; i < este->total; i++) {
                if (!este->ossos[i].ossos) continue;
                if (este->ossos[i].dados) uvria_apaga_vetor(este->ossos[i].dados);
                este->ossos[i].dados = NULL;
            }
            UVRIA_LARGA(este->ossos);
        }
        UVRIA_LARGA_LISTA(este->nomes_ossos, );
        UVRIA_LARGA_LISTA(este->nomes_malhas, );
        UVRIA_LARGA_LISTA(este->pesos, .vertices);
        solta_extras(este);
    }
    este->malhas = NULL;
    este->animacoes = NULL;
    este->matrizes = NULL;
    este->ossos = NULL;
    este->nomes_ossos = NULL;
    este->nomes_malhas = NULL;
    este->extra_a = NULL;
    este->extra_b = NULL;
    este->extra_c = NULL;
    este->extra_d = NULL;
    este->visibilidade = NULL;
    este->pesos = NULL;
    este->total = 0;
    return este;
}
