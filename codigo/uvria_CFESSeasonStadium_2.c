/* Componentes da tela de estádio da temporada. */
#include "uvria_CFEPanelScreen.h"
typedef struct {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    bool ativo;
    uint8_t desconhecido_1d[3];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
} uvria_ComponenteStadium_2;
UVRIA_LAYOUT32(uvria_ComponenteStadium_2,ativo,0x1c);
UVRIA_TAMANHO32(uvria_ComponenteStadium_2,0xa4);
typedef struct {
    uvria_ComponenteStadium_2 peca;
    uvria_TRect clique;
    bool ativo,habilitado;
} uvria_BotaoStadium_2;
UVRIA_LAYOUT32(uvria_BotaoStadium_2,habilitado,0xb5);
typedef struct {
    uvria_ComponenteStadium_2 peca;
    int32_t total,linhas_inteiras,colunas,estilo;
    float altura;
} uvria_MenuStadium_2;
UVRIA_LAYOUT32(uvria_MenuStadium_2,altura,0xb4);
typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[4];
    uvria_TPoint dados[8];
    uvria_CFEComponent *objeto;
} uvria_StadiumScreen_2;
UVRIA_LAYOUT32(uvria_StadiumScreen_2,dados,0xf0);
UVRIA_LAYOUT32(uvria_StadiumScreen_2,objeto,0x130);
UVRIA_JOGO(_ZN17CFESSeasonStadium19ms_pModelSelectMenuE) extern uvria_MenuStadium_2 *uvria_CFESSeasonStadium_ms_pModelSelectMenu[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_pPitchPatternSelectMenuE) extern uvria_MenuStadium_2 *uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu;
UVRIA_JOGO(_ZN17CFESSeasonStadium15ms_pResetButtonE) extern uvria_BotaoStadium_2 *uvria_CFESSeasonStadium_ms_pResetButton;
UVRIA_JOGO(_ZN17CFESSeasonStadium21ms_pStadiumNameButtonE) extern uvria_BotaoStadium_2 *uvria_CFESSeasonStadium_ms_pStadiumNameButton;
UVRIA_JOGO(_ZN17CFESSeasonStadium25ms_pActiveModelSelectMenuE) extern uvria_MenuStadium_2 *uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu;
UVRIA_JOGO(_ZN17CFESSeasonStadium13ms_p3DStadiumE) extern uvria_CFEComponent *uvria_CFESSeasonStadium_ms_p3DStadium;
UVRIA_JOGO(_ZN17CFESSeasonStadium8ms_eModeE) extern int32_t uvria_CFESSeasonStadium_ms_eMode;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZTV17CFESSeasonStadium) extern const void *const uvria_vt_CFESSeasonStadium[];
/* _ZN17CFESSeasonStadium13AddComponentsEv @00257c7c
*/
void uvria_CFESSeasonStadium_AddComponents(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(este,0,1);
    uvria_CFEComponent *p=(uvria_CFEComponent *)painel;
    for(int32_t i=0;i<8;++i) {
        uvria_MenuStadium_2 *menu=uvria_CFESSeasonStadium_ms_pModelSelectMenu[i];
        float x=uvria_CFEComponent_GetDrawW(p)/3.0f;
        float y=uvria_CFEComponent_GetDrawH(p)*0.5f-menu->altura*0.5f;
        uvria_CFEPanel_AddComponent(painel,(uvria_CFEComponent *)&menu->peca,x,y,0,false,false);
    }
    uvria_MenuStadium_2 *menu=uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu;
    float x=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)uvria_CFESSeasonStadium_ms_pResetButton)+8.0f;
    float y=uvria_CFEComponent_GetDrawH(p)*0.5f-menu->altura*0.5f;
    uvria_CFEPanel_AddComponent(painel,(uvria_CFEComponent *)&menu->peca,x,y,0,false,false);
    uvria_CFEComponent *botao=(uvria_CFEComponent *)uvria_CFESSeasonStadium_ms_pResetButton;
    y=uvria_CFEComponent_GetDrawH(p);
    y=y*0.5f-uvria_CFEComponent_GetDrawH(botao)*0.5f;
    uvria_CFEPanel_AddComponent(painel,botao,0.0f,y,0,false,false);
    botao=(uvria_CFEComponent *)uvria_CFESSeasonStadium_ms_pStadiumNameButton;
    y=uvria_CFEComponent_GetDrawH(p);
    y=y*0.5f-uvria_CFEComponent_GetDrawH(botao)*0.5f;
    uvria_CFEPanel_AddComponent(painel,botao,0.0f,y,0,false,false);
}
/* _ZN17CFESSeasonStadiumC2Ev @0025688c
 * construtor de tela */
