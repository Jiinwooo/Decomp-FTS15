/* Escolha dos onze cobradores: painel, ajuda e ordem da disputa. */
#include "uvria_CFESShootoutTakerSelect.h"
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t tipo,bool ativo);
/* _ZN23CFESShootoutTakerSelect12InitHelpTextEv @002415ac */
void uvria_CFESShootoutTakerSelect_InitHelpText(uvria_CFESShootoutTakerSelect *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(52),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,2,NULL,-1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,2,false);
    ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(53),-1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,false);
}
/* _ZN23CFESShootoutTakerSelect4ExitEv @00241640
*/
void uvria_CFESShootoutTakerSelect_Exit(uvria_CFESShootoutTakerSelect *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if(este->tabela){
        uvria_CFEComponent *c=&este->tabela->tabela.peca;
        c->vt->destroi_e_apaga(c);este->tabela=NULL;
    }
}
/* _ZN23CFESShootoutTakerSelectD0Ev @00241c94 */
void uvria_CFESShootoutTakerSelect_destroi_e_apaga(uvria_CFESShootoutTakerSelect *este){uvria_CFEPanelScreen_destroi(&este->tela);uvria_apaga(este);}
/* _ZN23CFESShootoutTakerSelect12IsFullscreenEv @00241ca4 */
bool uvria_CFESShootoutTakerSelect_IsFullscreen(const uvria_CFESShootoutTakerSelect *este){(void)este;return true;}

