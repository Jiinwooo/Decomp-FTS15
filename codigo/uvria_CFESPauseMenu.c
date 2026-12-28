/* Pausa da partida e estado compartilhado das duas equipes. */
#include "uvria_CFESPauseMenu.h"
#include "uvria_CMatchSetup.h"
typedef struct { uint16_t sequencia,temporizador; uint8_t ativa,pronto,confirmado,reserva; } uvria_Cabecalho_pausa;
typedef struct { int32_t valor; uint8_t opcao; } uvria_Selecao_pausa;
typedef struct {
    uvria_Cabecalho_pausa cabecalho; uvria_CTeamManagement tecnico; uvria_Selecao_pausa selecao;
} uvria_Pacote_pausa;
UVRIA_LAYOUT32(uvria_Pacote_pausa, tecnico,8);
UVRIA_LAYOUT32(uvria_Pacote_pausa, selecao,0x874);
UVRIA_TAMANHO32(uvria_Pacote_pausa,0x87c);
UVRIA_JOGO(g_cPauseMenuLink) extern uvria_Pacote_pausa uvria_g_cPauseMenuLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_Cabecalho_pausa *este);
UVRIA_JOGO(_ZN13CFESPauseMenu19ms_bPauseMenuActiveE) extern bool uvria_CFESPauseMenu_ativo;
UVRIA_JOGO(_ZN13CFESPauseMenu14ms_bMPTimerSetE) extern bool uvria_CFESPauseMenu_tempo_definido;
UVRIA_JOGO(_ZTV13CFESPauseMenu) extern const void *const uvria_vt_CFESPauseMenu[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
/* _ZN13CFESPauseMenuC2Ev @00236588 */
uvria_CFESPauseMenu *uvria_CFESPauseMenu_cria(uvria_CFESPauseMenu *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESPauseMenu + 2);
    este->menu=NULL; return este;
}
static void uvria_limpa_pacotes_pausa(void)
{
    for (int32_t i=0; i<2; ++i) {
        uvria_Cabecalho_pausa *p=&uvria_g_cPauseMenuLink[i].cabecalho;
        p->pronto=0; p->confirmado=0; uvria_CXSyncPacket_Clear(p);
    }
}
static void uvria_destroi_pausa(uvria_CFESPauseMenu *este)
{
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESPauseMenu + 2);
    uvria_limpa_pacotes_pausa();
    uvria_CFESPauseMenu_ativo=false; uvria_CFESPauseMenu_tempo_definido=false;
    uvria_CFEPanelScreen_destroi(&este->tela);
}
/* _ZN13CFESPauseMenuD2Ev @002365bc */
uvria_CFESPauseMenu *uvria_CFESPauseMenu_destroi(uvria_CFESPauseMenu *este)
{
    uvria_destroi_pausa(este); return este;
}
/* _ZN13CFESPauseMenuD0Ev @00236644 */
void uvria_CFESPauseMenu_destroi_e_apaga(uvria_CFESPauseMenu *este)
{
    uvria_destroi_pausa(este); uvria_apaga(este);
}
/* _ZN13CFESPauseMenu12InitHelpTextEv @00237ba0 */
void uvria_CFESPauseMenu_InitHelpText(uvria_CFESPauseMenu *este)
{
    /* O original consulta o modo da partida, mas o resultado não altera os botões. */
    (void)uvria_CMatchSetup_ms_tInfo.modo;
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    const uvria_letra *texto=uvria_FTSstring(0x29a);
    uvria_CFEHelpTextManager_NewHelpText(ajuda,0,texto,-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,0x13,NULL,-1);
}
/* _ZN13CFESPauseMenu12IsFullscreenEv @002393f4 */
bool uvria_CFESPauseMenu_IsFullscreen(const uvria_CFESPauseMenu *este)
{
    (void)este; return true;
}

