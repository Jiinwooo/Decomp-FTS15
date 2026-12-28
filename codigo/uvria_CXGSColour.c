/* Converte matiz em graus, saturação e luminosidade para componentes RGB. */
#include "uvria_CXGSColour.h"
#pragma STDC FP_CONTRACT OFF
static float canal(float h,float piso,float teto)
{
    if(h>360.0f) h-=360.0f; else if(h<0.0f) h+=360.0f;
    if(h<60.0f) return piso+(teto-piso)*h/60.0f;
    if(h<180.0f) return teto;
    if(h<240.0f) return piso+(teto-piso)*(240.0f-h)/60.0f;
    return piso;
}
/* _ZN10CXGSColour10SetFromHslERK13CXGSColourHsl @003ac5c8
*/
void uvria_CXGSColour_SetFromHsl(uvria_CXGSColour *este,const uvria_CXGSColourHsl *hsl)
{
    float s=hsl->saturacao,h=hsl->matiz,l=hsl->luminosidade;
    if(s==0.0f) {
        float cinza=h==0.0f?l:0.0f;
        este->vermelho=cinza;este->verde=cinza;este->azul=cinza;
        return;
    }
    float teto=l<0.5f ? l*(s+1.0f) : (s+l)-s*l;
    float piso=(l+l)-teto;
    este->vermelho=canal(h+120.0f,piso,teto);
    este->verde=canal(h,piso,teto);
    este->azul=canal(h-120.0f,piso,teto);
}
