/* Escrita no buffer intermediário; o ponteiro de linha não é oferecido por esta classe. */
#include "uvria_CXGSTextureWriterDropMip.h"
UVRIA_JOGO(_ZTV17CXGSTextureWriter) extern const void *const uvria_vt_CXGSTextureWriter[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN24CXGSTextureWriterDropMip16SetPlatformPixelEjii @003cedf0
*/
void uvria_CXGSTextureWriterDropMip_SetPlatformPixel(uvria_EscritorMip *este,uint32_t cor,int linha,int coluna)
{
    uint32_t deslocamento=este->bytes_linha*(uint32_t)linha+sizeof(cor)*(uint32_t)coluna;
    __builtin_memcpy((uint8_t *)este->pixels+deslocamento,&cor,sizeof(cor));
}

/* _ZN24CXGSTextureWriterDropMip14GetU32PixelRowEi @003cee08 */
uint32_t * uvria_CXGSTextureWriterDropMip_GetU32PixelRow(uvria_EscritorMip *este,int linha)
{
    (void)este; (void)linha; return NULL;
}

/* _ZN24CXGSTextureWriterDropMipD2Ev @003cedc8 */
uvria_EscritorMip *uvria_CXGSTextureWriterDropMip_destroi(uvria_EscritorMip *este){
    este->base.vt=(const uvria_EscritorTexturaVT *)(uvria_vt_CXGSTextureWriter+2); return este;
}
/* _ZN24CXGSTextureWriterDropMipD0Ev @003cedec */
void uvria_CXGSTextureWriterDropMip_destroi_e_apaga(uvria_EscritorMip *este){ uvria_apaga(este); }

UVRIA_JOGO(func_003ce65c) extern void uvria_CXGSTextureWriter_pixel(uvria_CXGSTexture *,uint32_t cor,int linha,int coluna);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN24CXGSTextureWriterDropMip8FinaliseEv @003cee10 : cada pixel da textura é a média de um quadrado de 2^reducao pixels escritos
*/
uvria_CXGSTexture *uvria_CXGSTextureWriterDropMip_Finalise(uvria_EscritorMip *este)
{
    uvria_CXGSTexture *t=este->base.textura;
    int altura=t->altura,largura=t->largura;
    uint32_t reducao=este->reducao;
    int lado=1<<reducao;
    for(int linha=0;linha<altura;linha++)for(int coluna=0;coluna<largura;coluna++){
        uint32_t soma[4]={0,0,0,0};
        for(int j=0;j<lado;j++)for(int i=0;i<lado;i++){
            uint32_t inicio=este->bytes_linha*(uint32_t)((linha<<este->reducao)+j)/sizeof(uint32_t);
            uint32_t cor=este->pixels[inicio+(uint32_t)((coluna<<este->reducao)+i)];
            soma[0]+=cor&255; soma[1]+=cor>>8&255; soma[2]+=cor>>16&255; soma[3]+=cor>>24;
        }
        uint32_t divide=2*reducao;
        uvria_CXGSTextureWriter_pixel(este->base.textura,soma[3]>>divide<<24|soma[2]>>divide<<16|soma[1]>>divide<<8|soma[0]>>divide,linha,coluna);
    }
    if(este->pixels)uvria_apaga_vetor(este->pixels);
    este->pixels=NULL;
    t=este->base.textura; este->base.textura=NULL;
    return t;
}
