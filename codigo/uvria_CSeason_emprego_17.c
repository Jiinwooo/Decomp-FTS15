/* Temporada: que nota pode ter um time para oferecer emprego ao técnico. */
#include "uvria_CSeason_16.h"
#include "uvria_Contratados_11.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase17GetStarRatingByIDEi) extern float uvria_CDataBase_GetStarRatingByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase16GetTeamMinRatingEv) extern int32_t uvria_CDataBase_GetTeamMinRating(void);
UVRIA_JOGO(_ZN11CCompAgents11GetCurAgentEv) extern const uvria_Agente_11 *uvria_CCompAgents_GetCurAgent(const uvria_CCompAgents *agentes);
UVRIA_JOGO(_ZN7CSeason19JobOfferIsValidTeamEi9ESeasonIDi) extern bool uvria_CSeason_JobOfferIsValidTeam(uvria_Temporada_16 *este, int32_t atual, int32_t temporada, int32_t candidato);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_Z26MCU_GetSeasonIDFromCountry8ECountry) extern int32_t uvria_MCU_GetSeasonIDFromCountry(int32_t pais);

#define T uvria_temporada
enum { UVRIA_ARVORES_DE_CLUBES = 9, UVRIA_PASSO_DA_NOTA = 4 };

static const uvria_Agente_11 *uvria_agente_atual(void)
{
    return uvria_CCompAgents_GetCurAgent(T && T->modo_tecnico ? T->agentes : NULL);
}
static void uvria_limita_faixa(int32_t *minima, int32_t *maxima)
{
    *minima = uvria_XMATH_Clamp(*minima, 0, 100);
    *maxima = uvria_XMATH_Clamp(*maxima, 0, 100);
}
/* algum time desta árvore pode oferecer emprego e tem a nota na faixa; em cada divisão a busca para no primeiro */
static bool uvria_arvore_tem_time(int32_t atual, int32_t arvore, const int32_t *minima, const int32_t *maxima)
{
    const uvria_ArvoreLigas *a = &T->arvores[arvore];
    bool achou = false;
    for (int i = 0; i < a->quantas; i++) {
        for (int j = 0; j < a->contagens[i]; j++) {
            int32_t time = a->times[i][j];
            if (!uvria_CSeason_JobOfferIsValidTeam(T, atual, arvore, time)) continue;
            int32_t nota = uvria_CDataBase_GetTeamRating(time);
            if (nota < *minima || nota > *maxima) continue;
            achou = true;
            break;
        }
    }
    return achou;
}

/* _ZN7CSeason28JobOfferFindValidRatingRangeEiRiS0_ @003371bc : a faixa sai do nível do agente; se nenhum time couber nela, o nível cai e a faixa anda de 4 em 4, primeiro para baixo e depois para cima
*/
void uvria_CSeason_JobOfferFindValidRatingRange(uvria_Temporada_16 *este, int32_t atual, int32_t *minima, int32_t *maxima)
{
    (void)este;
    static const struct { int32_t minima, maxima; } uvria_faixa_do_agente[4] = {{0, 71}, {71, 79}, {79, 100}, {100, 100}};
    const int32_t nota = uvria_CDataBase_GetTeamRating(T->time_do_usuario);
    const float estrelas = uvria_CDataBase_GetStarRatingByID(atual);
    int32_t nivel = UVRIA_SEM_AGENTE, pais = UVRIA_PAIS_NENHUM;
    if (uvria_agente_atual()) {
        nivel = uvria_agente_atual()->nivel;
        pais = uvria_agente_atual()->pais;
    }
    for (bool descendo = true;; nivel--) {
        if (nivel >= 0) {
            *minima = uvria_faixa_do_agente[nivel].minima;
            *maxima = uvria_faixa_do_agente[nivel].maxima;
        } else if (nivel == UVRIA_AGENTE_DISPENSADO) {
            const int32_t folga = estrelas == 5.0f ? 16 : estrelas < 4.0f ? 8 : 12;
            *minima = nota - folga;
            *maxima = nota - folga + UVRIA_PASSO_DA_NOTA;
        } else if (nivel == UVRIA_SEM_AGENTE) {
            *maxima = uvria_XMATH_InterpolateClamp((int32_t)(T->popularidade * 100.0f), 90, 100, nota, nota + 8);
            *minima = *maxima - UVRIA_PASSO_DA_NOTA;
        }
        uvria_limita_faixa(minima, maxima);
        bool achou = false;
        if (pais == UVRIA_PAIS_NENHUM) {
            for (int i = 0; i < UVRIA_ARVORES_DE_CLUBES; i++) achou |= uvria_arvore_tem_time(atual, i, minima, maxima);
        } else achou = uvria_arvore_tem_time(atual, uvria_MCU_GetSeasonIDFromCountry(pais), minima, maxima);
        if (achou) return;
        if (nivel < 0) {
            if (descendo) {
                *minima -= UVRIA_PASSO_DA_NOTA;
                *maxima -= UVRIA_PASSO_DA_NOTA;
                if (estrelas + (float)*maxima < (float)uvria_CDataBase_GetTeamMinRating()) {     /* desceu demais: volta ao começo e sobe */
                    const int32_t de = *minima;
                    *minima = 0;
                    *maxima -= de;
                    descendo = false;
                }
            } else {
                *minima += UVRIA_PASSO_DA_NOTA;
                *maxima += UVRIA_PASSO_DA_NOTA;
            }
        }
        uvria_limita_faixa(minima, maxima);
    }
}
