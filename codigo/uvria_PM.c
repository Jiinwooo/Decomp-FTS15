/* Acionamento de saída de bola controlada pela IA. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desc[0x3d + UVRIA_PONTEIROS(1)], acao; } uvria_Controle_pm;
typedef struct { uint8_t desc[0x89d4 + UVRIA_PONTEIROS(86)];uvria_Controle_pm *controle_a;uint8_t desc_d8[0x1c + UVRIA_PONTEIROS(5)];uvria_Controle_pm *controle_b;uint8_t desc_f8[12];int situacao;uint8_t desc_08[0x30];int tempo;uint8_t desc_3c[4];int time; } uvria_Jogo_pm;
UVRIA_LAYOUT32(uvria_Jogo_pm,situacao,0x8a04);
UVRIA_LAYOUT32(uvria_Jogo_pm,time,0x8a40);
UVRIA_JOGO(tGame) extern uvria_Jogo_pm uvria_tGame;
UVRIA_JOGO(_Z14CPUAI_IsActivei) extern int uvria_CPUAI_IsActive(int lado);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
/* _Z19PM_KickOffCPUAITakev @002b1430
*/
void uvria_PM_KickOffCPUAITake(void)
{
    int time=uvria_tGame.time;uvria_Controle_pm *c=time?uvria_tGame.controle_b:uvria_tGame.controle_a;
    if(c && uvria_CPUAI_IsActive(time)==1 && uvria_tGame.situacao==1 && uvria_tGame.tempo>=16){
        if(uvria_XSYS_Random(60)==0 || uvria_tGame.tempo>=91)c->acao=30;
    }
}
