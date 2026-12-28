/* Recursos padrão e medidas da fonte do motor. */
#include "uvria_CXGSFontBase.h"
UVRIA_JOGO(_ZTV12CXGSFontBase) extern const void *const uvria_vt_CXGSFontBase[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN12CXGSFontBase9CharIndexEw) extern unsigned uvria_CXGSFontBase_CharIndex(uvria_CXGSFontBase *,uvria_letra);

/* _ZN12CXGSFontBase23DeleteVolatileResourcesEv @00396cf4 */
bool uvria_CXGSFontBase_DeleteVolatileResources(uvria_CXGSFontBase *este)
{
    (void)este; return true;
}

/* _ZN12CXGSFontBase22DeleteManagedResourcesEv @00396cfc */
bool uvria_CXGSFontBase_DeleteManagedResources(uvria_CXGSFontBase *este)
{
    (void)este; return true;
}

/* _ZN12CXGSFontBase23CreateVolatileResourcesEv @00396d04 */
bool uvria_CXGSFontBase_CreateVolatileResources(uvria_CXGSFontBase *este)
{
    (void)este; return true;
}

/* _ZN12CXGSFontBase22CreateManagedResourcesEv @00396d0c */
bool uvria_CXGSFontBase_CreateManagedResources(uvria_CXGSFontBase *este)
{
    (void)este; return true;
}

/* _ZN12CXGSFontBase8FindCharEw @00396d7c
*/
unsigned uvria_CXGSFontBase_FindChar(uvria_CXGSFontBase *este,uvria_letra letra)
{
    unsigned inicio=0,fim=este->total-este->extras;
    while(inicio<fim){
        unsigned meio=(inicio+fim)/2;
        if(este->vt->glifo(este,meio)->letra < letra) inicio=meio+1;
        else fim=meio;
    }
    if(inicio<este->total && este->vt->glifo(este,inicio)->letra==letra) return inicio;
    return UINT32_MAX;
}

/* _ZN12CXGSFontBase17GetCharacterWidthEP10TXGSStringw @003970b4
*/
float uvria_CXGSFontBase_GetCharacterWidth(uvria_CXGSFontBase *este,const uvria_TextoFonte *texto,uvria_letra letra)
{
    float largura;
    if(letra==32 || letra==160) largura=(float)este->espaco;
    else {
        const uvria_MetricaGlifo *(*glifo)(uvria_CXGSFontBase *,unsigned)=este->vt->glifo;
        largura=glifo(este,uvria_CXGSFontBase_CharIndex(este,letra))->largura;
    }
    return largura*texto->escala_x;
}

/* _ZN12CXGSFontBaseC2Ev @00396d30 */
uvria_CXGSFontBase *uvria_CXGSFontBase_cria(uvria_CXGSFontBase *este)
{
    este->vt=(const uvria_CXGSFontBase_vt *)(uvria_vt_CXGSFontBase+2);
    este->desconhecido_04=0; este->extras=0; este->total=0;
    memset(este->desconhecido_10,0,sizeof este->desconhecido_10); este->espaco=0;
    memset(este->desconhecido_24,0,sizeof este->desconhecido_24); return este;
}

/* _ZN12CXGSFontBaseD1Ev @00396d74 */
uvria_CXGSFontBase *uvria_CXGSFontBase_destroi(uvria_CXGSFontBase *este)
{
    return este;
}

/* _ZN12CXGSFontBaseD0Ev @00396d78 */
void uvria_CXGSFontBase_destroi_e_apaga(uvria_CXGSFontBase *este)
{
    uvria_apaga(este);
}

