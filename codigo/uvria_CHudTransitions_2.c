/* Expansão horizontal centrada. */
#include "uvria_pontos.h"
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor,float minimo,float maximo);
/* _ZN15CHudTransitions16ExpandFromMiddleE5TRectfff @0028b318
*/
uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual)
{
    float t=uvria_XMATH_ClampFloat((atual-inicio)/(fim-inicio),0.0f,1.0f)-1.0f;
    float f=uvria_XMATH_ClampFloat(t*(t*t)+1.0f,0.0f,1.0f);
    float largura=destino.largura*f;
    float minimo=destino.largura*0.1f;
    if(largura<minimo) largura=minimo;
    destino.x=(destino.x+destino.largura*0.5f)-largura*0.5f;
    destino.largura=largura;
    return destino;
}
