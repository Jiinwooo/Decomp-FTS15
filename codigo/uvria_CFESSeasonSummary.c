/* Resumo da temporada e verificação dos objetivos. */
#include "uvria_CFESSeasonSummary.h"

UVRIA_JOGO(_ZTV17CFESSeasonSummary) extern const void *const uvria_vt_CFESSeasonSummary[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);

static void encerra(uvria_CFESSeasonSummary *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    /* A tela libera apenas as três primeiras tabelas. */
    for (int i = 0; i < 3; ++i) {
        uvria_CFEComponent *tabela = este->tabelas[i];
        if (tabela) {
            tabela->vt->destroi_e_apaga(tabela);
            este->tabelas[i] = NULL;
        }
    }
}

static void finaliza(uvria_CFESSeasonSummary *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonSummary + 2);
    encerra(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN17CFESSeasonSummaryC2Ev @0025cabc */
uvria_CFESSeasonSummary *uvria_CFESSeasonSummary_cria(uvria_CFESSeasonSummary *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonSummary + 2);
    for (int i = 0; i < 5; ++i) este->tabelas[i] = NULL;
    return este;
}

/* _ZN17CFESSeasonSummaryD1Ev @0025cafc
*/
uvria_CFESSeasonSummary *uvria_CFESSeasonSummary_destroi(uvria_CFESSeasonSummary *este)
{
    finaliza(este);
    return este;
}

/* _ZN17CFESSeasonSummaryD0Ev @0025cb98
*/
void uvria_CFESSeasonSummary_destroi_e_apaga(uvria_CFESSeasonSummary *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN17CFESSeasonSummary4ExitEv @0025cc3c
*/
void uvria_CFESSeasonSummary_Exit(uvria_CFESSeasonSummary *este)
{
    encerra(este);
}

/* _ZN17CFESSeasonSummary12InitHelpTextEv @0025eaa0 */
void uvria_CFESSeasonSummary_InitHelpText(uvria_CFESSeasonSummary *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(54), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 17, uvria_FTSstring(0x395), -1);
}

/* _ZN17CFESSeasonSummary12IsFullscreenEv @0025f124 */
bool uvria_CFESSeasonSummary_IsFullscreen(uvria_CFESSeasonSummary *este)
{
    (void)este;
    return true;
}
