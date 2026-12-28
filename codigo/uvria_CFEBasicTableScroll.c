/* Seleção e posicionamento das células de uma tabela rolável. */
#include "uvria_CFEBasicTableScroll.h"
UVRIA_JOGO(_ZN12CFEComponent16s_eTransitionDirE) extern int32_t uvria_CFEComponent_s_eTransitionDir;
UVRIA_JOGO(_ZN19CFEBasicTableScroll20RefreshCellPositionsEv) extern void uvria_CFEBasicTableScroll_RefreshCellPositions(uvria_CFEBasicTableScroll *este);
UVRIA_JOGO(_ZN19CFEBasicTableScroll14RenderAllCellsEv) extern void uvria_CFEBasicTableScroll_RenderAllCells(uvria_CFEBasicTableScroll *este);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETableD1Ev) extern uvria_CFETable *uvria_CFETable_destroi(uvria_CFETable *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN19CFEBasicTableScroll6RenderEv @001dbd08 */
void uvria_CFEBasicTableScroll_Render(uvria_CFEBasicTableScroll *este)
{
    if(uvria_CFEComponent_s_eTransitionDir!=0)uvria_CFEBasicTableScroll_RefreshCellPositions(este);
    uvria_CFEBasicTableScroll_RenderAllCells(este);
}
/* _ZN19CFEBasicTableScroll13IsCellVisibleEii @001dc2bc
*/
bool uvria_CFEBasicTableScroll_IsCellVisible(uvria_CFEBasicTableScroll *este,int32_t coluna,int32_t linha)
{
    int32_t i=uvria_CFETable_GetCellIndex(&este->tabela,coluna,linha);
    const uvria_CFEComponent *c=(const uvria_CFEComponent *)este->tabela.celulas[i];
    float topo=uvria_CFEComponent_GetDrawY(c);
    float altura=uvria_CFEComponent_GetDrawH(c);
    float janela=uvria_CFEComponent_GetDrawY(&este->tabela.peca);
    if(!(topo + altura > janela))return false;
    topo=uvria_CFEComponent_GetDrawY(c);janela=uvria_CFEComponent_GetDrawY(&este->tabela.peca);
    return topo < janela + uvria_CFEComponent_GetDrawH(&este->tabela.peca);
}
/* _ZN19CFEBasicTableScrollD0Ev @001dc354 */
void uvria_CFEBasicTableScroll_destroi_e_apaga(uvria_CFEBasicTableScroll *este)
{uvria_apaga(uvria_CFETable_destroi(&este->tabela));}
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN8CFETable12SetHighlightEii) extern void uvria_CFETable_SetHighlight(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN19CFEBasicTableScroll17ScrollToSelectionEib) extern void uvria_CFEBasicTableScroll_ScrollToSelection(uvria_CFEBasicTableScroll *este,int32_t linha,bool animar);
/* _ZN19CFEBasicTableScroll10SetScrollYE5TRect @001dbb38
*/
void uvria_CFEBasicTableScroll_SetScrollY(uvria_CFEBasicTableScroll *este,uvria_TRect area)
{
    (void)area;
    float x,y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    bool mantido=uvria_CFETouchPointer_HeldDown();
    este->arrastando=este->toque_ativo && mantido;
    if(este->arrastando){
        if(!(este->toque_x < 0.0f && este->toque_y < 0.0f)){
            float delta=este->toque_y - y;
            este->deslocamento-=delta;
            /* O ARM trunca e tira o módulo como inteiro; INT_MIN não vira positivo. */
            if(delta>=1.0f || (delta<=-1.0f && delta>-0x1p31f)){
                uvria_CFETable_SetHighlight(&este->tabela,-3,-3);
                este->pressionado=false;este->quadros=8;este->velocidade=este->toque_y - y;
            }else este->velocidade=0.0f;
        }
        este->toque_x=x;este->toque_y=y;uvria_CFEBasicTableScroll_RefreshCellPositions(este);return;
    }
    if(!(este->toque_y < 0.0f) && !este->pressionado){
        este->toque_x=-1.0f;este->toque_y=-1.0f;uvria_CFEBasicTableScroll_RefreshCellPositions(este);return;
    }
    este->selecionou=false;
    if(!este->pressionado){
        uvria_CFETable_SetSelection(&este->tabela,0,este->linha);
        este->selecionou=este->velocidade == 0.0f;
    }else if(uvria_CFETouchPointer_Released() && este->tabela.destaque.y>=0)
        este->tabela.selecao.y=este->tabela.destaque.y;
    uvria_CFEBasicTableScroll_ScrollToSelection(este,este->tabela.selecao.y,false);
}
