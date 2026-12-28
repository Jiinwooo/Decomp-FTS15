/* Seleção de jogador, lado do uniforme e opções de ajuda. */
#include "uvria_CFESSelectPlayer.h"

UVRIA_JOGO(_ZTV16CFESSelectPlayer) extern const void *const uvria_vt_CFESSelectPlayer[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN16CFESSelectPlayer13ms_pTeamTableE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pTeamTable;
UVRIA_JOGO(_ZN16CFESSelectPlayer16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pPlayerDialog;
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern void *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_bLoadGameE) extern bool uvria_CFESSelectPlayer_ms_bLoadGame;
UVRIA_JOGO(_ZN16CFESSelectPlayer11ms_bHomeKitE) extern bool uvria_CFESSelectPlayer_ms_bHomeKit;
UVRIA_JOGO(_ZN16CFESSelectPlayer8ms_eModeE) extern int32_t uvria_CFESSelectPlayer_ms_eMode;

/* _ZN16CFESSelectPlayerC2Ev @0023f4d4 */
uvria_CFESSelectPlayer *uvria_CFESSelectPlayer_cria(uvria_CFESSelectPlayer *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSelectPlayer + 2);
    uvria_CFESSelectPlayer_ms_pTeamTable = NULL;
    este->time = NULL;
    este->campo = NULL;
    uvria_CFESSelectPlayer_ms_pPlayerDialog = NULL;
    uvria_CFESSelectPlayer_ms_pPlayerInfo = NULL;
    uvria_CFESSelectPlayer_ms_bLoadGame = false;
    este->menu = NULL;
    return este;
}

/* _ZN16CFESSelectPlayerD2Ev @0023f550 */
uvria_CFESSelectPlayer *uvria_CFESSelectPlayer_destroi(uvria_CFESSelectPlayer *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN16CFESSelectPlayerD0Ev @0023f554 */
void uvria_CFESSelectPlayer_destroi_e_apaga(uvria_CFESSelectPlayer *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN16CFESSelectPlayer16SetPlayerKitTeamEb @0023f564 */
void uvria_CFESSelectPlayer_SetPlayerKitTeam(bool mandante)
{
    uvria_CFESSelectPlayer_ms_bHomeKit = mandante;
}

/* _ZN16CFESSelectPlayer12InitHelpTextEv @002400b8
*/
void uvria_CFESSelectPlayer_InitHelpText(uvria_CFESSelectPlayer *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    int32_t modo = uvria_CFESSelectPlayer_ms_eMode;
    if (modo == 2 || modo == 3) {
        uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(55), -1);
        uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    } else if (modo == 1) {
        uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(0x880), -1);
    }
}

/* _ZN16CFESSelectPlayer6RenderEv @00240bf8
*/
void uvria_CFESSelectPlayer_Render(uvria_CFESSelectPlayer *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (uvria_CFESSelectPlayer_ms_eMode == 0) este->menu->vt->Render(este->menu);
    uvria_CFEHelpTextManager_Render(este->tela.tela.ajuda);
}

/* _ZN16CFESSelectPlayer12IsFullscreenEv @00240c64 */
bool uvria_CFESSelectPlayer_IsFullscreen(uvria_CFESSelectPlayer *este)
{
    (void)este;
    return true;
}
