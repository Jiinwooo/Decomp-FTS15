/* Encerra o estado de alocação automática se ainda estiver ativo. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_00; } uvria_CXGSMemAutoShutdown;
UVRIA_JOGO(dado_00932310) extern uint8_t uvria_memoria_automatica_ativa;
/* _ZN19CXGSMemAutoShutdownD2Ev @003b44f4
*/
uvria_CXGSMemAutoShutdown *uvria_CXGSMemAutoShutdown_destroi(uvria_CXGSMemAutoShutdown *este)
{
    if(uvria_memoria_automatica_ativa) uvria_memoria_automatica_ativa=0;
    return este;
}
