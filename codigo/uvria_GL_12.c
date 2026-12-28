/* Regras da partida: impedimento, cartões, faltas, toques e reinícios. */
#include "uvria_Partida_12.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CNISScene.h"

#include "uvria_CPlayer.h"

typedef struct uvria_SuspensaoTime_12 uvria_SuspensaoTime_12;
typedef struct { uint8_t gols[2]; } uvria_AgregadoPlacar_12;
typedef struct { uint8_t desconhecido_0[4]; uint8_t contra; uint8_t desconhecido_5[3]; } uvria_HoraDoGol_12;
typedef struct { uint8_t desconhecido_0[0x8c48 + UVRIA_PONTEIROS(6)]; bool tutorial_curto; } uvria_Perfil_12;

enum { UVRIA_TREINO_12 = 7, UVRIA_JOGO_ABERTO_12 = 1 };
enum { UVRIA_TIME_AMARELOS_12 = 14, UVRIA_TIME_VERMELHOS_12 = 15, UVRIA_TIME_FALTAS_12 = 16, UVRIA_TIME_IMPEDIMENTOS_12 = 17, UVRIA_TIME_REACAO_12 = 18 };
enum { UVRIA_ATLETA_PASSES_RECEBIDOS_12 = 6, UVRIA_ATLETA_ASSISTENCIAS_12 = 15, UVRIA_ATLETA_TOQUES_12 = 17, UVRIA_ATLETA_AMARELOS_12 = 18, UVRIA_ATLETA_VERMELHOS_12 = 19, UVRIA_ATLETA_FALTAS_12 = 20, UVRIA_ATLETA_IMPEDIMENTOS_12 = 21 };

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_EstatTime_12 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int lado, bool novo);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito, bool prolonga);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo, int prioridade, int variante, bool fila);
UVRIA_JOGO(_Z19STAT_PlayerValidateP7TPStats) extern void uvria_STAT_PlayerValidate(uvria_EstatAtleta_12 *estat);
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern uvria_EstatAtleta_12 *uvria_STAT_GetPlayerStatPointer(int lado, uvria_Ficha_12 *ficha);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_Atleta_12 *j, int a, int b, int c);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_Atleta_12 *j, int rot, bool direto);
UVRIA_JOGO(_ZN9CGameLoop14GameMessageSetEiPKwS1_iib) extern void uvria_CGameLoop_GameMessageSet(int tipo, const uvria_letra *a, const uvria_letra *b, int x, int y, bool ja);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int id);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_Time_12 *este);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern uvria_SuspensaoTime_12 *uvria_CSeason_GetSuspensionInfo(void);
UVRIA_JOGO(_ZN7CSeason25GetTeamManTournamentIndexEv) extern int32_t uvria_CSeason_GetTeamManTournamentIndex(void);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv) extern int uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(uvria_SuspensaoTime_12 *este);
UVRIA_JOGO(_Z23AITEAM_ProcessBehaviourb) extern void uvria_AITEAM_ProcessBehaviour(bool inicio);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_Atleta_12 *j, int ritmo);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer6SetRotE6TPointb) extern void uvria_CPlayer_SetRot_ponto(uvria_Atleta_12 *j, uvria_TPoint alvo, bool ja);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_Atleta_12 *j, int rot);
UVRIA_JOGO(_Z24LOG_SetPieceCheckControlv) extern void uvria_LOG_SetPieceCheckControl(void);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo, bool imediato, uvria_Controle_12 *controle, int numero);
UVRIA_JOGO(_ZN14CPlayerManager12AvoidPlayersEv) extern void uvria_CPlayerManager_AvoidPlayers(void);
UVRIA_JOGO(_ZN7CPlayer10CheckAvoidEP6TPointii) extern bool uvria_CPlayer_CheckAvoid(uvria_Atleta_12 *este, uvria_TPoint *ponto, int alcance, int limite);
UVRIA_JOGO(_Z33ACT_TackleCheckPlayerDispossessedP7CPlayer) extern void uvria_ACT_TackleCheckPlayerDispossessed(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z12STAT_ShotEndb) extern void uvria_STAT_ShotEnd(bool avalia);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Anim_12 *uvria_CPlayer_GetAnimData(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z21COMM_PlayPassReceivedii) extern void uvria_COMM_PlayPassReceived(int lado, int numero);
UVRIA_JOGO(_Z17STAT_PassCheckEndv) extern void uvria_STAT_PassCheckEnd(void);
UVRIA_JOGO(_Z19GL_OffsideCheckKickii) extern void uvria_GL_OffsideCheckKick(int time, int jogador);
UVRIA_JOGO(_ZN9CBallProj9ClearProjEv) extern void uvria_CBallProj_ClearProj(uvria_Trajetoria_12 *este);
UVRIA_JOGO(_Z17GL_ClearDribblersv) extern void uvria_GL_ClearDribblers(void);
UVRIA_JOGO(_Z15GL_OffsideSetupi) extern void uvria_GL_OffsideSetup(int lado);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo, void (*inicio)(int), void (*processa)(uvria_CNISScene *, int), int indice, bool a, bool b);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_Atleta_12 *j, uvria_TPoint3D p);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int i);
UVRIA_JOGO(_Z17GL_BookingIsValidii) extern bool uvria_GL_BookingIsValid(int time, int camisa);
UVRIA_JOGO(_Z20FOUL_BookingCallbacki) extern void uvria_FOUL_BookingCallback(int modo);
UVRIA_JOGO(_Z26NISCallback_BookingProcessP9CNISScenei) extern void uvria_NISCallback_BookingProcess(uvria_CNISScene *cena, int motivo);
UVRIA_JOGO(_ZN9CGameLoop16GameMessageClearEv) extern void uvria_CGameLoop_GameMessageClear(void);
UVRIA_JOGO(_Z22X_PLAYEROPPONENTDISTSQiii) extern int uvria_X_PLAYEROPPONENTDISTSQ(int time, int jogador, int adversario);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_ZN7CReplay10SetInfoPosEi6TPoint) extern void uvria_CReplay_SetInfoPos(int qual, uvria_TPoint pos);
UVRIA_JOGO(_Z19GL_FreeKickIsDirect6TPoint) extern void uvria_GL_FreeKickIsDirect(uvria_TPoint ponto);
UVRIA_JOGO(_ZN12CAnimManager16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_Atleta_12 *j, int mao);
UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_Bola_12 *bola);
UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z41LOG_SetPieceGetKickTakerIndexFromPlayModeiii) extern int uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(int modo, int time, int id);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(NIS_eLastType) extern int uvria_NIS_eLastType;
UVRIA_JOGO(TRAINING_bTrainingInitiated) extern bool uvria_TRAINING_bTrainingInitiated;
UVRIA_JOGO(TRAINING_bFaded) extern bool uvria_TRAINING_bFaded;
UVRIA_JOGO(TRAINING_bForceFreeTraining) extern bool uvria_TRAINING_bForceFreeTraining;
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool novo);
UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool troca, uvria_Controle_12 *controle);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);
UVRIA_JOGO(_Z24AIGAME_SetPlayersToZonesb) extern void uvria_AIGAME_SetPlayersToZones(bool imediato);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_Atleta_12 *este, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer17NewPlayerStateGenEi) extern void uvria_CPlayer_NewPlayerStateGen(uvria_Atleta_12 *j, int estado);
UVRIA_JOGO(_ZN7CPlayer14SetRotExplicitEi) extern void uvria_CPlayer_SetRotExplicit(uvria_Atleta_12 *j, int angulo);
UVRIA_JOGO(_Z22LOG_SetPieceMarkerInitv) extern void uvria_LOG_SetPieceMarkerInit(void);
UVRIA_JOGO(_Z17GL_OfficialsSetupv) extern void uvria_GL_OfficialsSetup(void);
UVRIA_JOGO(_Z11GL_NewSceneb) extern void uvria_GL_NewScene(bool inicio);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z17GC_ThrowInControlv) extern void uvria_GC_ThrowInControl(void);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_Controle_12 *uvria_GC_GetPlayerControllerFromPlayer(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time, int jogador);
UVRIA_JOGO(_ZN14CPlayerManager17SetPlayersWalkingEb) extern void uvria_CPlayerManager_SetPlayersWalking(bool anda);
UVRIA_JOGO(_Z18LOG_SetPieceFinishv) extern void uvria_LOG_SetPieceFinish(void);
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *p);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_Controle_12 *controle, bool total);
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_Trajetoria_12 *este, int tempo);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
UVRIA_JOGO(_Z23ACT_GetPassTimeFromDest6TPoint) extern int uvria_ACT_GetPassTimeFromDest(uvria_TPoint destino);
UVRIA_JOGO(_ZN12CPassManager13AutoPassSetupEii) extern void uvria_CPassManager_AutoPassSetup(int32_t time, int32_t excluido);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_Atleta_12 *j, int estado, int rot, int c);
UVRIA_JOGO(_Z20GL_CalculateAggScorePh) extern void uvria_GL_CalculateAggScore(uvria_AgregadoPlacar_12 *placar);
UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(_Z19COMM_StopCommentaryv) extern void uvria_COMM_StopCommentary(void);
UVRIA_JOGO(_Z18GFXFADE_IsFadedOutv) extern bool uvria_GFXFADE_IsFadedOut(void);
UVRIA_JOGO(_Z18GFXFADE_IsFadingInv) extern bool uvria_GFXFADE_IsFadingIn(void);
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_12 uvria_MP_cMyProfile;
UVRIA_JOGO(_Z29SNDGAME_Commentary_SetEnabledb) extern void uvria_SNDGAME_Commentary_SetEnabled(bool b);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_Z25SYSCORE_SetTutorialPlayedv) extern void uvria_SYSCORE_SetTutorialPlayed(void);
UVRIA_JOGO(_Z14GL_GoallyResetv) extern void uvria_GL_GoallyReset(void);
UVRIA_JOGO(_Z20GL_KickOffSetPlayersv) extern void uvria_GL_KickOffSetPlayers(void);
UVRIA_JOGO(_Z14COMM_PlayScorei) extern void uvria_COMM_PlayScore(int lado);
UVRIA_JOGO(_ZN14CPlayerManager15ResetSprintRateEv) extern void uvria_CPlayerManager_ResetSprintRate(void);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool todos);
UVRIA_JOGO(_Z23GC_SelectPlayerNewScenev) extern void uvria_GC_SelectPlayerNewScene(void);
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);
UVRIA_JOGO(_ZN7CReplay5ResetEb) extern void uvria_CReplay_Reset(bool tudo);
UVRIA_JOGO(_Z19PM_KickOffCPUAITakev) extern void uvria_PM_KickOffCPUAITake(void);
UVRIA_JOGO(_Z15GL_ResetPlayersb) extern void uvria_GL_ResetPlayers(bool geral);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_Atleta_12 *este, int id);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_Atleta_12 *jogador);
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_Atleta_12 *j, uvria_TActionSetup *preparo, int tipo);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time, int numero);
UVRIA_JOGO(_ZN7CReplay15s_bRecordReplayE) extern bool uvria_CReplay_s_bRecordReplay;
UVRIA_JOGO(_ZN12CPassManager15AutoPassProcessEv) extern void uvria_CPassManager_AutoPassProcess(void);
UVRIA_JOGO(_Z16GL_OffsideUpdatev) extern void uvria_GL_OffsideUpdate(void);
UVRIA_JOGO(_Z29COUNTER_UpdateGenericCountersv) extern void uvria_COUNTER_UpdateGenericCounters(void);
UVRIA_JOGO(_Z41LOG_SetPieceCheckPlayerAllowedToTouchBallv) extern void uvria_LOG_SetPieceCheckPlayerAllowedToTouchBall(void);
UVRIA_JOGO(_ZN10CGameFeats20ProcessOpenPlayFeatsEv) extern void uvria_CGameFeats_ProcessOpenPlayFeats(void *este);
UVRIA_JOGO(_Z18GL_PossessionCheckv) extern void uvria_GL_PossessionCheck(void);
UVRIA_JOGO(_ZN7CGfxEnv17InitCameraFlashesEv) extern void uvria_CGfxEnv_InitCameraFlashes(void);
UVRIA_JOGO(_Z24GL_ShootoutCheckFinishedv) extern bool uvria_GL_ShootoutCheckFinished(void);
UVRIA_JOGO(_Z12STAT_IncGoaliP11TPlayerInfobbbbi) extern void uvria_STAT_IncGoal(int time, uvria_Ficha_12 *ficha, bool contra, bool penalti, bool comentario, bool de_fora, int minuto);
UVRIA_JOGO(_ZN10CGameFeats16ProcessGoalFeatsEv) extern void uvria_CGameFeats_ProcessGoalFeats(void *este);
UVRIA_JOGO(_ZN10CGameFeats23ProcessGoalFlurryEventsEv) extern void uvria_CGameFeats_ProcessGoalFlurryEvents(void *este);
UVRIA_JOGO(_ZN7CReplay17s_bAutoReplayDoneE) extern bool uvria_CReplay_s_bAutoReplayDone;
UVRIA_JOGO(_ZN7CReplay7SetTypeE11EReplayType) extern void uvria_CReplay_SetType(int tipo);
UVRIA_JOGO(_ZN10CHighlight5QSaveEi) extern void uvria_CHighlight_QSave(int tipo);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_Atleta_12 *j, bool parado);
UVRIA_JOGO(_Z21GL_ClearFoulAdvantageb) extern void uvria_GL_ClearFoulAdvantage(bool avisa);
UVRIA_JOGO(_Z18GC_OpenPlayControlv) extern void uvria_GC_OpenPlayControl(void);
UVRIA_JOGO(_Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime) extern void uvria_STAT_GetGoalTimes(int lado, uvria_Ficha_12 *ficha, int *total, uvria_HoraDoGol_12 *gols);
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(STAT_tScores) extern uvria_Placares_12 uvria_gols_stat;
UVRIA_JOGO(_ZN12CLeagueTable17HasTeamAlreadyWonEii) extern bool uvria_CLeagueTable_HasTeamAlreadyWon(uvria_Tabela_12 *este, int time, int jogos);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN12CLeagueTableC1Ev) extern uvria_Tabela_12 *uvria_CLeagueTable_cria(uvria_Tabela_12 *este);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN12CLeagueTable6UpdateEP20TTournamentRoundInfo) extern void uvria_CLeagueTable_Update(uvria_Tabela_12 *este, uvria_Rodada_12 *rodada);
UVRIA_JOGO(_ZN12CLeagueTableD1Ev) extern uvria_Tabela_12 *uvria_CLeagueTable_destroi(uvria_Tabela_12 *este);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool ja);
UVRIA_JOGO(_Z23NISCallback_OutroFinishi) extern void uvria_NISCallback_OutroFinish(int modo);
UVRIA_JOGO(_Z21GL_ShootoutSetPlayersb) extern void uvria_GL_ShootoutSetPlayers(bool inicio);
UVRIA_JOGO(_Z15GL_ShootoutInitv) extern void uvria_GL_ShootoutInit(void);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern bool uvria_GFXFADE_FadeOut(int tipo);
UVRIA_JOGO(_Z26SUB_SubstitutionCPUProcessb) extern void uvria_SUB_SubstitutionCPUProcess(bool ja);
UVRIA_JOGO(_Z15TIME_ResetClockv) extern void uvria_TIME_ResetClock(void);
UVRIA_JOGO(_ZN14CPlayerManager13LookAtBallAllEb) extern void uvria_CPlayerManager_LookAtBallAll(bool todos);
UVRIA_JOGO(_Z18GL_ValidatePlayersv) extern void uvria_GL_ValidatePlayers(void);
UVRIA_JOGO(_Z26GL_StaminaReplenishPlayersi) extern void uvria_GL_StaminaReplenishPlayers(int periodo);
UVRIA_JOGO(_Z18STAT_ShotStatResetv) extern void uvria_STAT_ShotStatReset(void);
UVRIA_JOGO(_Z20CAM_SetAllViewPointsb) extern void uvria_CAM_SetAllViewPoints(bool ajusta);
UVRIA_JOGO(_Z13NIS_IsInQueue8ENISType) extern bool uvria_NIS_IsInQueue(int tipo);
UVRIA_JOGO(_Z27NISCallback_CompFinalFinishi) extern void uvria_NISCallback_CompFinalFinish(int modo);
UVRIA_JOGO(_Z29NISCallback_CompFinishProcessP9CNISScenei) extern void uvria_NISCallback_CompFinishProcess(uvria_CNISScene *cena, int motivo);
UVRIA_JOGO(_Z18STAT_ManOfTheMatchRiS_) extern void uvria_STAT_ManOfTheMatch(int *time, int *numero);
UVRIA_JOGO(_ZN12CGraphicsHUD23SetManOfTheMatchMessageEv) extern void uvria_CGraphicsHUD_SetManOfTheMatchMessage(void);
UVRIA_JOGO(_ZN5CTeam11GetPlayerIDEi) extern int uvria_CTeam_GetPlayerID(uvria_Time_12 *este, int numero);
UVRIA_JOGO(_ZN11CMatchSetup8FullTimeEv) extern void uvria_CMatchSetup_FullTime(void);
UVRIA_JOGO(_Z12GL_SwapTeamsb) extern void uvria_GL_SwapTeams(bool replay);
UVRIA_JOGO(_ZN10CGfxPlayer12SwapTeamKitsEv) extern void uvria_CGfxPlayer_SwapTeamKits(void);

