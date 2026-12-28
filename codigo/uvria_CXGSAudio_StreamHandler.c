/* Controle da fila da plataforma sem interpretar nem reproduzir suas amostras. */
#include "uvria_CXGSAudio_StreamHandler.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void enfileirar(uvria_FluxoSom *este,uvria_EnvioSom *fila){
    uvria_BlocoFluxo *bloco=&este->blocos[este->atual]; fila->vt->enfileirar(fila,bloco->dados,bloco->bytes);
}

/* _ZN23CXGSAudio_StreamHandler7SetUsedEb @003a0c80 */
void uvria_CXGSAudio_StreamHandler_SetUsed(uvria_FluxoSom *este,bool usado)
{
    if(este->usado==usado) return;
    if(este->recurso){ uvria_apaga(este->recurso); este->recurso=NULL; }
    este->usado=usado;
}

/* _ZN23CXGSAudio_StreamHandler19PlatformBeginStreamEv @003a44b8
*/
void uvria_CXGSAudio_StreamHandler_PlatformBeginStream(uvria_FluxoSom *este)
{
    uvria_CanalSom *canal=este->canal;
    unsigned estado=3;
    if(canal->reproducao) canal->reproducao->vt->consultar(canal->reproducao,&estado);
    if(canal->fila){
        canal->fila->vt->limpar(canal->fila);
        if(canal->fila){
            unsigned info[2];
            canal->fila->vt->consultar(canal->fila,info);
            enfileirar(este,canal->fila);
        }
    }
    if(canal->reproducao) canal->reproducao->vt->definir(canal->reproducao,3);
}

/* _ZN23CXGSAudio_StreamHandler21PlatformEnqueueStreamEv @003a4570
*/
void uvria_CXGSAudio_StreamHandler_PlatformEnqueueStream(uvria_FluxoSom *este)
{
    uvria_EnvioSom *fila=este->canal->fila; if(fila) enfileirar(este,fila);
}


