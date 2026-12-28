#include "uvria_fts15_tipos.h"
typedef struct {void *dados; uint16_t total; uint8_t desconhecido_06[10];} uvria_GrupoRefletores;
UVRIA_TAMANHO32(uvria_GrupoRefletores,16);
UVRIA_JOGO(_ZN15CGfxFloodLights9ms_LightsE) extern uvria_GrupoRefletores uvria_refletores[2];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN15CGfxFloodLights4InitEv @0016a854 */
void uvria_CGfxFloodLights_Init(void)
{
    memset(uvria_refletores,0,sizeof uvria_refletores);
}

/* _ZN15CGfxFloodLights8ShutdownEv @0016accc */
void uvria_CGfxFloodLights_Shutdown(void)
{
    for(unsigned i=0;i<2;i++){
        if(uvria_refletores[i].dados){uvria_apaga_vetor(uvria_refletores[i].dados); uvria_refletores[i].dados=NULL;}
        uvria_refletores[i].total=0;
    }
}


