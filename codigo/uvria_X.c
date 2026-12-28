/* Distância ao quadrado entre dois jogadores adversários. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t dados[0x1e7c + UVRIA_PONTEIROS(35)];int distancias[22][25]; } uvria_TGame_opp;
UVRIA_JOGO(tGame) extern uvria_TGame_opp uvria_tGame;
/* _Z22X_PLAYEROPPONENTDISTSQiii @00310c74
*/
int uvria_X_PLAYEROPPONENTDISTSQ(int time,int camisa,int adversario)
{
    return uvria_tGame.distancias[11*time+camisa][11*(time^1)+adversario];
}
