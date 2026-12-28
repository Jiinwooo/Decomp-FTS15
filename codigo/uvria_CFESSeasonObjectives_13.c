/* Tela dos objetivos: uma tabela com os da temporada e outra com os do mês. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable_13.h"
#include "uvria_CSeasonSchedule.h"

enum { TEXTO = 256 };
enum { UVRIA_OBJETIVO_CUMPRIDO = 1, UVRIA_OBJETIVO_PERDIDO = 2 };
typedef struct { int32_t tipo, alvo, situacao; } uvria_Objetivo_tela_13;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFETable_13 *temporada, *mes;
} uvria_CFESSeasonObjectives_13;
UVRIA_LAYOUT32(uvria_CFESSeasonObjectives_13, mes, 0xf0);

UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_13 *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN7CSeason12GetStartYearEv) extern int32_t uvria_CSeason_GetStartYear(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason23GetNumMonthlyObjectivesEv) extern int32_t uvria_CSeason_GetNumMonthlyObjectives(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_Z19FESU_GetMonthString6EMonth) extern const uvria_letra *uvria_FESU_GetMonthString(int32_t mes);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN7CSeason18GetSeasonObjectiveEi) extern const uvria_Objetivo_tela_13 *uvria_CSeason_GetSeasonObjective(int32_t indice);
UVRIA_JOGO(_ZN7CSeason19GetMonthlyObjectiveEi) extern const uvria_Objetivo_tela_13 *uvria_CSeason_GetMonthlyObjective(int32_t indice);
UVRIA_JOGO(_ZN7CSeason26GetSeasonObjectiveProgressEPwP16TSeasonObjective) extern void uvria_CSeason_GetSeasonObjectiveProgress(uvria_letra *texto, const uvria_Objetivo_tela_13 *objetivo);
UVRIA_JOGO(_ZN7CSeason27GetMonthlyObjectiveProgressEPwP17TMonthlyObjective) extern void uvria_CSeason_GetMonthlyObjectiveProgress(uvria_letra *texto, const uvria_Objetivo_tela_13 *objetivo);
UVRIA_JOGO(_Z29FESU_GetSeasonObjectiveStringP16TSeasonObjectivePw) extern void uvria_FESU_GetSeasonObjectiveString(const uvria_Objetivo_tela_13 *objetivo, uvria_letra *texto);
UVRIA_JOGO(_Z30FESU_GetMonthlyObjectiveStringP17TMonthlyObjectivePw) extern void uvria_FESU_GetMonthlyObjectiveString(const uvria_Objetivo_tela_13 *objetivo, uvria_letra *texto);

static void tira(uvria_CFEPanel *painel, uvria_CFETable_13 **onde)
{
    if (*onde) {
        uvria_CFEPanel_NullComponent(painel, &(*onde)->peca);
        if (*onde) (*onde)->peca.vt->destroi_e_apaga(&(*onde)->peca);
        *onde = NULL;
    }
}
static void larguras(uvria_CFETable_13 *t, float descricao)
{
    uvria_CFETable_SetColWidth(t, 1, descricao);
    uvria_CFETable_SetColWidth(t, 2, 50.0f);
    uvria_CFETable_SetColWidth(t, 3, 50.0f);
}

/* Descrição com o andamento embaixo, a experiência e os créditos do prêmio, e o sinal de cumprido, perdido ou em aberto. */
static void poe_linha(uvria_CFETable_13 *t, int32_t i, const uvria_Objetivo_tela_13 *o, bool do_mes)
{
    uvria_letra texto[TEXTO], andamento[TEXTO];
    if (do_mes) {
        uvria_FESU_GetMonthlyObjectiveString(o, texto);
        uvria_CSeason_GetMonthlyObjectiveProgress(andamento, o);
    } else {
        uvria_FESU_GetSeasonObjectiveString(o, texto);
        uvria_CSeason_GetSeasonObjectiveProgress(andamento, o);
    }
    uvria_xsnprintf(texto, TEXTO, u"%s\n%s", texto, andamento);         /* em cima do próprio texto, como na original: o formatador anda letra a letra */
    uvria_CFETable_SetCellLabel(t, 1, i, texto, false, 0);
    int32_t experiencia = uvria_CConfig_GetVar(do_mes ? 0x54 + i : 0x53);
    uvria_xsnprintf(texto, TEXTO, u"%i %s", experiencia, uvria_FTSstring(0x8f4));
    uvria_CFETable_SetCellLabel(t, 2, i, texto, false, 0);
    const uvria_letra *creditos = uvria_FTSstring(0x75d);
    uvria_xsnprintf(texto, TEXTO, creditos, uvria_CConfig_GetVar(do_mes ? 0x18 + i : 0x17));
    uvria_CFETable_SetCellLabel(t, 3, i, texto, false, 0);
    uvria_CFETable_SetColTextAlign(t, 1, 0);
    uvria_CFETable_SetColTextAlign(t, 2, 1);
    uvria_CFETable_SetColTextAlign(t, 3, 1);
    const char *sinal = o->situacao == UVRIA_OBJETIVO_CUMPRIDO ? "fe_tick.png" : o->situacao == UVRIA_OBJETIVO_PERDIDO ? "fe_cross.png" : "fe_incomplete.png";
    if (!do_mes && o->situacao == UVRIA_OBJETIVO_CUMPRIDO) uvria_CFETable_SetCellImageOverride(t, 0, i, 0, sinal, -1, 1.0f, 18.0f, 18);        /* medidas trocadas na original */
    else uvria_CFETable_SetCellImageOverride(t, 0, i, 0, sinal, -1, 18.0f, 18.0f, -1);
}

