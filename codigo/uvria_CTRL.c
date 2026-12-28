/* Controles ativos, permissões locais de pausa e limpeza das teclas. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t status[4],demais[2]; } uvria_Botao_ctrl;
typedef struct { uint8_t anteriores[0x34 + UVRIA_PONTEIROS(1)];uvria_Botao_ctrl botoes[4];uint8_t desc_4c[0x68 - 0x4c],pediu; } uvria_Controle_ctrl;
typedef struct { uint8_t desconhecido_0,total,resto[2];uvria_Controle_ctrl *controles[6];int permite; } uvria_Grupo_ctrl;
UVRIA_TAMANHO32(uvria_Grupo_ctrl,0x20);
typedef struct { uint8_t dados[0x89bc + UVRIA_PONTEIROS(81)];uvria_Grupo_ctrl equipes[2]; } uvria_Partida_ctrl;
UVRIA_JOGO(tGame) extern uvria_Partida_ctrl uvria_tGame;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z10NIS_Activeb) extern uint8_t uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
/* _Z30CTRL_GetTeamControlActiveCounti @002bdc5c
*/
unsigned uvria_CTRL_GetTeamControlActiveCount(int time)
{
    return uvria_tGame.equipes[time].total;
}
/* _Z36CTRL_ControllersCanRequestCPUActionsi @002be3b8
*/
bool uvria_CTRL_ControllersCanRequestCPUActions(int time)
{
    return uvria_tGame.equipes[time].permite==1;
}
/* _Z38CTRL_GetControllerRequestingCPUActionsi @002be3e8
*/
uvria_Controle_ctrl * uvria_CTRL_GetControllerRequestingCPUActions(int time)
{
    uvria_Grupo_ctrl *g=&uvria_tGame.equipes[time];if(g->permite!=1)return NULL;
    for(int i=0;i<g->total;++i) if(g->controles[i]->pediu)return g->controles[i];
    return NULL;
}
/* _Z32CTRL_ControllerAllowedPauseInputP11TController @002be4dc */
bool uvria_CTRL_ControllerAllowedPauseInput(uvria_Controle_ctrl *controle)
{
    (void)controle;if(uvria_NIS_Active(false))return false;
    if(uvria_XNET_bAreLinked)(void)uvria_CXNetworkGame_GameIsOnline();return true;
}
/* _Z16CTRL_ButtonClearP17TControllerButton @002be530 */
void uvria_CTRL_ButtonClear(uvria_Botao_ctrl *botao)
{
    memset(botao->status,0,sizeof(botao->status));
}
/* _Z17CTRL_ButtonsClearP11TController @002be53c */
void uvria_CTRL_ButtonsClear(uvria_Controle_ctrl *controle)
{
    for(int i=0;i<4;++i) memset(controle->botoes[i].status,0,sizeof(controle->botoes[i].status));
}
