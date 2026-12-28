/* Criação do menu da central de técnicos. */
#include "uvria_CFESCoachingHUB.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_tecnicos *uvria_CFEPanelMenu_cria(uvria_Menu_tecnicos *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN15CFESCoachingHUB13ms_eCoachModeE) extern int32_t uvria_CFESCoachingHUB_modo;
UVRIA_JOGO(dado_00608dd0) extern int32_t uvria_rotulos_coaching[2];
/* _ZN15CFESCoachingHUB8InitMenuEv @00266024
*/
void uvria_CFESCoachingHUB_InitMenu(uvria_CFESCoachingHUB *este)
{
    if (este->menu) return;
    uvria_Paineis_tecnicos *paineis=uvria_novo_vetor(sizeof *paineis,0,0);
    /* ARM inicializa ambos; cada ponteiro é substituído antes de escapar da função. */
    paineis->itens[0]=NULL;
    paineis->itens[1]=NULL;
    paineis->itens[0]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    paineis->itens[1]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
    uvria_Menu_tecnicos *menu=uvria_novo(sizeof *menu,0,0);
    este->menu=uvria_CFEPanelMenu_cria(menu,paineis->itens,uvria_rotulos_coaching,2,0x5a,true,-1);
    uvria_CFEComponent_SetPosition(&este->menu->base.peca,0.0f,0.0f,0,NULL);
    este->menu->atual=uvria_CFESCoachingHUB_modo!=0;
}

#include "uvria_CFETable.h"
typedef struct { uvria_CFETable tabela; uint8_t restante[8]; } uvria_Tabela_tecnicos_3;
typedef struct {
    uint16_t id;
    uvria_letra nome[128];
    uint8_t desconhecido_102[10];
    uint16_t valor;
    uint8_t nivel;
    bool inativo;
} uvria_Tecnico_info_3;
UVRIA_TAMANHO32(uvria_Tabela_tecnicos_3,0x118);
UVRIA_LAYOUT_FIXO(uvria_Tecnico_info_3,valor,0x10c);
UVRIA_LAYOUT_FIXO(uvria_Tecnico_info_3,inativo,0x10f);
UVRIA_JOGO(_ZN15CFESCoachingHUB16ms_pCoachesTableE) extern uvria_CFETable *uvria_CFESCoachingHUB_tabela;
UVRIA_JOGO(_ZN15CFESCoachingHUB11ms_pCoachesE) extern void *uvria_CFESCoachingHUB_tecnicos;
UVRIA_JOGO(_ZN15CFESCoachingHUB20ms_iInitialSelectionE) extern int32_t uvria_CFESCoachingHUB_selecao_inicial;
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN12CCompCoaches20GetNumCurrentCoachesEv) extern int32_t uvria_CCompCoaches_GetNumCurrentCoaches(void *este);
UVRIA_JOGO(_ZN12CCompCoaches21GetAvailableCoachInfoEi) extern uvria_Tecnico_info_3 *uvria_CCompCoaches_GetAvailableCoachInfo(void *este,int32_t i);
UVRIA_JOGO(_ZN12CCompCoaches19GetCurrentCoachInfoEi) extern uvria_Tecnico_info_3 *uvria_CCompCoaches_GetCurrentCoachInfo(void *este,int32_t i);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable16SetSelectionTypeE10EGroupType) extern void uvria_CFETable_SetSelectionType(uvria_CFETable *este,int32_t tipo);
UVRIA_JOGO(_ZN8CFETable16SetHighlightTypeE10EGroupType) extern void uvria_CFETable_SetHighlightType(uvria_CFETable *este,int32_t tipo);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *este,int32_t coluna,float w);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable *este,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t id,float largura,float altura,int32_t modo);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool copia,int32_t limite);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *este,int32_t coluna,int32_t linha,const char *formato,...);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable *este,int32_t linha,void *dados,int32_t parametro);
UVRIA_JOGO(_ZN8CFETable16SetRowTextColourEij) extern void uvria_CFETable_SetRowTextColour(uvria_CFETable *este,int32_t linha,uint32_t cor);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(dado_0073792c) extern const char *uvria_imagens_cabecalhos_tecnicos[9];