uvria_StadiumScreen_2 *uvria_CFESSeasonStadium_cria(uvria_StadiumScreen_2 *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonStadium+2);
    uvria_CFESSeasonStadium_ms_p3DStadium=NULL;
    este->objeto=NULL;
    uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu=NULL;
    uvria_CFESSeasonStadium_ms_pStadiumNameButton=NULL;
    for(int32_t i=0;i<8;++i) uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]=NULL;
    uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu=NULL;
    uvria_CFESSeasonStadium_ms_pResetButton=NULL;
    for(int32_t i=0;i<8;++i) este->dados[i]=(uvria_TPoint){0,0};
    uvria_CFESSeasonStadium_ms_eMode=0;
    return este;
}

/* Dados fixos de configuração do estádio; as seções usam nomes de 32 bytes. */
typedef struct {
    uvria_letra nome[24];
    uint8_t desconhecido_30[0xe34-0x30];
    char secoes[10][32];
    uint8_t desconhecido_f74[0xfd4-0xf74];
    int32_t padrao;
    uint8_t desconhecido_fd8[4];
} uvria_EnvStadium_2;
UVRIA_TAMANHO32(uvria_EnvStadium_2,0xfdc);
typedef struct {
    uvria_letra nome[24];
    uint8_t desconhecido_30[0xe34-0x30];
    char secoes[10][32];
    uint8_t desconhecido_f74[0xfdc-0xf74];
    int32_t semanas[8];
} uvria_SeasonInfoStadium_2;
UVRIA_LAYOUT32(uvria_SeasonInfoStadium_2,secoes,0xe34);
UVRIA_LAYOUT32(uvria_SeasonInfoStadium_2,semanas,0xfdc);
UVRIA_JOGO(_ZN17CFESSeasonStadium10ms_tConfigE) extern uvria_EnvStadium_2 uvria_CFESSeasonStadium_ms_tConfig;
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern uvria_SeasonInfoStadium_2 *uvria_CSeason_GetStadiumInfo(void);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_SeasonInfoStadium_2 *,uvria_EnvStadium_2 *,bool);
UVRIA_JOGO(_ZN12CFE3DStadium16GetSectionEditedE15EStadiumSection) extern bool uvria_CFE3DStadium_GetSectionEdited(void *,int32_t);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
/* _ZN17CFESSeasonStadium21ResetCurrentEnvConfigEv @00257e54 : 0x2580c8 é falha do canário de pilha, fora de execução normal.
*/
void uvria_CFESSeasonStadium_ResetCurrentEnvConfig(void)
{
    uvria_EnvStadium_2 anterior=uvria_CFESSeasonStadium_ms_tConfig;
    uvria_SeasonInfoStadium_2 *info=uvria_CSeason_GetStadiumInfo();
    uvria_TSeasonStadiumInfo_GetEnvConfig(info,&uvria_CFESSeasonStadium_ms_tConfig,false);
    for(int32_t i=0;i<8;++i)
        if(uvria_CFE3DStadium_GetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium,i))
            uvria_strlcpy(uvria_CFESSeasonStadium_ms_tConfig.secoes[i],anterior.secoes[i],32);
}
UVRIA_JOGO(_ZN17CFESSeasonStadium25ms_eCurrentStadiumSectionE) extern uint32_t uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
UVRIA_JOGO(_ZN17CFESSeasonStadium20ms_iConstructionCostE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionCost[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium21ms_iConstructionWeeksE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionWeeks[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium23ms_iCompleteUpgradeCostE) extern int32_t uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[8];
typedef struct { char nome[32]; int32_t capacidade; } uvria_StadiumModel_2;
UVRIA_JOGO(_ZN7CGfxEnv19GetStadiumModelInfoE15EStadiumSectionPKc) extern uvria_StadiumModel_2 *uvria_CGfxEnv_GetStadiumModelInfo(int32_t,const char *);
UVRIA_JOGO(_ZN7CSeason33GetStadiumSectionConstructionCostE15EStadiumSectioniRiS1_S1_) extern void uvria_CSeason_GetStadiumSectionConstructionCost(int32_t,int32_t,int32_t *,int32_t *,int32_t *);
void uvria_CFESSeasonStadium_SetMode(int32_t);
/* _ZN17CFESSeasonStadium14AnimCompleteCBE15EStadiumSection @00258978 : 0x258a90 é falha do canário da pilha, fora de execução normal.
*/
void uvria_CFESSeasonStadium_AnimCompleteCB(int32_t secao)
{
    if(uvria_CFESSeasonStadium_ms_eMode!=1) return;
    if(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection==(uint32_t)secao) {
        uvria_CFESSeasonStadium_SetMode(1);
        return;
    }
    uvria_EnvStadium_2 config;
    __builtin_memcpy(&config,uvria_CSeason_GetStadiumInfo(),sizeof config);
    uvria_StadiumModel_2 *modelo=uvria_CGfxEnv_GetStadiumModelInfo(secao,config.secoes[secao]);
    uvria_CSeason_GetStadiumSectionConstructionCost(secao,modelo->capacidade,&uvria_CFESSeasonStadium_ms_iConstructionWeeks[secao],&uvria_CFESSeasonStadium_ms_iConstructionCost[secao],&uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[secao]);
}
UVRIA_JOGO(_ZN17CFESSeasonStadium30ms_bConstructingCurrentSectionE) extern bool uvria_CFESSeasonStadium_ms_bConstructingCurrentSection;
UVRIA_JOGO(_ZN17CFESSeasonStadium19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CFESSeasonStadium_ms_pHelpTextManager;
UVRIA_JOGO(_ZN12CFE3DStadium17GetCurrentSectionEv) extern uint32_t uvria_CFE3DStadium_GetCurrentSection(void *);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *,int32_t,bool);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *,int32_t,const uvria_letra *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
/* _ZN17CFESSeasonStadium15SectionSelectCBEv @002579d8 : 0x257a30 exige seção inválida acima de 7 e diferente de -1, que indexaria fora do vetor.
*/
void uvria_CFESSeasonStadium_SectionSelectCB(void)
{
    uint32_t secao=uvria_CFE3DStadium_GetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium);
    uvria_CFESSeasonStadium_ms_eCurrentStadiumSection=secao;
    uvria_SeasonInfoStadium_2 *info=uvria_CSeason_GetStadiumInfo();
    bool obra=secao<8 && info->semanas[secao]>0;
    uvria_CFESSeasonStadium_ms_bConstructingCurrentSection=obra;
    if(secao==UINT32_MAX) return;
    if(!uvria_CFE3DStadium_GetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium,(int32_t)secao))
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,true);
    uvria_CFEHelpTextManager *ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
    if(obra) {
        uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0x95e));
        return;
    }
    uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0xaa2));
    if(uvria_CFE3DStadium_GetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium,(int32_t)secao)) {
        uvria_CFESSeasonStadium_ms_pResetButton->habilitado=true;
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,true);
    } else {
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,false);
        uvria_CFESSeasonStadium_ms_pResetButton->habilitado=false;
    }
    if(uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu)
        uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca.ativo=false;
    uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu=uvria_CFESSeasonStadium_ms_pModelSelectMenu[secao];
    uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca.ativo=true;
    uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=true;
}
UVRIA_JOGO(_ZN17CFESSeasonStadium12ms_pKeyboardE) extern uvria_ComponenteStadium_2 *uvria_CFESSeasonStadium_ms_pKeyboard;
UVRIA_JOGO(_ZN17CFESSeasonStadium22ms_bStadiumNameUpdatedE) extern bool uvria_CFESSeasonStadium_ms_bStadiumNameUpdated;
UVRIA_JOGO(_ZN12CFE3DStadium17SetCurrentSectionE15EStadiumSectionP12CXGSVector32) extern void uvria_CFE3DStadium_SetCurrentSection(void *,int32_t,uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_ComponenteStadium_2 *);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_ComponenteStadium_2 *);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *,const uvria_letra *,uint32_t);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool,const char *);
UVRIA_JOGO(_ZN7CGfxEnv14SetStadiumNameEPw) extern void uvria_CGfxEnv_SetStadiumName(uvria_letra *);
/* _ZN17CFESSeasonStadium18KeyboardFinishedCBEv @0025811c
*/
void uvria_CFESSeasonStadium_KeyboardFinishedCB(void)
{
    uvria_CFESSeasonStadium_ms_eMode=0;
    uvria_CFE3DStadium_SetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium,-1,NULL);
    uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,false);
    uvria_CFEHelpTextManager *ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
    uvria_CFEHelpTextManager_UpdateText(ajuda,1,uvria_FTSstring(0x34));
    uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca.ativo=false;
    uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=false;
    uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca.ativo=true;
    uvria_CFESSeasonStadium_ms_pKeyboard->ativo=false;
    uvria_CFEKeyboard_HideTextField(uvria_CFESSeasonStadium_ms_pKeyboard);
    uvria_letra *nome=uvria_CFEKeyboard_GetString(uvria_CFESSeasonStadium_ms_pKeyboard);
    uvria_SeasonInfoStadium_2 *info=uvria_CSeason_GetStadiumInfo();
    uvria_xstrlcpy(info->nome,nome,24);
    info->nome[23]=0;
    uvria_CSeason_Save(false,NULL);
    uvria_CFESSeasonStadium_ResetCurrentEnvConfig();
    uvria_CGfxEnv_SetStadiumName(nome);
    uvria_CFESSeasonStadium_ms_bStadiumNameUpdated=true;
}

UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *);
/* _ZN17CFESSeasonStadiumD2Ev @002569f8
*/
uvria_StadiumScreen_2 *uvria_CFESSeasonStadium_destroi(uvria_StadiumScreen_2 *este)
{
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonStadium+2);
    if(uvria_CFESSeasonStadium_ms_p3DStadium) {
        uvria_CFEComponent *p=uvria_CFESSeasonStadium_ms_p3DStadium;
        p->vt->destroi_e_apaga(p);uvria_CFESSeasonStadium_ms_p3DStadium=NULL;
    }
    if(este->objeto) {este->objeto->vt->destroi_e_apaga(este->objeto);este->objeto=NULL;}
    for(int32_t i=0;i<8;++i) {
        uvria_MenuStadium_2 *p=uvria_CFESSeasonStadium_ms_pModelSelectMenu[i];
        if(p) p->peca.vt->destroi_e_apaga((uvria_CFEComponent *)&p->peca);
        uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]=NULL;
    }
    if(uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu) {
        uvria_ComponenteStadium_2 *p=&uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca;
        p->vt->destroi_e_apaga((uvria_CFEComponent *)p);uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu=NULL;
    }
    if(uvria_CFESSeasonStadium_ms_pResetButton) {
        uvria_ComponenteStadium_2 *p=&uvria_CFESSeasonStadium_ms_pResetButton->peca;
        p->vt->destroi_e_apaga((uvria_CFEComponent *)p);uvria_CFESSeasonStadium_ms_pResetButton=NULL;
    }
    if(uvria_CFESSeasonStadium_ms_pStadiumNameButton) {
        uvria_ComponenteStadium_2 *p=&uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca;
        p->vt->destroi_e_apaga((uvria_CFEComponent *)p);uvria_CFESSeasonStadium_ms_pStadiumNameButton=NULL;
    }
    if(uvria_CFESSeasonStadium_ms_pKeyboard) {
        uvria_ComponenteStadium_2 *p=uvria_CFESSeasonStadium_ms_pKeyboard;
        p->vt->destroi_e_apaga((uvria_CFEComponent *)p);uvria_CFESSeasonStadium_ms_pKeyboard=NULL;
    }
    return (uvria_StadiumScreen_2 *)uvria_CFEPanelScreen_destroi(&este->tela);
}

