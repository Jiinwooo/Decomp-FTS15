/* Converte os componentes RGB para matiz, saturação e luminosidade. */
#include "uvria_CXGSColour.h"
#pragma STDC FP_CONTRACT OFF
/* _ZN13CXGSColourHsl13SetFromColourERK10CXGSColour @003ac7e4 : o caminho sem componente máximo igual exige NaN; a prova complementar alcançou 100%. */
void uvria_CXGSColourHsl_SetFromColour(uvria_CXGSColourHsl *este,const uvria_CXGSColour *rgb)
{
    float r=rgb->vermelho,g=rgb->verde,b=rgb->azul;
    float menor_gb=g,maior=b;
    if(g>b){menor_gb=b;maior=g;}
    float menor=r>menor_gb?menor_gb:r;
    if(r>maior) maior=r;
    float soma=maior+menor,l=soma*0.5f;
    este->luminosidade=l;
    if(maior==menor){este->matiz=0.0f;este->saturacao=0.0f;return;}
    float intervalo=maior-menor;
    este->saturacao=intervalo/(l<0.5f?soma:2.0f-soma);
    float h;
    if(r==maior) h=(g-b)/intervalo;
    else if(g==maior) h=(b-r)/intervalo+2.0f;
    else if(b==maior) h=(r-g)/intervalo+4.0f;
    else h=este->matiz; /* Nenhum máximo é igual a NaN. */
    h*=60.0f;
    este->matiz=h<0.0f?h+360.0f:h;
}
