/* Construção de tabelas somente de leitura, para apresentar receitas da temporada. */
#include "uvria_CFESSeasonFinanceSummary.h"
#include "uvria_CFETable.h"
typedef struct {uvria_CFETable tabela;uint8_t restante[8];} uvria_Tabela_resumo_3;
UVRIA_TAMANHO32(uvria_Tabela_resumo_3,0x118);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15ms_pIncomeTableE) extern uvria_CFETable *uvria_CFESSeasonFinanceSummary_receitas;
UVRIA_JOGO(dado_006c4e2c) extern int32_t uvria_larguras_resumo_financeiro[3];
UVRIA_JOGO(g_iIncomeStrings) extern int32_t uvria_g_iIncomeStrings[7];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *painel,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool maiusculas,int32_t opcoes);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *este,int32_t coluna,int32_t linha,const char *formato,...);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable *este,int32_t coluna,int32_t linha,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,uint32_t sombra,float escala);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_CFETable *este,int32_t coluna,int32_t linha,int32_t flag);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason16GetCurrentIncomeE11EIncomeType) extern int32_t uvria_CSeason_GetCurrentIncome(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason24GetSeasonRemainingIncomeE11EIncomeTypei) extern int32_t uvria_CSeason_GetSeasonRemainingIncome(int32_t tipo,int32_t ano);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);

static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static int32_t soma(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static void substitui_tabela(uvria_CFEPanel *painel,uvria_CFETable **slot,int32_t linhas)
{
    uvria_CFEPanel_NullComponent(painel,*slot?&(*slot)->peca:NULL);
    if(*slot)(*slot)->peca.vt->destroi_e_apaga(&(*slot)->peca);
    uvria_Tabela_resumo_3 *mem=uvria_novo(sizeof *mem,0,0);
    *slot=uvria_CFETable_cria(&mem->tabela,linhas,3,0,0,NULL);
}
static void rotulo(uvria_CFETable **t,int32_t c,int32_t l,int32_t id,bool maiusculas)
{
    uvria_CFETable *tab=*t;
    const uvria_letra *texto=uvria_FTSstring(id);
    uvria_CFETable_SetCellLabel(tab,c,l,texto,maiusculas,0);
}
static void cabecalhos(uvria_CFEPanel *painel,uvria_CFETable **t,int32_t larguras[3],int32_t titulo,int32_t parcial)
{
    float largura=uvria_CFEComponent_GetDrawW(&painel->peca);
    larguras[0]=trunca((largura-(float)larguras[1])-(float)larguras[2]);
    uvria_CFETable_SetColWidth(*t,0,(float)larguras[0]);
    rotulo(t,0,-1,titulo,true);
    uvria_CFETable_SetColWidth(*t,1,(float)larguras[1]);
    rotulo(t,1,-1,parcial,true);
    uvria_CFETable_SetColWidth(*t,2,(float)larguras[2]);
    rotulo(t,2,-1,0x8b1,true);
    uvria_CFETable_SetColTextAlign(*t,0,0);
}
static void valor(uvria_CFETable **t,int32_t c,int32_t l,int32_t quantia)
{
    uvria_CFETable *tab=*t;
    if(quantia==0)uvria_CFETable_SetCellLabel_formato(tab,c,l,"-");
    else {
        const uvria_letra *texto=uvria_FESU_GetMoneyString(quantia,3,2,-1,true);
        uvria_CFETable_SetCellLabel(tab,c,l,texto,false,0);
    }
}
static void atributos(uvria_CFETable **t,int32_t l)
{
    uvria_CFETable_SetCellTextAttr(*t,1,l,2,1,1.0f,UINT32_MAX,0,-1.0f);
    uvria_CFETable_SetCellTextAttr(*t,2,l,2,1,1.0f,UINT32_MAX,0,-1.0f);
}
static void linhas_receitas(uvria_CFETable **t)
{
    int32_t atual=0,projetado=0;
    for(int32_t l=0;l<(*t)->linhas;l++){
        uvria_CFETable_SetRowHeight(*t,l,0x1.dcccccp+3f);
        if(l<7) {
            rotulo(t,0,l,uvria_g_iIncomeStrings[l],false);
            int32_t recebida=uvria_CSeason_GetCurrentIncome(l);
            int32_t restante=uvria_CSeason_GetSeasonRemainingIncome(l,0);
            int32_t total=soma(recebida,restante);
            valor(t,1,l,recebida);
            valor(t,2,l,l==4||total==0?recebida:total);
            atual=soma(atual,recebida);
            projetado=soma(projetado,l==4?recebida:total);
            atributos(t,l);
        } else {
            rotulo(t,0,l,0x8b2,false);
            atributos(t,l);
            valor(t,1,l,atual);
            valor(t,2,l,projetado);
        }
    }
}
/* _ZN24CFESSeasonFinanceSummary16SetupIncomeTableEP8CFEPanel @0024bdf4
*/
void uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanel *painel)
{
    uvria_CFETable **t=&uvria_CFESSeasonFinanceSummary_receitas;
    substitui_tabela(painel,t,8);
    cabecalhos(painel,t,uvria_larguras_resumo_financeiro,0x7cb,0xa44);
    linhas_receitas(t);
    uvria_CFETable_SetCellFlag(*t,-2,0,0x400);
    uvria_CFETable_SetCellFlag(*t,-2,7,0x800);
    uvria_CFEPanel_AddComponent(painel,&(*t)->peca,0,0,0,true,false);
    uvria_CFEComponent *c=&(*t)->peca;
    void (*altura)(uvria_CFEComponent *,float)=c->vt->SetH;
    float h=uvria_CFEComponent_GetDrawH(&painel->peca);
    altura(c,h*0.5f);
}
