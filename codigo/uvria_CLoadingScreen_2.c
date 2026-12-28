/* Desenho dos painéis durante o carregamento. */
#include "uvria_CFEPanel.h"
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pPanelE) extern uvria_CFEPanel *uvria_CLoadingScreen_ms_pPanel[7];
UVRIA_JOGO(_ZN8CFEPanel16RenderForegroundEv) extern void uvria_CFEPanel_RenderForeground(uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFEPanel16RenderComponentsEv) extern void uvria_CFEPanel_RenderComponents(uvria_CFEPanel *);
/* _ZN14CLoadingScreen12RenderPanelsEv @001a2468
*/
void uvria_CLoadingScreen_RenderPanels(void)
{
    for (int32_t i=0;i<7;++i) {
        uvria_CFEPanel *p=uvria_CLoadingScreen_ms_pPanel[i];
        if(p) {
            p->peca.vt->Render(&p->peca);
            uvria_CFEPanel_RenderForeground(p);
            uvria_CFEPanel_RenderComponents(p);
        }
    }
}

typedef struct { uint8_t desconhecido_0[0x8a68 + UVRIA_PONTEIROS(6)]; bool sem_dica; uint8_t desconhecido_8a69[0x8be4-0x8a69]; int32_t idioma; } uvria_PerfilDica_2;
UVRIA_LAYOUT32(uvria_PerfilDica_2,sem_dica,0x8a68);
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilDica_2 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN14CLoadingScreen12ms_pTeamInfoE) extern uvria_CFEComponent *uvria_CLoadingScreen_ms_pTeamInfo[2];
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bNumberTeamsE) extern int32_t uvria_CLoadingScreen_ms_bNumberTeams;
UVRIA_JOGO(_ZN14CLoadingScreen14ms_iHintAndTipE) extern int32_t uvria_CLoadingScreen_ms_iHintAndTip;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_fLoadPercentE) extern float uvria_CLoadingScreen_ms_fLoadPercent;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t,float,const uvria_letra *,...);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
/* _ZN14CLoadingScreen10RenderInfoEv @001a26f0
*/
void uvria_CLoadingScreen_RenderInfo(void)
{
    uvria_CFEComponent *p=uvria_CLoadingScreen_ms_pTeamInfo[0];
    if(p) p->vt->Render(p);
    if(uvria_CLoadingScreen_ms_bNumberTeams!=1) {
        p=uvria_CLoadingScreen_ms_pTeamInfo[1];
        if(p) p->vt->Render(p);
        return;
    }
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    float w=uvria_CFEComponent_GetDrawW(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    float h=uvria_CFEComponent_GetDrawH(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    const uvria_letra *texto=uvria_FTSstring(uvria_CLoadingScreen_ms_iHintAndTip);
    if(!uvria_MP_cMyProfile.sem_dica&&uvria_CLoadingScreen_ms_fLoadPercent<100.0f) texto=uvria_FTSstring(0x2fc);
    float largura=w-8.0f,altura=h-8.0f,escala=1.0f;
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,texto);
    while(dim.y>altura || dim.y==0.0f) {
        escala-=0.1f;
        uvria_FESU_SetFontScale(escala,-1.0f);
        dim=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,texto);
    }
    uvria_XGSFont_SetColour(0xff242424u,0);
    float x=uvria_CFEComponent_GetDrawX(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    float y=uvria_CFEComponent_GetDrawY(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    uvria_XGSFont_PrintWrapfUnicode(w*0.5f+x,(h*0.5f+y)-dim.y*0.5f,2,largura,altura,texto);
}

#include "uvria_CFEKitSelector_2.h"
#include "uvria_CTeam.h"
typedef struct {int32_t tipo,indice;uvria_TPlayerInfo *jogador;int32_t linha,coluna;} uvria_SelecaoLoading_2;
typedef struct {uvria_CFEComponent peca;uvria_CFEComponent *tabela,*reservas,*extras,*stats;uint8_t mostrar[4];uint32_t flags;uvria_CTeam *time;uvria_CTeamManagement *tecnico;uvria_SelecaoLoading_2 selecao[2];int32_t ativa;uint8_t unica,mostra_stats,alterada,desconhecido_f3;} uvria_TabelaLoading_2;
UVRIA_TAMANHO32(uvria_TabelaLoading_2,0xf4);
UVRIA_LAYOUT32(uvria_TabelaLoading_2,tabela,0xa4);
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pKitSelectorE) extern uvria_KitSelector_2 *uvria_CLoadingScreen_ms_pKitSelector;
UVRIA_JOGO(_ZN14CLoadingScreen13ms_pKitRenderE) extern void *uvria_CLoadingScreen_ms_pKitRender[2];
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pPlayerTableE) extern uvria_TabelaLoading_2 *uvria_CLoadingScreen_ms_pPlayerTable[2];
UVRIA_JOGO(_ZN14CLoadingScreen13ms_fStartTimeE) extern float uvria_CLoadingScreen_ms_fStartTime;
UVRIA_JOGO(_ZN14CLoadingScreen11ms_bStartedE) extern bool uvria_CLoadingScreen_ms_bStarted;
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_ZN11CMatchSetup23SetInGameTeamManagementEv) extern void uvria_CMatchSetup_SetInGameTeamManagement(void);
UVRIA_JOGO(_ZN11CMatchSetup12SetMatchKitsEii) extern void uvria_CMatchSetup_SetMatchKits(int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEKitSelector22UpdateKitTextureRenderEibb) extern void *uvria_CFEKitSelector_UpdateKitTextureRender(uvria_KitSelector_2 *,int32_t,bool,bool);
/* _ZN14CLoadingScreen5StartEv @001a2d2c
*/
void uvria_CLoadingScreen_Start(void)
{
    uvria_CLoadingScreen_ms_fStartTime=(float)uvria_SYSCORE_GetTick()/1000.0f;
    uvria_CLoadingScreen_ms_bStarted=true;
    uvria_CMatchSetup_SetInGameTeamManagement();
    if(uvria_CLoadingScreen_ms_pKitSelector) {
        uvria_CMatchSetup_SetMatchKits(uvria_CLoadingScreen_ms_pKitSelector->kits[0],uvria_CLoadingScreen_ms_pKitSelector->kits[1]);
        uvria_CLoadingScreen_ms_pKitRender[1]=uvria_CFEKitSelector_UpdateKitTextureRender(uvria_CLoadingScreen_ms_pKitSelector,1,true,true);
        uvria_CLoadingScreen_ms_pKitRender[0]=uvria_CFEKitSelector_UpdateKitTextureRender(uvria_CLoadingScreen_ms_pKitSelector,0,true,true);
        uvria_KitSelector_2 *g=uvria_CLoadingScreen_ms_pKitSelector;
        if(g) { g->peca.vt->destroi_e_apaga(&g->peca); uvria_CLoadingScreen_ms_pKitSelector=NULL; }
    }
    for(int32_t i=0;i<2;++i) {
        uvria_TabelaLoading_2 *p=uvria_CLoadingScreen_ms_pPlayerTable[i];
        if(p) {
            uvria_CFEComponent *t=p->tabela;
            void (*seth)(uvria_CFEComponent *,float)=t->vt->SetH;
            float h=uvria_CFEComponent_GetDrawH(&uvria_CLoadingScreen_ms_pPanel[i*4]->peca);
            seth(t,(h-20.0f)-2.0f);
        }
    }
}