static uvria_Ficha_12 *uvria_ficha_de(int lado, int numero)
{
    uvria_Ficha_12 *elenco = uvria_tGame.times[lado].elenco;
    return elenco ? &elenco[numero] : NULL;     /* guarda: sem elenco não há ficha */
}
static void uvria_conta_do_atleta(int lado, uvria_Ficha_12 *ficha, int qual)
{
    uvria_EstatAtleta_12 *estat = ficha ? uvria_STAT_GetPlayerStatPointer(lado, ficha) : NULL;
    if (estat) {
        ++estat->numeros[qual];
        uvria_STAT_PlayerValidate(estat);
    }
}

/* _Z17GL_OffsideTriggeri @002c4c5c : guarda: sem elenco não há nome para a mensagem
 * O trecho morto só roda se o histórico de posições for a própria bola_parada; são campos diferentes de tGame.
*/
void uvria_GL_OffsideTrigger(int numero)
{
    uvria_Ficha_12 *ficha = uvria_ficha_de(uvria_tGame.registro_lado, numero);
    if (uvria_GL_NewPlayMode(4, 1 - uvria_tGame.registro_lado, false) != 1) return;
    uvria_tGame.registro_numero = (uint8_t)numero;
    int distancia = uvria_tGame.ponto_impedimento.y - uvria_tGame.bola_no_impedimento[uvria_tGame.registro_lado].y;
    uvria_tGame.distancia_impedimento = distancia < 0 ? -distancia : distancia;
    const uvria_letra *aviso = uvria_FTSstring(1);
    uvria_CGameLoop_GameMessageSet(0, ficha ? ficha->nome_curto : NULL, aviso, -1, -1, true);

    uvria_tGame.bola_parada = uvria_tGame.historico_pos[uvria_tGame.registro_lado][numero];
    uvria_tGame.ultima_pos_falta = uvria_tGame.bola_parada;
    uvria_tGame.ponto_impedimento = uvria_tGame.bola_parada;
    uvria_Atleta_12 *atleta = uvria_tGame.jogadores[uvria_tGame.registro_lado][numero];
    const uvria_Atleta_12 *bandeira = uvria_tGame.oficiais[atleta->posicao.y > 0 ? 1 : 0];
    uvria_CPlayer_SetRot(atleta, uvria_XMATH_ArcTan(atleta->posicao.y - bandeira->posicao.y, bandeira->posicao.x - atleta->posicao.x), false);
    uvria_CPlayer_SetReaction(uvria_tGame.jogadores[uvria_tGame.registro_lado][numero], 3, -1, 0);
    ++uvria_STAT_tTeamStats[uvria_tGame.registro_lado].numeros[UVRIA_TIME_IMPEDIMENTOS_12];
    uvria_conta_do_atleta(uvria_tGame.registro_lado, ficha, UVRIA_ATLETA_IMPEDIMENTOS_12);

    uvria_tGame.direto = 0;
    uvria_tGame.lado = 1 - uvria_tGame.registro_lado;
    uvria_tGame.falta_pos = uvria_tGame.bola_parada;
    uvria_tGame.falta_adversario = uvria_tGame.ultimo_adversario;
    uvria_tGame.falta_lado = uvria_tGame.registro_lado;
    uvria_tGame.marcou = 0;
    uvria_tGame.replay_falta = 0;
    uvria_tGame.forcar_falta = 0;
    uvria_tGame.falta_indireta = 1;
    int cobrador = uvria_tGame.marcado[uvria_tGame.lado];
    while (cobrador == 0 || uvria_tGame.jogadores[uvria_tGame.lado][cobrador]->expulso) cobrador = (cobrador + 1) % 11;
    uvria_tGame.numero = cobrador;
    uvria_tGame.efeito = 0;
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12) uvria_SNDGAME_PlaySFX(0x17, false);
    int lado = uvria_tGame.registro_lado;
    uvria_COMM_PlayCommentary((1 - lado * 2) * uvria_tGame.dist_linha[lado][numero] > 0x10000 ? 0x6d : 0x6c, 0x46, -1, false);
}