typedef struct {uint8_t inicio[0x84 + UVRIA_PONTEIROS(16)];int32_t estado_tela;} uvria_Contexto_cobradores;
typedef struct {uint8_t inicio[12];int32_t modo;} uvria_Partida_cobradores;
typedef struct {
    uint8_t inicio[0x863c + UVRIA_PONTEIROS(74)], lado;uint8_t ate_inversao[0x8aab - 0x863d + UVRIA_PONTEIROS(19)];bool lado_direto;
    uint8_t ate_fase[0x9204 - 0x8aac + UVRIA_PONTEIROS(12)], fase;uint8_t ate_lista[0x9442 - 0x9205];int8_t ordens[2][11];
} uvria_Jogo_cobradores;
UVRIA_LAYOUT32(uvria_Contexto_cobradores,estado_tela,0x84);
UVRIA_LAYOUT32(uvria_Partida_cobradores,modo,12);
UVRIA_LAYOUT32(uvria_Jogo_cobradores,lado,0x863c);
UVRIA_LAYOUT32(uvria_Jogo_cobradores,lado_direto,0x8aab);
UVRIA_LAYOUT32(uvria_Jogo_cobradores,fase,0x9204);
UVRIA_LAYOUT32(uvria_Jogo_cobradores,ordens,0x9442);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_cobradores *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_cobradores uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(tGame) extern uvria_Jogo_cobradores uvria_tGame;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_Z25GL_ShootTakersHaveBeenSetv) extern bool uvria_GL_ShootTakersHaveBeenSet(void);
UVRIA_JOGO(_Z27GL_ShootoutSetTakersDefaultv) extern void uvria_GL_ShootoutSetTakersDefault(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
void uvria_CFESShootoutTakerSelect_SetupPenaltyTakersTable(uvria_CFESShootoutTakerSelect *este);
/* _ZN23CFESShootoutTakerSelect4InitEPvS0_ @002410c8
*/
void uvria_CFESShootoutTakerSelect_Init(uvria_CFESShootoutTakerSelect *este,uvria_CTeam *time,void *reserva)
{
    (void)reserva;
    if(uvria_CContext_ms_pThis->estado_tela==2)return;
    este->time=time;
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,1.0f);
    uvria_CFEPanelScreen_GetPanel(&este->tela,1,0)->opcoes=1;
    if(uvria_GL_ShootTakersHaveBeenSet())este->definidos=true;
    else{if(uvria_CMatchSetup_ms_tInfo.modo==10||uvria_tGame.fase==4)uvria_GL_ShootoutSetTakersDefault();este->definidos=false;}
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,1633,-1);
    uvria_CFESShootoutTakerSelect_SetupPenaltyTakersTable(este);
}
#include "uvria_CGraphicsHUD.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFESwapTableC1Eii10EGroupTypeS0_) extern uvria_Tabela_cobradores *uvria_CFESwapTable_cria(uvria_Tabela_cobradores *este,int32_t linhas,int32_t colunas,int32_t tipo,int32_t outra);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable *tab,int32_t c,int32_t l,int32_t fonte,int32_t alinhamento,float escala,uint32_t cor,uint32_t sombra,float margem);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *tab,int32_t c,float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *tab,int32_t l,float altura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *tab,int32_t coluna,int32_t linha,const uvria_letra *texto,bool copia,int32_t limite);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_Jogador_graphud *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *este,int32_t lugar);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *saida,const char *formato,...);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *painel,uvria_CFEComponent *item,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *texto);
static int32_t lado_cobrador(void){return uvria_tGame.lado^(uvria_tGame.lado_direto?0:1);}
/* _ZN23CFESShootoutTakerSelect23SetupPenaltyTakersTableEv @002411cc
*/
void uvria_CFESShootoutTakerSelect_SetupPenaltyTakersTable(uvria_CFESShootoutTakerSelect *este)
{
    memset(este->estado,0,sizeof este->estado);
    memset(este->cobradores,255,sizeof este->cobradores);
    este->tabela=uvria_CFESwapTable_cria(uvria_novo(sizeof *este->tabela,0,0),11,2,0,0);
    uvria_CFETable_SetCellTextAttr(&este->tabela->tabela,1,-2,0,2,1.0f,0xffffffffu,0,-1.0f);
    uvria_CFETable_SetColWidth(&este->tabela->tabela,0,30.0f);uvria_CFETable_SetColWidth(&este->tabela->tabela,1,128.0f);
    uvria_CFETable_SetRowHeight(&este->tabela->tabela,-2,20.0f);
    const int8_t *ordem=uvria_tGame.ordens[lado_cobrador()];
    for(int32_t l=0;l<11;++l){
        int32_t indice=ordem[l];
        const uvria_Jogador_graphud *j=uvria_CTeam_GetPlayerInfo(este->time,indice);
        uvria_letra numero[4];uvria_xsprintf_c(numero,"%i",l+1);
        uvria_CFETable_SetCellLabel(&este->tabela->tabela,0,l,numero,false,0);
        uvria_CFETable_SetCellLabel(&este->tabela->tabela,1,l,j->nome,false,0);
        este->cobradores[l]=indice;
    }
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CFEPanel_AddComponent(painel,&este->tabela->tabela.peca,0,20,0,true,false);
    uvria_CFEComponent *peca=&este->tabela->tabela.peca;
    void (*redimensiona)(uvria_CFEComponent*,float)=peca->vt->SetH;
    painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    redimensiona(peca,uvria_CFEComponent_GetDrawH(&painel->peca)-20.0f);
    painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);uvria_CFEPanel_SetTitle(painel,uvria_FTSstring(143));
}
#include "uvria_CMessageBox.h"
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern void uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN12CFESwapTable17CanSwapSelectionsEv) extern bool uvria_CFESwapTable_CanSwapSelections(const uvria_Tabela_cobradores *este);
UVRIA_JOGO(_ZN12CFESwapTable14SwapSelectionsEi) extern void uvria_CFESwapTable_SwapSelections(uvria_Tabela_cobradores *este,int32_t modo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t efeito,float volume);
UVRIA_JOGO(_Z20GL_ShootoutSetTakersiPi) extern void uvria_GL_ShootoutSetTakers(int32_t lado,int32_t *cobradores);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool a,bool b);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta,void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t selecao,uvria_letra *entrada,int32_t limite,int32_t largura,bool sobre3d);
/* _ZN23CFESShootoutTakerSelect7ProcessEv @0024141c
*/
void uvria_CFESShootoutTakerSelect_Process(uvria_CFESShootoutTakerSelect *este)
{
    if(uvria_XNET_bAreLinked)uvria_IGM_MPPauseUpdateLink();
    uvria_CFEComponent *peca=&este->tabela->tabela.peca;peca->vt->Process(peca);
    bool permite=uvria_CFESwapTable_CanSwapSelections(este->tabela)==1;
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,2,permite);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,false);
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if(acao==6){
        const uvria_letra *titulo=uvria_FTSstring(1633);const uvria_letra *mensagem=uvria_FTSstring(1634);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }else if(acao==2&&uvria_CFESwapTable_CanSwapSelections(este->tabela)==1){
        uvria_SNDFE_PlaySFX(1,1.0f);
        int32_t primeira=este->tabela->primeira,segunda=este->tabela->segunda;
        int32_t temp=este->cobradores[primeira];este->cobradores[primeira]=este->cobradores[segunda];este->cobradores[segunda]=temp;
        uvria_CFESwapTable_SwapSelections(este->tabela,1);
    }else if(acao==1){
        uvria_GL_ShootoutSetTakers(lado_cobrador(),este->cobradores);
        uvria_FE_BackToScreen(true,false,true);
    }
}
