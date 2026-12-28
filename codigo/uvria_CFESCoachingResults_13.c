/* Resultado do treino: tabela com os jogadores treinados e título do painel. */
#include "uvria_CFETable_13.h"
#include "uvria_CFEPanelScreen.h"

enum { TEXTO = 256, NOMES_TREINO = 6 };
typedef struct { uint8_t opaco[0x14]; } uvria_Treinado_13;
typedef struct { int32_t total; uvria_Treinado_13 *itens; } uvria_Treinados_13;
typedef struct {
    uvria_CFEPanelScreen tela;
    uint32_t treino;                                /* 0xec: qual treino foi feito */
    uint8_t desconhecido_f0[8 + UVRIA_PONTEIROS(1)];
    uvria_Treinados_13 *treinados;                  /* 0xf8 */
    uint8_t desconhecido_fc[8 + UVRIA_PONTEIROS(1)];
    uvria_CFETable_13 *tabela;                      /* 0x104 */
} uvria_CFESCoachingResults_13;
typedef struct {
    uvria_CFEComponent_vt peca;
    void (*SetPosition)(uvria_CFETable_13 *, float, float, int32_t);
} uvria_VirtualTabela_13;
UVRIA_LAYOUT32(uvria_VirtualTabela_13, SetPosition, 0x20);
UVRIA_LAYOUT32(uvria_CFESCoachingResults_13, treinados, 0xf8);
UVRIA_LAYOUT32(uvria_CFESCoachingResults_13, tabela, 0x104);

UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETable16SetHighlightTypeE10EGroupType) extern void uvria_CFETable_SetHighlightType(uvria_CFETable_13 *este,int32_t tipo);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable_13 *este, int32_t linha, void *dados, int32_t parametro);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_13 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);

typedef struct { const uvria_VirtualTabela_13 *vt; uint8_t restante[sizeof(uvria_CFETable_13) - sizeof(void *)]; } uvria_TabelaDoTreino_13;      /* a CFETable vista por quem só chama SetPosition */

/* _ZN19CFESCoachingResults10SetupTableEv @00267c60
 * Treino fora de 0..5: a original mostra a pilha sem limpar; aqui o título fica vazio. A tabela de nomes da original só tem 0..5.
*/
void uvria_CFESCoachingResults_SetupTable(uvria_CFESCoachingResults_13 *este)
{
    static const int32_t nomes[NOMES_TREINO] = { 0x706, 0x1a1, 0x705, 0x95, 0x93, 0x2f };
    if (este->treinados->total == 0) este->tabela = NULL;
    else {
        uvria_CFETable_13 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), este->treinados->total, 3, 2, 0, NULL);
        este->tabela = t;
        ((const uvria_TabelaDoTreino_13 *)(const void *)t)->vt->SetPosition(t, 16.0f, 78.0f, 0);
        uvria_CFETable_SetHighlightType(t, 2);
        uvria_CFETable_SetColTextAlign(t, 0, 0);
        uvria_CFETable_SetColTextAlign(t, 1, 2);
        uvria_CFETable_SetColTextAlign(t, 2, 2);
        uvria_CFETable_SetColWidth(t, 0, 162.0f);
        uvria_CFETable_SetColWidth(t, 1, 40.0f);
        uvria_CFETable_SetColWidth(t, 2, 40.0f);
        for (int32_t i = 0; i < este->treinados->total; ++i) {
            uvria_CFETable_SetRowHeight(t, i, 18.0f);
            uvria_CFETable_SetCustomRowRenderData(t, i, &este->treinados->itens[i], sizeof(uvria_Treinado_13) - 4);
        }
        uvria_CFETable_SetSelection(t, 0, 0);
        uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0), &t->peca, 0.0f, 20.0f, 0, true, false);
    }
    uvria_letra titulo[TEXTO];
    titulo[0] = 0;                                  /* a original mostraria lixo se o treino fosse desconhecido */
    if (este->treino < NOMES_TREINO) {
        const uvria_letra *nome = uvria_FTSstring(nomes[este->treino]);
        uvria_xsnprintf(titulo, TEXTO, u"%s %s", nome, uvria_FTSstring(0x719));
    }
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    if (painel) uvria_CFEPanel_SetTitle(painel, titulo);
}
