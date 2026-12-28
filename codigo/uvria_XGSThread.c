#include "uvria_XGSThread.h"

/* _ZN9XGSThread13ThreadWrapperEPv @003c34d8
*/
void * uvria_XGSThread_ThreadWrapper(uvria_Thread *t)
{
    t->executar(t->contexto); t->terminou=true; return NULL;
}

/* _ZN9XGSThread10GetCurrentEv @003c3520 */
int uvria_XGSThread_GetCurrent(void)
{
    return -1;
}

/* _ZN9XGSThread12ResumeThreadEv @003c35ac */
int uvria_XGSThread_ResumeThread_objeto(uvria_Thread *este)
{
    (void)este; return 0;
}

/* Entrada do trabalhador do motor. */
typedef struct {void *identificador;int (*executa)(void *);void *argumento;int desconhecido,resultado;uint8_t terminou;} uvria_TrabalhoMotor;
UVRIA_LAYOUT32(uvria_TrabalhoMotor,executa,4);
UVRIA_LAYOUT32(uvria_TrabalhoMotor,terminou,0x14);

/* FUN_003d37e8 @003c37e8
*/
int uvria_XGSThread_entrada(uvria_TrabalhoMotor *tarefa)
{
    tarefa->resultado=tarefa->executa(tarefa->argumento);tarefa->terminou=1;return 0;
}

/* _Z22XGSThread_ResumeThreadi @003c39e0 */
int uvria_XGSThread_ResumeThread_handle(int id){(void)id;return 0;}
