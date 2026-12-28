/* Zera a amostra inicial da repetição de jogo. */
#include "uvria_fts15_tipos.h"
typedef struct { int palavras[4]; } uvria_ControleRebobina;
UVRIA_JOGO(REWIND_pInfo) extern uvria_ControleRebobina *uvria_REWIND_pInfo;
/* _Z12REWIND_Resetv @0028fba4 */
void uvria_REWIND_Reset(void)
{
    for(int i=0;i<4;i++)uvria_REWIND_pInfo->palavras[i]=0;
}
