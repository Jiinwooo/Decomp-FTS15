/* Propriedade e ciclo de vida dos itens exibidos no quadro. */
#include "uvria_CFEStatsBox.h"
UVRIA_JOGO(_ZTV11CFEStatsBox) extern const void *const uvria_vt_CFEStatsBox[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
static void uvria_libera_estatisticas(uvria_CFEStatsBox *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEStatsBox + 2);
    if (este->itens) uvria_apaga_vetor(este->itens);
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN11CFEStatsBoxD1Ev @0020e598 */
uvria_CFEStatsBox *uvria_CFEStatsBox_destroi(uvria_CFEStatsBox *este)
{
    uvria_libera_estatisticas(este);
    return este;
}
/* _ZN11CFEStatsBoxD0Ev @0020e5dc */
void uvria_CFEStatsBox_destroi_e_apaga(uvria_CFEStatsBox *este)
{
    uvria_libera_estatisticas(este);
    uvria_apaga(este);
}

UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFEStatsBox23CalculateStatDimensionsEP5CStati) extern void uvria_CFEStatsBox_CalculateStatDimensions(uvria_CFEStatsBox *este,uvria_Estatistica_caixa *itens,int32_t total);
UVRIA_JOGO(_ZN11CFEStatsBox16ProcessScrollingEv) extern void uvria_CFEStatsBox_ProcessScrolling(uvria_CFEStatsBox *este);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor,float minimo,float maximo);
/* _ZN11CFEStatsBoxC1E5TRectb @0020e420
*/
uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEStatsBox + 2);
    uvria_CFEComponent_SetPosition(&este->peca,0,0,0,NULL);
    float largura = uvria_CContext_s_fViewportWidth * 0.25f;
    uvria_CFEComponent_SetDrawDimensions(&este->peca,largura,70.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,largura,70.0f);
    este->tipo = 0; este->itens = NULL; este->total = 0;
    este->direcao = -1; este->pausa = 0; este->flag_a = este->flag_b = 0;
    este->atual = 0; este->quadro = 0; este->fase = 0; este->x = 0; este->y = 0;
    este->area.x = area.x + 2.0f; este->area.y = area.y + 0.0f;
    este->area.largura = area.largura - 4.0f; este->area.altura = area.altura - (margem ? 20.0f : 0.0f);
    return este;
}
static uvria_Estatistica_caixa *uvria_cria_itens_caixa(int32_t total)
{
    uint32_t n = (uint32_t)total;
    uint32_t bytes = n > UINT32_MAX / sizeof(uvria_Estatistica_caixa) ? UINT32_MAX : n * sizeof(uvria_Estatistica_caixa);
    uvria_Estatistica_caixa *itens = uvria_novo_vetor(bytes,0,0);
    for (int32_t i=0; i<total; ++i) {
        itens[i].tipo = 0;
        memset(itens[i].conteudo,0,sizeof itens[i].conteudo);
    }
    return itens;
}
static float uvria_altura_itens(const uvria_CFEStatsBox *este)
{
    float soma = 0;
    for (int32_t i=0; i<este->total; ++i) { soma += este->itens[i].altura; if (i) soma += 14.0f; }
    return soma;
}
void uvria_CFEStatsBox_ProcessTransitioning(uvria_CFEStatsBox *este);
/* _ZN11CFEStatsBox7ProcessEv @0020f97c
*/
bool uvria_CFEStatsBox_Process(uvria_CFEStatsBox *este)
{
    switch (este->tipo) {
    case 0: este->x = este->area.x; este->y = (este->area.y + este->area.altura) - uvria_altura_itens(este) - 5.0f; break;
    case 1: uvria_CFEStatsBox_ProcessScrolling(este); break;
    case 2: uvria_CFEStatsBox_ProcessTransitioning(este); break;
    }
    return false;
}
/* _ZN11CFEStatsBox20ProcessTransitioningEv @0020fe88
*/
void uvria_CFEStatsBox_ProcessTransitioning(uvria_CFEStatsBox *este)
{
    float h;
    if (este->tipo == 2 && este->total > 1) {
        switch (este->fase) {
        case 0: if (++este->quadro == 60) { este->quadro=0; este->fase=1; } break;
        case 1: if (++este->quadro == 30) { este->quadro=0; este->fase=2; este->atual = este->atual < este->total - 1 ? este->atual + 1 : 0; } break;
        case 2: if (++este->quadro == 30) { este->quadro=0; este->fase=0; } break;
        }
        h = este->itens[este->atual].altura;
    } else h = uvria_altura_itens(este);
    este->x = este->area.x;
    este->y = (este->area.y + este->area.altura) - h - 5.0f;
}
static float uvria_pos_y_item(const uvria_CFEStatsBox *este,const uvria_Estatistica_caixa *item)
{
    float y=este->y, ciclo=0; bool achou=false;
    for (int32_t i=0; i<este->total; ++i) {
        if (&este->itens[i]==item) achou=true;
        if (!achou) y = y + este->itens[i].altura + 14.0f;
        ciclo = ciclo + este->itens[i].altura + 14.0f;
    }
    if (este->total>0 && y+item->altura < este->area.y) y = ciclo + y;
    return y;
}
float uvria_CFEStatsBox_GetAlphaFromTextPos(const uvria_CFEStatsBox *este,float x,float y,float escala);
/* _ZN11CFEStatsBox19GetAlphaFromTextPosEfff @00214f7c
*/
float uvria_CFEStatsBox_GetAlphaFromTextPos(const uvria_CFEStatsBox *este,float x,float y,float escala)
{
    (void)x; (void)escala;
    /* A direção horizontal não atenua o texto; só o eixo vertical usa a posição. */
    if (este->direcao != 0) return 1;
    if (este->direcao==0 && uvria_altura_itens(este)>este->area.altura-8.0f) {
        float a=(y-este->area.y)/este->area.altura;
        float b=((este->area.y+este->area.altura)-y)/este->area.altura;
        return uvria_XMATH_ClampFloat((a<b ? a:b)/0.3f,0,1);
    }
    return 1;
}
/* _ZN11CFEStatsBox7AddStatEP5CStat @0021516c
*/
void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este,uvria_Estatistica_caixa *item)
{
    ++este->total;
    uvria_CFEStatsBox_CalculateStatDimensions(este,item,1);
    uvria_Estatistica_caixa *antigos=este->itens;
    este->itens=uvria_cria_itens_caixa(este->total);
    if (antigos) { memcpy(este->itens,antigos,(este->total-1)*sizeof *antigos); uvria_apaga_vetor(antigos); }
    memcpy(&este->itens[este->total-1],item,sizeof *item);
    este->peca.vt->Process(&este->peca);
}
/* _ZN11CFEStatsBox14PauseScrollingEv @00215384
*/
bool uvria_CFEStatsBox_PauseScrolling(const uvria_CFEStatsBox *este)
{
    if (este->pausa>0 || este->tipo!=1 || este->direcao!=0) return false;
    for (int32_t i=0; i<este->total; ++i) {
        float centro=uvria_pos_y_item(este,&este->itens[i]) + este->itens[i].altura*0.5f;
        float distancia=(este->area.y + este->area.altura*0.5f)-centro;
        if (distancia>=0 && distancia<1) return true;
    }
    return false;
}

