/* Estado da rolagem e passagem pela última faixa de uma lista circular. */
#include "uvria_CFEScroller.h"
/* _ZN11CFEScroller12ResetOffsetsEv @00206bb4 */
void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este){este->desvio_x=0.0f;este->desvio_y=0.0f;}
/* _ZN11CFEScroller12WasScrollingEv @00206ca4 */
bool uvria_CFEScroller_WasScrolling(uvria_CFEScroller *este){return este->rolava;}
/* _ZN11CFEScroller11IsScrollingEv @00206cac */
bool uvria_CFEScroller_IsScrolling(uvria_CFEScroller *este)
{
    return __builtin_fabsf(este->velocidade_x) > este->limiar || __builtin_fabsf(este->velocidade_y) > este->limiar ||
           este->velocidade_x>=0.5f || este->velocidade_y>=0.5f;
}
static float coordenada_circular(float p,float passo,int32_t total)
{
    if(total < 2)return p;
    float volta=(float)total * passo;
    float ultima=(float)(total-1) * passo;
    if(p < 0.0f && p > -volta && p < -ultima)return volta + p;
    if(p > 0.0f && p < volta && p > ultima)return p - volta;
    return p;
}
/* _ZN11CFEScroller9FindRealXEf @00206d2c
*/
float uvria_CFEScroller_FindRealX(const uvria_CFEScroller *este,float x)
{
    if(este->estilo & 2)return coordenada_circular(x,este->passo_x,este->colunas);
    return x;
}
/* _ZN11CFEScroller9FindRealYEf @00206de4
*/
float uvria_CFEScroller_FindRealY(const uvria_CFEScroller *este,float y)
{
    if(este->estilo & 1)return coordenada_circular(y,este->passo_y,este->linhas);
    return y;
}
