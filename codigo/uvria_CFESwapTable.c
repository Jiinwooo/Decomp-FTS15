/* Tabela com duas linhas marcadas para trocar seus rótulos. */
#include "uvria_CFESwapTable.h"
UVRIA_JOGO(_ZTV12CFESwapTable) extern const void *const uvria_vt_CFESwapTable[];
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETableD1Ev) extern uvria_CFETable *uvria_CFETable_destroi(uvria_CFETable *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void limpar_selecoes(uvria_CFESwapTable *este)
{
    este->primeira=(uvria_Selecao_troca){-1,-1};
    este->segunda=(uvria_Selecao_troca){-1,-1};
}
/* _ZN12CFESwapTableC1Eii10EGroupTypeS0_ @001f56e4 */
uvria_CFESwapTable *uvria_CFESwapTable_cria(uvria_CFESwapTable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro)
{
    uvria_CFETable_cria(&este->tabela,linhas,colunas,grupo,outro,NULL);
    este->tabela.peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESwapTable+2);
    limpar_selecoes(este);return este;
}
/* _ZN12CFESwapTableD2Ev @001f5750 */
uvria_CFESwapTable *uvria_CFESwapTable_destroi(uvria_CFESwapTable *este){uvria_CFETable_destroi(&este->tabela);return este;}
/* _ZN12CFESwapTableD0Ev @001f5754 */
void uvria_CFESwapTable_destroi_e_apaga(uvria_CFESwapTable *este){uvria_CFETable_destroi(&este->tabela);uvria_apaga(este);}
/* _ZN12CFESwapTable17CanSwapSelectionsEv @001f5afc
*/
bool uvria_CFESwapTable_CanSwapSelections(const uvria_CFESwapTable *este){return este->primeira.linha!=-1 && este->segunda.linha!=-1;}

struct uvria_CFETableCell_tabela {uvria_CFETableCell celula;};
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN12CFEComponent16GetTouchPositionERfS0_) extern void uvria_CFEComponent_GetTouchPosition(uvria_CFEComponent *este,float *x,float *y);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent *este,int32_t area);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable *este,int32_t coluna,int32_t linha);
static uvria_CFETableCell *celula_em(uvria_CFESwapTable *este,int32_t i){return &este->tabela.celulas[i]->celula;}
static void alternar_linha(uvria_CFESwapTable *este,int32_t linha)
{
    uvria_Selecao_troca *s;
    if(este->primeira.linha==linha)s=&este->primeira;
    else if(este->segunda.linha==linha)s=&este->segunda;
    else{s=este->primeira.linha==-1?&este->primeira:&este->segunda;s->coluna=0;s->linha=linha;return;}
    s->coluna=0;s->linha=-1;
}
/* _ZN12CFESwapTable7ProcessEv @001f57ec
*/
bool uvria_CFESwapTable_Process(uvria_CFESwapTable *este)
{
    uvria_CFEComponent *p=&este->tabela.peca;
    uvria_CFEComponent_Scroller_Process_Component(p);
    if(!uvria_CFEComponent_IsOnScreen(p)||uvria_CFEComponent_IsScrolling(p))return false;
    if(uvria_CFETouchPointer_PressDown())uvria_CFEComponent_GetTouchPosition(p,&este->toque_x,&este->toque_y);
    if(!uvria_CFETouchPointer_Released())return false;
    float x,y;uvria_CFEComponent_GetTouchPosition(p,&x,&y);
    if(este->toque_x!=x||este->toque_y!=y)return false;
    for(int32_t c=0;c<este->tabela.colunas;++c)for(int32_t l=0;l<este->tabela.linhas;++l){
        int32_t i=uvria_CFETable_GetCellIndex(&este->tabela,c,l);uvria_CFEComponent *celula=&celula_em(este,i)->peca;
        celula->vt->Process(celula);
        if(uvria_CFEComponent_InTouchRect(&celula_em(este,i)->peca,5)){alternar_linha(este,l);return true;}
    }
    return false;
}
UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_CFETable *este);
UVRIA_JOGO(_ZN12CFETableCell7IsEmptyEv) extern bool uvria_CFETableCell_IsEmpty(uvria_CFETableCell *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable19GetRowHighlightRectEi) extern uvria_TRect uvria_CFETable_GetRowHighlightRect(uvria_CFETable *este,int32_t linha);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN12CFETableCell6RenderEbbifbii) extern void uvria_CFETableCell_Render_detalhe(uvria_CFETableCell *este,bool a,bool b,int32_t tipo,float escala,bool c,int32_t cor1,int32_t cor2);
/* _ZN12CFESwapTable6RenderEv @001f59a4
*/
void uvria_CFESwapTable_Render(uvria_CFESwapTable *este)
{
    uvria_CFETable_RefreshCellPositions(&este->tabela);
    for(int32_t c=0;c<este->tabela.colunas;++c)for(int32_t l=-1;l<este->tabela.linhas;++l){
        int32_t i=uvria_CFETable_GetCellIndex(&este->tabela,c,l);
        if(uvria_CFETableCell_IsEmpty(celula_em(este,i)))continue;
        i=uvria_CFETable_GetCellIndex(&este->tabela,c,l);uvria_CFETableCell *celula=celula_em(este,i);uvria_CFEComponent *p=&celula->peca;
        (void)uvria_CFEComponent_GetDrawX(p);(void)uvria_CFEComponent_GetDrawY(p);(void)uvria_CFEComponent_GetDrawW(p);(void)uvria_CFEComponent_GetDrawH(p);
        uint32_t cor;
        if(l==este->primeira.linha||l==este->segunda.linha){
            cor=l==este->primeira.linha?0xff2171bbu:0xb4e6293bu;
            (void)uvria_CFEComponent_GetDrawY(p);(void)uvria_CFEComponent_GetDrawH(p);
        }else cor=(l&1)?0xe6494949u:0xe6303030u;
        if(c==0){uvria_TRect r=uvria_CFETable_GetRowHighlightRect(&este->tabela,l);uvria_FTS2D_DrawRectCol(r.x,r.y,r.largura,r.altura,cor);}
        uvria_CFETableCell_Render_detalhe(celula,false,false,0,1.0f,false,-1,-1);
    }
}

UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino,const uvria_letra *origem,uint32_t cabe);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *rotulo,bool ajusta,int32_t tipo);
static void copia_rotulo(uvria_CFESwapTable *este,int32_t coluna,int32_t linha,uvria_letra rotulo[256])
{
    int32_t i=uvria_CFETable_GetCellIndex(&este->tabela,coluna,linha);
    uvria_xstrlcpy(rotulo,celula_em(este,i)->rotulo,256);
}
/* _ZN12CFESwapTable14SwapSelectionsEi @001f5b24 : a original copia sem limite; aqui o rótulo é cortado em 255 letras.
*/
void uvria_CFESwapTable_SwapSelections(uvria_CFESwapTable *este,int32_t coluna)
{
    uvria_letra primeiro[256],segundo[256];
    copia_rotulo(este,coluna,este->primeira.linha,primeiro);
    copia_rotulo(este,coluna,este->segunda.linha,segundo);
    uvria_CFETable_SetCellLabel(&este->tabela,coluna,este->primeira.linha,segundo,false,0);
    uvria_CFETable_SetCellLabel(&este->tabela,coluna,este->segunda.linha,primeiro,false,0);
    limpar_selecoes(este);
}
