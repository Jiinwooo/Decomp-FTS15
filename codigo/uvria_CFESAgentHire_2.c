/* Tabelas de informações e agentes disponíveis. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"

typedef struct { uvria_CFETable base; uint8_t desconhecido_110[8]; } uvria_TabelaAgentHire_2;
UVRIA_TAMANHO32(uvria_TabelaAgentHire_2,0x118);
typedef struct { uvria_CFEPanelScreen tela; uvria_TabelaAgentHire_2 *informacoes; } uvria_CFESAgentHire_2;
UVRIA_LAYOUT32(uvria_CFESAgentHire_2,informacoes,0xec);
typedef struct {
    uint16_t id;
    uvria_letra nome[128];
    uint8_t desconhecido_102[6];
    int32_t classe,pais;
} uvria_TAgentInfo_hire_2;
UVRIA_LAYOUT_FIXO(uvria_TAgentInfo_hire_2,classe,0x108);
UVRIA_LAYOUT_FIXO(uvria_TAgentInfo_hire_2,pais,0x10c);

UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaAgentHire_2 *uvria_CFETable_cria(uvria_TabelaAgentHire_2 *este,int32_t linhas,int32_t colunas,int32_t grupo1,int32_t grupo2,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaAgentHire_2 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_TabelaAgentHire_2 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_TabelaAgentHire_2 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_TabelaAgentHire_2 *este,int32_t coluna,int32_t linha,const char *fmt,...);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_TabelaAgentHire_2 *este,int32_t coluna,int32_t linha,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,uint32_t opcoes,float escala);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z24FESU_GetAgentClassString11EAgentClassb) extern const uvria_letra *uvria_FESU_GetAgentClassString(int32_t classe,bool abreviado);
UVRIA_JOGO(_Z29FESU_GetAgentClassDescription11EAgentClass) extern const uvria_letra *uvria_FESU_GetAgentClassDescription(int32_t classe);
UVRIA_JOGO(_ZN8CFETable12SetTitleRectEffff) extern void uvria_CFETable_SetTitleRect(uvria_TabelaAgentHire_2 *este,float x,float y,float w,float h);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);

/* _ZN13CFESAgentHire14SetupInfoTableEv @002489c0
*/
void uvria_CFESAgentHire_SetupInfoTable(uvria_CFESAgentHire_2 *este)
{
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
    uvria_TabelaAgentHire_2 *t=uvria_novo(sizeof *t,0,0);
    este->informacoes=t=uvria_CFETable_cria(t,4,2,0,0,NULL);
    (void)uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel);
    uvria_CFETable_SetColWidth(t,0,50.0f);
    uvria_CFETable_SetColWidth(t,1,uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel)-50.0f);
    uvria_CFETable_SetColTextAlign(t,1,0);
    uvria_CFETable_SetCellLabel(t,0,-1,uvria_FTSstring(0x6b5),false,0);
    uvria_CFETable_SetCellLabel(t,1,-1,uvria_FTSstring(0x926),false,0);
    uvria_CFETable_SetCellTextAttr(t,1,-1,2,2,1.0f,UINT32_MAX,0,-1.0f);
    for(int32_t i=0;i<4;++i) {
        uvria_CFETable_SetCellLabel(t,0,i,uvria_FESU_GetAgentClassString(3-i,false),false,0);
        uvria_CFETable_SetCellLabel(t,1,i,uvria_FESU_GetAgentClassDescription(3-i),false,0);
    }
    uvria_CFETable_SetTitleRect(t,-1.0f,-1.0f,-1.0f,20.0f);
    uvria_CFEPanel_AddComponent(painel,&t->base.peca,0.0f,0.0f,0,true,true);
    float h=(float)(int32_t)uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)painel);
    t->base.peca.vt->SetH(&t->base.peca,h);
}

