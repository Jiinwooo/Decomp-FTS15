/* Recomeça o relógio em 00, 45, 90 ou 105 minutos. */
#include "uvria_CMatchSetup.h"
typedef struct {uint8_t cabecalho[20 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t previa[0x91dc-0x6c + UVRIA_PONTEIROS(80)];uint32_t segundos,ignorado,passo,ignorado2,fracao,ignorado3;
 char texto[7],ate_periodo[0x9204-0x91fb];uint8_t periodo,ate_extra[6],extra;} uvria_RelogioPartida;
UVRIA_LAYOUT32(uvria_RelogioPartida,segundos,0x91dc);
UVRIA_LAYOUT32(uvria_RelogioPartida,texto,0x91f4);
UVRIA_LAYOUT32(uvria_RelogioPartida,extra,0x920b);
UVRIA_JOGO(tGame) extern uvria_RelogioPartida uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t,int32_t);
/* _Z15TIME_ResetClockv @002c3a10
*/
void uvria_TIME_ResetClock(void)
{
    bool segundo=(uvria_tGame.periodo&1u)!=0;
    if(uvria_tGame.extra){
        uvria_tGame.segundos=900;
        if(segundo)__builtin_memcpy(uvria_tGame.texto,"105:00",7);
        else __builtin_memcpy(uvria_tGame.texto,"90:00",6);
    }else{uvria_tGame.segundos=2700;__builtin_memcpy(uvria_tGame.texto,segundo?"45:00":"00:00",6);}
    uvria_tGame.passo=uvria_divisao_inteira(90,uvria_CMatchSetup_ms_tInfo.duracao_tempo);uvria_tGame.fracao=0;
}
