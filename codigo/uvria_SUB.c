/* Substituições pendentes e identificadores do elenco. */
#include "uvria_fts15_tipos.h"
typedef struct { uint16_t id;uint8_t dados[0x72]; } uvria_Ficha_sub;
typedef struct { uint8_t dados[0x10ec];uvria_Ficha_sub *elenco;uint8_t fim[8 + UVRIA_PONTEIROS(2)]; } uvria_Equipe_sub;
typedef struct { uint8_t dados[0x2840 + UVRIA_PONTEIROS(35)];uvria_Equipe_sub equipes[2];uint8_t desconhecido_4a30[0x91e0 - (0x2840 + 2*0x10f8) + UVRIA_PONTEIROS(64)];int quadro; } uvria_TGame_sub;
UVRIA_LAYOUT32(uvria_TGame_sub,quadro,0x91e0);
UVRIA_JOGO(tGame) extern uvria_TGame_sub uvria_tGame;
UVRIA_JOGO(_Z20SUB_PendingSubsCounti) extern int uvria_SUB_PendingSubsCount(int time);
UVRIA_JOGO(_Z24SUB_GetSubPlayersByIndexiiRiS_) extern bool uvria_SUB_GetSubPlayersByIndex(int time,int troca,int *a,int *b);
UVRIA_JOGO(_Z26SUB_SubstitutionCPUProcessb) extern void uvria_SUB_SubstitutionCPUProcess(bool forcar);
/* _Z26SUB_GetFirstPendingSubTeamv @002cdfb8 */
int uvria_SUB_GetFirstPendingSubTeam(void)
{
    if(uvria_SUB_PendingSubsCount(0)>0)return 0;return uvria_SUB_PendingSubsCount(1)>0 ? 1:-1;
}
/* _Z17SUB_GetSubPlayersiiRiS_ @002ce22c
*/
bool uvria_SUB_GetSubPlayers(int time,int troca,int *sai,int *entra)
{
    if(uvria_SUB_GetSubPlayersByIndex(time,troca,sai,entra)!=1)return false;
    *sai=uvria_tGame.equipes[time].elenco[*sai].id;*entra=uvria_tGame.equipes[time].elenco[*entra].id;
    return true;
}
/* _Z11SUB_Pendingv @002cf910 */
bool uvria_SUB_Pending(void)
{
    uvria_SUB_SubstitutionCPUProcess(false);
    return uvria_SUB_PendingSubsCount(0)!=0 || uvria_SUB_PendingSubsCount(1)!=0;
}
UVRIA_JOGO(dado_0076c138) extern int uvria_ultima_substituicao;
/* _Z12SUB_JustMadev @002cf944
*/
bool uvria_SUB_JustMade(void)
{
    int agora=uvria_tGame.quadro, ultima=uvria_ultima_substituicao;
    if(agora<ultima){uvria_ultima_substituicao=0;return false;}
    return agora==ultima;
}
