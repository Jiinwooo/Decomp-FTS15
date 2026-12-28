/* Índice da constante relativa, inclusive recalculando cada hash. */
#include "uvria_pontos.h"
typedef struct { uint32_t id; const char *nome; } uvria_ConstanteRelativa_3;
UVRIA_TAMANHO32(uvria_ConstanteRelativa_3,8);
UVRIA_JOGO(_ZN18CNISRelativeConsts10ms_cConstsE) extern uvria_ConstanteRelativa_3 uvria_CNISRelativeConsts_ms_cConsts[17];
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
/* _ZN18CNISRelativeConsts8GetIndexEPKc @002f280c
*/
int uvria_CNISRelativeConsts_GetIndex(const char *texto){
    for(int i=0;i<17;i++){
        uint32_t id=uvria_XGSHash(texto);
        if(id==uvria_CNISRelativeConsts_ms_cConsts[i].id)return i;
    }
    return -1;
}
