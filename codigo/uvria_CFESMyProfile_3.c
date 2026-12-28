/* Navegação e atualização dos seis quadros da tela de perfil. */
#include "uvria_CFESMyProfile.h"
typedef struct uvria_Menu_perfil_3 uvria_Menu_perfil_3;
typedef struct {
    void (*destroi)(uvria_Menu_perfil_3 *);
    void (*destroi_e_apaga)(uvria_Menu_perfil_3 *);
    bool (*Process)(uvria_Menu_perfil_3 *);
    void (*Render)(uvria_Menu_perfil_3 *);
} uvria_Menu_perfil_vt_3;
struct uvria_Menu_perfil_3 {
    const uvria_Menu_perfil_vt_3 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t transicao[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0xb4-0x24];
    int32_t selecao;
};
UVRIA_LAYOUT32(uvria_Menu_perfil_3,selecao,0xb4);
UVRIA_JOGO(_ZN13CFESMyProfile7m_pMenuE) extern uvria_Menu_perfil_3 *uvria_CFESMyProfile_menu;
UVRIA_JOGO(_ZN20CLeaderboardDownload15ProcessDownloadEv) extern void uvria_CLeaderboardDownload_ProcessDownload(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN16CFESReplayViewer9FindFilesEv) extern int32_t uvria_CFESReplayViewer_FindFiles(void);
UVRIA_JOGO(_ZN20CXGSSocialNetworking15ShowLeaderboardEii) extern void uvria_CXGSSocialNetworking_ShowLeaderboard(int32_t qual,int32_t intervalo);
UVRIA_JOGO(_ZN20CXGSSocialNetworking16ShowAchievementsEi) extern void uvria_CXGSSocialNetworking_ShowAchievements(int32_t qual);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool b,bool c);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
/* _ZN13CFESMyProfile7ProcessEv @00232b1c
*/
void uvria_CFESMyProfile_Process(uvria_CFESMyProfile *este)
{
    uvria_CLeaderboardDownload_ProcessDownload();
    uvria_CFEPanelScreen_Process(&este->tela);
    for (int32_t i=0;i<6;i++) {
        uvria_CFEComponent *quadro=este->quadros->itens[i];
        if (quadro) quadro->vt->Process(quadro);
    }
    uvria_Menu_perfil_3 *menu=uvria_CFESMyProfile_menu;
    if (menu->vt->Process(menu)) {
        int32_t destino=-1;
        switch (uvria_CFESMyProfile_menu->selecao) {
        case 0: destino=2; break;
        case 1: destino=9; break;
        case 2:
            if (uvria_CFESReplayViewer_FindFiles()) destino=0x19;
            else {
                const uvria_letra *titulo=uvria_FTSstring(0x3ad);
                const uvria_letra *mensagem=uvria_FTSstring(0x552);
                uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
            }
            break;
        case 3: destino=7; break;
        case 4: uvria_CXGSSocialNetworking_ShowLeaderboard(8,-1); break;
        case 5: uvria_CXGSSocialNetworking_ShowAchievements(8); break;
        }
        if (destino>=0) uvria_FE_ForwardToScreen(destino,true,NULL,NULL);
    }
    int32_t ajuda=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (ajuda==18) uvria_FE_ForwardToScreen(0xf,true,NULL,NULL);
    else if (ajuda==1) uvria_FE_BackToScreen(true,false,true);
}