#include "uvria_CMyProfile.h"
typedef struct {uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(1)]; float y;uint8_t desconhecido_10[0x4c-0x10 + UVRIA_PONTEIROS(4)];float x;uint8_t desconhecido_50[4];float z;} uvria_ModeloSecao_2;
UVRIA_LAYOUT32(uvria_ModeloSecao_2,x,0x4c);
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionTime_DiffE) extern float uvria_CFEComponent_s_fTransitionTime_Diff;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_ZN7CGfxEnv15GetSectionModelE15EStadiumSection) extern uvria_ModeloSecao_2 *uvria_CGfxEnv_GetSectionModel(int32_t);
UVRIA_JOGO(_ZN7CGfxEnv16GetSectionMatrixE15EStadiumSectionb) extern uvria_CXGSMatrix32 uvria_CGfxEnv_GetSectionMatrix(int32_t,bool);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23GFXCAMERA_WorldToScreenP6TPointP12CXGSVector32) extern void uvria_GFXCAMERA_WorldToScreen(uvria_TPoint *,uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN17CFESSeasonStadium29Render2DStadiumSectionSummaryE15EStadiumSection6TPoint) extern void uvria_CFESSeasonStadium_Render2DStadiumSectionSummary(uvria_StadiumScreen_2 *,int32_t,uvria_TPoint);
/* _ZN17CFESSeasonStadium12RenderOver3DEv @0025a78c
*/
void uvria_CFESSeasonStadium_RenderOver3D(uvria_StadiumScreen_2 *este)
{
    uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uint32_t secao=uvria_CFE3DStadium_GetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium);
    if(uvria_CFESSeasonStadium_ms_eMode==0&&uvria_CFEComponent_s_fTransitionTime_Diff==0.0f) {
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,0.7f),0);
        if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x1000)) {
            uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(2);
            float x=uvria_CContext_s_fViewportWidth,y=uvria_CFEComponent_GetDrawY(p);
            uvria_XGSFont_PrintfUnicode(x*0.5f,y+32.0f,uvria_FTSstring(0xac0));
        }
        if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x2000)) {
            uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(2);
            float x=uvria_CContext_s_fViewportWidth,y=uvria_CFEComponent_GetDrawY(p);
            float h=uvria_CFEComponent_GetDrawH(p);
            uvria_XGSFont_PrintfUnicode(x*0.5f,y+h*0.5f,uvria_FTSstring(0xac1));
        }
    }
    if(secao!=UINT32_MAX) for(int32_t i=0;i<8;++i) {
        uvria_ModeloSecao_2 *m=uvria_CGfxEnv_GetSectionModel(i);
        uvria_CXGSMatrix32 matriz=uvria_CGfxEnv_GetSectionMatrix(i,true);
        uvria_CXGSVector32 v={m->x,m->y,m->z};
        uvria_VectorMatrixMultiply(&v,&v,&matriz);
        uvria_TPoint pos;
        uvria_GFXCAMERA_WorldToScreen(&pos,&v);
        este->dados[i].x+=(pos.x-este->dados[i].x)/3;
        este->dados[i].y+=(pos.y-este->dados[i].y)/3;
        uvria_CFESSeasonStadium_Render2DStadiumSectionSummary(este,i,este->dados[i]);
    }
    if(uvria_CFESSeasonStadium_ms_eMode==2) {
        uvria_ComponenteStadium_2 *k=uvria_CFESSeasonStadium_ms_pKeyboard;
        k->vt->Render((uvria_CFEComponent *)k);
    }
}

UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_ComponenteStadium_2 *);
UVRIA_JOGO(_ZN11CFEKeyboard12ShowKeyboardEb) extern void uvria_CFEKeyboard_ShowKeyboard(uvria_ComponenteStadium_2 *,bool);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_ComponenteStadium_2 *,const uvria_letra *);
UVRIA_JOGO(_ZN12CFE3DStadium11SetViewModeE16EStadiumViewMode) extern void uvria_CFE3DStadium_SetViewMode(void *,int32_t);
/* _ZN17CFESSeasonStadium7SetModeE18ESeasonStadiumMode @00258240
*/
void uvria_CFESSeasonStadium_SetMode(int32_t modo)
{
    uvria_CFESSeasonStadium_ms_eMode=modo;
    uvria_CFEHelpTextManager *ajuda;
    switch(modo) {
    case 0:
        uvria_CFE3DStadium_SetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium,-1,NULL);
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,false);
        ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
        uvria_CFEHelpTextManager_UpdateText(ajuda,1,uvria_FTSstring(0x34));
        uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca.ativo=false;
        uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=false;
        uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca.ativo=true;
        break;
    case 1:{
        uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca.ativo=false;
        uint32_t secao=uvria_CFE3DStadium_GetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium);
        uvria_CFESSeasonStadium_ms_eCurrentStadiumSection=secao;
        uvria_SeasonInfoStadium_2 *info=uvria_CSeason_GetStadiumInfo();
        uvria_CFESSeasonStadium_ms_bConstructingCurrentSection=secao<8&&info->semanas[secao]>0;
        uvria_EnvStadium_2 config;
        __builtin_memcpy(&config,uvria_CSeason_GetStadiumInfo(),sizeof config);
        uvria_StadiumModel_2 *modelo=uvria_CGfxEnv_GetStadiumModelInfo((int32_t)secao,config.secoes[secao]);
        uvria_CSeason_GetStadiumSectionConstructionCost((int32_t)secao,modelo->capacidade,&uvria_CFESSeasonStadium_ms_iConstructionWeeks[secao],&uvria_CFESSeasonStadium_ms_iConstructionCost[secao],&uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[secao]);
        ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
        uvria_CFEHelpTextManager_UpdateText(ajuda,1,uvria_FTSstring(0x8ae));
        ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
        if(uvria_CFESSeasonStadium_ms_bConstructingCurrentSection) {
            uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0x95e));
            uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,true);
        } else {
            uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0xaa2));
            uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,true);
            uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu=uvria_CFESSeasonStadium_ms_pModelSelectMenu[secao];
            uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca.ativo=true;
            uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,false);
            uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=true;
        }
        break;}
    case 2:{
        uvria_CFEKeyboard_ShowTextField(uvria_CFESSeasonStadium_ms_pKeyboard);
        uvria_CFEKeyboard_ShowKeyboard(uvria_CFESSeasonStadium_ms_pKeyboard,true);
        uvria_ComponenteStadium_2 *k=uvria_CFESSeasonStadium_ms_pKeyboard;
        k->ativo=true;
        uvria_CFEKeyboard_SetString(k,uvria_CSeason_GetStadiumInfo()->nome);
        break;}
    case 3:
        uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca.ativo=false;
        if(uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu) {
            uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca.ativo=false;
            uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=false;
            uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu=NULL;
        }
        uvria_CFESSeasonStadium_ms_pResetButton->peca.ativo=true;
        uvria_CFESSeasonStadium_ms_pResetButton->habilitado=false;
        ajuda=uvria_CFESSeasonStadium_ms_pHelpTextManager;
        uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0x37));
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager,0,true);
        uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca.ativo=true;
        uvria_CFE3DStadium_SetViewMode(uvria_CFESSeasonStadium_ms_p3DStadium,9);
        break;
    default:break;
    }
}

