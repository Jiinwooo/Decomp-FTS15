/* Recalcular posições e áreas de toque das células e dos cabeçalhos. */
#include "uvria_CFETableCell.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho,*pulso;
    int32_t colunas,linhas,total;
    uvria_CFETableCell **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];int32_t tipo_selecao,tipo_destaque;
    uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[0xec-0xd8];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];bool crescente;uint8_t desconhecido_f9;bool efeitos_iniciados;
    uint8_t desconhecido_fb[5 + UVRIA_PONTEIROS(1)];uvria_TRect titulo;
} uvria_CFETablePos_3;
UVRIA_LAYOUT32(uvria_CFETablePos_3,titulo,0x100);
UVRIA_LAYOUT32(uvria_CFETablePos_3,celulas,0xb8);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *,float,float,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *,float);
static uvria_CFETableCell *celula(uvria_CFETablePos_3 *este,int32_t c,int32_t l)
{
    if(c==-1)c=este->colunas;
    if(l==-1)l=este->linhas;
    int32_t i=(int32_t)(((uint32_t)este->colunas+1u)*(uint32_t)l+(uint32_t)c);
    return este->celulas[i>=0&&i<este->total?i:0];
}
static int32_t inicio_colunas(uvria_CFETablePos_3 *este)
{
    int32_t inicio=0;
    if(este->linhas>=0)for(int32_t l=-1;l<este->linhas;l++)if(celula(este,-1,l)->conteudo!=0)inicio=-1;
    return inicio;
}
static bool tem_titulo_linha(uvria_CFETablePos_3 *este)
{
    if(este->colunas<0)return false;
    for(int32_t c=-1;c<este->colunas;c++)if(celula(este,c,-1)->rotulo)return true;
    return false;
}
static void posiciona_corpo(uvria_CFETablePos_3 *este,int32_t coluna,bool linha_titulo)
{
    (void)uvria_CFEComponent_GetDrawX(&este->peca);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    for(int32_t l=linha_titulo?-1:0;l<este->linhas;l++){
        float x=uvria_CFEComponent_GetDrawX(&este->peca);
        for(int32_t c=coluna;c<este->colunas;c++){
            uvria_CFEComponent *p=&celula(este,c,l)->peca;
            uvria_CFEComponent_SetPosition(p,x,y,0,NULL);
            x+=uvria_CFEComponent_GetDrawW(p);
        }
        y+=uvria_CFEComponent_GetDrawH(&celula(este,0,l)->peca);
    }
}
static void muda_x(uvria_CFEComponent *p,float x)
{
    uvria_CFEComponent_SetDrawX(p,x);
    uvria_CFEComponent_SetTouchX(p,x);
}
static void muda_y(uvria_CFEComponent *p,float y)
{
    uvria_CFEComponent_SetDrawY(p,y);
    uvria_CFEComponent_SetTouchY(p,y);
}
static void titulo_horizontal(uvria_CFETablePos_3 *este)
{
    for(int32_t c=-1;c<este->colunas;c++){
        uvria_CFEComponent *p=&celula(este,c,-1)->peca;
        if(este->titulo.largura!=-1.0f)p->vt->SetW(p,este->titulo.largura/(float)este->colunas);
        if(este->titulo.altura!=-1.0f)p->vt->SetH(p,este->titulo.altura);
        if(este->titulo.x!=-1.0f){
            float origem=este->titulo.x;
            float w=uvria_CFEComponent_GetDrawW(&celula(este,c,-1)->peca);
            muda_x(p,origem+((float)c*w+1.0f));
        }
        if(este->titulo.y!=-1.0f)muda_y(p,este->titulo.y);
    }
}
static void titulo_vertical(uvria_CFETablePos_3 *este)
{
    for(int32_t l=-1;l<este->linhas;l++){
        uvria_CFEComponent *p=&celula(este,-1,l)->peca;
        if(este->titulo.x!=-1.0f)muda_x(p,este->titulo.x);
        if(este->titulo.y!=-1.0f)muda_y(p,este->titulo.y);
        if(este->titulo.largura!=-1.0f)p->vt->SetW(p,este->titulo.largura);
        if(este->titulo.altura!=-1.0f)p->vt->SetH(p,este->titulo.altura);
    }
}
/* _ZN8CFETable20RefreshCellPositionsEv @00218300
 * 0x21846c e 0x2184dc inalcançáveis: dentro do laço o índice já usa a última linha/coluna não negativa em lugar de -1; (colunas+1)*linha+coluna não é negativo para dimensões válidas de tabela.
*/
void uvria_CFETable_RefreshCellPositions(uvria_CFETablePos_3 *este)
{
    int32_t primeira_coluna=inicio_colunas(este);
    bool cabecalho_linha=tem_titulo_linha(este);
    posiciona_corpo(este,primeira_coluna,cabecalho_linha);
    if(este->titulo.x!=-1.0f||este->titulo.y!=-1.0f||este->titulo.largura!=-1.0f||este->titulo.altura!=-1.0f){
        if(cabecalho_linha&&este->colunas>=0)titulo_horizontal(este);
        if(primeira_coluna==-1&&este->linhas>=0)titulo_vertical(este);
    }
}
