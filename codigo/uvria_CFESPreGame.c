/* Preparação da partida, carregamento e sincronização dos dois lados. */
#include "uvria_CFESPreGame.h"

typedef struct {
    uint8_t desconhecido_0[0x880 + UVRIA_PONTEIROS(1)];
    bool recebido;
    uint8_t desconhecido_881[3];
} uvria_Pacote_pre_jogo;
UVRIA_LAYOUT32(uvria_Pacote_pre_jogo, recebido, 0x880);
UVRIA_TAMANHO32(uvria_Pacote_pre_jogo, 0x884);
UVRIA_JOGO(g_cPreGameLink) extern uvria_Pacote_pre_jogo uvria_g_cPreGameLink[2];
UVRIA_JOGO(_ZTV11CFESPreGame) extern const void *const uvria_vt_CFESPreGame[];
UVRIA_JOGO(_ZN9CFEScreenC2Ev) extern uvria_CFEScreen *uvria_CFEScreen_cria(uvria_CFEScreen *este);
UVRIA_JOGO(_ZN9CFEScreenD2Ev) extern uvria_CFEScreen *uvria_CFEScreen_destroi(uvria_CFEScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bSetupTablesE) extern bool uvria_CLoadingScreen_atualiza_tabelas;
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(void);
UVRIA_JOGO(_ZN11CFESPreGame13ApplySyncDataEv) extern void uvria_CFESPreGame_ApplySyncData(void);
UVRIA_JOGO(_ZN14CLoadingScreen8Render3DEv) extern void uvria_CLoadingScreen_Render3D(void);
UVRIA_JOGO(_ZN14CLoadingScreen6RenderEb) extern void uvria_CLoadingScreen_Render(bool fundo);

/* _ZN11CFESPreGameC1Ev @0023982c */
uvria_CFESPreGame *uvria_CFESPreGame_cria(uvria_CFESPreGame *este)
{
    uvria_CFEScreen_cria(&este->tela);
    este->tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESPreGame + 2);
    este->dados = NULL;
    for (int i = 0; i < 3; ++i) este->componentes[i] = NULL;
    return este;
}

/* _ZN11CFESPreGame12InitHelpTextEv @00239cd8 */
void uvria_CFESPreGame_InitHelpText(uvria_CFESPreGame *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.ajuda, 0, uvria_FTSstring(54), -1);
    if (!uvria_XNET_bAreLinked)
        uvria_CFEHelpTextManager_NewHelpText(este->tela.ajuda, 6, NULL, -1);
}

/* _ZN11CFESPreGame20PreGamePacketReceiveEv @0023a790 */
void uvria_CFESPreGame_PreGamePacketReceive(void)
{
    for (int i = 0; i < 2; ++i) {
        if (uvria_g_cPreGameLink[i].recebido) {
            uvria_CLoadingScreen_atualiza_tabelas = true;
            uvria_g_cPreGameLink[i].recebido = false;
        }
    }
    uvria_CFESPreGame_ApplySyncData();
}

/* _ZN11CFESPreGame8Render3DEv @0023a944 */
void uvria_CFESPreGame_Render3D(uvria_CFESPreGame *este)
{
    (void)este;
    if (uvria_CMessageBoxHandler_GetActive()) return;
    uvria_CFEScreen_SetupDefaultOrthoCamera();
    uvria_CLoadingScreen_Render3D();
}

/* _ZN11CFESPreGame6RenderEv @0023a968
*/
void uvria_CFESPreGame_Render(uvria_CFESPreGame *este)
{
    uvria_CLoadingScreen_Render(false);
    for (int i = 0; i < 3; ++i) {
        uvria_CFEComponent *peca = este->componentes[i];
        if (peca) peca->vt->Render(peca);
    }
}

/* _ZN11CFESPreGameD0Ev @0023a9c4 */
void uvria_CFESPreGame_destroi_e_apaga(uvria_CFESPreGame *este)
{
    uvria_CFEScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN11CFESPreGame12IsFullscreenEv @0023a9d4 */
bool uvria_CFESPreGame_IsFullscreen(uvria_CFESPreGame *este)
{
    (void)este;
    return true;
}
