/* Eventos de cenas e notificações de campo. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t antes[8 + UVRIA_PONTEIROS(1)];int16_t quadro; } uvria_Cena_cb;
typedef struct { uint8_t dados[0x6e],cartao,fim[5]; } uvria_Escalado_cb;
typedef struct { uint8_t dados[0x10ec];uvria_Escalado_cb *elenco;uint8_t fim[8 + UVRIA_PONTEIROS(2)]; } uvria_Equipe_cb;
typedef struct { uint8_t dados[0x2840 + UVRIA_PONTEIROS(35)];uvria_Equipe_cb equipes[2];uint8_t desc_4a30[0x8aa1 - 0x4a30 + UVRIA_PONTEIROS(52)], marcador, desc_8aa2[0x8ad2 - 0x8aa2], time, camisa; } uvria_Partida_cb;
UVRIA_TAMANHO32(uvria_Equipe_cb,0x10f8);
UVRIA_LAYOUT32(uvria_Partida_cb,time,0x8ad2);
UVRIA_JOGO(tGame) extern uvria_Partida_cb uvria_tGame;
UVRIA_JOGO(_Z14NISTEST_Activev) extern int uvria_NISTEST_Active(void);
UVRIA_JOGO(_ZN7CGfxNIS9SetActiveENS_8ENISPropEb) extern void uvria_CGfxNIS_SetActive(int jogo,bool cena);
UVRIA_JOGO(_ZN11CMatchSetup8FullTimeEv) extern void uvria_CMatchSetup_FullTime(void);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool sim);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int fala,int variante,bool fila);
UVRIA_JOGO(_ZN12CGfxSubBoard12FreeTexturesEv) extern void uvria_CGfxSubBoard_FreeTextures(void);
UVRIA_JOGO(_ZN14CGfxFakePlayer15ResetAllPlayersEv) extern void uvria_CGfxFakePlayer_ResetAllPlayers(void);
UVRIA_JOGO(_Z26SUB_GetFirstPendingSubTeamv) extern int uvria_SUB_GetFirstPendingSubTeam(void);
UVRIA_JOGO(_Z21SUB_SwapLineupPlayersbi) extern void uvria_SUB_SwapLineupPlayers(bool sim,int time);
/* _Z23NISCallback_OutroFinishi @002df3cc */
void uvria_NISCallback_OutroFinish(int motivo)
{
    (void)motivo;
}
/* _Z27NISCallback_CompFinalFinishi @002df3d0 */
void uvria_NISCallback_CompFinalFinish(int motivo)
{
    (void)motivo;if(uvria_NISTEST_Active()==1){ uvria_CGfxNIS_SetActive(false,false);return;}
    uvria_CMatchSetup_FullTime();uvria_CGameLoop_SetToFinish(true);
}
/* _Z29NISCallback_CompFinishProcessP9CNISScenei @002df400
*/
void uvria_NISCallback_CompFinishProcess(uvria_Cena_cb *cena,int motivo)
{
    (void)motivo;int quadro=cena->quadro;uvria_CGfxNIS_SetActive(false,true);
    if(quadro==5)uvria_COMM_PlayCommentary(25,110,-1,false);
}
/* _Z21NISCallback_SubFinishi @002df434 */
void uvria_NISCallback_SubFinish(int motivo)
{
    (void)motivo;uvria_CGfxNIS_SetActive(true,false);uvria_CGfxSubBoard_FreeTextures();uvria_CGfxFakePlayer_ResetAllPlayers();
    int time=uvria_SUB_GetFirstPendingSubTeam();uvria_SUB_SwapLineupPlayers(true,time);
}
/* _Z27NISCallback_AddedTimeFinishi @002df814 */
void uvria_NISCallback_AddedTimeFinish(int motivo)
{
    (void)motivo;uvria_CGfxNIS_SetActive(true,false);uvria_CGfxSubBoard_FreeTextures();
}
/* _Z25NISCallback_InjuryProcessP9CNISScenei @002df82c
*/
void uvria_NISCallback_InjuryProcess(uvria_Cena_cb *cena,int motivo)
{
    (void)motivo;if(cena->quadro==15)uvria_COMM_PlayCommentary(65,68,-1,false);
}
/* _Z26NISCallback_BookingProcessP9CNISScenei @002df84c
*/
void uvria_NISCallback_BookingProcess(uvria_Cena_cb *cena,int motivo)
{
    (void)motivo;if(cena->quadro!=70)return;int tipo=6;
    if(!(uvria_tGame.marcador&16)) tipo=uvria_tGame.equipes[uvria_tGame.time].elenco[uvria_tGame.camisa].cartao==1 ? 8:7;
    uvria_COMM_PlayCommentary(tipo,80,-1,false);
}