UVRIA_JOGO(_Z22XMATH_InterpolateFloatfffff) extern float uvria_XMATH_InterpolateFloat(float x,float inicio,float fim,float a,float b);
/* _ZN11CFEStatsBox8GetAlphaEfff @00210944
 * O auxiliar não lê x nem escala. O compilador da original reutilizou os registradores desses argumentos.
*/
float uvria_CFEStatsBox_GetAlpha(const uvria_CFEStatsBox *este,float x,float y,float escala)
{
    if (este->tipo==1) {
        float total=0,limite;
        if (este->direcao==1) {
            for (int32_t i=0;i<este->total;++i) total=total+este->itens[i].largura+14.0f;
            limite=este->area.largura;
        } else if (!este->direcao) {
            total=uvria_altura_itens(este); limite=este->area.altura-8.0f;
        } else return 1.0f;
        if (total>limite) return uvria_XMATH_ClampFloat(uvria_CFEStatsBox_GetAlphaFromTextPos(este,x,y,escala),0.0f,1.0f);
    } else if (este->tipo==2 && este->total>1) {
        if (este->fase==2) return uvria_XMATH_InterpolateFloat((float)este->quadro,0,30,0,1);
        if (este->fase==1) return uvria_XMATH_InterpolateFloat((float)este->quadro,0,30,1,0);
    }
    return 1.0f;
}