/* Algum colega, fora o próprio, já levou vermelho? */
static bool uvria_outro_expulso(const uvria_Ficha_12 *elenco, int numero)
{
    for (int k = 0; k < 11; k++)
        if (k != numero && elenco[k].cartao > 1) return true;
    return false;
}
static void uvria_conta_amarelo(int lado, uvria_Ficha_12 *ficha)
{
    ++uvria_STAT_tTeamStats[lado].numeros[UVRIA_TIME_AMARELOS_12];
    uvria_conta_do_atleta(lado, ficha, UVRIA_ATLETA_AMARELOS_12);
}
/* _Z20GL_BookingCardPlayerii @002bfff8 : devolve se o time já tinha outro expulso. guarda: ficha ausente
 * O trecho morto pede número acima de 10, que não existe em campo.
*/
bool uvria_GL_BookingCardPlayer(int lado, int numero)
{
    uvria_Ficha_12 *ficha = uvria_ficha_de(lado, numero);
    if (!ficha) return false;
    if (ficha->cartao == 0 && uvria_tGame.cartao < 0x10) {
        const uvria_EstatTime_12 *t = uvria_STAT_tTeamStats;
        if (t[0].numeros[UVRIA_TIME_AMARELOS_12] + t[0].numeros[UVRIA_TIME_VERMELHOS_12] + t[1].numeros[UVRIA_TIME_AMARELOS_12] + t[1].numeros[UVRIA_TIME_VERMELHOS_12] == 0)
            uvria_COMM_PlayCommentary(9, 0x40, -1, false);
        int id = ficha->id;
        const uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeam_GetTeamMan(&uvria_tGame.times[lado]), id);
        if (estado) {
            uvria_SuspensaoTime_12 *regra = uvria_CSeason_GetSuspensionInfo();
            int amarelos = estado->amarelos[uvria_CSeason_GetTeamManTournamentIndex()] + 1;
            if (amarelos >= uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(regra)) uvria_COMM_PlayCommentary(10, 0x40, -1, false);
        }
        uvria_conta_amarelo(lado, ficha);
        ficha->cartao = 1;
        uvria_tGame.mudou = 1;
        return false;
    }
    ficha->cartao = 2;
    bool outro = uvria_outro_expulso(uvria_tGame.times[lado].elenco, numero);
    ++uvria_STAT_tTeamStats[lado].numeros[UVRIA_TIME_VERMELHOS_12];
    uvria_conta_do_atleta(lado, ficha, UVRIA_ATLETA_VERMELHOS_12);
    if (uvria_tGame.cartao >= 0x10) {
        uvria_tGame.cartao_direto = 1;
    } else {
        uvria_tGame.cartao_direto = 0;
        uvria_conta_amarelo(lado, ficha);
    }
    return outro;
}

/* Os dois cobradores da saída: os de maior número ainda em campo. */
typedef struct { int primeiro, segundo; } uvria_ParDaSaida_12;
static uvria_ParDaSaida_12 uvria_saida_cobradores(int lado)
{
    const uvria_Ficha_12 *elenco = uvria_tGame.times[lado].elenco;
    int achados = 0, quem[2] = { 0, 0 };        /* guarda: com menos de dois aptos a original usa números sem valor */
    for (int k = 10; elenco && k >= 0 && achados < 2; k--)
        if (elenco[k].cartao <= 1 && !uvria_tGame.jogadores[lado][k]->expulso) quem[achados++] = k;
    return (uvria_ParDaSaida_12){ quem[0], quem[1] };
}
/* _Z21GL_KickOffMovePlayersv @002d5410 : guarda: ver uvria_saida_cobradores
*/
void uvria_GL_KickOffMovePlayers(void)
{
    int sentido = 1 - uvria_tGame.lado * 2;
    uvria_AITEAM_ProcessBehaviour(false);
    uvria_ParDaSaida_12 par = uvria_saida_cobradores(uvria_tGame.lado);
    int cobradores[2] = { par.primeiro, par.segundo };
    for (int i = 0; i < 2; i++) {
        uvria_Atleta_12 *j = uvria_tGame.jogadores[uvria_tGame.lado][cobradores[i]];
        uvria_TPoint lugar = i ? (uvria_TPoint){ -0xc000, sentido * 0x800 } : (uvria_TPoint){ 0x4000, sentido * -0x1000 };
        uvria_CPlayer_SetMoveDest_ponto(j, lugar);
        uvria_CPlayer_SetUrgency(j, 0x800);
        uvria_CPlayer_SetPosDest(j);
        uvria_CPlayer_SetRot_ponto(j, (uvria_TPoint){ uvria_cBall.posicao.x, uvria_cBall.posicao.y }, true);
        uvria_CPlayer_Stop(j, j->rot);
    }
    uvria_tGame.numero = cobradores[0];
    uvria_LOG_SetPieceCheckControl();
    int controles = uvria_tGame.grupos[uvria_tGame.lado].total;
    uvria_GC_SelectPlayerControlSetToPlayer(2, true, uvria_tGame.grupos[uvria_tGame.lado].lista[0], cobradores[0]);
    if (controles >= 2) uvria_GC_SelectPlayerControlSetToPlayer(2, true, uvria_tGame.grupos[uvria_tGame.lado].lista[1], cobradores[1]);
    uvria_CPlayerManager_AvoidPlayers();
    int outro = 1 - uvria_tGame.lado;
    for (int k = 0; k < 11; k++) {
        uvria_Atleta_12 *j = uvria_tGame.jogadores[outro][k];
        if (j->tempo_bola >> 15 <= 10) uvria_CPlayer_CheckAvoid(j, (uvria_TPoint *)&uvria_cBall.posicao, 0x50000, 0x1000);
    }
}

/* O toque só vale com a bola em jogo ou na cobrança já liberada. */
static bool uvria_toque_vale(void)
{
    int modo = uvria_tGame.modo;
    if ((modo >= 2 && modo <= 8) || modo == 15) return uvria_tGame.fase == 2;
    return modo == UVRIA_JOGO_ABERTO_12 && uvria_tGame.fase != 2;
}
/* O rival que estava com a bola a perdeu neste toque? */
static void uvria_toque_confere_desarme(uvria_Atleta_12 *rival, const uvria_Atleta_12 *atleta, int lado, int numero)
{
    int outro = 1 - lado;
    bool dele = uvria_tGame.lado_toque == outro && uvria_tGame.numero_toque == rival->numero;
    if (!rival->posse && !(uvria_tGame.tipo_toque == 8 && dele)) return;
    if (rival->tempo_bola >> 16 != 0 || atleta->estado == 7 || atleta->estado == 11 || atleta->estado == 13) return;
    if (uvria_tGame.numero_penultimo == numero && uvria_tGame.lado_penultimo == lado && dele) return;
    uvria_ACT_TackleCheckPlayerDispossessed(rival);
}
static void uvria_toque_som(const uvria_Atleta_12 *atleta, int tipo)
{
    int som;
    if (tipo == 10 || uvria_tGame.posse < 11 || atleta->estado == 0x11) return;
    if (tipo != 8) som = uvria_tGame.comentario ? 0x1d : 0xb;
    else som = uvria_cBall.posicao.z > 0x8000 ? 0x12 : uvria_XSYS_Random(5) + 0xd;
    uvria_SNDGAME_PlaySFX(som, false);
}
/* Bola em outro pé: conta o toque e, se foi passe, quem recebeu. */
static void uvria_toque_troca_de_dono(int lado, int numero, bool intencional)
{
    if (intencional) uvria_tGame.trocas = 0;
    uvria_conta_do_atleta(lado, uvria_ficha_de(lado, (int8_t)numero), UVRIA_ATLETA_TOQUES_12);
    int ultimo = uvria_tGame.lado_ultimo;
    if (ultimo != -1 && (uint8_t)uvria_tGame.numero_toque != 0xff && uvria_tGame.lado_penultimo != -1 && ultimo != uvria_tGame.lado_penultimo)
        uvria_conta_do_atleta(ultimo, uvria_ficha_de(ultimo, uvria_tGame.numero_ultimo), UVRIA_ATLETA_PASSES_RECEBIDOS_12);
    if (intencional && uvria_tGame.toque_anterior <= 7 && uvria_tGame.toque_anterior != 0 && uvria_tGame.lado_penultimo == uvria_tGame.lado_toque) {
        if (uvria_tGame.numero_penultimo != uvria_tGame.numero_ultimo) uvria_tGame.parceiro = uvria_tGame.numero_penultimo;
    } else {
        uvria_tGame.parceiro = -1;
    }
}
/* _Z11GL_SetTouchiib9EKickTypePKc @00295f90 : guarda: ficha só com elenco carregado; o texto é só de depuração
*/
void uvria_GL_SetTouch(int lado, int numero, bool intencional, int tipo, const char *origem)
{
    (void)origem;
    int outro = 1 - lado;
    uvria_Atleta_12 *rival = uvria_tGame.jogadores[outro][uvria_tGame.marcado[outro]], *atleta = uvria_tGame.jogadores[lado][numero];
    if (!uvria_toque_vale()) return;
    uvria_tGame.tempo_equipe[lado] = 0;
    if (intencional) uvria_tGame.tempo_sem_bola[outro] = 0;
    uvria_toque_confere_desarme(rival, atleta, lado, numero);
    uvria_STAT_ShotEnd(!intencional);
    uvria_toque_som(atleta, tipo);

    const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(uvria_tGame.jogadores[lado][numero]);
    bool de_mao = uvria_tGame.modo != 3 && uvria_tGame.modo != 8 && tipo != 8 && (anim->marcas & 0x180) == 0;
    if (uvria_tGame.modo == UVRIA_JOGO_ABERTO_12 && (tipo == 1 || tipo == 8) && uvria_tGame.lado == lado && uvria_tGame.numero != numero) uvria_COMM_PlayPassReceived(lado, numero);

    bool mesmo = uvria_tGame.numero_ultimo == numero && (int8_t)uvria_tGame.lado_ultimo == lado;
    uvria_tGame.lado_penultimo = (int8_t)uvria_tGame.lado_ultimo;
    uvria_tGame.numero_penultimo = uvria_tGame.numero_ultimo;
    uvria_tGame.toque_anterior = uvria_tGame.tipo_toque;
    uvria_tGame.lado = lado;
    uvria_tGame.numero = numero;
    uvria_tGame.lado_ultimo = lado;
    uvria_tGame.tipo_toque = tipo;
    uvria_tGame.quadro_toque = uvria_tGame.quadro;
    uvria_tGame.numero_ultimo = (int8_t)numero;
    uvria_tGame.posse = 0;
    if (tipo <= 7 && tipo != 0) {
        uvria_tGame.ultima_jogada = tipo;
        uvria_tGame.lado_toque = lado;
        uvria_tGame.numero_toque = (int8_t)numero;
        uvria_tGame.pos_toque = (uvria_TPoint){ uvria_cBall.posicao.x, uvria_cBall.posicao.y };
        uvria_tGame.quadro_toque_pos = uvria_tGame.quadro;
        uvria_tGame.idade = 0;
    }
    if (!mesmo) uvria_toque_troca_de_dono(lado, numero, intencional);
    if (intencional) uvria_STAT_PassCheckEnd();

    if (intencional && !de_mao) {
        if (numero != 0 || uvria_tGame.tipo_toque == 10) uvria_tGame.lado_posse = lado;
    } else if (numero != 0 || uvria_tGame.lado_posse != lado) {
        uvria_tGame.lado_posse = -1;
    }
    if (uvria_tGame.lado_penultimo != uvria_tGame.lado_ultimo) uvria_tGame.reinicio[lado].toques_seguidos = 0;
    else if (uvria_tGame.toque_anterior <= 7 && uvria_tGame.toque_anterior != 0) ++uvria_tGame.reinicio[lado].toques_seguidos;
    uvria_GL_OffsideCheckKick(lado, numero);
    uvria_CBallProj_ClearProj(&uvria_cBallProj);
    uvria_GL_ClearDribblers();
    if (tipo == 8) atleta->posse = 1;
    uvria_GL_OffsideSetup(intencional ? lado : -1);
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12) uvria_tGame.linha_registrada[0] = uvria_cBall.posicao.y + (0x1b8000 - uvria_cBall.posicao.y) / 2;
    uvria_tGame.ultimo_contato = NULL;
}

