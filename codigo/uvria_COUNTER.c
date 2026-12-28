/* Atualização, por quadro, dos cronômetros das equipes e do estado da partida. */
#include "uvria_fts15_tipos.h"
typedef struct {
uint8_t cabecalho[0x14 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t reservado108[35284 + UVRIA_PONTEIROS(68)];int32_t equipe;
uint8_t reservado35396[1188 + UVRIA_PONTEIROS(9)];uint32_t tempoA;
uint16_t curtoA;
uint8_t reservado36590[34 + UVRIA_PONTEIROS(1)];uint32_t tempoB;
uint16_t curtoB;
uint8_t reservado36630[582 + UVRIA_PONTEIROS(2)];uint32_t sequencia[6];
uint8_t reservado37236[12];uint32_t oponente[2];
uint8_t reservado37256[8];uint32_t ritmo[4];
uint8_t reservado37280[12];uint32_t periodo[3];
uint8_t reservado37304[8];uint32_t controle[3];
uint8_t reservado37324[4];uint32_t ultimos[3];
} uvria_ContadoresPartida;
UVRIA_LAYOUT32(uvria_ContadoresPartida,equipe,35392);
UVRIA_LAYOUT32(uvria_ContadoresPartida,oponente,0x9180);
UVRIA_LAYOUT32(uvria_ContadoresPartida,ultimos,37328);
UVRIA_JOGO(tGame) extern uvria_ContadoresPartida uvria_tGame;
/* _Z29COUNTER_UpdateGenericCountersv @002c0850
*/
void uvria_COUNTER_UpdateGenericCounters(void)
{
    uvria_ContadoresPartida *p=&uvria_tGame;
    --p->tempoA;--p->curtoA;--p->tempoB;--p->curtoB;
    ++p->sequencia[0];++p->sequencia[1];--p->sequencia[2];++p->sequencia[3];++p->sequencia[4];++p->sequencia[5];
    ++p->oponente[p->equipe^1];
    for(unsigned i=0;i<4;i++)++p->ritmo[i];
    for(unsigned i=0;i<3;i++){++p->periodo[i];++p->controle[i];}
    ++p->ultimos[0];++p->ultimos[1];--p->ultimos[2];
}
