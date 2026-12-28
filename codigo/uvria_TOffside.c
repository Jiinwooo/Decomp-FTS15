/* Estado da linha de impedimento e posições das duas equipes. */
#include "uvria_pontos.h"
typedef struct {
    uint8_t equipe,dados_01[0x6b];
    uvria_TPoint posicoes[2][11];
    int32_t dados_decisao[5],dados_finais[4];
} uvria_TOffside;
UVRIA_LAYOUT32(uvria_TOffside,posicoes,0x6c);
UVRIA_LAYOUT32(uvria_TOffside,dados_decisao,0x11c);
UVRIA_LAYOUT32(uvria_TOffside,dados_finais,0x130);
UVRIA_TAMANHO32(uvria_TOffside,0x140);
/* _ZN8TOffsideaSERKS_ @0031b044
*/
uvria_TOffside *uvria_TOffside_Atribuir(uvria_TOffside *este,const uvria_TOffside *origem)
{
    if(este!=origem)*este=*origem;
    return este;
}