static void uvria_cena(int tipo, void (*fim)(int), void (*processa)(uvria_CNISScene *, int))
{
    uvria_NIS_Start(tipo, fim, processa, -1, false, false);
}
static uvria_TPoint uvria_plano(const uvria_TPoint3D *p)
{
    return (uvria_TPoint){ p->x, p->y };
}
/* Por trás ou de lado? O infrator vinha na direção em que a vítima olha, mais longe da bola que ela, e a bola e a vítima ficavam para o mesmo lado. */
static bool uvria_falta_por_tras(const uvria_Atleta_12 *infrator, uvria_Atleta_12 *vitima, uvria_TPoint origem, uvria_TPoint alvo)
{
    int rumo = uvria_XMATH_ArcTan(origem.y - alvo.y, alvo.x - origem.x) + 0x2000;
    int giro = ((rumo - uvria_CPlayer_GetRotPoint_3d(vitima, uvria_cBall.posicao)) & 0x3fff) - 0x2000;
    if ((giro < 0 ? -giro : giro) > 0x554 || infrator->dist_bola <= vitima->dist_bola) return false;
    return (alvo.x - origem.x) / 1024 * ((vitima->posicao.x - origem.x) / 1024) + (alvo.y - origem.y) / 1024 * ((vitima->posicao.y - origem.y) / 1024) > 0;
}
/* Cobrança dentro da área: vira pênalti. */
static bool uvria_falta_na_area(uvria_TPoint local)
{
    if (local.x < -0xaffff || local.x > 0xaffff) return false;
    return uvria_tGame.lado == 1 ? local.y < -0x128000 : uvria_tGame.lado == 0 && local.y > 0x128000;
}
static void uvria_falta_da_cartao(int lado, int numero, bool grave)
{
    int outro = 1 - lado, pressao = uvria_tGame.pressao_final[outro];
    uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2) + 6);
    uvria_tGame.cartao = (int8_t)numero;
    int sorte = uvria_XSYS_Random(100);
    if ((grave || pressao > 0x800) && sorte <= 49) {
        const uvria_Ficha_12 *ficha = uvria_ficha_de(outro, uvria_tGame.cartao);    /* defeito da original: confere o cartão no time errado */
        if (ficha && ficha->cartao == 0) {
            uvria_tGame.cartao |= 0x10;
            if (!uvria_GL_BookingIsValid(lado, numero)) uvria_tGame.cartao &= 0xf;
        }
    }
    uvria_cena(2, uvria_FOUL_BookingCallback, uvria_NISCallback_BookingProcess);
    uvria_tGame.efeito = uvria_tGame.bola_parada.y > 0;
    uvria_tGame.bola_parada.y += uvria_tGame.bola_parada.y > 0 ? -0x28000 : 0x28000;
}
/* Sem cartão: quem já fez faltas demais leva bronca. */
static void uvria_falta_sem_cartao(void)
{
    uvria_Ficha_12 *ficha = uvria_ficha_de(uvria_tGame.falta_lado, uvria_tGame.falta_jogador);
    const uvria_EstatAtleta_12 *estat = uvria_STAT_GetPlayerStatPointer(uvria_tGame.infrator->time, ficha);
    int faltas = estat ? estat->numeros[UVRIA_ATLETA_FALTAS_12] : 0;
    if (uvria_XSYS_Random(3) <= faltas) {
        uvria_cena(3, uvria_FOUL_BookingCallback, NULL);
        uvria_tGame.forcar_falta = 1;
    }
    uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2) + 4);
    uvria_tGame.cartao = -1;
}
/* _Z10GL_SetFoulP7CPlayerS0_iii6TPoint @002c0f90 : guarda: ficha só com elenco carregado
*/
void uvria_GL_SetFoul(uvria_Atleta_12 *infrator, uvria_Atleta_12 *vitima, int lado, int numero, int adversario, uvria_TPoint local)
{
    int estado = infrator->estado, vantagem = uvria_tGame.vantagem, sorte = uvria_XSYS_Random(100), outro = 1 - lado;
    bool longe = false, por_tras = false, perto_do_gol = false, com_cartao = false;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12 || uvria_GL_NewPlayMode(4, outro, false) != 1) return;
    if (uvria_tGame.vantagem) uvria_CGameLoop_GameMessageClear();
    uvria_tGame.vantagem = 0;
    uvria_tGame.falta_jogador = (uint8_t)numero;
    uvria_tGame.falta_adversario = (uint8_t)adversario;
    uvria_tGame.infrator = infrator;
    uvria_tGame.marcou = 0;
    uvria_tGame.vitima = vitima;
    uvria_tGame.falta_lado = (uint8_t)lado;
    uvria_tGame.falta_pos = local;
    int do_goleiro = uvria_X_PLAYEROPPONENTDISTSQ(lado, numero, 0);
    if (do_goleiro < uvria_X_PLAYEROPPONENTDISTSQ(lado, numero, adversario)) vitima = uvria_tGame.jogadores[outro][0];
    if (vantagem) {
        uvria_tGame.replay_infrator = (uint8_t)numero;
        uvria_tGame.replay_vitima = (uint8_t)adversario;
    } else {
        bool carrinho = infrator->estado == 9 || infrator->estado == 10;
        uvria_TPoint origem = carrinho ? infrator->acao.origem : uvria_plano(&infrator->posicao);
        uvria_TPoint alvo = uvria_plano(carrinho ? &infrator->acao.ponto_defesa : &uvria_cBall.posicao);
        int da_bola = uvria_XMATH_DistanceSq(&local, (const uvria_TPoint *)&uvria_cBall.posicao);
        por_tras = uvria_falta_por_tras(infrator, vitima, origem, alvo);
        int chance = uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[lado] / 1024, 0x140, 0x640, 50, 100);
        perto_do_gol = uvria_XSYS_Random(100) > chance;
        uvria_tGame.replay_infrator = (uint8_t)numero;
        uvria_tGame.replay_vitima = (uint8_t)adversario;
        if (da_bola > 0x10000) {
            longe = true;
            uvria_COMM_PlayCommentary(13, 0x50, -1, false);
        } else if (por_tras || vitima->tempo_bola > 0x8000) {
            uvria_COMM_PlayCommentary(11, 0x50, -1, false);
        } else {
            uvria_COMM_PlayCommentary(uvria_tGame.distancia_gol[lado] >= 0xe0000 ? 2 : 1, 0x46, -1, false);
        }
    }
    uvria_tGame.lado = outro;
    uvria_tGame.numero = adversario;
    uvria_tGame.bola_parada = local;
    uvria_CReplay_SetInfoPos(0, uvria_plano(&uvria_tGame.jogadores[outro][adversario]->posicao));
    uvria_CReplay_SetInfoPos(1, uvria_plano(&uvria_cBall.posicao));
    uvria_CReplay_SetInfoPos(2, uvria_plano(&uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero]->velocidade));
    uvria_GL_FreeKickIsDirect(uvria_tGame.bola_parada);
    uvria_tGame.ultima_pos_falta = uvria_tGame.bola_parada;
    ++uvria_STAT_tTeamStats[uvria_tGame.lado ^ 1].numeros[UVRIA_TIME_FALTAS_12];
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12 && uvria_falta_na_area(local)) {
        uvria_cena(7, NULL, NULL);
        uvria_GL_NewPlayMode(5, uvria_tGame.lado, true);
        uvria_COMM_PlayCommentary(4, 0x4b, -1, false);
    }
    bool merece = estado == 9 && (longe || por_tras || perto_do_gol || sorte <= 24);
    if (!vantagem && merece && uvria_CMatchSetup_ms_tInfo.cartoes && uvria_GL_BookingIsValid(lado, numero)) {
        uvria_falta_da_cartao(lado, numero, por_tras);
        com_cartao = true;
    } else if (!vantagem) {
        uvria_falta_sem_cartao();
    }
    uvria_tGame.forcar_falta = com_cartao;
    uvria_tGame.replay_falta = 1;
    if (uvria_tGame.avisa_falta) uvria_tGame.avisa_falta(uvria_tGame.infrator->time, uvria_tGame.infrator->numero, uvria_tGame.vitima->numero);
    uvria_conta_do_atleta(uvria_tGame.infrator->time, uvria_ficha_de(uvria_tGame.falta_lado, uvria_tGame.falta_jogador), UVRIA_ATLETA_FALTAS_12);
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12) uvria_SNDGAME_PlaySFX(0x16, false);
}

