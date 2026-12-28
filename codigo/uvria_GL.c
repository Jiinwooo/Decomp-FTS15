/* Regras em campo, estados da partida e reposicionamento dos jogadores. */
#include "uvria_pontos.h"
typedef struct { uint8_t ini[4]; uvria_TPoint3D posicao; uint8_t desconhecido_10[0x2c - 0x10], lado, camisa, travado, desconhecido_2f[0xde - 0x2f]; int16_t tempo_goleiro; uint8_t desconhecido_e0[0x10a - 0xe0 + UVRIA_PONTEIROS(1)]; uint16_t pique_lesao; uint8_t desconhecido_10c[0x174 - 0x10c]; } uvria_Jogador_gl;
UVRIA_TAMANHO32(uvria_Jogador_gl,0x174);
typedef struct { uint8_t dados[0x6e], situacao, fim[5]; } uvria_Escalado_gl;
typedef struct { uint8_t desconhecido_0[0x10ec]; uvria_Escalado_gl *escalados; uint8_t fim[8 + UVRIA_PONTEIROS(2)]; } uvria_Equipe_gl;
UVRIA_TAMANHO32(uvria_Equipe_gl,0x10f8);
typedef struct { uint8_t desconhecido_0[0x12 + UVRIA_PONTEIROS(1)], camisa; } uvria_Reserva_gl;
typedef struct {
    uint8_t desconhecido_0[4];int total;uint8_t desconhecido_8[12 + UVRIA_PONTEIROS(3)];uvria_Jogador_gl *elenco[2][11], *goleiros[2];
    uint8_t desconhecido_74[0x2840 - 0x74 + UVRIA_PONTEIROS(8)];uvria_Equipe_gl equipes[2];uvria_Jogador_gl jogadores[33];
    uint8_t desconhecido_7a24[0x7fca - 0x7a24];int16_t avanco_a;uint8_t desconhecido_7fcc[0x85d2 - 0x7fcc];int16_t avanco_b;
    uint8_t desconhecido_85d4[0x863c - 0x85d4],lado_reserva,desconhecido_863d[3];uvria_Reserva_gl *reserva;
    uint8_t desconhecido_8644[0x89fc - 0x8644 + UVRIA_PONTEIROS(18)], troca, comecou, acabou, desconhecido_89ff[5];
    int estado;uint8_t desconhecido_8a08[12];int parametro,desc_8a18,etapa,quadros_anteriores;uint8_t desconhecido_8a24[20];int quadros,desc_8a3c,equipe;
    uint8_t desconhecido_8a44[0x8aa1 - 0x8a44];int8_t marcador;uint8_t desconhecido_8aa2,permite_lesao,desconhecido_8aa4[2],bloqueia_lesao;
    uint8_t desconhecido_8aa7[0x8ad0 - 0x8aa7];uint16_t vantagem;
    uint8_t desconhecido_8ad2[0x9212 - 0x8ad2 + UVRIA_PONTEIROS(12)];uint16_t impedimento;
} uvria_TGame_gl;
UVRIA_LAYOUT32(uvria_TGame_gl,goleiros,0x6c);
UVRIA_LAYOUT32(uvria_TGame_gl,jogadores,0x4a30);
UVRIA_LAYOUT32(uvria_TGame_gl,estado,0x8a04);
UVRIA_LAYOUT32(uvria_TGame_gl,impedimento,0x9212);
typedef struct { uint8_t inicio[12]; int tipo; uint8_t desconhecido_10[0x24], lesoes; } uvria_Setup_gl;
typedef struct { uint8_t dados[0x68]; int preparo; } uvria_Ficha_gl;
UVRIA_JOGO(tGame) extern uvria_TGame_gl uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Setup_gl uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(COMM_bPlaySetpieceWaitComm) extern bool uvria_COMM_espera_bola_parada;
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_Jogador_gl *jogador,bool imediato);
UVRIA_JOGO(_Z14GAI_GKSetStateP7CPlayer14TPlayerAIState) extern void uvria_GAI_GKSetState(uvria_Jogador_gl *jogador,int estado);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Jogador_gl *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_Z24AIGAME_SetPlayersToZonesb) extern void uvria_AIGAME_SetPlayersToZones(bool imediato);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_Jogador_gl *jogador,int x,int y,int z);
UVRIA_JOGO(_ZN14CPlayerManager17SetPlayersWalkingEb) extern void uvria_CPlayerManager_SetPlayersWalking(bool ativo);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int fala,int variante,bool fila);
UVRIA_JOGO(_ZN9CGameLoop19PlayerObjectsUpdateEv) extern void uvria_CGameLoop_PlayerObjectsUpdate(void);
UVRIA_JOGO(_ZN5CTeam14GetNumSubsUsedEb) extern int uvria_CTeam_GetNumSubsUsed(uvria_Equipe_gl *time,bool atuais);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_Jogador_gl *jogador);
UVRIA_JOGO(_ZN7CPlayer11ClearActionEv) extern void uvria_CPlayer_ClearAction(uvria_Jogador_gl *jogador);
UVRIA_JOGO(_Z16GL_OffsideUpdatev) extern void uvria_GL_OffsideUpdate(void);
UVRIA_JOGO(_Z19GL_SetupNewPlayMode9EPlayMode) extern void uvria_GL_SetupNewPlayMode(int modo);
UVRIA_JOGO(_Z12STAT_ShotEndb) extern void uvria_STAT_ShotEnd(bool gol);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
/* _Z14GL_GoallyResetv @0029fa78 */
void uvria_GL_GoallyReset(void)
{
    for (int i=0; i<2; ++i) {
        uvria_CPlayer_SetStateStand(uvria_tGame.goleiros[i],false);
        uvria_GAI_GKSetState(uvria_tGame.goleiros[i],100);
        uvria_tGame.goleiros[i]->tempo_goleiro=0;
    }
}
/* _Z15GL_GoallyPushUpi @002af96c
*/
void uvria_GL_GoallyPushUp(int time)
{
    int avanco = time ? uvria_tGame.avanco_b : uvria_tGame.avanco_a;
    if (avanco < 0) uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.goleiros[time],(uvria_TPoint){0,time ? -0x178000 : 0x178000});
}
/* _Z22GL_FreeKickMovePlayersv @002affa8
*/
void uvria_GL_FreeKickMovePlayers(void)
{
    int lado=uvria_tGame.equipe;
    uvria_AIGAME_SetPlayersToZones(false);
    if (uvria_tGame.marcador > 15) {
        unsigned i=(uint8_t)uvria_tGame.marcador & 15u;
        uvria_Jogador_gl *j=uvria_tGame.elenco[1-lado][i];
        uvria_CPlayer_SetPos(j,0x150000,(uvria_tGame.equipe*2-1)*(int)i*65536,j->posicao.z);
    }
    uvria_CPlayerManager_SetPlayersWalking(false);
}
/* _Z17GL_BookingIsValidii @002bff44
*/
bool uvria_GL_BookingIsValid(int time, int camisa)
{
    if (uvria_CMatchSetup_ms_tInfo.tipo==7) return false;
    const uvria_Escalado_gl *lista=uvria_tGame.equipes[time].escalados;
    if (camisa==0 && lista[0].situacao) return false;
    if (lista[camisa].situacao==0 && (uint8_t)uvria_tGame.marcador<16) return true;
    return camisa!=0;
}
/* _Z21GL_ClearFoulAdvantageb @002c1990 */
void uvria_GL_ClearFoulAdvantage(bool comenta)
{
    if (comenta) uvria_COMM_PlayCommentary(44,80,-1,false);
    uvria_tGame.vantagem=0;
}
/* _Z22GL_InjuryReduceFitnessP11TPlayerInfoP7CPlayer @002c20a0 */
int uvria_GL_InjuryReduceFitness(uvria_Ficha_gl *ficha, uvria_Jogador_gl *jogador)
{
    ficha->preparo=18374;
    jogador->pique_lesao=0x3232;
    uvria_CGameLoop_PlayerObjectsUpdate();
    return 1;
}
/* _Z24GL_InjuryIsPlayerInjuredi @002c20c4
*/
int uvria_GL_InjuryIsPlayerInjured(int time)
{
    if (!uvria_CMatchSetup_ms_tInfo.lesoes || !uvria_tGame.permite_lesao || uvria_tGame.bloqueia_lesao) return 0;
    if (uvria_CTeam_GetNumSubsUsed(&uvria_tGame.equipes[time],true)>=3) return 0;
    return uvria_XSYS_Random(1000)<100;
}
/* _Z28GL_InjuryCanPlayerGetInjuredii @002c2160
*/
bool uvria_GL_InjuryCanPlayerGetInjured(int time, int camisa)
{
    return uvria_tGame.lado_reserva!=time || uvria_tGame.reserva->camisa!=camisa;
}
/* _Z15GL_ResetPlayersb @002c8054
*/
void uvria_GL_ResetPlayers(bool limpa)
{
    for (int i=0; i<uvria_tGame.total; ++i) {
        uvria_Jogador_gl *j=&uvria_tGame.jogadores[i]; if (j->travado) continue;
        uvria_CPlayer_SetStateStand(j,limpa);
        if (limpa) { uvria_CPlayer_ClearBlend(j); uvria_CPlayer_ClearAction(j); }
    }
}
/* _Z18GL_NewPlayModeStep13EPlayModeStep @002c8694 */
void uvria_GL_NewPlayModeStep(int etapa)
{
    if (uvria_tGame.etapa!=etapa) uvria_tGame.etapa=etapa;
}
/* _Z14GL_NewPlayMode9EPlayModeib @002c88b4 */
int uvria_GL_NewPlayMode(int modo, int parametro, bool forca)
{
    if (!forca) {
        if (uvria_tGame.troca) return 0;
        if (uvria_tGame.impedimento) { uvria_tGame.impedimento=1; uvria_GL_OffsideUpdate(); return 0; }
    }
    uvria_tGame.troca=1;
    uvria_tGame.parametro=parametro;
    uvria_GL_SetupNewPlayMode(modo);
    return 1;
}
/* _Z19GL_NewPlayModeState14EPlayModeState @002c8964
*/
void uvria_GL_NewPlayModeState(int novo_estado)
{
    if (uvria_tGame.estado==novo_estado) return;
    uvria_tGame.quadros_anteriores=uvria_tGame.quadros;
    uvria_tGame.quadros=0;uvria_tGame.etapa=0;uvria_tGame.comecou=1;uvria_tGame.estado=novo_estado;
    uvria_STAT_ShotEnd(false);if (novo_estado==2) uvria_COMM_espera_bola_parada=true;
}
/* _Z17GL_UpdatePlayModev @002c89f8 */
void uvria_GL_UpdatePlayMode(void)
{
    if (uvria_NIS_Active(true)) return;
    uvria_tGame.quadros=(uint32_t)uvria_tGame.quadros+1;
    uvria_tGame.acabou=uvria_tGame.comecou;uvria_tGame.troca=0;uvria_tGame.comecou=0;
}
/* _Z16GL_IsEnergyValidi @002cdf9c
*/
bool uvria_GL_IsEnergyValid(int energia)
{
    return (uint32_t)energia - 18374u < 19127u;
}
/* _Z20GL_KickOffGetPlayersPi @002d5028
*/
void uvria_GL_KickOffGetPlayers(int *saida)
{
    int n=0;int time=uvria_tGame.equipe;
    for(int camisa=10; camisa>=0; --camisa) {
        if (uvria_tGame.equipes[time].escalados[camisa].situacao < 2 && !uvria_tGame.elenco[time][camisa]->travado) {
            saida[n++]=camisa;if(n==2)return;
        }
    }
}
