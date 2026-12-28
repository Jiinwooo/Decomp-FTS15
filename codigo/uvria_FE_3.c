/* Remover telas até encontrar um dos identificadores preservados. */
#include "uvria_CFEScreen.h"
typedef struct {
    uint8_t estado[4];
    uvria_CFEScreen *telas[16];
    int32_t ids[16],proxima,retorno,quantas;
} uvria_Contexto_FE_3;
UVRIA_LAYOUT32(uvria_Contexto_FE_3,telas,4);
UVRIA_LAYOUT32(uvria_Contexto_FE_3,ids,0x44);
UVRIA_LAYOUT32(uvria_Contexto_FE_3,quantas,0x8c);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_FE_3 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext15DeleteTopScreenEv) extern void uvria_CContext_DeleteTopScreen(uvria_Contexto_FE_3 *este);
/* _Z20FE_DeleteScreenStackiPi @001a0dec : cobertura 97%: 1a0eb8 e 1a0ebc inatingíveis, pois 1a0e38 já desviou quando numero < 1.
*/
void uvria_FE_DeleteScreenStack(int32_t numero,const int32_t *manter)
{
    while (uvria_CContext_ms_pThis->quantas>0) {
        if (numero>0) {
            int32_t topo=uvria_CContext_ms_pThis->ids[uvria_CContext_ms_pThis->quantas-1];
            bool remover=true;
            for (int32_t i=0;i<numero;i++) remover &= topo!=manter[i];
            if (!remover) return;
        }
        uvria_CContext_DeleteTopScreen(uvria_CContext_ms_pThis);
    }
}
