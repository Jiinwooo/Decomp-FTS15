/* Consulta da estratégia de apresentação e da decisão do controlador. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Ctrl_ex uvria_Ctrl_ex;
typedef struct { uint8_t dados[0x104 + UVRIA_PONTEIROS(1)];bool (*processa)(uvria_Ctrl_ex *,bool); } uvria_Comandos_ex;
typedef struct { int modo,desconhecido;uvria_Comandos_ex *comandos; } uvria_Info_ex;
UVRIA_JOGO(EX_tInfo) extern uvria_Info_ex uvria_EX_tInfo;
/* _Z16EX_ProcessTeamAIi @0031c92c
*/
bool uvria_EX_ProcessTeamAI(int time)
{
    return time!=0 || (uvria_EX_tInfo.modo|2)==14;
}
/* _Z12EX_ProcessAIP11TControllerb @0031c96c */
bool uvria_EX_ProcessAI(uvria_Ctrl_ex *controle,bool ativo)
{
    return uvria_EX_tInfo.comandos->processa ? uvria_EX_tInfo.comandos->processa(controle,ativo) : false;
}
