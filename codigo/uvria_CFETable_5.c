/* Composição de fundos e células, recorte da rolagem e títulos. */
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFEComponent peca;void (*acao)(int32_t,int32_t);
    void *dados;int32_t parametro;uvria_letra *rotulo;uvria_CFETable *tabela;
    int32_t conteudo;uint32_t opcoes;uint8_t desconhecido_c0[0xd8-0xc0];
    uint32_t cor;int32_t alinhamento;bool ativa;uint8_t desconhecido_e1[7];void *auxiliar;
} uvria_CelulaRender_3;
typedef struct {
    uvria_CFEComponent peca;uvria_Efeito_tabela *brilho,*pulso;
    int32_t colunas,linhas,total;uvria_CelulaRender_3 **celulas;void *ordens;
    int32_t tipo_selecao,tipo_destaque;uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[4];int32_t linha_pulso;uint8_t desconhecido_e0[12];
    int32_t coluna_ordenada;uvria_TPoint pressionado;bool crescente,destaque_ativo,efeitos_iniciados,desmarcar;
    uvria_CFEComponent *limite;uvria_TRect titulo;int32_t tempo_toque;uint32_t cor_selecao;
} uvria_TabelaRender_3;
UVRIA_LAYOUT32(uvria_TabelaRender_3,linha_pulso,0xdc);
UVRIA_LAYOUT32(uvria_TabelaRender_3,limite,0xfc);
UVRIA_LAYOUT32(uvria_TabelaRender_3,cor_selecao,0x114);
UVRIA_TAMANHO32(uvria_TabelaRender_3,0x118);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent15GetDrawPositionERfS0_) extern void uvria_CFEComponent_GetDrawPosition(const uvria_CFEComponent *,float *x,float *y);
UVRIA_JOGO(_ZN12CFEComponent17GetDrawDimensionsERfS0_) extern void uvria_CFEComponent_GetDrawDimensions(const uvria_CFEComponent *,float *w,float *h);
UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_TabelaRender_3 *);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN8CContext13TransitioningEv) extern bool uvria_CContext_Transitioning(void);
UVRIA_JOGO(_ZN10CFEEffects17InitStaticTwinkleEffffiii) extern uvria_Efeito_tabela *uvria_CFEEffects_InitStaticTwinkle(float,float,float,float,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN10CFEEffects23InitHorizontalPulseAnimEffiiii) extern uvria_Efeito_tabela *uvria_CFEEffects_InitHorizontalPulseAnim(float,float,int32_t,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float,float,float,float,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8s_fPulseE) extern float uvria_CFEComponent_s_fPulse;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *,uvria_CFEScroller *,uvria_CFEScreen *);
UVRIA_JOGO(_ZN8CFETable19GetRowHighlightRectEi) extern uvria_TRect uvria_CFETable_GetRowHighlightRect(uvria_TabelaRender_3 *,int32_t);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_ZN12CFETableCell6RenderEbbifbii) extern void uvria_CFETableCell_Render_detalhe(uvria_CelulaRender_3 *,bool,bool,int32_t,float,bool,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFETable21RenderTitleBackgroundEv) extern void uvria_CFETable_RenderTitleBackground(uvria_TabelaRender_3 *);
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static uvria_CelulaRender_3 *celula(uvria_TabelaRender_3 *t,int32_t c,int32_t l)
{
    if(c==-1)c=t->colunas;if(l==-1)l=t->linhas;
    int32_t i=(int32_t)(((uint32_t)t->colunas+1)*(uint32_t)l+(uint32_t)c);
    return t->celulas[i>=0&&i<t->total?i:0];
}
static bool recorta(uvria_TabelaRender_3 *t)
{
    uvria_CFEScroller *r=t->peca.rolagem;
    if(!r||!(r->estilo&1))return false;
    float x0,y0,x1,y1;
    if(t->limite){
        float x,y,w,h;
        uvria_CFEComponent_GetDrawPosition(t->limite,&x,&y);
        uvria_CFEComponent_GetDrawDimensions(t->limite,&w,&h);
        x+=1.0f;y+=1.0f;w-=2.0f;h-=2.0f;
        x0=x;
        y0=uvria_CContext_GetNativeYFromUniformY(r->tocavel.y);
        x1=uvria_CContext_GetNativeXFromUniformX(x+w);
        y1=uvria_CContext_GetNativeYFromUniformY(y+h);
    }else{
        float topo=r->tocavel.y;
        float x=uvria_CFEComponent_GetDrawX(&t->peca);
        x0=uvria_CContext_GetNativeXFromUniformX(x-6.0f);
        y0=uvria_CContext_GetNativeYFromUniformY(topo);
        x=uvria_CFEComponent_GetDrawX(&t->peca);
        float w=uvria_CFEComponent_GetDrawW(&t->peca);
        x1=uvria_CContext_GetNativeXFromUniformX((x+w)+12.0f);
        y1=uvria_CContext_GetNativeYFromUniformY(topo+r->tocavel.altura);
    }
    uvria_XGS2D_EnableScissorTesting(trunca(x0),trunca(y0),trunca(x1),trunca(y1));
    return true;
}
static bool tem_titulo(uvria_TabelaRender_3 *t)
{
    for(int32_t c=-1;c<t->colunas;c++)if(celula(t,c,-1)->rotulo)return true;
    return false;
}
static void inicia_efeitos(uvria_TabelaRender_3 *t)
{
    if(t->efeitos_iniciados||uvria_CMessageBoxHandler_GetActive())return;
    if(tem_titulo(t)){
        uvria_CFEComponent *p=&celula(t,0,-1)->peca;
        if(!uvria_CContext_Transitioning()){
            float x=uvria_CFEComponent_GetDrawX(p);
            float y=uvria_CFEComponent_GetDrawY(p);
            t->brilho=uvria_CFEEffects_InitStaticTwinkle(x+1.0f,y+1.0f,2.5f,0.3f,45,50,150);
            x=uvria_CFEComponent_GetDrawX(p);
            y=uvria_CFEComponent_GetDrawY(p);
            float h=uvria_CFEComponent_GetDrawH(p);
            float w=uvria_CFEComponent_GetDrawW(&t->peca);
            t->pulso=uvria_CFEEffects_InitHorizontalPulseAnim(x,y+h,trunca(w),40,50,150);
        }
    }
    t->efeitos_iniciados=true;
}
static bool visivel(uvria_TabelaRender_3 *t,uvria_CFEComponent *p,bool recorte)
{
    if(!recorte)return true;
    float y=uvria_CFEComponent_GetDrawY(p);
    float h=uvria_CFEComponent_GetDrawH(p);
    float topo=t->peca.rolagem->tocavel.y+0.0f;
    return y+h>=topo&&y<=(topo+t->peca.rolagem->tocavel.altura)+8.0f;
}
static void realce(uvria_TabelaRender_3 *t,uvria_CFEComponent *p,uint32_t cor)
{
    uvria_FTS2D_SetBlendAdditive();
    float x=uvria_CFEComponent_GetDrawX(&t->peca);
    float y=uvria_CFEComponent_GetDrawY(p);
    float w=uvria_CFEComponent_GetDrawW(&t->peca);
    float h=uvria_CFEComponent_GetDrawH(p);
    uvria_FEBU_Highlight(x,y,w,h,(int32_t)cor);
    uvria_FTS2D_SetBlendModulate();
}
static void realca(uvria_TabelaRender_3 *t,bool recorte)
{
    for(int32_t c=0;c<t->colunas;c++)for(int32_t l=0;l<t->linhas;l++){
        if(t->tipo_destaque==3&&l==0){
            uvria_CelulaRender_3 *p=celula(t,c,0);
            if(visivel(t,&p->peca,recorte)&&t->destaque_ativo&&c==t->destaque.x&&p->ativa)realce(t,&p->peca,0xff202020);
        }else if(t->tipo_destaque==2&&c==0){
            uvria_CelulaRender_3 *p=celula(t,0,l);
            if(!visivel(t,&p->peca,recorte)||!t->destaque_ativo)continue;
            if(l==t->destaque.y&&p->ativa)realce(t,&p->peca,0xff202020);
            if(l==t->linha_pulso){
                float a=uvria_XMATH_InterpolateClampFloat(uvria_CFEComponent_s_fPulse,-8.0f,8.0f,0.0f,0.5f);
                realce(t,&p->peca,uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,a));
            }
        }
    }
}
static void desenha_retangulo(uvria_TRect r,uint32_t cor)
{
    uvria_FTS2D_DrawRectCol(r.x,r.y,r.largura,r.altura,cor);
}
static void divisoria(uvria_TabelaRender_3 *t,uvria_CelulaRender_3 *p)
{
    uint32_t flags=p->opcoes;
    uint32_t cor=flags&0x20?0xff00ff00u:flags&0x40?0xffffff00u:0xffff0000u;
    (void)uvria_CFEComponent_GetDrawY(&p->peca);
    if(!(flags&0xe0)||(p->opcoes&0x400))return;
    float x=uvria_CFEComponent_GetDrawX(&t->peca);
    float y=uvria_CFEComponent_GetDrawY(&p->peca);
    float w=uvria_CFEComponent_GetDrawW(&t->peca);
    uvria_FTS2D_DrawRectCol(x+1.0f,y,w-1.0f,1.0f,cor);
}
static void desenha_celulas(uvria_TabelaRender_3 *t,bool recorte)
{
    for(int32_t c=0;c<t->colunas;c++)for(int32_t l=0;l<t->linhas;l++){
        uvria_CelulaRender_3 *p=celula(t,c,l);
        if(!visivel(t,&p->peca,recorte))continue;
        uvria_CFEComponent_SetScroller(&p->peca,t->peca.rolagem,NULL);
        if(c==0)desenha_retangulo(uvria_CFETable_GetRowHighlightRect(t,l),l&1?0xe6494949u:0xe6303030u);
        bool selecionada=false;
        if(t->tipo_selecao==2){
            uvria_TRect r=uvria_CFETable_GetRowHighlightRect(t,l);
            if(c==0&&l==t->selecao.y)desenha_retangulo(r,t->cor_selecao);
        }else if(t->tipo_selecao==1){
            selecionada=(c==t->selecao.x&&l==t->selecao.y)||(c==t->destaque.x&&l==t->destaque.y);
        }
        uvria_CFETableCell_Render_detalhe(p,selecionada,c==t->coluna_ordenada,0,1.0f,false,c,l);
        divisoria(t,p);
    }
}
static void desenha_titulos(uvria_TabelaRender_3 *t)
{
    if(!tem_titulo(t))return;
    uvria_CFETable_RenderTitleBackground(t);
    for(int32_t c=-1;c<t->colunas;c++){
        uvria_CelulaRender_3 *p=celula(t,c,-1);
        if(p->conteudo==0)continue;
        uvria_CFEComponent_SetScroller(&p->peca,t->peca.rolagem,NULL);
        uvria_CFETableCell_Render_detalhe(p,false,c==t->coluna_ordenada,t->crescente?1:2,1.0f,true,c,-1);
    }
}
/* _ZN8CFETable6RenderEv @0021958c
 * 0x219904, 0x219a64 e 0x219bb0 são checagens de índice negativo inalcançáveis: linhas e colunas dos laços de corpo começam em zero e tamanhos válidos não estouram int32_t.
*/
void uvria_CFETable_Render(uvria_TabelaRender_3 *este)
{
    bool recorte=recorta(este);
    uvria_CFETable_RefreshCellPositions(este);
    inicia_efeitos(este);
    realca(este,recorte);
    desenha_celulas(este,recorte);
    if(recorte)uvria_XGS2D_DisableScissorTesting();
    desenha_titulos(este);
}