/* Rotação de quem cobra na lateral em que a bola está. */
static int uvria_rot_para_o_campo(int x)
{
    return x < 0 ? 0x1000 : 0x3000;
}
static void uvria_bola_nas_maos(uvria_Atleta_12 *atleta)
{
    uvria_cBall.posicao = uvria_CAnimManager_GetHandsPosition(atleta, 3);
    uvria_CBall_Stop(&uvria_cBall);
}
static void uvria_lateral_escolhe(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12) uvria_TRAINING_GetMode();
    uvria_tGame.lado = uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12 ? 0 : uvria_tGame.lado_seguinte;
    if (uvria_XSYS_Random(100) <= 14) uvria_COMM_PlayCommentary(5, 0x46, -1, false);
    uvria_tGame.numero = uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(8, uvria_tGame.lado, -1);
    if (uvria_tGame.numero == 0)
        for (int k = 10; k > 0; k--)
            if (!uvria_tGame.jogadores[uvria_tGame.lado][k]->expulso) {
                uvria_tGame.numero = k;
                break;
            }
    uvria_tGame.bola_parada.y = uvria_cBall.posicao.y;
    uvria_tGame.bola_parada.x = uvria_cBall.posicao.x < 0 ? -0x129555 : 0x129555;
}
/* No treino sem cena no ar, a lateral reinicia o exercício. */
static bool uvria_lateral_volta_ao_treino(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12 || uvria_TRAINING_GetMode() == 4 || uvria_NIS_Active(true)) return false;
    bool depois_da_cena = uvria_NIS_eLastType == 16;
    if (!depois_da_cena && uvria_tGame.tempo <= 0x78) return true;
    uvria_TRAINING_bTrainingInitiated = false;
    uvria_TRAINING_bFaded = true;
    uvria_TRAINING_bForceFreeTraining = false;
    uvria_TRAINING_Init(false);
    if (depois_da_cena) uvria_NIS_eLastType = 5;
    return true;
}
static void uvria_lateral_busca_a_bola(void)
{
    if (uvria_lateral_volta_ao_treino()) return;
    uvria_AITEAM_ProcessBehaviour(false);
    uvria_Atleta_12 *atleta = uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    if (atleta->expulso) {
        uvria_GC_SelectPlayerReSelect(false, uvria_tGame.grupos[uvria_tGame.lado].lista[0]);
        uvria_tGame.numero = uvria_tGame.grupos[uvria_tGame.lado].lista[0]->numero;
    }
    uvria_CPlayer_SetMoveDest_ponto(atleta, uvria_plano(&uvria_cBall.posicao));
    if (!uvria_tGame.cobra_ja && uvria_tGame.tempo != 120 && (uvria_tGame.tempo <= 60 || atleta->dist_bola > 0x3c0)) return;
    uvria_tGame.cobra_ja = 0;
    uvria_cBall.posicao = (uvria_TPoint3D){ uvria_tGame.bola_parada.x, uvria_tGame.bola_parada.y, 0x1000 };
    uvria_CBall_Stop(&uvria_cBall);
    uvria_GL_NewPlayModeState(1);
    uvria_AIGAME_SetPlayersToZones(true);
    uvria_AIGAME_SetPlayersToZones(true);
    uvria_CPlayer_SetPos(atleta, uvria_tGame.bola_parada.x, uvria_tGame.bola_parada.y, atleta->posicao.z);
    uvria_CPlayer_NewPlayerStateGen(atleta, 8);
    atleta->passo = 0;
    uvria_CPlayer_SetRotExplicit(atleta, uvria_rot_para_o_campo(uvria_tGame.bola_parada.x));
    uvria_tGame.marcador_visivel = 1;
    uvria_LOG_SetPieceMarkerInit();
    uvria_GL_OfficialsSetup();
    uvria_GL_NewScene(false);
}
static void uvria_lateral_mira(uvria_Atleta_12 *atleta)
{
    if (uvria_tGame.entrou || atleta->estado != 8) {
        uvria_CPlayer_NewPlayerStateGen(atleta, 8);
        atleta->passo = 0;
        uvria_CPlayer_SetRotExplicit(atleta, uvria_rot_para_o_campo(uvria_cBall.posicao.x));
    }
    atleta->passo = 0;
    uvria_CPlayer_ClearBlend(atleta);
    uvria_CPlayer_SetRot(atleta, uvria_tGame.angulo_chute, false);
    uvria_LOG_SetPieceCheckControl();
    uvria_AITEAM_ProcessBehaviour(true);
    uvria_CPlayer_SetPos(atleta, uvria_tGame.bola_parada.x, uvria_tGame.bola_parada.y, atleta->posicao.z);
    atleta->posicao.x += uvria_cBall.posicao.x > 0 ? 0x2aaa : -0x2aaa;
    uvria_bola_nas_maos(atleta);
    uvria_GC_ThrowInControl();
}
static int uvria_modulo(int n)
{
    return n < 0 ? -n : n;
}
/* A bola sai das mãos com a força pedida, nunca parada na linha. */
static void uvria_lateral_solta(uvria_Atleta_12 *atleta)
{
    uvria_Controle_12 *controle = uvria_GC_GetPlayerControllerFromPlayer(atleta);
    if (!controle) {
        uvria_GC_SelectPlayerEnsurePlayerControlled(uvria_tGame.lado, uvria_tGame.numero);
        controle = uvria_GC_GetPlayerControllerFromPlayer(atleta);
    }
    uvria_CPlayerManager_SetPlayersWalking(false);
    if (!controle) return;
    uvria_cBall.velocidade = controle->jogador->acao.vel;
    if (uvria_modulo(uvria_cBall.velocidade.x) <= 0xa6d) uvria_cBall.velocidade.x = uvria_cBall.posicao.x < 0 ? 0x537 : -0x537;
    uvria_LOG_SetPieceFinish();
    uvria_tGame.tempo = 2000;
    int rapidez = uvria_XMATH_Mag3D(&uvria_cBall.velocidade);
    if (uvria_XSYS_Random(100) <= 14) {
        int para_dentro = uvria_modulo(uvria_cBall.velocidade.x), na_linha = uvria_modulo(uvria_cBall.velocidade.y);
        uvria_COMM_PlayCommentary(rapidez < 0x29b9 ? 0x95 : na_linha > para_dentro * 3 ? 0x93 : 0x94, 0x40, -1, false);
    }
    uvria_GC_ControllerZero(controle, false);
    uvria_CAnimManager_GetHandsPosition(atleta, 3);
}
/* Bola em campo: o jogo recomeça e o passe já tem dono. */
static void uvria_lateral_recomeca(uvria_Atleta_12 *atleta)
{
    uvria_CBallProj_EnsureProj(&uvria_cBallProj, 180);
    if (uvria_modulo(uvria_cBall.posicao.x) + 0x1000 >= 0x128000) {
        if (uvria_tGame.tempo >= 0x7ef) uvria_cBall.velocidade.x -= uvria_cBall.posicao.x / 4096;
        return;
    }
    uvria_GL_NewPlayMode(UVRIA_JOGO_ABERTO_12, uvria_tGame.lado, true);
    uvria_CPlayerManager_SetPlayersWalking(false);
    int lado = uvria_tGame.lado, receptor = (int8_t)atleta->acao.receptor;
    uvria_tGame.numero_toque = (int8_t)uvria_tGame.numero;
    uvria_tGame.lado_penultimo = (int8_t)lado;
    uvria_tGame.lado_toque = lado;
    uvria_tGame.lado_ultimo = lado;
    if (receptor < 0) {
        uvria_ACT_PassCancel();
    } else {
        uvria_Reinicio_12 *passe = &uvria_tGame.reinicio[lado];
        passe->ativo = 1;
        passe->numero = (int16_t)receptor;
        passe->pos = uvria_plano(&uvria_tGame.jogadores[lado][receptor]->posicao);
        passe->tempo = uvria_ACT_GetPassTimeFromDest(passe->pos);
        atleta->acao.receptor = 0xff;
    }
    uvria_CPassManager_AutoPassSetup(uvria_tGame.lado, uvria_tGame.numero);
}
static void uvria_lateral_arremessa(uvria_Atleta_12 *atleta)
{
    if (uvria_tGame.entrou) {
        uvria_GC_GetPlayerControllerFromPlayer(atleta);
        int forca = uvria_XMATH_Mag3D(&atleta->acao.vel);
        uvria_CPlayer_SetRot(atleta, uvria_tGame.angulo_chute, false);
        uvria_CPlayer_NewPlayerStateX(atleta, 8, -1, forca <= 0x2480 ? 0 : forca < 0x3426 ? 0x10 : 0x20);
        uvria_tGame.marcador_visivel = 0;
    }
    const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(atleta);
    uvria_tGame.marcador_visivel = 0;
    uvria_AITEAM_ProcessBehaviour(true);
    uvria_GC_ThrowInControl();
    if (uvria_cBall.velocidade.z < 0) uvria_cBall.velocidade.z = 0;
    if (uvria_tGame.tempo >= 2000) {
        uvria_lateral_recomeca(atleta);
    } else if (uvria_tGame.tempo < 1000) {
        if (atleta->passo + atleta->quadro < anim->quadro_acao) {
            uvria_CPlayer_SetRot(atleta, uvria_tGame.angulo_chute, false);
            uvria_bola_nas_maos(atleta);
        } else {
            uvria_lateral_solta(atleta);
        }
    }
}
/* _Z17GL_ThrowInProcessv @002d9de0 : guarda: se nem depois de escolher há controle, não arremessa
 * O trecho morto compara o ponto do passe com uma variável local: nunca são o mesmo.
*/
void uvria_GL_ThrowInProcess(void)
{
    if (uvria_tGame.fase == 0) {
        if (uvria_tGame.entrou) uvria_lateral_escolhe();
        uvria_lateral_busca_a_bola();
    } else if (uvria_tGame.fase == 1) {
        uvria_lateral_mira(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero]);
    } else if (uvria_tGame.fase == 2) {
        uvria_lateral_arremessa(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero]);
    }
}

