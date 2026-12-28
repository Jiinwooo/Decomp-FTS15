/* Distribuição vertical das células, incluindo os cabeçalhos e a seleção. */
#include "uvria_CFEBasicTableScroll_3.h"
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_TabelaRolavelBase_3 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFETableCell7IsEmptyEv) extern bool uvria_CFETableCell_IsEmpty(uvria_CFETableCell_tabela *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaRolavelBase_3 *este,int32_t coluna,int32_t linha);
static uvria_CFETableCell_tabela *celula(uvria_TabelaRolavelBase_3 *tabela,int32_t coluna,int32_t linha)
{
    int32_t indice=uvria_CFETable_GetCellIndex(tabela,coluna,linha);
    return tabela->celulas[indice];
}
static float altura_celula(uvria_TabelaRolavelBase_3 *tabela,int32_t coluna,int32_t linha)
{
    return uvria_CFEComponent_GetDrawH((const uvria_CFEComponent *)celula(tabela,coluna,linha));
}
static int32_t trunca_arm(float x)
{
    if (x!=x) return 0;
    if (x>=2147483648.0f) return INT32_MAX;
    if (x<=-2147483648.0f) return INT32_MIN;
    return (int32_t)x;
}
static int32_t modulo_arm(int32_t x)
{
    return x<0?(int32_t)(0u-(uint32_t)x):x;
}
static void limita_deslocamento(uvria_CFEBasicTableScroll_3 *este,float limite)
{
    este->deslocamento=limite;
    uvria_CFETable_SetSelection(&este->tabela,0,este->linha);
    if (este->velocidade==0.0f) este->selecionou=true;
    este->velocidade=0.0f;
    este->selecionou=true;
}
/* _ZN19CFEBasicTableScroll20RefreshCellPositionsEv @001da938
*/
void uvria_CFEBasicTableScroll_RefreshCellPositions(uvria_CFEBasicTableScroll_3 *este)
{
    uvria_TabelaRolavelBase_3 *tabela=&este->tabela;
    uvria_CFEComponent *peca=&tabela->peca;
    int32_t primeira_linha=0,primeira_coluna=0;
    for (int32_t i=-1;i<tabela->linhas;i++)
        if (!uvria_CFETableCell_IsEmpty(celula(tabela,-1,i))) primeira_coluna=-1;
    for (int32_t i=-1;i<tabela->colunas;i++)
        if (!uvria_CFETableCell_IsEmpty(celula(tabela,i,-1))) primeira_linha=-1;
    float altura=altura_celula(tabela,0,0);
    int32_t linhas=tabela->linhas;
    uvria_CFEComponent_GetDrawX(peca);
    int32_t comprimento=trunca_arm(altura*(float)linhas);
    float total=(float)comprimento;
    float h=uvria_CFEComponent_GetDrawH(peca);
    float cel=altura_celula(tabela,0,0);
    if (total<h+cel) {
        float h1=uvria_CFEComponent_GetDrawH(peca);
        float h2=uvria_CFEComponent_GetDrawH(peca);
        float maximo=(float)trunca_arm(h1*0.5f),minimo=(float)trunca_arm(h2*0.5f-total);
        if (este->deslocamento>maximo) limita_deslocamento(este,maximo);
        if (este->deslocamento<minimo) limita_deslocamento(este,minimo);
    } else {
        if (este->deslocamento>total) este->deslocamento-=total;
        else if (este->deslocamento<(float)(int32_t)(0u-(uint32_t)comprimento)) este->deslocamento+=total;
    }
    float y=uvria_CFEComponent_GetDrawY(peca);
    float deslocamento=este->deslocamento;
    float topo=uvria_CFEComponent_GetDrawY(peca);
    float meia_altura=uvria_CFEComponent_GetDrawH(peca)*0.5f;
    float meia_celula=altura_celula(tabela,0,0)*0.5f;
    este->centro=trunca_arm((topo+meia_altura)-meia_celula);
    y+=deslocamento;
    for (int32_t lin=primeira_linha;lin<tabela->linhas;lin++) {
        float topo1=uvria_CFEComponent_GetDrawY(peca);
        float altura1=altura_celula(tabela,0,0);
        if (y>topo1+(total-altura1)) {
            if (total>uvria_CFEComponent_GetDrawH(peca)) y-=total;
        } else {
            float topo2=uvria_CFEComponent_GetDrawY(peca);
            float altura2=altura_celula(tabela,0,0);
            if (y<topo2-altura2 && total>uvria_CFEComponent_GetDrawH(peca)) y+=total;
        }
        int32_t centro1=este->centro;
        float x=uvria_CFEComponent_GetDrawX(peca);
        float sel=uvria_CFEComponent_GetDrawY((const uvria_CFEComponent *)celula(tabela,0,este->linha));
        int32_t centro2=este->centro;
        float pos=uvria_CFEComponent_GetDrawY((const uvria_CFEComponent *)celula(tabela,0,lin));
        int32_t dist_y=modulo_arm(trunca_arm(y-(float)centro1));
        int32_t dist_sel=modulo_arm(trunca_arm(sel-(float)centro2));
        int32_t dist_pos=modulo_arm(trunca_arm(pos-(float)este->centro));
        if ((float)dist_y<1.0f) y=(float)centro1;
        if (dist_pos<dist_sel) este->linha=lin;
        for (int32_t col=primeira_coluna;col<tabela->colunas;col++) {
            uvria_CFEComponent_SetPosition((uvria_CFEComponent *)celula(tabela,col,lin),x,y,0,NULL);
            x+=uvria_CFEComponent_GetDrawW((const uvria_CFEComponent *)celula(tabela,col,lin));
        }
        y+=altura_celula(tabela,0,lin);
    }
}

UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN19CFEBasicTableScroll10SetScrollYE5TRect) extern void uvria_CFEBasicTableScroll_SetScrollY(uvria_CFEBasicTableScroll_3 *este,uvria_TRect area);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN8CFETable14HasColumnTitleEv) extern bool uvria_CFETable_HasColumnTitle(uvria_TabelaRolavelBase_3 *este);
UVRIA_JOGO(_ZN10CFEEffects17InitStaticTwinkleEffffiii) extern uvria_Efeito_tabela *uvria_CFEEffects_InitStaticTwinkle(float x,float y,float a,float b,int32_t c,int32_t d,int32_t e);
UVRIA_JOGO(_ZN10CFEEffects23InitHorizontalPulseAnimEffiiii) extern uvria_Efeito_tabela *uvria_CFEEffects_InitHorizontalPulseAnim(float x,float y,int32_t largura,int32_t a,int32_t b,int32_t c);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent *este,int32_t area);
UVRIA_JOGO(_ZN8CFETable12SetHighlightEii) extern void uvria_CFETable_SetHighlight(uvria_TabelaRolavelBase_3 *este,int32_t coluna,int32_t linha);
static bool ponto_interno(const uvria_TRect *r,float x,float y)
{
    return x>=r->x && x<=r->x+r->largura && y>=r->y && y<=r->y+r->altura;
}
static bool permite_selecao(const uvria_CFEBasicTableScroll_3 *este)
{
    return !este->pressionado && este->velocidade==0.0f && !este->arrastando;
}
static bool selecionavel(uvria_CFEBasicTableScroll_3 *este,uvria_CFETableCell_tabela *c,const uvria_TRect *r,float x,float y)
{
    return c->ativa && permite_selecao(este) && uvria_CFEComponent_InTouchRect(&c->peca,5) && ponto_interno(r,x,y);
}
static void inicia_efeitos(uvria_CFEBasicTableScroll_3 *este)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    if (uvria_CFETable_HasColumnTitle(t)) {
        uvria_CFEComponent *titulo=&celula(t,0,-1)->peca;
        float x=uvria_CFEComponent_GetDrawX(titulo)-4.0f;
        float y=uvria_CFEComponent_GetDrawY(titulo);
        t->brilho=uvria_CFEEffects_InitStaticTwinkle(x,y,1.8f,0.6f,45,50,150);
        x=uvria_CFEComponent_GetDrawX(titulo);
        y=uvria_CFEComponent_GetDrawY(titulo);
        float h=uvria_CFEComponent_GetDrawH(titulo);
        float w=uvria_CFEComponent_GetDrawW(&t->peca);
        t->pulso=uvria_CFEEffects_InitHorizontalPulseAnim(x,y+h,trunca_arm(w),3,50,150);
    }
    t->efeitos_iniciados=true;
}
static const uint32_t cor_realce_3=0xff282828u;
static bool tem_realce(uvria_TabelaRolavelBase_3 *t)
{
    bool tem=false;
    for (int32_t col=-1;col<t->colunas;col++)
        for (int32_t lin=-1;lin<t->linhas;lin++)
            tem|=celula(t,col,lin)->cor==cor_realce_3;
    return tem;
}
static void realca_linha(uvria_CFEBasicTableScroll_3 *este,const uvria_TRect *r,float x,float y)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    int32_t escolhida=-1;
    for (int32_t col=-1;col<t->colunas;col++) {
        for (int32_t lin=-1;lin<t->linhas;lin++) {
            int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
            uvria_CFETableCell_tabela *c=t->celulas[indice];
            c->peca.vt->Process(&c->peca);
            if (col!=-1 && lin!=-1 && selecionavel(este,t->celulas[indice],r,x,y)) {
                escolhida=lin;
                break;
            }
        }
    }
    if (escolhida==-1 || t->colunas<0) return;
    for (int32_t col=-1;col<t->colunas;col++)
        for (int32_t lin=-1;lin<t->linhas;lin++) {
            int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
            if (col!=-1 && lin!=-1 && t->celulas[indice]->ativa)
                t->celulas[indice]->cor=0xffffffffu;
        }
    for (int32_t col=0;col<t->colunas;col++) celula(t,col,escolhida)->cor=cor_realce_3;
}
static void realca_celulas(uvria_CFEBasicTableScroll_3 *este,const uvria_TRect *r,float x,float y,bool ja_realce)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    for (int32_t col=-1;col<t->colunas;col++)
        for (int32_t lin=-1;lin<t->linhas;lin++) {
            int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
            uvria_CFETableCell_tabela *c=t->celulas[indice];
            c->peca.vt->Process(&c->peca);
            if (col==-1 || lin==-1 || !t->celulas[indice]->ativa) continue;
            if (selecionavel(este,t->celulas[indice],r,x,y)) {
                c=t->celulas[indice];
                if (c->cor==0xffffffffu && !ja_realce &&
                    !(col==t->selecao.x && lin==t->selecao.y)) c->cor=cor_realce_3;
            } else {
                c=t->celulas[indice];
                if (c->cor==cor_realce_3) c->cor=0xffffffffu;
            }
        }
}
static void atualiza_pressao(uvria_CFEBasicTableScroll_3 *este,const uvria_TRect *r,float x,float y)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    for (int32_t col=-1;col<t->colunas;col++)
        for (int32_t lin=-1;lin<t->linhas;lin++) {
            int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
            if (este->velocidade==0.0f && uvria_CFEComponent_InTouchRect(&t->celulas[indice]->peca,5) &&
                ponto_interno(r,x,y)) {
                if (este->quadros<=7) {
                    uvria_CFETable_SetHighlight(t,col,lin);
                    este->pressionado=true;
                    este->quadros=(int32_t)((uint32_t)este->quadros+1u);
                    return;
                }
                este->pressionado=false;
            }
        }
}
/* _ZN19CFEBasicTableScroll7ProcessEv @001db3ec
*/
bool uvria_CFEBasicTableScroll_Process(uvria_CFEBasicTableScroll_3 *este)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    uvria_CFEComponent *p=&t->peca;
    uvria_CFEComponent_Scroller_Process_Component(p);
    if (!uvria_CFEComponent_IsOnScreen(p)) return false;
    uvria_TRect r;
    r.x=uvria_CFEComponent_GetDrawX(p);
    r.y=uvria_CFEComponent_GetDrawY(p);
    r.largura=uvria_CFEComponent_GetDrawW(p);
    r.altura=uvria_CFEComponent_GetDrawH(p);
    /* A rotina chamada não usa seu argumento TRect. */
    uvria_CFEBasicTableScroll_SetScrollY(este,(uvria_TRect){0});
    altura_celula(t,0,0);
    float x,y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    if (uvria_CFETouchPointer_PressDown() && ponto_interno(&r,x,y)) este->toque_ativo=true;
    if (!este->toque_ativo) return este->selecionou;
    if (!t->efeitos_iniciados) inicia_efeitos(este);
    if (t->interativo) {
        if (uvria_CFETouchPointer_PressDown() || uvria_CFETouchPointer_HeldDown()) {
            bool ja_realce=tem_realce(t);
            if (t->colunas>=0 && permite_selecao(este)) {
                if (t->tipo_selecao==2) realca_linha(este,&r,x,y);
                else realca_celulas(este,&r,x,y,ja_realce);
            }
        }
        if (uvria_CFETouchPointer_HeldDown()) atualiza_pressao(este,&r,x,y);
        if (uvria_CFETouchPointer_Released()) {
            uvria_CFETable_SetHighlight(t,-3,-3);
            este->quadros=0;
            este->toque_ativo=false;
        }
    }
    return este->selecionou;
}

UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float x);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float y);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t esquerda,int32_t topo,int32_t direita,int32_t fundo);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN19CFEBasicTableScroll13IsCellVisibleEii) extern bool uvria_CFEBasicTableScroll_IsCellVisible(uvria_CFEBasicTableScroll_3 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x,float y,float w,float h,int32_t cor);
UVRIA_JOGO(_ZN12CFEComponent8s_fPulseE) extern float uvria_CFEComponent_s_fPulse;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float t,float inicio,float fim,float a,float b);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFETableCell6RenderEbbifbii) extern void uvria_CFETableCell_Render_detalhe(uvria_CFETableCell_tabela *este,bool a,bool b,int32_t tipo,float escala,bool c,int32_t cor1,int32_t cor2);
UVRIA_JOGO(_Z17FTS2D_DrawLineColffffjb) extern void uvria_FTS2D_DrawLineCol(float x,float y,float w,float h,uint32_t cor,bool opcao);
UVRIA_JOGO(_ZN8CFETable21RenderTitleBackgroundEv) extern void uvria_CFETable_RenderTitleBackground(uvria_TabelaRolavelBase_3 *este);

static void fundo_realce(uvria_TabelaRolavelBase_3 *t,uvria_CFETableCell_tabela *c,uint32_t cor)
{
    uvria_FTS2D_SetBlendAdditive();
    float x=uvria_CFEComponent_GetDrawX(&t->peca);
    float y=uvria_CFEComponent_GetDrawY(&c->peca);
    float w=uvria_CFEComponent_GetDrawW(&t->peca);
    float h=uvria_CFEComponent_GetDrawH(&c->peca);
    uvria_FEBU_Highlight(x,y,w,h,(int32_t)cor);
    uvria_FTS2D_SetBlendModulate();
}

