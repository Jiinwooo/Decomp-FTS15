/* Estado de toque, realce e seleção das células da tabela. */
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFEComponent peca;void (*acao)(int32_t,int32_t);
    void *dados;int32_t parametro;uvria_letra *rotulo;uvria_CFETable *tabela;
    int32_t conteudo,opcoes;uint8_t desconhecido_c0[0xd8-0xc0];
    uint32_t cor;int32_t alinhamento;bool ativa;uint8_t desconhecido_e1[7];void *auxiliar;
} uvria_CelulaProc_3;
UVRIA_LAYOUT32(uvria_CelulaProc_3,acao,0xa4);
UVRIA_LAYOUT32(uvria_CelulaProc_3,cor,0xd8);
UVRIA_LAYOUT32(uvria_CelulaProc_3,ativa,0xe0);
typedef struct {
    uvria_CFEComponent peca;uvria_Efeito_tabela *brilho,*pulso;
    int32_t colunas,linhas,total;uvria_CelulaProc_3 **celulas;
    void *ordens;int32_t tipo_selecao,tipo_destaque;uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[16];bool interativa;uint8_t desconhecido_e9[3];int32_t coluna_ordenada;
    uvria_TPoint pressionado;bool crescente;uint8_t resto_f9;bool efeitos_iniciados;bool desmarcar;
    uint8_t desconhecido_fc[4 + UVRIA_PONTEIROS(1)];uvria_TRect titulo;int32_t tempo_toque;uint8_t restante_114[4];
} uvria_TabelaProc_3;
UVRIA_LAYOUT32(uvria_TabelaProc_3,interativa,0xe8);
UVRIA_LAYOUT32(uvria_TabelaProc_3,pressionado,0xf0);
UVRIA_LAYOUT32(uvria_TabelaProc_3,desmarcar,0xfb);
UVRIA_LAYOUT32(uvria_TabelaProc_3,tempo_toque,0x110);
UVRIA_TAMANHO32(uvria_TabelaProc_3,0x118);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_TabelaProc_3 *);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent12WasScrollingEv) extern bool uvria_CFEComponent_WasScrolling(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent17Scroller_IsMovingEv) extern bool uvria_CFEComponent_Scroller_IsMoving(uvria_CFEComponent *);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent *,int32_t);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t,float);
#define COR_NORMAL UINT32_MAX
#define COR_ATIVA 0xff282828u
static uvria_CelulaProc_3 *celula(uvria_TabelaProc_3 *t,int32_t c,int32_t l)
{
    if(c==-1)c=t->colunas;if(l==-1)l=t->linhas;
    int32_t i=(int32_t)(((uint32_t)t->colunas+1)*(uint32_t)l+(uint32_t)c);
    return t->celulas[i>=0&&i<t->total?i:0];
}
static bool toca_cabecalho(uvria_TabelaProc_3 *t,uvria_CelulaProc_3 *p)
{
    float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    if(t->peca.rolagem)r.y-=t->peca.rolagem->desvio_y;
    return x>=r.x&&x<=r.x+r.largura&&y>=r.y&&y<=r.y+r.altura;
}
static bool registra_toque(uvria_TabelaProc_3 *t)
{
    bool realcada=false;
    for(int32_t c=-1;c<t->colunas;c++)for(int32_t l=-1;l<t->linhas;l++){
        uvria_CelulaProc_3 *p=celula(t,c,l);
        bool tocou=l==-1?(toca_cabecalho(t,p)&&uvria_CFETouchPointer_PressDown()):uvria_CFEComponent_InTouchRect(&p->peca,5);
        if(tocou)t->pressionado=(uvria_TPoint){c,l};
        realcada|=p->cor==COR_ATIVA;
    }
    return realcada;
}
/* Os laços começam em -1: os cabeçalhos existem mesmo com zero linhas/colunas. */
static void pinta_linhas(uvria_TabelaProc_3 *t,int32_t linha,uint32_t cor)
{
    for(int32_t c=0;c<t->colunas;c++)celula(t,c,linha)->cor=cor;
}
static void processa_linha(uvria_TabelaProc_3 *t)
{
    int32_t escolhida=-1;
    for(int32_t c=0;c<t->colunas;c++){
        for(int32_t l=0;l<t->linhas;l++){
            uvria_CelulaProc_3 *p=celula(t,c,l);
            p->peca.vt->Process(&p->peca);
            p=celula(t,c,l);
            if(p->ativa&&!uvria_CFEComponent_IsScrolling(&t->peca)&&uvria_CFEComponent_InTouchRect(&p->peca,5)){
                escolhida=l;
                break;
            }
        }
    }
    if(escolhida==-1)return;
    for(int32_t c=-1;c<t->colunas;c++)for(int32_t l=-1;l<t->linhas;l++)
        if(c>=0&&l>=0&&celula(t,c,l)->ativa)celula(t,c,l)->cor=COR_NORMAL;
    pinta_linhas(t,escolhida,COR_ATIVA);
}
static void processa_celulas(uvria_TabelaProc_3 *t,bool realcada)
{
    for(int32_t c=-1;c<t->colunas;c++)for(int32_t l=-1;l<t->linhas;l++){
        uvria_CelulaProc_3 *p=celula(t,c,l);
        p->peca.vt->Process(&p->peca);
        if(c<0||l<0)continue;
        p=celula(t,c,l);
        if(!p->ativa)continue;
        if(!uvria_CFEComponent_IsScrolling(&t->peca)&&uvria_CFEComponent_InTouchRect(&p->peca,5)){
            if(p->cor==COR_NORMAL&&!realcada&&(c!=t->selecao.x||l!=t->selecao.y))p->cor=COR_ATIVA;
        }else if(p->cor==COR_ATIVA)p->cor=COR_NORMAL;
    }
}
static void toque_continuo(uvria_TabelaProc_3 *t)
{
    if(!uvria_CFETouchPointer_HeldDown())return;
    if(!uvria_CFEComponent_IsScrolling(&t->peca)&&!uvria_CFEComponent_WasScrolling(&t->peca)&&t->tempo_toque>5){
        bool encontrou=false;
        for(int32_t c=-1;c<t->colunas&&!encontrou;c++)for(int32_t l=-1;l<t->linhas;l++){
            if(!uvria_CFEComponent_IsScrolling(&t->peca)&&uvria_CFEComponent_InTouchRect(&celula(t,c,l)->peca,5)){
                t->destaque=(uvria_TPoint){c,l};encontrou=true;break;
            }
        }
    }else t->destaque=(uvria_TPoint){-3,-3};
    t->tempo_toque=(int32_t)((uint32_t)t->tempo_toque+1);
}
static int32_t soltou(uvria_TabelaProc_3 *t)
{
    t->tempo_toque=0;
    t->destaque=(uvria_TPoint){-3,-3};
    int32_t evento=0;
    for(int32_t c=-1;c<t->colunas;c++)for(int32_t l=-1;l<t->linhas;l++){
        uvria_CelulaProc_3 *p=celula(t,c,l);
        if(l==-1&&t->pressionado.y==-1&&t->peca.rolagem&&toca_cabecalho(t,p)){
            t->selecao=(uvria_TPoint){c,-1};
            return 1;
        }
        if(!uvria_CFEComponent_InTouchRect(&p->peca,5))continue;
        if(!p->ativa)return 0;
        if(c==-1||l==-1){
            if(t->pressionado.x==c&&t->pressionado.y==l){
                t->selecao=(uvria_TPoint){c,l};evento=1;
            }
            break;
        }
        if(t->selecao.x!=-1&&t->selecao.y!=-1&&
           (c!=t->selecao.x||(l!=t->selecao.y&&!uvria_CFEComponent_WasScrolling(&t->peca))))
            t->selecao=(uvria_TPoint){-1,-1};
        if(uvria_CFEComponent_IsScrolling(&t->peca)||uvria_CFEComponent_WasScrolling(&t->peca))continue;
        if(t->tipo_selecao==2)pinta_linhas(t,l,COR_NORMAL);
        else if(p->cor==COR_ATIVA)p->cor=COR_NORMAL;
        int32_t novo=2;
        if(t->desmarcar&&t->selecao.x==c&&t->selecao.y==l){
            t->selecao=(uvria_TPoint){-1,-1};novo=4;
        }else t->selecao=(uvria_TPoint){c,l};
        if(t->tipo_selecao==1||t->tipo_selecao==2)uvria_SNDFE_PlaySFX(1,1.0f);
        if(p->acao){p->acao(c,l);return 0;}
        if(!uvria_CFEComponent_Scroller_IsMoving(&t->peca))return novo;
    }
    return evento;
}
/* _ZN8CFETable7ProcessEv @00218c08
 * Os oito destinos 0x218ccc, 0x218e38, 0x218f18, 0x218f90, 0x219048, 0x2191b4, 0x2192d0, 0x21943c são checagens de índice negativo dentro de laços com dimensões válidas: -1 já é trocado pelo índice do cabeçalho, o produto e a soma são não negativos.
*/
int32_t uvria_CFETable_Process(uvria_TabelaProc_3 *este)
{
    if(uvria_CFEComponent_Scroller_Process_Component(&este->peca))uvria_CFETable_RefreshCellPositions(este);
    if(!uvria_CFEComponent_IsOnScreen(&este->peca)||!este->interativa)return 0;
    if(uvria_CFETouchPointer_PressDown()||uvria_CFETouchPointer_HeldDown()){
        bool realcada=registra_toque(este);
        int32_t tipo=este->tipo_selecao;
        if(!uvria_CFEComponent_IsScrolling(&este->peca)&&!uvria_CFEComponent_WasScrolling(&este->peca)){
            if(tipo==2)processa_linha(este);
            else processa_celulas(este,realcada);
        }
    }
    toque_continuo(este);
    if(uvria_CFETouchPointer_Released())return soltou(este);
    return 0;
}