typedef struct { uint8_t inicio_do_item[4]; uvria_Selecao_pausa *selecao; uint8_t desconhecido_8[0x20-8 + UVRIA_PONTEIROS(5)]; } uvria_Controle_pausa;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam equipes[2];
    uint8_t desconhecido_4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)]; uint8_t lado;
    uint8_t desconhecido_863d[0x89bc - 0x863d + UVRIA_PONTEIROS(7)]; uvria_Controle_pausa controles[2];
    uint8_t desconhecido_89fc[0x8a91 - 0x89fc]; uint8_t estado;
    uint8_t desconhecido_8a92[0x8aac-0x8a92]; uint8_t compacto;
} uvria_Partida_pausa;
UVRIA_LAYOUT32(uvria_Partida_pausa,lado,0x863c);
UVRIA_LAYOUT32(uvria_Partida_pausa,controles,0x89bc);
UVRIA_LAYOUT32(uvria_Partida_pausa,compacto,0x8aac);
UVRIA_JOGO(tGame) extern uvria_Partida_pausa uvria_tGame;
UVRIA_JOGO(_ZN13CXGSBannerAds17GetIsBannerActiveEv) extern bool uvria_CXGSBannerAds_GetIsBannerActive(void);
UVRIA_JOGO(_ZN13CXGSBannerAds11GetAdHeightEbfb) extern int32_t uvria_CXGSBannerAds_GetAdHeight(bool a,float escala,bool b);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN14CFEPanelScreen11SetupPanelsEib) extern void uvria_CFEPanelScreen_SetupPanels(uvria_CFEPanelScreen *este,int32_t coluna,bool principal);
UVRIA_JOGO(_ZN16CFETeamMatchStat4InitEfb) extern void uvria_CFETeamMatchStat_Init(uvria_CFEComponent *este,float escala,bool atualizar);
/* _ZN13CFESPauseMenu14SetAdPanelSizeEv @00238a60
*/
void uvria_CFESPauseMenu_SetAdPanelSize(uvria_CFESPauseMenu *este)
{
    int32_t altura=0;
    if (uvria_CXGSBannerAds_GetIsBannerActive()) {
        int32_t pixels=uvria_CXGSBannerAds_GetAdHeight(false,-1.0f,false);
        altura=(int32_t)((float)pixels*(uvria_CContext_s_fViewportHeight/uvria_CContext_s_fHardwareHeight)+2.0f);
    }
    if (este->altura_anuncio>=altura) return;
    este->altura_anuncio=altura;
    float linhas=uvria_tGame.compacto ? 3.0f : 5.0f;
    float parte=altura-22<20 ? 20.0f : (float)(altura-22);
    float peso=1.0f/(((uvria_CContext_s_fViewportHeight-22.0f-22.0f)/linhas)/parte);
    float anterior=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0)->peso_altura;
    uvria_CFEPanelScreen_GetPanel(&este->tela,0,0)->peso_altura=peso;
    /* O primeiro peso da tela fica no início da extensão ainda opaca da base compartilhada. */
    float soma;
    memcpy(&soma,este->tela.desconhecido_dc,sizeof soma);
    soma=(peso-anterior)+soma;
    memcpy(este->tela.desconhecido_dc,&soma,sizeof soma);
    for (int32_t i=0;i<4;++i) uvria_CFEPanelScreen_SetupPanels(&este->tela,i,i==0);
    if (este->estatistica) uvria_CFETeamMatchStat_Init(este->estatistica,0.0f,true);
}
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement *este);
static uvria_Pacote_pausa *uvria_pacote_pausa(bool outro)
{
    return &uvria_g_cPauseMenuLink[outro ? 1 - uvria_XNET_iLinkNumber : uvria_XNET_iLinkNumber];
}
/* _ZN13CFESPauseMenu19LocalDataSyncFinishEv @00238cac
*/
void uvria_CFESPauseMenu_LocalDataSyncFinish(void)
{
    if (!uvria_XNET_bAreLinked) return;
    int32_t adversario=1-uvria_tGame.lado;
    uvria_CTeamManagement *time=uvria_CTeam_GetTeamMan(&uvria_tGame.equipes[adversario]);
    uvria_CTeamLineup *esc=uvria_CTeamManagement_GetLineup(time);
    const uvria_CTeamLineup *recebida=uvria_CTeamManagement_GetLineup(&uvria_pacote_pausa(true)->tecnico);
    memcpy(esc,recebida,sizeof *esc);
    uvria_CTeamTactics *tat=uvria_CTeamManagement_GetTactics(time);
    *tat=*uvria_CTeamManagement_GetTactics(&uvria_pacote_pausa(true)->tecnico);
    uvria_CTeamRoles *fun=uvria_CTeamManagement_GetRoles(time);
    *fun=*uvria_CTeamManagement_GetRoles(&uvria_pacote_pausa(true)->tecnico);
    uvria_CTeamManagement_Save(uvria_CTeam_GetTeamMan(&uvria_tGame.equipes[0]));
    uvria_CTeamManagement_Save(uvria_CTeam_GetTeamMan(&uvria_tGame.equipes[1]));
    uvria_Selecao_pausa *selecao=uvria_tGame.controles[adversario].selecao;
    const uvria_Selecao_pausa *origem=&uvria_pacote_pausa(true)->selecao;
    int32_t valor=origem->valor; selecao->opcao=origem->opcao; selecao->valor=valor;
}
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
/* _ZN13CFESPauseMenu6RenderEv @00238fb0 */
void uvria_CFESPauseMenu_Render(uvria_CFESPauseMenu *este)
{
    (void)uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,uvria_CFEComponent_s_fAlpha_General);
    uvria_FTS2D_DrawRectCol(0,0,uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight,0x801e1e1eu);
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if (este->menu) este->menu->vt->Render(este->menu);
    if (este->aviso) este->aviso->vt->Render(este->aviso);
}
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFECompControl5ClearEv) extern void uvria_CFECompControl_Clear(void);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN9CFEScreen25StopMusicPlayerTransitionEv) extern void uvria_CFEScreen_StopMusicPlayerTransition(void);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
static void uvria_libera_peca_pausa(uvria_CFEComponent **alvo)
{
    if (*alvo) { (*alvo)->vt->destroi_e_apaga(*alvo); *alvo=NULL; }
}
/* _ZN13CFESPauseMenu4ExitEv @00239070
*/
void uvria_CFESPauseMenu_Exit(uvria_CFESPauseMenu *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_CFECompControl_Clear();
    uvria_limpa_pacotes_pausa();
    if ((uint8_t)(uvria_tGame.estado - 1)>=3) uvria_SNDFE_Music_Pause();
    uvria_CFESPauseMenu_ativo=false; uvria_CFESPauseMenu_tempo_definido=false;
    uvria_libera_peca_pausa(&este->menu);
    uvria_libera_peca_pausa(&este->estatistica);
    uvria_libera_peca_pausa(&este->estatistica_aux);
    uvria_libera_peca_pausa(&este->aviso);
    if (este->quadros) {
        if (este->quadros[0]) {
            uvria_CFEComponent *p=este->quadros[0]; p->vt->destroi_e_apaga(p);
            este->quadros[0]=NULL;
        }
        if (este->quadros) uvria_apaga_vetor(este->quadros);
    }
    este->quadros=NULL; uvria_CFEScreen_StopMusicPlayerTransition();
}
/* _ZN13CFESPauseMenu16LocalDataSyncSetEv @002391ec
*/
void uvria_CFESPauseMenu_LocalDataSyncSet(void)
{
    if (!uvria_XNET_bAreLinked) return;
    int32_t lado=uvria_tGame.lado;
    uvria_CTeamManagement *time=uvria_CTeam_GetTeamMan(&uvria_tGame.equipes[lado]);
    uvria_CTeamLineup *esc=uvria_CTeamManagement_GetLineup(&uvria_pacote_pausa(false)->tecnico);
    const uvria_CTeamLineup *enviada=uvria_CTeamManagement_GetLineup(time);
    memcpy(esc,enviada,sizeof *esc);
    uvria_CTeamTactics *tat=uvria_CTeamManagement_GetTactics(&uvria_pacote_pausa(false)->tecnico);
    *tat=*uvria_CTeamManagement_GetTactics(time);
    uvria_CTeamRoles *fun=uvria_CTeamManagement_GetRoles(&uvria_pacote_pausa(false)->tecnico);
    *fun=*uvria_CTeamManagement_GetRoles(time);
    const uvria_Selecao_pausa *origem=uvria_tGame.controles[lado].selecao;
    uvria_Selecao_pausa *selecao=&uvria_pacote_pausa(false)->selecao;
    int32_t valor=origem->valor; selecao->opcao=origem->opcao; selecao->valor=valor;
}