/* _ZN19CFEBasicTableScroll14RenderAllCellsEv @001dbd44
*/
void uvria_CFEBasicTableScroll_RenderAllCells(uvria_CFEBasicTableScroll_3 *este)
{
    uvria_TabelaRolavelBase_3 *t=&este->tabela;
    uvria_CFEComponent *p=&t->peca;
    float x=uvria_CFEComponent_GetDrawX(p);
    float esq=uvria_CContext_GetNativeXFromUniformX(x-6.0f);
    float y=uvria_CFEComponent_GetDrawY(p);
    float topo=uvria_CContext_GetNativeYFromUniformY(y);
    x=uvria_CFEComponent_GetDrawX(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    float dir=uvria_CContext_GetNativeXFromUniformX(x+w+12.0f);
    y=uvria_CFEComponent_GetDrawY(p);
    float h=uvria_CFEComponent_GetDrawH(p);
    float fundo=uvria_CContext_GetNativeYFromUniformY(y+h);
    uvria_XGS2D_EnableScissorTesting(trunca_arm(esq),trunca_arm(topo),trunca_arm(dir),trunca_arm(fundo));
    for (int32_t col=0;col<t->colunas;col++) {
        for (int32_t lin=0;lin<t->linhas;lin++) {
            if (!uvria_CFEBasicTableScroll_IsCellVisible(este,col,lin)) continue;
            if (t->tipo_destaque==3 && lin==0) {
                int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
                if (t->destaque_ativo && col==t->destaque.x && t->celulas[indice]->ativa)
                    fundo_realce(t,t->celulas[indice],0xff202020u);
            } else if (t->tipo_destaque==2 && col==0) {
                int32_t indice=uvria_CFETable_GetCellIndex(t,col,lin);
                if (t->destaque_ativo && lin==t->destaque.y && t->celulas[indice]->ativa)
                    fundo_realce(t,t->celulas[indice],0xff202020u);
                if (t->destaque_ativo && lin==t->linha_pulso) {
                    float alfa=uvria_XMATH_InterpolateClampFloat(uvria_CFEComponent_s_fPulse,-8.0f,8.0f,0.0f,0.5f);
                    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xffffffffu,alfa);
                    fundo_realce(t,t->celulas[indice],cor);
                }
            }
        }
    }
    for (int32_t col=-1;col<t->colunas;col++) {
        for (int32_t lin=0;lin<t->linhas;lin++) {
            if (!uvria_CFEBasicTableScroll_IsCellVisible(este,col,lin)) continue;
            if (uvria_CFETableCell_IsEmpty(celula(t,col,lin))) continue;
            uvria_CFETableCell_tabela *c=celula(t,col,lin);
            uvria_CFEComponent_SetScroller(&c->peca,p->rolagem,NULL);
            uvria_CFETableCell_Render_detalhe(c,false,col==t->coluna_ordenada,0,1.0f,false,-1,-1);
            uvria_CFEComponent_GetDrawY(&c->peca);
            x=uvria_CFEComponent_GetDrawX(p);
            y=uvria_CFEComponent_GetDrawY(&c->peca);
            w=uvria_CFEComponent_GetDrawW(p);
            uvria_FTS2D_DrawLineCol(x,y,w-1.0f,0.0f,0xffa0a0a0u,false);
        }
    }
    uvria_XGS2D_DisableScissorTesting();
    if (uvria_CFETable_HasColumnTitle(t)) {
        uvria_CFETable_RenderTitleBackground(t);
        for (int32_t col=-1;col<t->colunas;col++) {
            uvria_CFETableCell_tabela *c=celula(t,col,-1);
            if (uvria_CFETableCell_IsEmpty(c)) continue;
            uvria_CFEComponent_SetScroller(&c->peca,p->rolagem,NULL);
            uvria_CFETableCell_Render_detalhe(c,false,col==t->coluna_ordenada,t->crescente?1:2,1.0f,false,-1,-1);
        }
    }
}
