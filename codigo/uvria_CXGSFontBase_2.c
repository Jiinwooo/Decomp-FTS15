/* Busca de glifos extras e fallback de acentuação. */
#include "uvria_CXGSFontBase.h"
typedef struct {
    const uvria_CXGSFontBase_vt *vt;
    uintptr_t desconhecido_04; uint32_t extras, total, padrao;
    uint8_t desconhecido_14[12 + UVRIA_PONTEIROS(1)];
    int espaco;
    uint8_t desconhecido_24[6];
} uvria_FonteIndice_2;
UVRIA_LAYOUT32(uvria_FonteIndice_2,padrao,0x10);
UVRIA_LAYOUT32(uvria_FonteIndice_2,espaco,0x20);
UVRIA_JOGO(_Z20XGSFont_RemoveAccentwb) extern uvria_letra uvria_XGSFont_RemoveAccent(uvria_letra,bool);
/* _ZN12CXGSFontBase9CharIndexEw @00396eac
*/
unsigned uvria_CXGSFontBase_CharIndex(uvria_FonteIndice_2 *este,uvria_letra letra)
{
    uvria_CXGSFontBase *base=(uvria_CXGSFontBase *)(void *)este;
    unsigned i=este->vt->achar(base,letra);
    if(i!=UINT32_MAX)return i;
    unsigned fim=este->total;
    i=fim-este->extras;
    while(i<fim){
        unsigned meio=(i+fim)>>1;
        if(este->vt->glifo(base,meio)->letra<letra)i=meio+1;
        else fim=meio;
    }
    if(i<este->total && este->vt->glifo(base,i)->letra==letra)return i;
    unsigned (*achar)(uvria_CXGSFontBase *,uvria_letra)=este->vt->achar;
    i=achar(base,uvria_XGSFont_RemoveAccent(letra,false));
    return i==UINT32_MAX?este->padrao:i;
}