UVRIA_JOGO(_Z27XGSFont_GetUnicodeTextWidthPKwz) extern float uvria_XGSFont_GetUnicodeTextWidth(const uvria_letra *,...);
UVRIA_JOGO(_Z28XGSFont_PrintWrapRotfUnicodeff13EFontWrapTypefffffPKwz) extern void uvria_XGSFont_PrintWrapRotfUnicode(float,float,int32_t,float,float,float,float,float,const uvria_letra *,...);
/* _ZN14CLoadingScreen21RenderInitialFlowTextEv @001a2944
*/
void uvria_CLoadingScreen_RenderInitialFlowText(void)
{
    int32_t idioma=uvria_MP_cMyProfile.idioma;
    uvria_XGSFont_SetColour(0xff000000u,0);
    uvria_XGSFont_SetAlign(0);
    uint32_t idx=(uint32_t)idioma-1u;
    float a,b,c,escala=1.0f;
    if(idx<4) {
        static const float aa[4]={0.35f,0.35f,0.3375f,0.35f};
        static const float bb[4]={0.3375f,0.3375f,0.35f,0.3625f};
        a=aa[idx];b=bb[idx];c=0.425f;
    } else {
        if(idioma==5) escala=1.25f;
        c=idioma==5?0.45f:0.425f;
        a=b=idioma==5?0.45f:0.35f;
    }
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(escala,-1.0f);
    float largura=uvria_XGSFont_GetUnicodeTextWidth(uvria_FTSstring(0x75f));
    uvria_FESU_SetFontScale(escala*(250.0f/largura),escala);
    for(int32_t i=0;i<5;++i)
        uvria_XGSFont_PrintWrapRotfUnicode(4.0f+(float)i*0.25f,105.0f,2,300.0f,250.0f,0,0,0,uvria_FTSstring(0x75f));
    uvria_FESU_SetFontScale(a,-1.0f);
    uvria_XGSFont_PrintWrapRotfUnicode(5.0f,130.0f,2,225.0f,200.0f,0,0,0,uvria_FTSstring(0x760));
    uvria_FESU_SetFontScale(b,-1.0f);
    uvria_XGSFont_PrintWrapRotfUnicode(5.0f,185.0f,2,105.0f,200.0f,0,0,0,uvria_FTSstring(0x761));
    uvria_FESU_SetFontScale(b*0.5f,-1.0f);
    uvria_XGSFont_PrintWrapRotfUnicode(115.0f,290.0f,2,50.0f,200.0f,0,0,0,uvria_FTSstring(0x760));
    uvria_XGSFont_PrintWrapRotfUnicode(167.5f,290.0f,2,50.0f,200.0f,0,0,0,uvria_FTSstring(0x761));
    uvria_FESU_SetFontScale(c,-1.0f);
    uvria_XGSFont_PrintWrapRotfUnicode(265.0f,91.0f,2,240.0f,200.0f,0.175f,0,0,uvria_FTSstring(0x762));
}