static int uvria_saida_comentario(void)
{
    uvria_AgregadoPlacar_12 placar = { { 0, 0 } };
    if (uvria_tGame.prorrogacao) {
        if (uvria_tGame.periodo == 3) return 0xa3;
        if (uvria_tGame.periodo != 2) return 0;
        uvria_GL_CalculateAggScore(&placar);
        return placar.gols[0] == placar.gols[1] ? 0xa4 : placar.gols[0] > placar.gols[1] ? 0xa5 : 0;
    }
    if (uvria_tGame.periodo == 0) return 0xab;
    if (uvria_tGame.periodo != 1) return 0;
    uvria_GL_CalculateAggScore(&placar);
    int diferenca = uvria_modulo(placar.gols[0] - placar.gols[1]);
    if (diferenca == 0) return 0xa7;
    if (placar.gols[0] > 4 || placar.gols[1] > 4) return 0xa9;
    return diferenca < 2 ? 0xac : 0xa8;
}
/* Tutorial: a mensagem avança quando o controle pede. */
static void uvria_saida_mostra_dica(int mensagem, int fala)
{
    uvria_G_iTutorialMessageMode = mensagem;
    uvria_COMM_StopCommentary();
    uvria_COMM_PlayCommentary(fala, 0x40, -1, false);
}
static void uvria_saida_tutorial(void)
{
    if (uvria_CMatchSetup_ms_tInfo.tipo_jogo != 6) return;
    if (uvria_G_iTutorialMessageMode == 0) {
        bool clareando = false;
        bool escuro = uvria_GFXFADE_IsFadedOut();
        if (!escuro) clareando = uvria_GFXFADE_IsFadingIn();
        uvria_G_iTutorialMessageMode = !escuro && uvria_CMatchSetup_ms_tInfo.mudou_dificuldade[0] && !clareando ? 1 : 3;
    }
    if (!uvria_tGame.controles[0].avanca) return;
    int mensagem = uvria_G_iTutorialMessageMode;
    if (mensagem >= 1 && mensagem <= 16) {
        if (mensagem == 3 && uvria_MP_cMyProfile.tutorial_curto) {
            uvria_G_iTutorialMessageMode = 11;
            uvria_COMM_StopCommentary();
            uvria_SNDGAME_Commentary_SetEnabled(false);
        } else if (mensagem >= 3 && mensagem <= 9) {
            uvria_saida_mostra_dica(mensagem + 1, 0xca + mensagem - 3);
        } else if (mensagem == 10 || mensagem == 16) {
            uvria_G_iTutorialMessageMode = 17;
            uvria_CMatchSetup_ms_tInfo.tipo_jogo = 0;
            uvria_COMM_StopCommentary();
            uvria_SNDGAME_Commentary_SetEnabled(false);
        } else if (mensagem >= 11) {
            uvria_G_iTutorialMessageMode = mensagem + 1;
        }
        uvria_SNDFE_PlaySFX(0, 1.0f);
    }
    if (uvria_G_iTutorialMessageMode >= 17) {
        uvria_SYSCORE_SetTutorialPlayed();
        uvria_GL_NewPlayModeState(1);
    }
    uvria_tGame.controles[0].avanca = 0;
}
static bool uvria_mudou_dificuldade(void)
{
    return uvria_CMatchSetup_ms_tInfo.mudou_dificuldade[0] || uvria_CMatchSetup_ms_tInfo.mudou_dificuldade[1];
}
/* Depois de um gol a favor, com cena guardada, a saída espera a comemoração. */
static bool uvria_saida_tem_cena(void)
{
    return uvria_tGame.modo != 6 && !uvria_tGame.gol_contra && uvria_tGame.cena_pendente >= 1;
}
static void uvria_saida_arruma(void)
{
    uvria_tGame.lado = uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12 ? 0 : uvria_tGame.lado_seguinte;
    uvria_CBall_Stop(&uvria_cBall);
    if (uvria_tGame.entrou) {
        if (uvria_tGame.modo == 6) uvria_SNDGAME_Crowd_PlayReaction(0);
        if (uvria_tGame.modo == 15) {
            uvria_GL_GoallyReset();
            uvria_GL_KickOffSetPlayers();
            uvria_COMM_PlayScore(1 - uvria_tGame.lado);
        }
        uvria_CPlayerManager_ResetSprintRate();
    }
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12 || uvria_CMatchSetup_ms_tInfo.tipo_jogo != 6 || uvria_mudou_dificuldade()) uvria_GC_ControllerZeroAll(true);
    uvria_GL_KickOffMovePlayers();
    if (uvria_tGame.tempo == 10) uvria_GC_SelectPlayerNewScene();
    bool livre = !uvria_NIS_Active(false);
    if (uvria_tGame.tempo == 90 && livre) {
        if (uvria_saida_tem_cena()) {
            uvria_cena(12, NULL, NULL);
            if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12 && uvria_tGame.modo == 15) uvria_SNDGAME_Crowd_PlayReaction(15);
        }
    } else if (uvria_tGame.tempo > 90 && !uvria_CMatchSetup_InTrainingMessageBoxFlow() && !uvria_mudou_dificuldade()) {
        if (uvria_saida_tem_cena()) uvria_GL_KickOffSetPlayers();
        uvria_GL_NewPlayModeState(1);
    }
    if (!uvria_NIS_Active(false)) {
        if (uvria_CMatchSetup_ms_tInfo.mudou_dificuldade[0]) uvria_G_iTutorialMessageMode = 1;
        else if (uvria_CMatchSetup_ms_tInfo.mudou_dificuldade[1]) uvria_G_iTutorialMessageMode = 2;
    }
    uvria_saida_tutorial();
}
static void uvria_saida_espera_o_toque(void)
{
    if (uvria_tGame.entrou) uvria_CReplay_Reset(false);
    uvria_PM_KickOffCPUAITake();
    uvria_tGame.comando_a = 0;
    uvria_cBall.posicao.x = uvria_cBall.posicao.y = 0;
    uvria_cBall.velocidade.z = 0;
    uvria_GL_KickOffMovePlayers();
    if (uvria_tGame.tempo < 15 || (uvria_tGame.tempo < 240 && !uvria_tGame.grupos[uvria_tGame.lado].lista[0]->botoes[1].ativo)) return;
    if (uvria_tGame.modo == 6) {
        int fala = uvria_saida_comentario();
        if (fala) uvria_COMM_PlayCommentary(fala, 0x40, -1, false);
    }
    uvria_GL_NewPlayModeState(2);
}
static void uvria_saida_prepara_chute(uvria_Atleta_12 *atleta)
{
    uvria_GL_ResetPlayers(false);
    int lado = uvria_tGame.lado;
    uvria_ParDaSaida_12 par = uvria_saida_cobradores(lado);
    uvria_tGame.reinicio[lado].numero = (int16_t)(uvria_tGame.numero == par.primeiro ? par.segundo : par.primeiro);
    uvria_tGame.reinicio[lado].ativo = 1;
    atleta->acao.vel = (uvria_TPoint3D){ -0x1000, (1 - lado * 2) * 0x200, 300 };
    atleta->estado = 13;
    uvria_CPlayer_SetAnim(atleta, 0x99);
    uvria_TActionSetup preparo;
    preparo.a = uvria_CPlayer_GetActionTime(atleta);
    preparo.b = 0;
    preparo.destino = uvria_cBall.posicao;
    preparo.desconhecido_0 = 0x99;
    preparo.rot = atleta->rot;
    preparo.velocidade = uvria_g_vZero3;
    uvria_CPlayer_ActionTendSetup(atleta, &preparo, 2);
    uvria_tGame.tempo = 150 - uvria_CPlayer_GetActionTime(atleta);
}
static void uvria_saida_chuta(void)
{
    uvria_ParDaSaida_12 par = uvria_saida_cobradores(uvria_tGame.lado);
    uvria_cBall.velocidade = (uvria_TPoint3D){ -0xa6e, (1 - uvria_tGame.lado * 2) * 0x321, 0x10b };
    uvria_tGame.pontape = 1;
    uvria_cBall.rapidez_plana = uvria_XMATH_Mag3D(&uvria_cBall.velocidade);
    int lado = uvria_tGame.lado;
    uvria_Reinicio_12 *passe = &uvria_tGame.reinicio[lado];
    passe->numero = (int16_t)(uvria_tGame.marcado[lado] == par.primeiro ? par.segundo : par.primeiro);
    passe->pos = uvria_plano(&uvria_tGame.jogadores[lado][passe->numero]->posicao);
    passe->tempo = 30;
    uvria_tGame.tempo_d = 30;
    passe->ativo = 1;
    passe->rapidez = 0x2400;
    uvria_tGame.tempo_drible = 0;
    uvria_tGame.intervalo_drible = 0x200;
    uvria_tGame.posse = 0;
    uvria_GL_NewPlayMode(UVRIA_JOGO_ABERTO_12, uvria_tGame.lado, true);
    uvria_tGame.fase = 1;
    uvria_tGame.reacao = 210;
    uvria_tGame.aleatorio = uvria_XSYS_Random(10) + 10;
    uvria_GC_ControllerZero(uvria_tGame.grupos[uvria_tGame.lado].lista[0], false);
    lado = uvria_tGame.lado;
    if (!uvria_GC_PlayerIsControlled(lado, uvria_tGame.reinicio[lado].numero))
        uvria_GC_SelectPlayerControlSetToPlayer(1, true, uvria_tGame.grupos[uvria_tGame.lado].lista[0], uvria_tGame.reinicio[uvria_tGame.lado].numero);
}
static void uvria_saida_em_andamento(void)
{
    uvria_CReplay_s_bRecordReplay = true;
    if (uvria_tGame.entrou && uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12) uvria_SNDGAME_PlaySFX(0x16, false);
    uvria_Atleta_12 *atleta = uvria_tGame.pressao[uvria_tGame.lado];
    uvria_CPlayer_SetMoveDest_ponto(atleta, uvria_plano(&uvria_cBall.posicao));
    uvria_CBall_Stop(&uvria_cBall);
    if (uvria_tGame.tempo >= 100) {
        uvria_CPlayer_SetRot(atleta, 0x3000, false);
        if (uvria_tGame.tempo >= 150) uvria_saida_chuta();
    } else if (atleta->dist_bola >> 8 <= 0x18) {
        uvria_saida_prepara_chute(atleta);
    }
}
/* _Z17GL_KickOffProcessv @002d5920 : guarda: ver uvria_saida_cobradores
 * O trecho morto compara o ponto do passe com uma variável local: nunca são o mesmo.
*/
void uvria_GL_KickOffProcess(void)
{
    uvria_CReplay_s_bRecordReplay = false;
    if (uvria_tGame.fase == 0) uvria_saida_arruma();
    else if (uvria_tGame.fase == 1) uvria_saida_espera_o_toque();
    else if (uvria_tGame.fase == 2) uvria_saida_em_andamento();
}

