/* Atualização da câmera e de todas as peças gráficas do HUD da partida. */
#include "uvria_CGraphicsHUD.h"
UVRIA_JOGO(_ZN12CGraphicsHUD16s_pHUDComponentsE) extern uvria_CHudComponent *uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_TOTAL];
UVRIA_JOGO(_ZN12CGraphicsHUD18s_vPlayerMarkerPosE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPlayerMarkerPos[4];
UVRIA_JOGO(_ZN12CGraphicsHUD14s_vPowerBarPosE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPowerBarPos;
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float a,float b);
UVRIA_JOGO(_Z24GFXCAMERA_UpdateMatricesv) extern void uvria_GFXCAMERA_UpdateMatrices(void);
UVRIA_JOGO(_ZN12CGraphicsHUD19PlayerMarkerProcessEv) extern void uvria_CGraphicsHUD_PlayerMarkerProcess(void);
UVRIA_JOGO(_ZN12CGraphicsHUD20SetPieceTakerProcessEv) extern void uvria_CGraphicsHUD_SetPieceTakerProcess(void);
UVRIA_JOGO(_ZN18CHudCompPlayerName7ProcessEiP6TPoint) extern void uvria_CHudCompPlayerName_Process(uvria_CHudComponent *este,int32_t modo,uvria_TPoint *pos);
UVRIA_JOGO(_ZN20CHudCompPlayerMarker7ProcessEiP6TPoint) extern void uvria_CHudCompPlayerMarker_Process(uvria_CHudComponent *este,int32_t modo,uvria_TPoint *pos);
UVRIA_JOGO(_ZN16CHudCompPowerBar7ProcessEiP6TPoint) extern void uvria_CHudCompPowerBar_Process(uvria_CHudComponent *este,int32_t modo,uvria_TPoint *pos);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_ZN12CGraphicsHUD18ProcessNISMessagesEv) extern void uvria_CGraphicsHUD_ProcessNISMessages(void);
/* _ZN12CGraphicsHUD7ProcessEv @0036b894
*/
void uvria_CGraphicsHUD_Process(void)
{
    uvria_GFXCAMERA_ApplyIngameSettings(-1.0f,-1.0f);
    uvria_GFXCAMERA_UpdateMatrices();
    uvria_CGraphicsHUD_PlayerMarkerProcess();
    uvria_CGraphicsHUD_SetPieceTakerProcess();
    for (int32_t i=0;i<UVRIA_HUD_TOTAL;i++) {
        uvria_CHudComponent *peca=uvria_CGraphicsHUD_s_pHUDComponents[i];
        if (!peca) continue;
        switch (peca->desconhecido_4) {
        case 2: uvria_CHudCompPlayerName_Process(peca,0,uvria_CGraphicsHUD_s_vPlayerMarkerPos); break;
        case 3: uvria_CHudCompPlayerMarker_Process(peca,0,uvria_CGraphicsHUD_s_vPlayerMarkerPos); break;
        case 4: uvria_CHudCompPowerBar_Process(peca,0,&uvria_CGraphicsHUD_s_vPowerBarPos); break;
        default:
            if (peca->desconhecido_4>=0 && peca->desconhecido_4<UVRIA_HUD_TOTAL)
                peca->vt->Process(peca,0);
            break;
        }
    }
    if (uvria_NIS_Active(true) || uvria_NIS_QueueCount()>0)
        uvria_CGraphicsHUD_ProcessNISMessages();
}
