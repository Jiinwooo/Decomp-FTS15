/* Condições de jogo e posse de bola. */
#include "uvria_CPlayer.h"
typedef struct { uint8_t dados[0x8a00 + UVRIA_PONTEIROS(93)];uint32_t modo;int estado;uint8_t desc_8a08[0x38];int equipe,posse[2];uint8_t desc_8a4c[0x8a89 - 0x8a4c],manual,desc_8a8a[8],livre;uint8_t desc_8a93[0x8c68 - 0x8a93 + UVRIA_PONTEIROS(8)];int distancia[2];uint8_t desc_8c70[0x91c0 - 0x8c70 + UVRIA_PONTEIROS(4)];int tempo_perigo,desc_91c4,tempo_escanteio; } uvria_Partida_ai;
UVRIA_LAYOUT32(uvria_Partida_ai,tempo_escanteio,0x91c8);
UVRIA_JOGO(tGame) extern uvria_Partida_ai uvria_tGame;
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern void *uvria_GC_PlayerIsControlled(int time,int camisa);
/* _Z17AIGAME_InOpenPlayv @0029c33c
*/
bool uvria_AIGAME_InOpenPlay(void)
{
    return (uvria_tGame.modo & ~2u) == 1u;
}
/* _Z24AIGAME_InCompetitivePlayv @0029c36c
*/
bool uvria_AIGAME_InCompetitivePlay(void)
{
    if(uvria_tGame.estado!=1)return false;
    switch(uvria_tGame.modo){case 1:case 2:case 3:case 4:case 7:case 8:return true;default:return false;}
}
/* _Z20AIGAME_GetPossessioni @0029c3d4
*/
int uvria_AIGAME_GetPossession(int time)
{
    return uvria_tGame.posse[time];
}
/* _Z15AIGAME_IsCornerv @0029c924
*/
bool uvria_AIGAME_IsCorner(void)
{
    if ((uvria_tGame.modo & ~2u)==5u) {uvria_tGame.tempo_escanteio=0;return true;}
    return uvria_tGame.modo==1 && uvria_tGame.tempo_escanteio<60;
}
/* _Z26AIGAME_IsDangerousSetPiecev @0029ca70
*/
bool uvria_AIGAME_IsDangerousSetPiece(void)
{
    if ((uvria_tGame.modo & ~2u)==5u || (uvria_tGame.modo==4 && (uvria_tGame.livre || uvria_tGame.distancia[1-uvria_tGame.equipe]<=0x257fff))) {
        uvria_tGame.tempo_perigo=0;return true;
    }
    return uvria_tGame.modo==1 && uvria_tGame.tempo_perigo<60;
}
/* _Z27AIGAME_AllowAIPlayerProcessP7CPlayer @0029d3f4
*/
bool uvria_AIGAME_AllowAIPlayerProcess(uvria_CPlayer *jogador)
{
    if (uvria_tGame.manual && uvria_GC_PlayerIsControlled(jogador->desconhecido_2c,jogador->desconhecido_2d)) return false;
    return !jogador->trava_estado;
}