static void uvria_jogo_corre(void)
{
    uvria_AITEAM_ProcessBehaviour(true);
    uvria_GC_OpenPlayControl();
    if (!uvria_tGame.selecao && !uvria_tGame.disputa) uvria_CPassManager_AutoPassProcess();
    uvria_GL_OffsideUpdate();
    uvria_COUNTER_UpdateGenericCounters();
    uvria_LOG_SetPieceCheckPlayerAllowedToTouchBall();
    int lado = uvria_tGame.caido_lado, numero = uvria_tGame.caido_numero;
    if (numero >= 0 && numero <= 10 && (lado == 0 || lado == 1)) {      /* guarda: a original aceita o número 11, que não existe */
        int estado = uvria_tGame.jogadores[lado][numero]->estado;
        if (estado != 9 && estado != 10) uvria_tGame.caido_lado = uvria_tGame.caido_numero = -1;
    }
    uvria_CGameFeats_ProcessOpenPlayFeats(uvria_CMatchSetup_ms_tInfo.feitos);
    uvria_GL_PossessionCheck();
}
/* Tamanho da comemoração, pelo que o gol valeu. */
static int uvria_gol_efeito(int lado, bool no_fim)
{
    int dif = uvria_tGame.placar[lado] - uvria_tGame.placar[lado ^ 1];
    if (dif >= 1 ? no_fim || dif == 2 : dif == 0 && uvria_STAT_tTeamStats[lado ^ 1].numeros[UVRIA_TIME_REACAO_12] >= 2) return uvria_XSYS_Random(2) ? 3 : 5;
    if (dif < 0) return 6;
    if (dif >= 1 && !uvria_XSYS_Random(2)) return 0;
    return uvria_XSYS_Random(2) ? 2 : 4;
}
static int uvria_gol_comentario(bool no_fim, bool driblou)
{
    const uint8_t *placar = uvria_tGame.placar;
    int lado = uvria_tGame.gol_lado;
    if (uvria_tGame.gol_contra) return 0x3e;
    if (no_fim) {
        if (placar[0] == placar[1]) return 0x3c;
        if (placar[lado] == placar[1 - lado] + 1) return 0x3d;
    }
    const uvria_Ficha_12 *ficha = uvria_ficha_de(lado, uvria_tGame.gol_numero);
    if (ficha && ficha->gols == 3 && !uvria_tGame.disputa) return 0x3a;
    if (driblou) return 0x3b;
    if (uvria_tGame.quadro_toque_pos - uvria_tGame.quadro <= 0x77 && uvria_XMATH_DistanceSq(&uvria_tGame.pos_toque, (const uvria_TPoint *)&uvria_cBall.posicao) > 0x64000) return 0x39;
    return placar[0] == placar[1] ? 0x37 : 0x38;
}
/* O autor corre para a bandeira, a torcida e o narrador reagem. */
static void uvria_gol_comemora(void)
{
    uvria_CGfxEnv_InitCameraFlashes();
    const uvria_Atleta_12 *autor = uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.gol_numero];
    uvria_tGame.bola_parada.x = (autor->posicao.x * 3 + uvria_XSYS_Random(0x1b0000)) / 4;
    int y = autor->posicao.y, sorte = uvria_XSYS_Random(0x14a000);
    uvria_tGame.bola_parada.y = (y * 3 - (uvria_tGame.lado * 2 - 1) * sorte) / 4;
    int lado = uvria_tGame.lado = uvria_tGame.gol_lado;
    bool driblou = uvria_tGame.drible_numero == uvria_tGame.gol_numero && uvria_tGame.drible_time == lado && uvria_tGame.drible_inicio.y * (1 - lado * 2) < 0;
    bool no_fim = uvria_tGame.minuto > (uvria_tGame.prorrogacao ? 0x70 : 0x50);
    uvria_tGame.efeito = uvria_gol_efeito(lado, no_fim);
    int fala = 0x7f;
    if (!uvria_tGame.selecao) fala = uvria_gol_comentario(no_fim, driblou);
    else if (uvria_tGame.disputa && uvria_GL_ShootoutCheckFinished()) return;
    uvria_COMM_PlayCommentary(fala, 0x50, -1, false);
}
static void uvria_gol_conta(void)
{
    int autor = uvria_tGame.lado ^ uvria_tGame.gol_contra;
    uvria_STAT_IncGoal(autor, uvria_ficha_de(autor, uvria_tGame.gol_numero), uvria_tGame.gol_contra, uvria_tGame.selecao, uvria_tGame.comentario, uvria_tGame.gol_de_fora, uvria_tGame.minuto);
    int passou = uvria_tGame.parceiro;
    if (passou != -1 && passou != uvria_tGame.gol_numero && !uvria_tGame.gol_contra && uvria_tGame.tempo_d < 240) {
        uvria_Ficha_12 *ficha = uvria_ficha_de(autor, passou);
        uvria_conta_do_atleta(autor, ficha, UVRIA_ATLETA_ASSISTENCIAS_12);
        if (ficha) ++ficha->assistencias;       /* guarda: a original soma mesmo sem ficha */
    }
    uvria_CGameFeats_ProcessGoalFeats(uvria_CMatchSetup_ms_tInfo.feitos);
    uvria_CGameFeats_ProcessGoalFlurryEvents(uvria_CMatchSetup_ms_tInfo.feitos);
}
/* Replay guardado e todos de volta para a saída. */
static void uvria_gol_recomeca(void)
{
    if (!uvria_tGame.disputa) uvria_tGame.selecao = 0;
    if (!uvria_CReplay_s_bAutoReplayDone && !uvria_tGame.disputa && uvria_CMatchSetup_ms_tInfo.modo != UVRIA_TREINO_12) {
        uvria_CReplay_SetType(5);
        uvria_CReplay_SetInfoPos(0, uvria_plano(&uvria_tGame.jogadores[uvria_tGame.gol_lado][uvria_tGame.gol_numero]->posicao));
    }
    uvria_tGame.lado = 1 - uvria_tGame.gol_lado;
    int melhor = uvria_tGame.placar[uvria_tGame.gol_lado] == 1 ? 110 : 100;
    uvria_CHighlight_QSave(melhor + uvria_XSYS_Random(5));
    if (uvria_tGame.disputa) return;
    uvria_tGame.comando_a = 0;
    for (int k = 0; k < 11; k++) {
        uvria_Atleta_12 *j = uvria_tGame.jogadores[uvria_tGame.gol_lado][k];
        if (j->estado != 15) uvria_CPlayer_SetStateStand(j, false);
    }
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12 && uvria_tGame.lado == 1) {
        uvria_GL_NewPlayMode(7, uvria_tGame.gol_lado, false);
        return;
    }
    uvria_GL_NewPlayMode(15, 1 - uvria_tGame.gol_lado, true);
    uvria_GL_GoallyReset();
    uvria_cBall.posicao.x = uvria_cBall.posicao.y = 0;
    uvria_GL_KickOffSetPlayers();
    uvria_GL_OfficialsSetup();
}
static void uvria_gol(void)
{
    uvria_tGame.comando_a = uvria_tGame.comando_b = 1;
    uvria_GL_ClearFoulAdvantage(false);
    if (uvria_tGame.entrou) uvria_gol_comemora();
    if (uvria_tGame.entrou && !uvria_tGame.disputa && uvria_CMatchSetup_ms_tInfo.modo != 12 && !uvria_NIS_Active(false)) {
        if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12) {
            if ((uvria_TRAINING_GetMode() & ~1) == 4 || uvria_tGame.gol_lado != 0) return;
        } else {
            uvria_gol_conta();
        }
        uvria_cena(5, NULL, NULL);
        return;
    }
    if (uvria_tGame.tempo > 60) uvria_CReplay_s_bRecordReplay = false;
    uvria_CReplay_SetInfoPos(1, uvria_plano(&uvria_cBall.posicao));
    uvria_CReplay_SetInfoPos(2, uvria_tGame.pos_toque);
    if (uvria_NIS_Active(true) || uvria_CMatchSetup_ms_tInfo.modo == 12) return;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_TREINO_12) {
        uvria_TRAINING_Init(false);
        uvria_tGame.comando_a = 0;
        return;
    }
    uvria_gol_recomeca();
}
/* _Z18GL_OpenPlayProcessv @002d75f4 : guarda: assistência só com ficha
 * O trecho morto é o recomeço do treino: com modo 7 a função já saiu antes, e nada no caminho muda o modo.
*/
void uvria_GL_OpenPlayProcess(void)
{
    if (uvria_tGame.fase == 0) uvria_tGame.fase = 1;
    if (uvria_tGame.fase == 1) uvria_jogo_corre();
    else if (uvria_tGame.fase == 2) uvria_gol();
}

enum { UVRIA_FIM_TEMPO_12 = 9, UVRIA_FIM_PARTIDA_12 = 10, UVRIA_SAIDA_12 = 6, UVRIA_DISPUTA_12 = 14, UVRIA_FINAL_12 = 3, UVRIA_NENHUM_ATLETA_12 = 11 };
UVRIA_JOGO(_ZN9CGameLoop5PauseEi10EPauseTypeb) extern void uvria_CGameLoop_Pause(int jogador, int tipo, bool narracao);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_12 *perfil);

/* As duas equipes voltam ao túnel, em fila. */
static void uvria_fila_para_o_tunel(void)
{
    for (int t = 0; t < 2; t++)
        for (int k = 0; k < 11; k++) {
            int y = 0x80000 - 0x8000 * k;
            uvria_TPoint tunel = { -0x198000, t == 0 ? -y : y };
            uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[t][k], tunel);
        }
}

static int uvria_soma_do_placar(void)
{
    return uvria_tGame.placar[0] + uvria_tGame.placar[1];
}

/* A frase do narrador ao apito, conforme o placar e o que aconteceu. */
static void uvria_narra_fim_normal(void)
{
    uvria_AgregadoPlacar_12 soma = { { 0, 0 } };
    int frase;
    uvria_GL_CalculateAggScore(&soma);
    if (soma.gols[0] == soma.gols[1] && uvria_CMatchSetup_ms_tInfo.tem_prorrogacao != 0) frase = 0x9a;
    else frase = uvria_soma_do_placar() >= 5 ? 0x98 : uvria_soma_do_placar() == 0 ? 0x97 : 0x99;
    uvria_COMM_PlayCommentary(frase, 0x64, -1, false);
}

static void uvria_narra_intervalo(void)
{
    int amarelos = 0, vermelhos = 0, frase;
    bool contra = false;
    for (int t = 0; t < 2; t++)
        for (int k = 0; k < uvria_tGame.times[t].total_jogadores; k++) {
            uvria_HoraDoGol_12 gols[64] = { { { 0 }, 0, { 0 } } };
            int total = 0;
            uvria_Ficha_12 *ficha = &uvria_tGame.times[t].elenco[k];
            uvria_STAT_GetGoalTimes(t, ficha, &total, gols);
            for (int i = 0; i < total && i < 64; i++) contra |= gols[i].contra != 0;
            if (ficha->cartao == 1) amarelos++;
            else if (ficha->cartao == 2) vermelhos++;
        }
    if (uvria_soma_do_placar() > 4) frase = 0x9e;
    else if (uvria_soma_do_placar() >= 3) frase = 0x9d;
    else if (vermelhos == 1) frase = 0xa0;
    else if (amarelos >= 5) frase = 0xa1;
    else if (contra) frase = 0x9f;
    else frase = uvria_soma_do_placar() != 0 ? 0x9b : 0x9c;
    uvria_COMM_PlayCommentary(frase, 0x64, -1, false);
}

static void uvria_narra_fim_prorrogacao(void)
{
    bool penaltis = !uvria_CMatchSetup_ms_tInfo.vale_gol_fora
        || uvria_tGame.placar[uvria_tGame.vez ^ 1] == uvria_CMatchSetup_ms_tInfo.gols_fora_ida;
    int frase;
    if (uvria_CMatchSetup_IsAnyTournMode() && uvria_CMatchSetup_ms_tInfo.tipo_jogo == UVRIA_FINAL_12) return;
    if (penaltis) frase = 0x96;
    else frase = uvria_soma_do_placar() >= 5 ? 0x98 : uvria_soma_do_placar() > 1 ? 0x99 : 0x97;
    uvria_COMM_PlayCommentary(frase, 0x64, -1, false);
}

static void uvria_mensagem_fim(int tipo, int texto, int torcida)
{
    uvria_CGameLoop_GameMessageSet(tipo, uvria_FTSstring(texto), NULL, -1, -1, false);
    if (torcida >= 0) uvria_SNDGAME_Crowd_PlayReaction(torcida);
}

static void uvria_apito_final(void)
{
    bool empate = uvria_tGame.placar[0] == uvria_tGame.placar[1];
    if (uvria_tGame.modo != UVRIA_FIM_PARTIDA_12) {
        uvria_SNDGAME_PlaySFX(0x17, false);
        if (uvria_tGame.prorrogacao) uvria_mensagem_fim(4, 6, 8);
        else uvria_mensagem_fim(1, 4, 8);
        return;
    }
    if (!uvria_tGame.encerrar && !uvria_tGame.disputa) uvria_SNDGAME_PlaySFX(0x17, false);
    if (uvria_tGame.encerrar == 2) uvria_mensagem_fim(7, 0x288, -1);
    else if (uvria_tGame.disputa) return;
    else if (uvria_tGame.prorrogacao) uvria_mensagem_fim(6, 7, 8);
    else uvria_mensagem_fim(2, 5, empate ? 8 : 0xe);
}

static void uvria_guarda_placar_do_tempo(void)
{
    int qual;
    if (!uvria_tGame.prorrogacao && uvria_tGame.periodo <= 1) qual = uvria_tGame.periodo;
    else if (uvria_tGame.prorrogacao && uvria_tGame.periodo == 3) qual = 2;
    else return;
    uvria_tGame.placar_extra[qual][0] = uvria_tGame.placar[0];
    uvria_tGame.placar_extra[qual][1] = uvria_tGame.placar[1];
}

