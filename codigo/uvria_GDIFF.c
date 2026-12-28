/* Ajuste de dificuldade das ações de bola e de corrida. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t dados[4];int16_t rotacao; } uvria_Botao_dif;
typedef struct { uint8_t dados[7], time, desc_08[0x4c - 8 + UVRIA_PONTEIROS(1)], acao, desc_4d[0x62 - 0x4d], bloqueio; } uvria_Controle_dif;
typedef struct { uint8_t inicio[0x5dc];int precisao,manter;uint8_t fim[0x608 - 0x5e4]; } uvria_Serie_dif;
typedef struct { uint8_t dados[0x7a2c + UVRIA_PONTEIROS(74)];uvria_Serie_dif times[2]; } uvria_Partida_dif;
UVRIA_JOGO(tGame) extern uvria_Partida_dif uvria_tGame;
UVRIA_JOGO(_Z28AITEAM_ValidatePlayerSprintsi) extern void uvria_AITEAM_ValidatePlayerSprints(int time);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
/* _Z11GDIFF_Resetv @002b3100 */
void uvria_GDIFF_Reset(void)
{
    return;
}
/* _Z18GDIFF_AdjustSprintv @002b33ac */
void uvria_GDIFF_AdjustSprint(void)
{
    uvria_AITEAM_ValidatePlayerSprints(0);uvria_AITEAM_ValidatePlayerSprints(1);
}
/* _Z16GDIFF_AdjustKickiP17TControllerButton @002b33c4
*/
void uvria_GDIFF_AdjustKick(int time,uvria_Botao_dif *botao)
{
    if(uvria_XSYS_Random(100)>=uvria_tGame.times[time].precisao)return;
    uint16_t delta=(uint16_t)uvria_XSYS_Random(0x556);botao->rotacao=(uint16_t)botao->rotacao+delta-0x2aau;
}
/* _Z26GDIFF_AdjustOpenPlayActionP11TController @002b3b70
*/
void uvria_GDIFF_AdjustOpenPlayAction(uvria_Controle_dif *controle)
{
    if(controle->bloqueio || !controle->acao)return;
    int time=controle->time;int teto=uvria_XSYS_Random(101);if(uvria_XSYS_Random(teto)<uvria_tGame.times[time].manter)controle->acao=0;
}
