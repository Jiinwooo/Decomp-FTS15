/* Movimento, contato com jogadores e colisões esportivas da bola. */
#include "uvria_CBall.h"
#include "uvria_CPlayer.h"
typedef struct {
    uint8_t desconhecido_0[35328 + UVRIA_PONTEIROS(93)];
    int modo;
    uint8_t desconhecido_8a04[52];
    int quadros;
    uint8_t desconhecido_8a3c[1816 + UVRIA_PONTEIROS(11)];
    int modo_maos;
    uvria_CPlayer *dono;
    uint8_t desconhecido_915c[120];
    int intensidade_rede;
} uvria_TGame_bola;
UVRIA_LAYOUT32(uvria_TGame_bola, quadros, 35384);
UVRIA_LAYOUT32(uvria_TGame_bola, modo_maos, 37204);
UVRIA_LAYOUT32(uvria_TGame_bola, intensidade_rede, 37332);
UVRIA_JOGO(tGame) extern uvria_TGame_bola uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_ZN12CAnimManager16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_CPlayer *jogador, int modo);
UVRIA_JOGO(_ZN5CBall9CalcSpeedEv) extern void uvria_CBall_CalcSpeed(uvria_CBall *este);
UVRIA_JOGO(_ZN5CBall20s_iAirResistanceMultE) extern int16_t uvria_CBall_resistencia[321];
UVRIA_JOGO(_ZN5CBall24s_iAirResistanceDistMultE) extern int16_t uvria_CBall_s_iAirResistanceDistMult[321];
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int som, bool repetir);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z29COL_PlayerAllCollisionProcessv) extern void uvria_COL_PlayerAllCollisionProcess(void);
UVRIA_JOGO(_Z29COL_PlayerCornerFlagCollisionv) extern void uvria_COL_PlayerCornerFlagCollision(void);
UVRIA_JOGO(_Z21UTILCOL_RayCircleTestP6TPointiS0_S0_i) extern int uvria_UTILCOL_RayCircleTest(uvria_TPoint *ponto, int raio, uvria_TPoint *de, uvria_TPoint *ate, int limite);
UVRIA_JOGO(_Z17XMATH_Normalize2D8TPoint3Di) extern uvria_TPoint3D uvria_XMATH_Normalize2D(uvria_TPoint3D ponto, int modulo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);

/* _ZN5CBall16UpdateBallInHandEv @002b5740 */
bool uvria_CBall_UpdateBallInHand(uvria_CBall *este)
{
    if (!uvria_tGame.dono || !uvria_tGame.modo_maos) return false;
    este->posicao = uvria_CAnimManager_GetHandsPosition(uvria_tGame.dono, uvria_tGame.modo_maos);
    return true;
}
/* _ZN5CBall4StopEv @002b68e4 */
void uvria_CBall_Stop(uvria_CBall *este)
{
    este->velocidade = (uvria_TPoint3D){0,0,0};
    este->derivados_iniciais[0] = 0;
    este->derivados_iniciais[1] = 0;
    este->derivados_iniciais[2] = 0;
    este->rapidez_plana = 0;
    este->rapidez = 0;
}
/* _ZN5CBall6SetVelEiii @002b68fc */
void uvria_CBall_SetVel(uvria_CBall *este, int x, int y, int z)
{
    este->velocidade = (uvria_TPoint3D){x,y,z};
    uvria_CBall_CalcSpeed(este);
}
/* _ZN5CBall9SetVelRelEiii @002b6908 */
void uvria_CBall_SetVelRel(uvria_CBall *este, int x, int y, int z)
{
    este->velocidade.x = (uint32_t)este->velocidade.x + x;
    este->velocidade.y = (uint32_t)este->velocidade.y + y;
    este->velocidade.z = (uint32_t)este->velocidade.z + z;
}
/* _ZN5CBall17AirResistanceInitEv @002b7038 */
void uvria_CBall_AirResistanceInit(void)
{
    int velocidade = 32768, acumulado = 0;
    uvria_CBall_resistencia[0] = 2048;
    uvria_CBall_s_iAirResistanceDistMult[0] = 0;
    for (int i = 1; i <= 320; ++i) {
        acumulado += velocidade;
        velocidade = (velocidade * 2032) / 2048;
        uvria_CBall_resistencia[i] = (velocidade + 8) / 16;
        uvria_CBall_s_iAirResistanceDistMult[i] = (acumulado / i + 8) / 16;
    }
}
/* _ZN5CBall12PlayNetSoundEv @002b7604
*/
void uvria_CBall_PlayNetSound(uvria_CBall *este)
{
    if (uvria_tGame.intensidade_rede < 6 || este->espera_som_rede) return;
    este->espera_som_rede = 64;
    uvria_SNDGAME_PlaySFX(21, false);
}
/* _ZN5CBall19CheckBallCollisionsEv @002b7754
*/
void uvria_CBall_CheckBallCollisions(void)
{
    if (uvria_NIS_Active(true)) return;
    if (uvria_tGame.quadros > 9 && uvria_tGame.modo != 6 && uvria_tGame.modo != 15)
        uvria_COL_PlayerAllCollisionProcess();
    if (uvria_tGame.modo != 7) uvria_COL_PlayerCornerFlagCollision();
}
/* _ZN5CBall13PointBallTestEP6TPointi @002b77d4 */
int uvria_CBall_PointBallTest(uvria_CBall *este, uvria_TPoint *ponto, int raio)
{
    (void)este;
    return uvria_UTILCOL_RayCircleTest(ponto, raio, &uvria_cBall.ponto_anterior, &uvria_cBall.ponto_atual, (uint32_t)uvria_cBall.rapidez_plana + 2000);
}
/* _ZN5CBall9ApplySpinEP8TPoint3DS1_ii @002b9500 */
void uvria_CBall_ApplySpin(uvria_CBall *este, uvria_TPoint3D *saida, const uvria_TPoint3D *entrada, int modulo, int altura)
{
    (void)este;
    saida->x = -(entrada->y / 4);
    saida->y = entrada->x / 4;
    uvria_TPoint3D normal = uvria_XMATH_Normalize2D(*saida, modulo);
    saida->x = normal.x;
    saida->y = normal.y;
    saida->z = altura;
    saida->x = (uint32_t)saida->x + uvria_XSYS_Random(257) - 128;
    saida->y = (uint32_t)saida->y + uvria_XSYS_Random(257) - 128;
    saida->z = (uint32_t)saida->z + uvria_XSYS_Random(257) - 128;
}
UVRIA_JOGO(_ZN5CBall14CheckPostXYColE8TPoint3D) extern bool uvria_CBall_CheckPostXYCol(uvria_CBall *este, uvria_TPoint3D posicao);
UVRIA_JOGO(_ZN5CBall14CheckPostYZColE8TPoint3D) extern bool uvria_CBall_CheckPostYZCol(uvria_CBall *este, uvria_TPoint3D posicao);
/* _ZN5CBall20DoBallPostCollisionsEv @002b8454
*/
int uvria_CBall_DoBallPostCollisions(uvria_CBall *este)
{
    int y = uvria_cBall.posicao.y > 0 ? 0x1b8000 : -0x1b8000;
    if (uvria_CBall_CheckPostXYCol(este, (uvria_TPoint3D){-0x20800, y, 0})) return 1;
    if (uvria_CBall_CheckPostXYCol(este, (uvria_TPoint3D){0x20800, y, 0})) return 1;
    return uvria_CBall_CheckPostYZCol(este, (uvria_TPoint3D){0x20800, y, 0x15d55});
}
