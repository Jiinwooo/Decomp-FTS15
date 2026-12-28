/* Estado dos cálculos da partida, com seleções de jogadores e a última falta. */
#include "uvria_CPlayer.h"
typedef struct {
    uint8_t dados_00[0x124];
    /* Cada dupla tem uma entrada por equipe. O jogo compara esses campos a CPlayer*. */
    uvria_CPlayer *jogadores[3][2];
    uint8_t dados_13c[0xc0];
    uvria_TPoint pontos_por_time[2][11];
    uint8_t dados_2ac[0x80]; uvria_TPoint posicao;
    uint8_t dados_334[0x5c]; uvria_CPlayer *jogador_da_falta;
    uint8_t dados_394[8]; int32_t limite_x,limite_y,coeficientes[4];
} uvria_TMath;
UVRIA_LAYOUT32(uvria_TMath,jogadores,0x124);
UVRIA_LAYOUT32(uvria_TMath,pontos_por_time,0x1fc);
UVRIA_LAYOUT32(uvria_TMath,posicao,0x32c);
UVRIA_LAYOUT32(uvria_TMath,jogador_da_falta,0x390);
UVRIA_LAYOUT32(uvria_TMath,coeficientes,0x3a4);
UVRIA_TAMANHO32(uvria_TMath,0x3b4);
/* _ZN5TMathaSERKS_ @0031aeec
*/
uvria_TMath *uvria_TMath_Atribuir(uvria_TMath *este,const uvria_TMath *origem)
{
    if(este!=origem) *este=*origem;
    return este;
}