UVRIA_JOGO(_ZN13CFESAgentHire24ms_pAgentsAvailableTableE) extern uvria_TabelaAgentHire_2 *uvria_CFESAgentHire_ms_pAgentsAvailableTable;
UVRIA_JOGO(_ZN13CFESAgentHire10ms_pAgentsE) extern void *uvria_CFESAgentHire_ms_pAgents;
UVRIA_JOGO(_ZN13CFESAgentHire20ms_iInitialSelectionE) extern int32_t uvria_CFESAgentHire_ms_iInitialSelection;
UVRIA_JOGO(_ZN11CCompAgents21GetNumAvailableAgentsEv) extern int32_t uvria_CCompAgents_GetNumAvailableAgents(void *este);
UVRIA_JOGO(_ZN11CCompAgents21GetAvailableAgentInfoEi) extern uvria_TAgentInfo_hire_2 *uvria_CCompAgents_GetAvailableAgentInfo(void *este,int32_t indice);
UVRIA_JOGO(_ZN11CCompAgents20GetAgentPriceCreditsEP10TAgentInfo) extern int32_t uvria_CCompAgents_GetAgentPriceCredits(uvria_TAgentInfo_hire_2 *info);
UVRIA_JOGO(_Z25FESU_GetNationalityString8ECountry) extern const uvria_letra *uvria_FESU_GetNationalityString(int32_t pais);
UVRIA_JOGO(_ZN8CFETable16SetSelectionTypeE10EGroupType) extern void uvria_CFETable_SetSelectionType(uvria_TabelaAgentHire_2 *este,int32_t tipo);
UVRIA_JOGO(_ZN8CFETable16SetHighlightTypeE10EGroupType) extern void uvria_CFETable_SetHighlightType(uvria_TabelaAgentHire_2 *este,int32_t tipo);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaAgentHire_2 *este,int32_t coluna,int32_t linha);

/* _ZN13CFESAgentHire15SetupAgentTableEv @002485f4
*/
void uvria_CFESAgentHire_SetupAgentTable(uvria_CFESAgentHire_2 *este)
{
    uvria_TabelaAgentHire_2 *t=uvria_CFESAgentHire_ms_pAgentsAvailableTable;
    if(t) t->base.peca.vt->destroi_e_apaga(&t->base.peca);
    uvria_CFESAgentHire_ms_pAgentsAvailableTable=NULL;
    int32_t n=uvria_CCompAgents_GetNumAvailableAgents(uvria_CFESAgentHire_ms_pAgents);
    if(n!=0) {
        t=uvria_novo(sizeof *t,0,0);
        uvria_CFESAgentHire_ms_pAgentsAvailableTable=t=uvria_CFETable_cria(t,n,5,0,0,NULL);
        uvria_CFETable_SetColTextAlign(t,1,0);
        uvria_CFETable_SetColTextAlign(t,4,1);
        uvria_CFETable_SetSelectionType(t,2);
        uvria_CFETable_SetHighlightType(t,2);
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
        float w=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel);
        uvria_CFETable_SetColWidth(t,-2,85.0f);
        uvria_CFETable_SetColWidth(t,0,6.0f);
        uvria_CFETable_SetColWidth(t,1,(w-8.0f)-255.0f);
        uvria_CFETable_SetColWidth(t,4,42.5f);
        static const int32_t titulos[]={0x1ad,0x923,0x6b5,0x758};
        for(int32_t i=0;i<4;++i) uvria_CFETable_SetCellLabel(t,i+1,-1,uvria_FTSstring(titulos[i]),false,0);
        for(int32_t i=0;i<n;++i) {
            uvria_TAgentInfo_hire_2 *a=uvria_CCompAgents_GetAvailableAgentInfo(uvria_CFESAgentHire_ms_pAgents,i);
            uvria_CFETable_SetCellLabel(t,1,i,a->nome,false,0);
            if(a->classe==3) uvria_CFETable_SetCellLabel_formato(t,2,i,"-");
            else uvria_CFETable_SetCellLabel(t,2,i,uvria_FESU_GetNationalityString(a->pais),false,0);
            uvria_CFETable_SetCellLabel(t,3,i,uvria_FESU_GetAgentClassString(a->classe,false),false,0);
            uvria_CFETable_SetCellLabel_formato(t,4,i,"%i",uvria_CCompAgents_GetAgentPriceCredits(a));
        }
        uvria_CFETable_SetSelectionType(t,2);
        uvria_CFETable_SetSelection(t,0,uvria_CFESAgentHire_ms_iInitialSelection);
    }
    uvria_CFETable_SetTitleRect(uvria_CFESAgentHire_ms_pAgentsAvailableTable,-1.0f,-1.0f,-1.0f,20.0f);
}