typedef struct {uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_ContextoStadium_2;
typedef struct {
    uvria_CFEComponent peca;
    uvria_TRect area;
    uint8_t desconhecido_b4[12];
    uvria_CXGSVector32 posicao,alvo,eixo;
    float angulo;
    uint8_t selecionada[8];
    void (*ao_mudar)(void);
    uvria_CFEPanel *painel;
    int32_t modo,secao;
    uint8_t desconhecido_100[0x14];
    float movimento,transicao;
    uint32_t cor;
} uvria_Stadium3DAloca_2;
UVRIA_TAMANHO32(uvria_Stadium3DAloca_2,0x120);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoStadium_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CGfxEnv26ScanStadiumModelsDirectoryEv) extern void uvria_CGfxEnv_ScanStadiumModelsDirectory(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN7CGfxEnv25ResetUpgradeAnimationInfoEv) extern void uvria_CGfxEnv_ResetUpgradeAnimationInfo(void);
UVRIA_JOGO(_ZN17CFESSeasonStadium14InitComponentsEv) extern void uvria_CFESSeasonStadium_InitComponents(uvria_StadiumScreen_2 *);
UVRIA_JOGO(_ZN11CMatchSetup9SetSunDirERK12CXGSVector32) extern void uvria_CMatchSetup_SetSunDir(const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN11CMatchSetup12SetTimeOfDayE10ETimeOfDay) extern void uvria_CMatchSetup_SetTimeOfDay(int32_t);
UVRIA_JOGO(_ZN11CMatchSetup11SetFloodLitEb) extern void uvria_CMatchSetup_SetFloodLit(bool);
UVRIA_JOGO(_ZN7CSeason18GetStadiumCapacityEb) extern int32_t uvria_CSeason_GetStadiumCapacity(bool);
UVRIA_JOGO(_ZN11CMatchSetup13SetAttendanceEi) extern void uvria_CMatchSetup_SetAttendance(int32_t);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool);
UVRIA_JOGO(_ZN10CGfxShadow8InitGameEv) extern void uvria_CGfxShadow_InitGame(void);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN7CGfxEnv25ms_iStadiumSectionIndicesE) extern int32_t uvria_CGfxEnv_indices[10];
UVRIA_JOGO(_ZN10CGfxGravel4InitEv) extern void uvria_CGfxGravel_Init(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFE3DStadiumC2EP8CFEPanel) extern uvria_Stadium3DAloca_2 *uvria_CFE3DStadium_cria(uvria_Stadium3DAloca_2 *,uvria_CFEPanel *);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN12CFE3DStadium4InitERK10TEnvConfigiPFvvE) extern void uvria_CFE3DStadium_Init(uvria_Stadium3DAloca_2 *,const uvria_EnvStadium_2 *,int32_t,void (*)(void));
UVRIA_JOGO(_ZN9CGfxPitch4InitE13EPitchPatternif) extern void uvria_CGfxPitch_Init(int32_t,int32_t,float);
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentSectionCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentStadiumCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity;
UVRIA_JOGO(_ZN7CGfxEnv18GetSectionCapacityE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionCapacity(int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
/* _ZN17CFESSeasonStadium4InitEPvS0_ @00256db8 : 0x2570dc é falha de canário, fora do fluxo normal.
*/
void uvria_CFESSeasonStadium_Init(uvria_StadiumScreen_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    uvria_CGfxEnv_ScanStadiumModelsDirectory();
    if(uvria_CContext_ms_pThis->direcao==2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,7.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,1.0f);
    uvria_CGfxEnv_ResetUpgradeAnimationInfo();
    uvria_CFESSeasonStadium_InitComponents(este);
    uvria_CXGSVector32 sol={0.6f,-0.9f,0.6f};
    uvria_CMatchSetup_SetSunDir(&sol);
    uvria_CMatchSetup_SetTimeOfDay(0);
    uvria_CMatchSetup_SetFloodLit(false);
    uvria_CMatchSetup_SetAttendance(uvria_CSeason_GetStadiumCapacity(false));
    uvria_GFXSCENE_Apply(true);
    uvria_CGfxShadow_InitGame();
    if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x10)) {
        uvria_letra texto[2048];
        uvria_xsprintf(texto,uvria_FTSstring(0x30a));
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,uvria_FTSstring(0x1c3),texto,0,NULL,0,128,true);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x10);
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    for(int32_t i=0;i<6;++i) uvria_CGfxEnv_indices[i]=0;
    uvria_CGfxGravel_Init();
    uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_CSeason_GetStadiumInfo(),&uvria_CFESSeasonStadium_ms_tConfig,false);
    if(!uvria_CFESSeasonStadium_ms_p3DStadium) {
        uvria_Stadium3DAloca_2 *s=uvria_novo(sizeof *s,0,0);
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
        (void)uvria_CFE3DStadium_cria(s,p);
        uvria_CFESSeasonStadium_ms_p3DStadium=&s->peca;
        int32_t time=uvria_CSeason_GetUserTeamID();
        uvria_CFE3DStadium_Init(s,&uvria_CFESSeasonStadium_ms_tConfig,time,uvria_CFESSeasonStadium_SectionSelectCB);
    }
    uvria_CGfxPitch_Init(uvria_CFESSeasonStadium_ms_tConfig.padrao,15,1.0f);
    for(int32_t i=0;i<8;++i) {
        uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[i]=uvria_CGfxEnv_GetSectionCapacity(i);
        uvria_EnvStadium_2 config;
        __builtin_memcpy(&config,uvria_CSeason_GetStadiumInfo(),sizeof config);
        uvria_StadiumModel_2 *m=uvria_CGfxEnv_GetStadiumModelInfo(i,config.secoes[i]);
        uvria_CSeason_GetStadiumSectionConstructionCost(i,m->capacidade,&uvria_CFESSeasonStadium_ms_iConstructionWeeks[i],&uvria_CFESSeasonStadium_ms_iConstructionCost[i],&uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[i]);
    }
    uvria_CFEPanel_SetTitle(uvria_CFEPanelScreen_GetPanel(&este->tela,0,0),uvria_CFESSeasonStadium_ms_tConfig.nome);
    uvria_CFESSeasonStadium_AddComponents(&este->tela);
    uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity=uvria_CSeason_GetStadiumCapacity(false);
}