#include "uvria_CMatchSetup.h"
#include "uvria_CFEHelpTextManager.h"
typedef struct {uint8_t desconhecido[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_LoadingContexto_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_LoadingContexto_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN14CLoadingScreen10ms_bInitedE) extern bool uvria_CLoadingScreen_ms_bInited;
UVRIA_JOGO(_ZN14CLoadingScreen18ms_cLoadingMessageE) extern char uvria_CLoadingScreen_ms_cLoadingMessage[128];
UVRIA_JOGO(_ZN14CLoadingScreen19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CLoadingScreen_ms_pHelpTextManager;
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pTitleE) extern uvria_CFEComponent *uvria_CLoadingScreen_ms_pTitle;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern void *uvria_CXGSTexture_destroi(void *);
UVRIA_JOGO(_ZN18CFEHelpTextManagerD2Ev) extern uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_destroi(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z24GFXFADE_SetUpWithoutFadev) extern void uvria_GFXFADE_SetUpWithoutFade(void);
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t,int32_t);
UVRIA_JOGO(_ZN13CXGSBannerAds9AddBannerEi) extern void uvria_CXGSBannerAds_AddBanner(int32_t);
/* _ZN14CLoadingScreen8ShutdownEb @001a3908
*/
void uvria_CLoadingScreen_Shutdown(bool anuncios)
{
    uvria_CLoadingScreen_ms_bInited=false;uvria_CLoadingScreen_ms_bStarted=false;
    (void)uvria_strlcpy(uvria_CLoadingScreen_ms_cLoadingMessage,"",128);
    uvria_CLoadingScreen_ms_cLoadingMessage[127]=0;
    if(uvria_CLoadingScreen_ms_pKitSelector) {
        uvria_CFEComponent *p=&uvria_CLoadingScreen_ms_pKitSelector->peca;
        p->vt->destroi_e_apaga(p);uvria_CLoadingScreen_ms_pKitSelector=NULL;
    }
    for(int i=0;i<2;++i) if(uvria_CLoadingScreen_ms_pKitRender[i]) {
        uvria_apaga(uvria_CXGSTexture_destroi(uvria_CLoadingScreen_ms_pKitRender[i]));
        uvria_CLoadingScreen_ms_pKitRender[i]=NULL;
    }
    if(uvria_CLoadingScreen_ms_pHelpTextManager) {
        uvria_apaga(uvria_CFEHelpTextManager_destroi(uvria_CLoadingScreen_ms_pHelpTextManager));
        uvria_CLoadingScreen_ms_pHelpTextManager=NULL;
    }
    if(uvria_CLoadingScreen_ms_pTitle) {
        uvria_CFEComponent *p=uvria_CLoadingScreen_ms_pTitle;
        p->vt->destroi_e_apaga(p);uvria_CLoadingScreen_ms_pTitle=NULL;
    }
    if(uvria_CContext_ms_pThis->direcao!=2) uvria_GFXFADE_SetUpWithoutFade();
    for(int i=0;i<2;++i) if(uvria_CLoadingScreen_ms_pTeamInfo[i]) {
        uvria_CFEComponent *p=uvria_CLoadingScreen_ms_pTeamInfo[i];
        p->vt->destroi_e_apaga(p);uvria_CLoadingScreen_ms_pTeamInfo[i]=NULL;
    }
    for(int i=0;i<2;++i) if(uvria_CLoadingScreen_ms_pPlayerTable[i]) {
        uvria_CFEComponent *p=&uvria_CLoadingScreen_ms_pPlayerTable[i]->peca;
        p->vt->destroi_e_apaga(p);uvria_CLoadingScreen_ms_pPlayerTable[i]=NULL;
    }
    for(int i=0;i<7;++i) if(uvria_CLoadingScreen_ms_pPanel[i]) {
        uvria_CFEComponent *p=&uvria_CLoadingScreen_ms_pPanel[i]->peca;
        p->vt->destroi_e_apaga(p);uvria_CLoadingScreen_ms_pPanel[i]=NULL;
    }
    if(anuncios&&uvria_CMatchSetup_ms_tInfo.modo!=10&&uvria_CMatchSetup_ms_tInfo.modo!=7&&!uvria_CMatchSetup_ms_tInfo.retomada&&!uvria_MR_bReplayViewer&&uvria_CConfig_GetShowAdvert(2,0)) uvria_CXGSBannerAds_AddBanner(-1);
}

