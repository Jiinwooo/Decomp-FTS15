#include "uvria_CXGSTextureAtlas.h"
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN16CXGSTextureAtlas20HashOrderingQSort_CBEPKvS1_ @003ca13c */
int uvria_CXGSTextureAtlas_HashOrderingQSort_CB(const int32_t *a,const int32_t *b)
{
    return (*a>*b)-(*a<*b);
}

/* _ZN16CXGSTextureAtlasC1Ev @003c9b60 */
uvria_Atlas *uvria_CXGSTextureAtlas_cria(uvria_Atlas *este)
{
    memset(este->nome,0,sizeof este->nome); este->total=0; este->texturas=NULL; este->total_regioes=0; este->regioes=NULL; return este;
}
/* _ZN16CXGSTextureAtlasD1Ev @003c9b88
*/
uvria_Atlas *uvria_CXGSTextureAtlas_destroi(uvria_Atlas *este)
{
    if(este->texturas){
        for(unsigned i=0;i<este->total;i++){
            uvria_CXGSTexture *t=este->texturas[i];
            if(t){ uvria_CXGSTexture_destroi(t); uvria_apaga(t); }
        }
        if(este->texturas) uvria_apaga_vetor(este->texturas);
    }
    if(este->regioes) uvria_apaga_vetor(este->regioes);
    return este;
}