static void cria_tabela_tecnicos(void)
{
    uvria_Tabela_tecnicos_3 *tab=uvria_novo(sizeof *tab,0,0);
    uvria_CFESCoachingHUB_tabela=uvria_CFETable_cria(&tab->tabela,5,9,0,0,NULL);
}
static void colunas_tecnicos(bool disponiveis)
{
    static const int32_t larguras[2][9]={{10,90,26,26,26,26,26,26,55},{10,104,36,36,36,36,36,36,42}};
    static const int32_t rotulos[2][9]={{0,429,1798,417,1797,149,2174,2175,2716},{0,429,1798,417,1797,149,589,47,1880}};
    for(int32_t i=0;i<9;i++) {
        uvria_CFETable_SetColWidth(uvria_CFESCoachingHUB_tabela,i,(float)larguras[disponiveis][i]);
        const char *imagem=uvria_imagens_cabecalhos_tecnicos[i];
        if(imagem)uvria_CFETable_SetCellImageOverride(uvria_CFESCoachingHUB_tabela,i,-1,0,imagem,-1,-1.0f,-1.0f,-1);
        else if(i!=0) {
            uvria_CFETable *t=uvria_CFESCoachingHUB_tabela;
            const uvria_letra *texto=uvria_FTSstring(rotulos[disponiveis][i]);
            uvria_CFETable_SetCellLabel(t,i,-1,texto,false,0);
        }
    }
}
static void alinha_tecnicos(void)
{
    uvria_CFETable_SetColTextAlign(uvria_CFESCoachingHUB_tabela,1,0);
    uvria_CFETable_SetColTextAlign(uvria_CFESCoachingHUB_tabela,8,1);
}
static void linha_tecnico(int32_t linha,uvria_Tecnico_info_3 *info)
{
    uvria_CFETable_SetCustomRowRenderData(uvria_CFESCoachingHUB_tabela,linha,info,8);
    uvria_CFETable_SetCellLabel(uvria_CFESCoachingHUB_tabela,1,linha,info->nome,false,0);
}
static void linha_vazia(int32_t linha)
{
    for(int32_t col=1;col<=8;col++)uvria_CFETable_SetCellLabel_formato(uvria_CFESCoachingHUB_tabela,col,linha,"-");
}
static void tabela_disponiveis(int32_t total)
{
    cria_tabela_tecnicos();
    uvria_CFETable_SetSelectionType(uvria_CFESCoachingHUB_tabela,2);
    uvria_CFETable_SetHighlightType(uvria_CFESCoachingHUB_tabela,2);
    colunas_tecnicos(true);
    alinha_tecnicos();
    for(int32_t i=0;i<5;i++) {
        if(i<total) {
            uvria_Tecnico_info_3 *info=uvria_CCompCoaches_GetAvailableCoachInfo(uvria_CFESCoachingHUB_tecnicos,i);
            linha_tecnico(i,info);
            uvria_CFETable_SetCellLabel_formato(uvria_CFESCoachingHUB_tabela,8,i,"%i",(int32_t)info->valor);
        } else linha_vazia(i);
    }
    uvria_CFETable_SetSelection(uvria_CFESCoachingHUB_tabela,0,uvria_CFESCoachingHUB_selecao_inicial);
}
static void tabela_atuais(void)
{
    cria_tabela_tecnicos();
    int32_t tipo=uvria_CCompCoaches_GetNumCurrentCoaches(uvria_CFESCoachingHUB_tecnicos)==0?0:2;
    uvria_CFETable_SetSelectionType(uvria_CFESCoachingHUB_tabela,tipo);
    uvria_CFETable_SetHighlightType(uvria_CFESCoachingHUB_tabela,tipo);
    colunas_tecnicos(false);
    for(int32_t i=0;i<5;i++) {
        if(i<uvria_CCompCoaches_GetNumCurrentCoaches(uvria_CFESCoachingHUB_tecnicos)) {
            uvria_Tecnico_info_3 *info=uvria_CCompCoaches_GetCurrentCoachInfo(uvria_CFESCoachingHUB_tecnicos,i);
            linha_tecnico(i,info);
            uvria_CFETable_SetCellLabel_formato(uvria_CFESCoachingHUB_tabela,8,i,"%i",(int32_t)info->nivel);
            alinha_tecnicos();
            if(info->inativo)uvria_CFETable_SetRowTextColour(uvria_CFESCoachingHUB_tabela,i,0xffa0a0a0u);
        } else linha_vazia(i);
    }
    uvria_CFETable_SetSelection(uvria_CFESCoachingHUB_tabela,0,0);
}
/* _ZN15CFESCoachingHUB15SetupCoachTableEv @00266118
*/
void uvria_CFESCoachingHUB_SetupCoachTable(uvria_CFESCoachingHUB *este)
{
    if(uvria_CFESCoachingHUB_modo==1) {
        int32_t total=uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CFESCoachingHUB_tecnicos);
        if(total!=0)tabela_disponiveis(total);
    } else if(uvria_CFESCoachingHUB_modo==0)tabela_atuais();
    if(uvria_CFESCoachingHUB_tabela) {
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        uvria_CFEPanel_AddComponent(p,&uvria_CFESCoachingHUB_tabela->peca,0.0f,0.0f,0,true,true);
    }
}