typedef struct {uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];uint8_t desconhecido_4a30[0x8aab-0x4a30 + UVRIA_PONTEIROS(52)];uint8_t lado,pad[4];int32_t fase;} uvria_LoadingGame_2;
UVRIA_LAYOUT32(uvria_LoadingGame_2,lado,0x8aab);
UVRIA_LAYOUT32(uvria_LoadingGame_2,fase,0x8ab0);
UVRIA_JOGO(tGame) extern uvria_LoadingGame_2 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN11CMatchSetup15GetOpponentSideEi) extern int32_t uvria_CMatchSetup_GetOpponentSide(int32_t);
UVRIA_JOGO(_ZN11CMatchSetup24GetPreGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t);
UVRIA_JOGO(_ZN5CTeam10SetTeamManEP15CTeamManagement) extern void uvria_CTeam_SetTeamMan(uvria_CTeam *,uvria_CTeamManagement *);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(uvria_CTeamLineup *);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *,uvria_CFEComponent *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFETeamTableC2EP5CTeamjbb) extern uvria_TabelaLoading_2 *uvria_CFETeamTable_cria(uvria_TabelaLoading_2 *,uvria_CTeam *,uint32_t,bool,bool);
UVRIA_JOGO(_ZN8CFETable13GetTableWidthEv) extern float uvria_CFETable_GetTableWidth(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
static void cria_tabela_loading(int i,int lado)
{
    uvria_CTeamManagement *m=uvria_CMatchSetup_GetPreGameTeamManagement(i);
    if(uvria_tGame.fase!=2) uvria_CTeam_SetTeamMan(&uvria_tGame.times[lado],m);
    (void)uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(m));
    uvria_TabelaLoading_2 *antiga=uvria_CLoadingScreen_ms_pPlayerTable[i];
    if(antiga) {
        if(antiga->tabela) antiga->tabela->vt->destroi_e_apaga(antiga->tabela);
        uvria_CFEPanel_NullComponent(uvria_CLoadingScreen_ms_pPanel[i*4],antiga->tabela);
    }
    uvria_TabelaLoading_2 *t=uvria_novo(sizeof *t,0,0);
    uvria_CLoadingScreen_ms_pPlayerTable[i]=uvria_CFETeamTable_cria(t,&uvria_tGame.times[lado],0x41,false,true);
}
static void posiciona_tabela_loading(int i,bool pequena)
{
    uvria_CFEPanel *painel=uvria_CLoadingScreen_ms_pPanel[i*4];
    uvria_CFEComponent *p=uvria_CLoadingScreen_ms_pPlayerTable[i]->tabela;
    uvria_CFEPanel_AddComponent(painel,p,0,20.0f,0,true,false);
    void (*seth)(uvria_CFEComponent *,float)=p->vt->SetH;
    float h=uvria_CFEComponent_GetDrawH(&painel->peca)-20.0f;
    seth(p,pequena?h-2.0f:(h-20.0f)-3.0f);
}
/* _ZN14CLoadingScreen11SetupTablesEv @001a4478
*/
void uvria_CLoadingScreen_SetupTables(void)
{
    if(uvria_MR_bReplayViewer) return;
    int32_t adversario=uvria_CMatchSetup_GetOpponentSide(uvria_XNET_iLinkNumber);
    if(uvria_CLoadingScreen_ms_bNumberTeams>0) {
        cria_tabela_loading(0,uvria_tGame.lado!=0);
        int lado=uvria_tGame.lado==0;
        (void)uvria_CFETable_GetTableWidth(uvria_CLoadingScreen_ms_pPlayerTable[0]->tabela);
        if(uvria_CLoadingScreen_ms_bNumberTeams==2) {
            cria_tabela_loading(1,lado);
            posiciona_tabela_loading(1,adversario==1||uvria_CMatchSetup_ms_tInfo.retomada);
        }
    }
    posiciona_tabela_loading(0,adversario==0||uvria_CLoadingScreen_ms_bNumberTeams<2||uvria_CMatchSetup_ms_tInfo.retomada);
}