/* O time do usuário vira campeão com o placar desta partida? Simula a rodada na tabela e desfaz. */
static bool uvria_titulo_sai_agora(void)
{
    uvria_Tabela_12 *tabela = uvria_gols_stat.tabela, antes;
    uvria_Rodada_12 *rodada = uvria_gols_stat.rodada;
    uint8_t gols[256];
    bool ja = uvria_CLeagueTable_HasTeamAlreadyWon(tabela, uvria_CSeason_GetUserTeamID(), uvria_gols_stat.jogos), ganhou;
    uvria_CLeagueTable_cria(&antes);
    antes.total_linhas = tabela->total_linhas;
    antes.total_ordem = tabela->total_ordem;
    antes.linhas = uvria_novo_vetor(tabela->total_linhas * sizeof(uvria_TLeagueTableEntry), 0, 0);
    for (int i = 0; i < tabela->total_linhas; i++) antes.linhas[i] = tabela->linhas[i];
    antes.ordem = uvria_novo_vetor(tabela->total_ordem, 0, 0);
    for (int i = 0; i < tabela->total_ordem; i++) antes.ordem[i] = tabela->ordem[i];
    antes.desconhecido_c = tabela->desconhecido_c;
    for (int i = 0; i < rodada->total; i++) {
        gols[i] = rodada->gols[i];
        if (rodada->times[i] == uvria_tGame.times[0].id) rodada->gols[i] = uvria_tGame.placar[0];
        else if (rodada->times[i] == uvria_tGame.times[1].id) rodada->gols[i] = uvria_tGame.placar[1];
    }
    uvria_CLeagueTable_Update(tabela, rodada);
    ganhou = uvria_CLeagueTable_HasTeamAlreadyWon(tabela, uvria_CSeason_GetUserTeamID(), uvria_gols_stat.jogos);
    tabela->total_linhas = antes.total_linhas;
    tabela->total_ordem = antes.total_ordem;
    for (int i = 0; i < tabela->total_linhas; i++) tabela->linhas[i] = antes.linhas[i];
    for (int i = 0; i < tabela->total_ordem; i++) tabela->ordem[i] = antes.ordem[i];
    tabela->desconhecido_c = antes.desconhecido_c;
    for (int i = 0; i < rodada->total; i++) rodada->gols[i] = gols[i];
    uvria_CLeagueTable_destroi(&antes);
    return !ja && ganhou;
}

/* O apito acabou de soar: som, frase, mensagem e o placar guardado. */
static void uvria_anuncia_fim(void)
{
    uvria_tGame.pontape = 0;
    if (uvria_tGame.encerrar) {
        uvria_CGameLoop_SetToFinish(true);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    uvria_tGame.aviso_tempo = 0;
    uvria_GL_ClearFoulAdvantage(false);
    if (uvria_tGame.entrou && !uvria_tGame.disputa) {
        bool normal = uvria_tGame.modo == UVRIA_FIM_PARTIDA_12 && !uvria_tGame.encerrar && !uvria_tGame.prorrogacao;
        if (normal) uvria_narra_fim_normal();
        if (uvria_tGame.modo == UVRIA_FIM_TEMPO_12 && !uvria_tGame.prorrogacao) uvria_narra_intervalo();
        else if (uvria_tGame.modo == UVRIA_FIM_PARTIDA_12 && uvria_CMatchSetup_ms_tInfo.tem_penaltis && uvria_tGame.prorrogacao
                 && uvria_tGame.placar[0] == uvria_tGame.placar[1]) uvria_narra_fim_prorrogacao();
    }
    if (uvria_tGame.entrou) uvria_apito_final();
    uvria_guarda_placar_do_tempo();
}

/* Enquanto o relógio da cena corre: caminhar e, no fim, a cena de encerramento. Devolve se ainda não é hora de seguir. */
static bool uvria_espera_a_cena(const uvria_AgregadoPlacar_12 *soma)
{
    if (uvria_tGame.disputa) return false;
    if (uvria_tGame.tempo <= 0x1d) {
        uvria_CPlayerManager_SetPlayersWalking(true);
        uvria_AITEAM_ProcessBehaviour(false);
        return true;
    }
    if (uvria_tGame.tempo == 0x1f) return true;
    if (uvria_tGame.tempo != 0x1e) return false;
    if (uvria_CMatchSetup_ms_tInfo.tipo_jogo == UVRIA_FINAL_12) {
        if ((uvria_tGame.periodo | 2) != 2 && soma->gols[0] != soma->gols[1]) return true;
    } else if (uvria_CMatchSetup_ms_tInfo.modo == 3 && uvria_tGame.periodo != 0 && uvria_gols_stat.ativo
               && uvria_titulo_sai_agora()) return true;
    uvria_NIS_Start(1, uvria_NISCallback_OutroFinish, NULL, -1, false, false);
    return true;
}

static void uvria_nova_saida(void)
{
    uvria_GL_NewPlayMode(UVRIA_SAIDA_12, uvria_tGame.lado_saida, true);
    uvria_GL_KickOffSetPlayers();
}

static void uvria_abre_disputa(void)
{
    uvria_GL_NewPlayMode(UVRIA_DISPUTA_12, 1, true);
    uvria_tGame.rotacoes = 0;
    uvria_tGame.rodada = 0;
    for (int t = 0; t < 2; t++)
        for (int i = 0; i < 8; i++) uvria_tGame.resultado_disputa[t][i] = 0xff;
    uvria_GL_ShootoutSetPlayers(true);
    uvria_tGame.fase = 0;
    uvria_tGame.disputa = 1;
    uvria_GL_ShootoutInit();
}

/* O que vem depois deste tempo: outro tempo, prorrogação, pênaltis ou o fim. */
static void uvria_proximo_tempo(const uvria_AgregadoPlacar_12 *soma)
{
    const uvria_Preparo_12 *preparo = &uvria_CMatchSetup_ms_tInfo;
    bool empate = soma->gols[0] == soma->gols[1]
        && (!preparo->vale_gol_fora || uvria_tGame.placar[uvria_tGame.vez ^ 1] == preparo->gols_fora_prorrogacao);
    if (uvria_tGame.periodo <= 1) {
        uvria_GFXFADE_FadeOut(0);
        uvria_SUB_SubstitutionCPUProcess(true);
        uvria_nova_saida();
    } else if (uvria_tGame.periodo == 3 && uvria_tGame.prorrogacao) uvria_nova_saida();
    else if (uvria_tGame.periodo == 2) {
        if (!empate || (!preparo->tem_prorrogacao && !preparo->tem_penaltis)) uvria_CGameLoop_SetToFinish(preparo->tipo_jogo != UVRIA_FINAL_12);
        else if (uvria_tGame.prorrogacao || !preparo->tem_prorrogacao) uvria_CGameLoop_SetToFinish(true);
        else {
            uvria_mensagem_fim(3, 2, -1);
            uvria_tGame.prorrogacao = 1;
            uvria_TIME_ResetClock();
            uvria_nova_saida();
        }
    } else if (preparo->tem_penaltis && empate) uvria_abre_disputa();
    else if (uvria_tGame.periodo == 4 && !empate) uvria_CGameLoop_SetToFinish(true);
}

static void uvria_volta_a_jogar(void)
{
    uvria_CPlayerManager_LookAtBallAll(true);
    uvria_GL_ValidatePlayers();
    uvria_GL_StaminaReplenishPlayers(uvria_tGame.periodo);
    if (uvria_tGame.modo == UVRIA_FIM_TEMPO_12) uvria_STAT_ShotStatReset();
    uvria_CGameLoop_Pause(-1, 0, false);
    uvria_CAM_SetAllViewPoints(false);
}

/* A partida acabou: festa do título, melhor em campo e a tela final. */
static void uvria_encerra_partida(void)
{
    int time = 0, numero = UVRIA_NENHUM_ATLETA_12;
    bool destaque;
    const uvria_Preparo_12 *preparo = &uvria_CMatchSetup_ms_tInfo;
    if (uvria_CMatchSetup_IsAnyTournMode()
        && ((preparo->tipo_jogo == UVRIA_FINAL_12 && !uvria_NIS_IsInQueue(0xb))
            || (preparo->modo == 3 && uvria_gols_stat.ativo && uvria_titulo_sai_agora())))
        uvria_NIS_Start(0xb, uvria_NISCallback_CompFinalFinish, uvria_NISCallback_CompFinishProcess, -1, false, false);
    uvria_STAT_ManOfTheMatch(&time, &numero);
    destaque = numero <= 10 && uvria_tGame.times[time].elenco[numero].cartao < 2;
    if (!uvria_NIS_IsInQueue(0xb) && !uvria_NIS_IsInQueue(0xc) && destaque) {
        const uvria_Time_12 *local = &uvria_tGame.times[uvria_tGame.lado_local];
        bool craque;
        uvria_CGraphicsHUD_SetManOfTheMatchMessage();
        uvria_NIS_Start(0xc, uvria_NISCallback_CompFinalFinish, NULL, -1, false, true);
        craque = time == uvria_tGame.lado_local
            && uvria_CTeam_GetPlayerID(&uvria_tGame.times[time], numero) == local->papeis[0];
        uvria_COMM_PlayCommentary(craque ? 0x1d : 0x1c, 0x40, -1, false);
    }
    uvria_tGame.fim_de_jogo = 0;
    if (!destaque) {
        uvria_CMatchSetup_FullTime();
        uvria_CGameLoop_SetToFinish(true);
    }
}

/* _Z17GL_EndHalfProcessv @002d0664 : guarda: destaque começa em 0 e 11 (nenhum), não no lixo da pilha
 * O tempo acabou: anuncia, espera a cena e passa ao próximo tempo, à prorrogação, aos pênaltis ou ao fim.
 * Se ninguém recebeu nota, STAT_ManOfTheMatch não escreve a equipe nem a camisa, e a original leria a pilha.
*/
void uvria_GL_EndHalfProcess(void)
{
    uvria_AgregadoPlacar_12 soma = { { 0, 0 } };
    if (uvria_tGame.fase == 1) {
        uvria_fila_para_o_tunel();
        if (uvria_tGame.periodo <= 1) {
            uvria_GL_NewPlayMode(UVRIA_SAIDA_12, uvria_tGame.lado_saida, true);
            uvria_tGame.segundos = 0x3a;
        } else uvria_CGameLoop_SetToFinish(true);
        return;
    }
    if (uvria_tGame.fase != 0) return;
    uvria_anuncia_fim();
    uvria_GL_CalculateAggScore(&soma);
    if (uvria_espera_a_cena(&soma) || uvria_NIS_Active(false)) return;
    uvria_tGame.periodo++;
    if (uvria_tGame.periodo <= 4) {
        uvria_GL_SwapTeams(true);
        uvria_CGfxPlayer_SwapTeamKits();
        uvria_tGame.lado = uvria_tGame.lado_saida;
    }
    if (uvria_tGame.disputa || uvria_tGame.encerrar) uvria_CGameLoop_SetToFinish(true);
    else uvria_proximo_tempo(&soma);
    if (!uvria_tGame.fim_de_jogo) {
        if (uvria_tGame.prorrogacao && (uvria_tGame.periodo & 1)) uvria_mensagem_fim(5, 3, -1);
        uvria_TIME_ResetClock();
    }
    uvria_GL_OfficialsSetup();
    if (!uvria_tGame.fim_de_jogo) uvria_volta_a_jogar();
    else uvria_encerra_partida();
}
