/* Central de técnicos, ofertas de contratação e ajuda contextual. */
#include "uvria_CFESCoachingHUB.h"
#include "uvria_CTeam.h"
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZTV15CFESCoachingHUB) extern const void *const uvria_vt_CFESCoachingHUB[];
UVRIA_JOGO(_ZN15CFESCoachingHUB14ms_bSetupTableE) extern bool uvria_CFESCoachingHUB_recarrega;
UVRIA_JOGO(_ZN15CFESCoachingHUB16ms_pCoachesTableE) extern uvria_CFEComponent *uvria_CFESCoachingHUB_tabela;
UVRIA_JOGO(_ZN15CFESCoachingHUB12ms_pKeyTableE) extern uvria_CFEComponent *uvria_CFESCoachingHUB_legenda;
UVRIA_JOGO(_ZN15CFESCoachingHUB13ms_eCoachModeE) extern int32_t uvria_CFESCoachingHUB_modo;
UVRIA_JOGO(_ZN15CFESCoachingHUB8ms_pTeamE) extern uvria_CTeam *uvria_CFESCoachingHUB_time;
UVRIA_JOGO(_ZN18CPlayerDevelopment8ms_eModeE) extern int32_t uvria_CPlayerDevelopment_ms_eMode;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
/* _ZN15CFESCoachingHUBC1Ev @00265e3c */
uvria_CFESCoachingHUB *uvria_CFESCoachingHUB_cria(uvria_CFESCoachingHUB *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESCoachingHUB + 2);
    uvria_CFESCoachingHUB_recarrega=false; este->menu=NULL;
    uvria_CFESCoachingHUB_tabela=NULL; uvria_CFESCoachingHUB_legenda=NULL;
    return este;
}
/* _ZN15CFESCoachingHUB12InitHelpTextEv @00266cc8
*/
void uvria_CFESCoachingHUB_InitHelpText(uvria_CFESCoachingHUB *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    const uvria_letra *texto=uvria_FTSstring(0x34);
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,texto,-1);
    int32_t modo=uvria_CFESCoachingHUB_modo;
    if (modo==1 || modo==0) {
        ajuda=este->tela.tela.ajuda;
        texto=uvria_FTSstring(modo==1 ? 0x882 : 0x880);
        uvria_CFEHelpTextManager_NewHelpText(ajuda,0,texto,-1);
    }
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
}
/* _ZN15CFESCoachingHUB28TeamIndividualSelectCallbackEiPv @00266e44
*/
bool uvria_CFESCoachingHUB_TeamIndividualSelectCallback(int32_t escolha,void *dados)
{
    (void)dados;
    if (escolha==2) {
        uvria_CPlayerDevelopment_ms_eMode=0; uvria_FE_eMode=11;
        /* O último argumento é a marca de convocação da tela, não um endereço a ler. */
        uvria_FE_ForwardToScreen(0x27,true,uvria_CFESCoachingHUB_time,(void *)(uintptr_t)1);
    } else if (escolha==1) {
        uvria_CPlayerDevelopment_ms_eMode=1; uvria_FE_ForwardToScreen(0x3d,true,NULL,NULL);
    }
    return false;
}
typedef struct { uint8_t desconhecido_0[0x10a4 + UVRIA_PONTEIROS(2)]; uint8_t estatisticas; } uvria_Perfil_tecnicos;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_tecnicos uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN15CFESCoachingHUB11ms_pCoachesE) extern void *uvria_CFESCoachingHUB_tecnicos;
/* _ZN15CFESCoachingHUBD0Ev @002678c0 */
void uvria_CFESCoachingHUB_destroi_e_apaga(uvria_CFESCoachingHUB *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN15CFESCoachingHUB12IsFullscreenEv @002678d0 */
bool uvria_CFESCoachingHUB_IsFullscreen(const uvria_CFESCoachingHUB *este)
{
    (void)este; return true;
}
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_tecnicos;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_tecnicos *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN15CFESCoachingHUB8InitMenuEv) extern void uvria_CFESCoachingHUB_InitMenu(uvria_CFESCoachingHUB *este);
UVRIA_JOGO(_ZN15CFESCoachingHUB15SetupCoachTableEv) extern void uvria_CFESCoachingHUB_SetupCoachTable(uvria_CFESCoachingHUB *este);
UVRIA_JOGO(_ZN15CFESCoachingHUB13SetupKeyTableEv) extern void uvria_CFESCoachingHUB_SetupKeyTable(uvria_CFESCoachingHUB *este);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_Perfil_tecnicos *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_Perfil_tecnicos *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_tecnicos *perfil);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
/* _ZN15CFESCoachingHUB4InitEPvS0_ @00265ea0
*/
void uvria_CFESCoachingHUB_Init(uvria_CFESCoachingHUB *este,uvria_CTeam *time,void *dados)
{
    (void)dados;
    uvria_CFESCoachingHUB_tecnicos=uvria_CSeason_GetCoaches();
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x8bd,-1);
    if (uvria_CContext_ms_pThis->direcao==2) {
        uvria_CFESCoachingHUB_recarrega=true; uvria_FE_eMode=3; return;
    }
    uvria_CFESCoachingHUB_time=time;
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,14,2,1.0f);
    uvria_CFESCoachingHUB_InitMenu(este);
    uvria_CFESCoachingHUB_SetupCoachTable(este); uvria_CFESCoachingHUB_SetupKeyTable(este);
    if (!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,2)) {
        const uvria_letra *titulo=uvria_FTSstring(0x8bd);
        const uvria_letra *texto=uvria_FTSstring(0x708);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,2);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}

UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN15CFESCoachingHUB20ms_iInitialSelectionE) extern int32_t uvria_CFESCoachingHUB_selecao_inicial;
/* _ZN15CFESCoachingHUB4ExitEv @00266d60 */
void uvria_CFESCoachingHUB_Exit(uvria_CFESCoachingHUB *este)
{
    if (este->menu) {
        uvria_CFEComponent *menu=&este->menu->base.peca;
        menu->vt->destroi_e_apaga(menu); este->menu=NULL;
    }
    uvria_CFEComponent *tabela=uvria_CFESCoachingHUB_tabela;
    if (tabela) { tabela->vt->destroi_e_apaga(tabela); uvria_CFESCoachingHUB_tabela=NULL; }
    uvria_CFEComponent *legenda=uvria_CFESCoachingHUB_legenda;
    if (legenda) { legenda->vt->destroi_e_apaga(legenda); uvria_CFESCoachingHUB_legenda=NULL; }
    uvria_CFEPanelScreen_Exit(&este->tela); uvria_CFESCoachingHUB_selecao_inicial=0;
}
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo,float largura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
/* _ZN15CFESCoachingHUB6RenderEv @00267708
*/
void uvria_CFESCoachingHUB_Render(uvria_CFESCoachingHUB *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if (este->menu) {
        uvria_CFEComponent *menu=&este->menu->base.peca; menu->vt->Render(menu);
    }
    if (uvria_CFESCoachingHUB_modo != 1 || uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CFESCoachingHUB_tecnicos)) return;
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    float largura=uvria_CFEComponent_GetDrawW(&painel->peca)-80.0f;
    const uvria_letra *texto=uvria_FTSstring(0x881);
    uvria_CXGSVector32x2 tamanho=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,texto);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xff242424u,uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSFont_SetColour(cor,0);
    float x=uvria_CFEComponent_GetDrawX(&painel->peca);
    x += uvria_CFEComponent_GetDrawW(&painel->peca)*0.5f;
    float y=uvria_CFEComponent_GetDrawY(&painel->peca);
    y += uvria_CFEComponent_GetDrawH(&painel->peca)*0.5f;
    y -= tamanho.y*0.5f;
    largura=uvria_CFEComponent_GetDrawW(&painel->peca)-80.0f;
    texto=uvria_FTSstring(0x881);
    uvria_XGSFont_PrintWrapfUnicode(x,y,2,largura,60.0f,texto);
}

typedef struct { uint16_t id; uvria_letra nome[36]; uint8_t reservado[0x10c-74]; uint16_t preco; } uvria_Oferta_tecnico;
typedef struct { uvria_letra nome[36]; int32_t preco; } uvria_Transacao_tecnico;
UVRIA_LAYOUT32(uvria_Oferta_tecnico,preco,0x10c);
UVRIA_LAYOUT32(uvria_Transacao_tecnico,preco,0x48);
UVRIA_TAMANHO32(uvria_Transacao_tecnico,0x4c);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_ZN14CFEEmailReader21DeleteCoachOfferEmailEP10TCoachInfo) extern void uvria_CFEEmailReader_DeleteCoachOfferEmail(uvria_Oferta_tecnico *oferta);
UVRIA_JOGO(_ZN17CManagerModeStats32CheckForMostExpensiveTransactionEP17THighStatInfoName17EHighStatNameType) extern void uvria_CManagerModeStats_CheckForMostExpensiveTransaction(void *estatisticas,const uvria_Transacao_tecnico *transacao,int32_t tipo);
UVRIA_JOGO(_ZN12CCompCoaches9HireCoachEP10TCoachInfo) extern void uvria_CCompCoaches_HireCoach(void *tecnicos,uvria_Oferta_tecnico *oferta);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida,const char *nome);
/* _ZN15CFESCoachingHUB17HireCoachCallbackEiPv @00266ee4
 * O observador original em 0x1cac1c só lê a oferta: testa o preço e copia dela para o perfil.
*/
bool uvria_CFESCoachingHUB_HireCoachCallback(int32_t escolha,uvria_Oferta_tecnico *oferta)
{
    if (escolha==0) {
        uvria_Transacao_tecnico transacao;
        uvria_xstrcpy(transacao.nome,oferta->nome);
        transacao.preco=oferta->preco;
        uvria_CFEEmailReader_DeleteCoachOfferEmail(oferta);
        uvria_CManagerModeStats_CheckForMostExpensiveTransaction(&uvria_MP_cMyProfile.estatisticas,&transacao,2);
        uvria_CCompCoaches_HireCoach(uvria_CFESCoachingHUB_tecnicos,oferta);
        uvria_CSeason_Save(false,NULL); uvria_CFESCoachingHUB_recarrega=true;
    }
    return false;
}
