/* Calendário de jogos da temporada. */
#include "uvria_CFESSeasonSchedule.h"

UVRIA_JOGO(_ZTV18CFESSeasonSchedule) extern const void *const uvria_vt_CFESSeasonSchedule[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool limpar, bool som);

/* _ZN18CFESSeasonScheduleC2Ev @00255b3c */
uvria_CFESSeasonSchedule *uvria_CFESSeasonSchedule_cria(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonSchedule + 2);
    este->agenda = NULL;
    return este;
}

/* _ZN18CFESSeasonScheduleD2Ev @00255b70 */
uvria_CFESSeasonSchedule *uvria_CFESSeasonSchedule_destroi(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN18CFESSeasonScheduleD0Ev @00255b74 */
void uvria_CFESSeasonSchedule_destroi_e_apaga(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN18CFESSeasonSchedule12InitHelpTextEv @00255b84 */
void uvria_CFESSeasonSchedule_InitHelpText(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN18CFESSeasonSchedule4ExitEv @00256580
*/
void uvria_CFESSeasonSchedule_Exit(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->tabelas) {
        for (int i = 0; i < 2; ++i) {
            uvria_CFEComponent *tabela = este->tabelas[i];
            if (tabela) {
                tabela->vt->destroi_e_apaga(tabela);
                este->tabelas[i] = NULL;
            }
        }
        if (este->tabelas) uvria_apaga_vetor(este->tabelas);
    }
    este->tabelas = NULL;
    if (este->agenda) {
        este->agenda->vt->destroi_e_apaga(este->agenda);
        este->agenda = NULL;
    }
}

/* _ZN18CFESSeasonSchedule7ProcessEv @00256624
*/
void uvria_CFESSeasonSchedule_Process(uvria_CFESSeasonSchedule *este)
{
    if (este->agenda) este->agenda->vt->Process(este->agenda);
    for (int i = 0; i < 2; ++i) {
        uvria_CFEComponent *tabela = este->tabelas[i];
        if (tabela) tabela->vt->Process(tabela);
    }
    if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == 1)
        uvria_FE_BackToScreen(true, false, true);
}

/* _ZN18CFESSeasonSchedule6RenderEv @002566a0 */
void uvria_CFESSeasonSchedule_Render(uvria_CFESSeasonSchedule *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN18CFESSeasonSchedule12IsFullscreenEv @00256884 */
bool uvria_CFESSeasonSchedule_IsFullscreen(uvria_CFESSeasonSchedule *este)
{
    (void)este;
    return true;
}
