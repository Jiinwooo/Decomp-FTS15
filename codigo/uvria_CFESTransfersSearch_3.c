#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETransferSearchSelection.h"
#include "uvria_CFETransferSearchMinMax.h"
UVRIA_TAMANHO32(uvria_CFETransferSearchSelection,0xb8);
UVRIA_TAMANHO32(uvria_CFETransferSearchMinMax,0x13f0);
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFETransferSearchSelection *posicoes,*idade,*tipo;
    uvria_CFETransferSearchMinMax *valor,*habilidade;
    uvria_CFEButton *buscar,*limpar;
} uvria_CFESTransfersSearch_3;
UVRIA_LAYOUT32(uvria_CFESTransfersSearch_3,posicoes,0xec);
UVRIA_LAYOUT32(uvria_CFESTransfersSearch_3,valor,0xf8);
UVRIA_LAYOUT32(uvria_CFESTransfersSearch_3,buscar,0x100);
typedef struct {
    int32_t idade,posicoes;
    uint8_t outros[0x1c-8];
    int32_t tipo;
    uint8_t restante[0x4c-0x20];
} uvria_CriteriosBusca_3;
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_CriteriosBusca_3 uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(dado_00608cdc) extern int32_t uvria_opcoes_posicao[4];
UVRIA_JOGO(dado_00608cec) extern int32_t uvria_opcoes_idade[3];
UVRIA_JOGO(dado_00608cf8) extern int32_t uvria_opcoes_tipo[3];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN26CFETransferSearchSelectionC2Ev) extern uvria_CFETransferSearchSelection *uvria_CFETransferSearchSelection_cria(uvria_CFETransferSearchSelection *);
UVRIA_JOGO(_ZN23CFETransferSearchMinMaxC1Ev) extern uvria_CFETransferSearchMinMax *uvria_CFETransferSearchMinMax_cria(uvria_CFETransferSearchMinMax *);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_CFEButton *uvria_CFEButton_cria(uvria_CFEButton *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN26CFETransferSearchSelection4InitEbiiffPi) extern void uvria_CFETransferSearchSelection_Init(uvria_CFETransferSearchSelection *,bool,int32_t,int32_t,float,float,int32_t *);
UVRIA_JOGO(_ZN23CFETransferSearchMinMax4InitEffbiiiiiiiiiib) extern void uvria_CFETransferSearchMinMax_Init(uvria_CFETransferSearchMinMax *,float,float,bool,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,bool);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *,const uvria_letra *,float,float,float,float,uint32_t,bool,bool);

static int32_t trunca(float a)
{
    if(a>=2147483648.0f)return INT32_MAX;
    if(a< -2147483648.0f)return INT32_MIN;
    if(a!=a)return 0;
    return (int32_t)a;
}
static float limita(int32_t tamanho,int32_t teto){return (float)(tamanho<teto?tamanho:teto);}
static void adiciona(uvria_CFESTransfersSearch_3 *este,uvria_CFEComponent *item,int32_t coluna,int32_t linha)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,coluna,linha);
    uvria_CFEPanel_AddComponent(p,item,0,0,0,false,false);
}
static void cria_seletores(uvria_CFESTransfersSearch_3 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    este->posicoes=uvria_CFETransferSearchSelection_cria(uvria_novo(sizeof *este->posicoes,0,0));
    adiciona(este,&este->posicoes->peca,0,0);
    float lado=limita((int32_t)((uint32_t)trunca(h)-39),70);
    uvria_CFETransferSearchSelection_Init(este->posicoes,true,4,uvria_CTransfers_ms_tSearchCriteria.posicoes,lado,lado,uvria_opcoes_posicao);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
    float w=uvria_CFEComponent_GetDrawW(&p->peca);
    este->idade=uvria_CFETransferSearchSelection_cria(uvria_novo(sizeof *este->idade,0,0));
    adiciona(este,&este->idade->peca,0,1);
    float largura=(float)trunca(lado+w/11.0f);
    uvria_CFETransferSearchSelection_Init(este->idade,false,3,uvria_CTransfers_ms_tSearchCriteria.idade,largura,lado,uvria_opcoes_idade);
    este->tipo=uvria_CFETransferSearchSelection_cria(uvria_novo(sizeof *este->tipo,0,0));
    adiciona(este,&este->tipo->peca,0,2);
    uvria_CFETransferSearchSelection_Init(este->tipo,false,3,uvria_CTransfers_ms_tSearchCriteria.tipo,largura,lado,uvria_opcoes_tipo);
}
static void cria_intervalos(uvria_CFESTransfersSearch_3 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    este->habilidade=uvria_CFETransferSearchMinMax_cria(uvria_novo(sizeof *este->habilidade,0,0));
    adiciona(este,&este->habilidade->peca,2,0);
    float lado=limita((int32_t)((uint32_t)trunca(h)-20)/2-11,30);
    uvria_CFETransferSearchMinMax_Init(este->habilidade,lado,lado,false,0,100,0,100,5,5,5,5,0xacd,0xace,true);
    este->valor=uvria_CFETransferSearchMinMax_cria(uvria_novo(sizeof *este->valor,0,0));
    adiciona(este,&este->valor->peca,2,1);
    uvria_CFETransferSearchMinMax_Init(este->valor,lado,lado,true,0,100000000,0,100000000,500000,10000000,500000,10000000,0x959,0x67a,true);
}
static void configura_botao(uvria_CFEButton *botao,uvria_CFEPanel *painel,float altura,int32_t rotulo)
{
    const uvria_letra *texto=uvria_FTSstring(rotulo);
    float w=uvria_CFEComponent_GetDrawW(&painel->peca);
    float h=uvria_CFEComponent_GetDrawH(&painel->peca);
    uvria_CFEButton_Setup(botao,texto,(w-100.0f)*0.5f,((h-altura)-20.0f)*0.5f+20.0f,100.0f,altura,0xff2171bb,false,false);
}
/* _ZN19CFESTransfersSearch20InitSearchComponentsEv @00260430
*/
void uvria_CFESTransfersSearch_InitSearchComponents(uvria_CFESTransfersSearch_3 *este)
{
    cria_seletores(este);
    cria_intervalos(este);
    este->buscar=uvria_CFEButton_cria(uvria_novo(sizeof *este->buscar,0,0));
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,2);
    uvria_CFEPanel_AddComponent(p,&este->buscar->peca,0,0,0,false,false);
    uvria_CFEPanel *p0=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    float altura=limita((int32_t)((uint32_t)trunca(uvria_CFEComponent_GetDrawH(&p0->peca))-39),40);
    configura_botao(este->buscar,p,altura,0x236);
    este->limpar=uvria_CFEButton_cria(uvria_novo(sizeof *este->limpar,0,0));
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,2);
    uvria_CFEPanel_AddComponent(p,&este->limpar->peca,0,0,0,false,false);
    configura_botao(este->limpar,p,altura,0x1e8);
}