/* _ZN20CFESSeasonObjectives11SetupTablesEv @0025392c

 * ret(uvria_CSeason_GetSeasonObjective)=! ret(uvria_CSeason_GetMonthlyObjective)=! ret(uvria_FTSstring)@0x75d=texto:%d~cr */
void uvria_CFESSeasonObjectives_SetupTables(uvria_CFESSeasonObjectives_13 *este)
{
    uvria_letra titulo[TEXTO];
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    tira(painel, &este->temporada);
    uvria_CFETable_13 *t = uvria_novo(sizeof *t, 0, 0);
    uvria_CFETable_cria(t, uvria_CSeason_GetNumSeasonObjectives(), 4, 0, 0, NULL);
    este->temporada = t;
    float descricao = uvria_CFEComponent_GetDrawW(&painel->peca) - 30.0f;
    uvria_CFETable_SetColWidth(t, 0, 30.0f);
    larguras(t, descricao);
    float altura = uvria_CFEComponent_GetDrawH(&painel->peca) - 20.0f;
    uvria_CFETable_SetRowHeight(t, -2, altura / (float)uvria_CSeason_GetNumSeasonObjectives());
    int32_t ano = uvria_CSeason_GetStartYear();
    ano += uvria_CSeason_GetSeasonCount();
    uvria_xsnprintf(titulo, TEXTO, u"%s - %i/%i", uvria_FTSstring(0x6dc), ano, ano + 1);
    uvria_CFEPanel_SetTitle(painel, titulo);
    for (int32_t i = 0; i < uvria_CSeason_GetNumSeasonObjectives(); ++i) poe_linha(t, i, uvria_CSeason_GetSeasonObjective(i), false);
    uvria_CFEPanel_AddComponent(painel, &t->peca, 0.0f, 20.0f, 0, true, false);

    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 1);
    tira(painel, &este->mes);
    if (uvria_CSeason_GetNumMonthlyObjectives() == 0) {
        este->mes = NULL;
        painel->desconhecido_155[0] = 1;
        return;
    }
    t = uvria_novo(sizeof *t, 0, 0);
    uvria_CFETable_cria(t, uvria_CSeason_GetNumMonthlyObjectives(), 4, 0, 0, NULL);
    este->mes = t;
    uvria_CFETable_SetColWidth(t, 0, 30.0f);
    larguras(t, descricao);
    altura = uvria_CFEComponent_GetDrawH(&painel->peca) - 20.0f;
    uvria_CFETable_SetRowHeight(t, -2, altura / (float)uvria_CSeason_GetNumMonthlyObjectives());
    uvria_CDateInfo hoje = uvria_CSeason_GetCurrentDate();
    const uvria_letra *nome = uvria_FTSstring(0x9af);
    uvria_xsnprintf(titulo, TEXTO, u"%s - %s", nome, uvria_FESU_GetMonthString(hoje.mes));
    uvria_CFEPanel_SetTitle(painel, titulo);
    for (int32_t i = 0; i < uvria_CSeason_GetNumMonthlyObjectives(); ++i) poe_linha(t, i, uvria_CSeason_GetMonthlyObjective(i), true);
    uvria_CFEPanel_AddComponent(painel, &t->peca, 0.0f, 20.0f, 0, true, false);
}
