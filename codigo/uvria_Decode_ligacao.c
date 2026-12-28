#include "uvria_CXGSAudio_Patch.h"
extern void uvria_CXGSAudio_Patch_DecodificaBloco(const uvria_PreditoresPatch *,const uint8_t *,int16_t *,int32_t);
void uvria_DecodeADPCMBlocoNativo(const uvria_PreditoresPatch *cfg,const uint8_t *entrada,int16_t *saida,int32_t amostras)
{
    uvria_CXGSAudio_Patch_DecodificaBloco(cfg,entrada,saida,amostras);
}
