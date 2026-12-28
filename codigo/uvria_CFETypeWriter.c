/* Conta os intervalos de digitação e libera uma letra de cada vez. */
#include "uvria_CFETypeWriter.h"
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN13CFETypeWriter7ProcessEv @002253c4
*/
int32_t uvria_CFETypeWriter_Process(uvria_CFETypeWriter *este)
{
    if(!este->ativo || este->terminou)return -1;
    if(este->espera == este->atraso){
        ++este->letras;este->espera=0;
        if(este->letras == uvria_xstrlen(este->texto))este->terminou=true;
    }else ++este->espera;
    return 0;
}
/* _ZN13CFETypeWriterD0Ev @0022558c */
void uvria_CFETypeWriter_destroi_e_apaga(uvria_CFETypeWriter *este)
{uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
