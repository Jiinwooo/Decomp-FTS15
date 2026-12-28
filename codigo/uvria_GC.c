/* Seleção de jogadores e entrada em bolas paradas. */
#include "uvria_CPlayer.h"
typedef struct {
 uint8_t desconhecido_0[5], indice, desconhecido_6, lado, desconhecido_8[4];uvria_CPlayer *jogador;
 int8_t camisa;uint8_t desconhecido_11[0x24 - 0x11], troca, desconhecido_25[0x92 - 0x25], inicio_toque, final;
} uvria_Controle_gc;
UVRIA_LAYOUT32(uvria_Controle_gc,camisa,0x10);
UVRIA_LAYOUT32(uvria_Controle_gc,inicio_toque,0x92);
typedef struct { uint8_t desconhecido_0,total,desconhecido_2[2];uvria_Controle_gc *controles[6]; int32_t individual; } uvria_GrupoControles_gc;
UVRIA_TAMANHO32(uvria_GrupoControles_gc,0x20);
typedef struct { uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer *elenco[2][11];uint8_t desconhecido_6c[0x89bc - 0x6c + UVRIA_PONTEIROS(56)];uvria_GrupoControles_gc grupos[2]; } uvria_TGame_gc;
UVRIA_LAYOUT32(uvria_TGame_gc,grupos,0x89bc);
UVRIA_JOGO(tGame) extern uvria_TGame_gc uvria_tGame;
UVRIA_JOGO(_Z19GC_AutoSelectPlayerP11TControllerbbb) extern void uvria_GC_AutoSelectPlayer(uvria_Controle_gc *controle,bool manual,bool repetir,bool forca);
UVRIA_JOGO(_Z30GL_CornerAllowGoalkeeperChargei) extern void uvria_GL_CornerAllowGoalkeeperCharge(int lado);
UVRIA_JOGO(_Z26LOG_SetPieceProcessControlv) extern void uvria_LOG_SetPieceProcessControl(void);
UVRIA_JOGO(_Z18PM_CornerCPUAITakev) extern void uvria_PM_CornerCPUAITake(void);
UVRIA_JOGO(_Z19PM_ThrowInCPUAITakev) extern void uvria_PM_ThrowInCPUAITake(void);
UVRIA_JOGO(_Z20PM_FreeKickCPUAITakev) extern void uvria_PM_FreeKickCPUAITake(void);
UVRIA_JOGO(_Z20PM_GoalKickAICpuTakev) extern void uvria_PM_GoalKickAICpuTake(void);
/* _Z18GC_SelectPlayerCPUP11TControllerb @0029b1c4 */
void uvria_GC_SelectPlayerCPU(uvria_Controle_gc *controle, bool preferir)
{
    uvria_GC_AutoSelectPlayer(controle,preferir,false,false);
}
/* _Z23GC_SelectPlayerReSelectbP11TController @0029b1d0 */
void uvria_GC_SelectPlayerReSelect(bool forca, uvria_Controle_gc *controle)
{
    uvria_GC_AutoSelectPlayer(controle,true,true,forca);
}
/* _Z29GC_SelectPlayerUserSelectionsP11TController @0029b1e4
*/
void uvria_GC_SelectPlayerUserSelections(uvria_Controle_gc *controle)
{
    uvria_CPlayer *j=controle->jogador;
    if (!j->trava_estado && (!controle->troca || j->acao_a)) return;
    uvria_GC_AutoSelectPlayer(uvria_tGame.grupos[controle->lado].controles[controle->indice],true,true,true);
}
/* _Z21GC_PlayerIsControlledii @002bd978
*/
uvria_Controle_gc * uvria_GC_PlayerIsControlled(int time, int camisa)
{
    uvria_GrupoControles_gc *g=&uvria_tGame.grupos[time];
    for(int i=0;i<g->total;++i) {
        uvria_Controle_gc *c=g->controles[i];
        if(c->camisa==camisa) { c->jogador=uvria_tGame.elenco[time][camisa]; return c; }
    }
    return NULL;
}
/* _Z27GC_ResetTouchInitialPressesv @002bdc84 */
void uvria_GC_ResetTouchInitialPresses(void)
{
    for (int t=0;t<2;++t)
        for (int i=0;i<2;++i)
            if (uvria_tGame.grupos[t].controles[i]) uvria_tGame.grupos[t].controles[i]->inicio_toque=0;
}
/* _Z21GC_IsExclusiveControlP11TController @002bde2c
*/
bool uvria_GC_IsExclusiveControl(uvria_Controle_gc *controle)
{
    uvria_GrupoControles_gc *g=&uvria_tGame.grupos[controle->lado];
    for(int i=0;i<g->total;++i) { uvria_Controle_gc *c=g->controles[i];
        if(c!=controle && c->camisa==controle->camisa) return true; }
    return false;
}
/* _Z32GC_GetPlayerControllerFromPlayerP7CPlayer @002bdebc
*/
uvria_Controle_gc * uvria_GC_GetPlayerControllerFromPlayer(uvria_CPlayer *jogador)
{
    uvria_GrupoControles_gc *g=&uvria_tGame.grupos[jogador->desconhecido_2c];
    for(int i=0;i<g->total;++i) if(g->controles[i]->jogador==jogador)return g->controles[i];
    return NULL;
}
/* _Z33GC_CornerControlCheckGoallyPushUpi @002cf9a0 */
int uvria_GC_CornerControlCheckGoallyPushUp(int time)
{
    uvria_GL_CornerAllowGoalkeeperCharge(time);
    return 0;
}
/* _Z16GC_CornerControlv @002cf9b0 */
void uvria_GC_CornerControl(void)
{
    uvria_PM_CornerCPUAITake();
    uvria_LOG_SetPieceProcessControl();
}
/* _Z18GC_FreeKickControlv @002d1eb0 */
void uvria_GC_FreeKickControl(void)
{
    uvria_PM_FreeKickCPUAITake();
    uvria_LOG_SetPieceProcessControl();
}
/* _Z18GC_GoalKickControlv @002d4584 */
void uvria_GC_GoalKickControl(void)
{
    uvria_PM_GoalKickAICpuTake();
    uvria_LOG_SetPieceProcessControl();
}
/* _Z17GC_ThrowInControlv @002d9dd0 */
void uvria_GC_ThrowInControl(void)
{
    uvria_PM_ThrowInCPUAITake();
    uvria_LOG_SetPieceProcessControl();
}
/* _Z25GC_GetDifferentControllerP11TController @002bda24
*/
uvria_Controle_gc * uvria_GC_GetDifferentController(uvria_Controle_gc *este)
{
    uvria_GrupoControles_gc *g=&uvria_tGame.grupos[este->lado];
    if (g->total>1) for(int i=0;i<g->total;++i) if(g->controles[i]!=este)return g->controles[i];
    return este;
}
