/* Tabelas de alcance do passe rasteiro e do lançamento, calculadas uma vez. */
#include "uvria_Partida_12.h"

UVRIA_JOGO(_ZN5CBall23s_iPassProjectionLengthE) extern int32_t uvria_CBall_s_iPassProjectionLength[8000];
UVRIA_JOGO(_ZN5CBall22s_iLobProjectionLengthE) extern int32_t uvria_CBall_s_iLobProjectionLength[8000];
UVRIA_JOGO(_ZN5CBall31s_iPassProjectionLength_COKTimeE) extern int32_t uvria_CBall_s_iPassProjectionLength_COKTime[80];
UVRIA_JOGO(_ZN5CBall30s_iLobProjectionLength_COKTimeE) extern int32_t uvria_CBall_s_iLobProjectionLength_COKTime[80];
/* Aqui só interessa a bola simulada, que é o começo da trajetória prevista. */
typedef struct { uvria_Bola_12 bola; } uvria_BolaSimulada_12;
UVRIA_JOGO(_ZN9CBallProj7IterateEP5CBall) extern void uvria_CBallProj_Iterate(uvria_BolaSimulada_12 *este, uvria_Bola_12 *bola);
UVRIA_JOGO(cBallProj) extern uvria_BolaSimulada_12 uvria_cBallProj;
UVRIA_JOGO(_Z12PASS_Z_POWERii) extern int uvria_PASS_Z_POWER(int distancia, int altura);
UVRIA_JOGO(_ZN5CBall9ApplySpinEP8TPoint3DS1_ii) extern void uvria_CBall_ApplySpin(uvria_Bola_12 *bola, uvria_TPoint3D *giro, const uvria_TPoint3D *chute, int modulo, int altura);
UVRIA_JOGO(_Z12PASS_FW_SPINi) extern int uvria_PASS_FW_SPIN(int velocidade);
UVRIA_JOGO(_Z17XMATH_Interpolateiiiii) extern int32_t uvria_XMATH_Interpolate(int32_t v, int32_t a, int32_t b, int32_t inicio, int32_t fim);

enum { UVRIA_FORCAS_12 = 80, UVRIA_TEMPOS_12 = 100, UVRIA_PASSO_FORCA_12 = 0x10b, UVRIA_ALTURA_PE_12 = 0x1000 };

static void uvria_avanca_bola(int passos)
{
    for (int i = 0; i < passos; i++)
        uvria_CBallProj_Iterate(&uvria_cBallProj, &uvria_cBallProj.bola);
}

/* Bola parada na altura do pé, saindo para a frente com a força pedida. */
static void uvria_prepara_chute(int forca)
{
    uvria_cBallProj.bola = (uvria_Bola_12){0};
    uvria_cBallProj.bola.posicao.z = UVRIA_ALTURA_PE_12;
    uvria_cBallProj.bola.velocidade.x = 0;
    uvria_cBallProj.bola.velocidade.y = forca * UVRIA_PASSO_FORCA_12;
}

static void uvria_tabela_do_passe(uvria_Bola_12 *este, int forca)
{
    uvria_Bola_12 *bola = &uvria_cBallProj.bola;
    uvria_prepara_chute(forca);
    bola->velocidade.z = uvria_PASS_Z_POWER(forca * UVRIA_PASSO_FORCA_12, UVRIA_ALTURA_PE_12);
    uvria_CBall_ApplySpin(este, &bola->giro, &bola->velocidade, uvria_PASS_FW_SPIN(bola->velocidade.y), 0);
    uvria_avanca_bola(10);
    for (int t = 0; t < UVRIA_TEMPOS_12; t++) {
        uvria_avanca_bola(2);
        uvria_CBall_s_iPassProjectionLength[forca * UVRIA_TEMPOS_12 + t] = bola->posicao.y;
        if (bola->velocidade.y >= 0x2ef0)
            uvria_CBall_s_iPassProjectionLength_COKTime[forca] = t + 1;
    }
}

static void uvria_tabela_do_lancamento(int forca)
{
    uvria_Bola_12 *bola = &uvria_cBallProj.bola;
    uvria_prepara_chute(forca);
    const int arco = uvria_XMATH_Interpolate(forca * UVRIA_PASSO_FORCA_12, 0x14dc, 0x4902, 0, 0x1e0);
    bola->velocidade.z = uvria_XMATH_Interpolate(arco, 0, 0x1e0, 0xc84, 0x16f2);
    uvria_avanca_bola(10);
    uvria_CBall_s_iLobProjectionLength_COKTime[forca] = 0;
    for (int t = 0; t < UVRIA_TEMPOS_12; t++) {
        uvria_avanca_bola(2);
        uvria_CBall_s_iLobProjectionLength[forca * UVRIA_TEMPOS_12 + t] = bola->posicao.y;
        if (!uvria_CBall_s_iLobProjectionLength_COKTime[forca] && bola->velocidade.y <= 0x2eee && bola->posicao.z < 0x8000 && bola->velocidade.z < 0)
            uvria_CBall_s_iLobProjectionLength_COKTime[forca] = t;
    }
}

/* _ZN5CBall24ProjectionPassLengthInitEv @002b70dc
 * Simula 80 forças de passe e de lançamento e guarda até onde a bola vai em cada instante, e quando já dá para dominar.
*/
void uvria_CBall_ProjectionPassLengthInit(uvria_Bola_12 *este)
{
    este->posicao.x = 0;
    este->posicao.y = 0;
    uvria_cBallProj.bola = *este;
    for (int forca = 0; forca < UVRIA_FORCAS_12; forca++)
        uvria_tabela_do_passe(este, forca);
    uvria_cBallProj.bola = *este;
    for (int forca = 0; forca < UVRIA_FORCAS_12; forca++)
        uvria_tabela_do_lancamento(forca);
}
