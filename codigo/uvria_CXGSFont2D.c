#include "uvria_CXGSFont2D.h"
UVRIA_JOGO(_ZN10CXGSFont2DD2Ev) extern uvria_Fonte2D *uvria_CXGSFont2D_destroi(uvria_Fonte2D *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZNK10CXGSFont2D11CalcUOffsetEPK10TXGSString) extern float uvria_CXGSFont2D_CalcUOffset(uvria_Fonte2D *,const uvria_TextoFonte *);
UVRIA_JOGO(_ZN12CXGSFontBase13PrepareStringEP10TXGSStringff13EFontWrapTypeffPKw) extern void uvria_CXGSFontBase_PrepareString(uvria_CXGSFontBase *,uvria_TextoFonte *,float,float,int,float,float,const uvria_letra *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN16CXGSFontBuffer2DC1EP10TXGSStringffff) extern uvria_BufferFonte2D *uvria_CXGSFontBuffer2D_cria(uvria_BufferFonte2D *,uvria_TextoFonte *,float,float,float,float);

/* _ZN10CXGSFont2D12BufferStringEP10TXGSStringff13EFontWrapTypefffffPKw @003965e8
*/
uvria_BufferFonte2D * uvria_CXGSFont2D_BufferString(uvria_Fonte2D *este,uvria_TextoFonte *texto,float x,float y,int quebra,float largura,float altura,float angulo,float centro_x,float centro_y,const uvria_letra *letras)
{
    float deslocamento=uvria_CXGSFont2D_CalcUOffset(este,texto);
    uvria_CXGSFontBase_PrepareString(&este->base,texto,x,y,quebra,largura,altura,letras);
    return uvria_CXGSFontBuffer2D_cria(uvria_novo(sizeof(uvria_BufferFonte2D),0,0),texto,angulo,centro_x,centro_y,deslocamento);
}

/* _ZN10CXGSFont2D11GetCharDataEi @00396d14
*/
uvria_Glifo2D * uvria_CXGSFont2D_GetCharData(uvria_Fonte2D *este,int indice)
{
    return &este->glifos[indice];
}

/* _ZN10CXGSFont2DD0Ev @00396180 */
void uvria_CXGSFont2D_destroi_e_apaga(uvria_Fonte2D *este) { uvria_apaga(uvria_CXGSFont2D_destroi(este)); }
