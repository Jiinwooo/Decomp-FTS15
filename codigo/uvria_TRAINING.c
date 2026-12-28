/* O modo de treino (TRAINING_*): livre, falta, escanteio, pênalti e defesa de pênalti. */
#include "uvria_Partida_12.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(vLastBallPos) extern uvria_TPoint uvria_vLastBallPos;
UVRIA_JOGO(TRAINING_bTrainingInitiated) extern bool uvria_TRAINING_bTrainingInitiated;
UVRIA_JOGO(TRAINING_bPlayedOpeningNIS) extern bool uvria_TRAINING_bPlayedOpeningNIS;
UVRIA_JOGO(TRAINING_bFaded) extern bool uvria_TRAINING_bFaded;
UVRIA_JOGO(TRAINING_bForceFreeTraining) extern bool uvria_TRAINING_bForceFreeTraining;
UVRIA_JOGO(dado_007de570) extern int32_t uvria_treino_pedido;
UVRIA_JOGO(dado_007de574) extern int32_t uvria_treino_atual;

UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_Bola_12 *este);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer14SetRotExplicitEi) extern void uvria_CPlayer_SetRotExplicit(uvria_Atleta_12 *este, int32_t rot);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_Atleta_12 *este, bool forca);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_Atleta_12 *este, int32_t x, int32_t y, int32_t z);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer18NewPlayerStateDataEiiii) extern void uvria_CPlayer_NewPlayerStateData(uvria_Atleta_12 *este, int32_t estado, int32_t tipo, int32_t fase, int32_t mascara);
UVRIA_JOGO(_ZN9CGameData15GetRolePlayerIDEi7TTDRole) extern uint32_t uvria_CGameData_GetRolePlayerID(int32_t time, uint32_t papel);
UVRIA_JOGO(_ZN9CGameLoop27RunLogicUntilNotInInitStateEv) extern void uvria_CGameLoop_RunLogicUntilNotInInitState(void);
UVRIA_JOGO(_ZN7CReplay5ResetEb) extern void uvria_CReplay_Reset(bool limpa);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int32_t uvria_GL_NewPlayMode(int32_t modo, int32_t lado, bool forca);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int32_t estado);
UVRIA_JOGO(_Z17GL_UpdatePlayModev) extern void uvria_GL_UpdatePlayMode(void);
UVRIA_JOGO(_Z20GL_KickOffSetPlayersv) extern void uvria_GL_KickOffSetPlayers(void);
UVRIA_JOGO(_Z17GL_ClearDribblersv) extern void uvria_GL_ClearDribblers(void);
UVRIA_JOGO(_Z19GL_FreeKickIsDirect6TPoint) extern void uvria_GL_FreeKickIsDirect(uvria_TPoint ponto);
UVRIA_JOGO(_Z24GM_GetPlayerNearestPointi6TPointiPi) extern int32_t uvria_GM_GetPlayerNearestPoint(int32_t time, uvria_TPoint p, int32_t excluido, int32_t *distancia);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int32_t tipo, bool forca, uvria_Controle_12 *controle, int32_t numero);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool limpa);
UVRIA_JOGO(_Z22LOG_SetPieceMarkerInitv) extern void uvria_LOG_SetPieceMarkerInit(void);
UVRIA_JOGO(_Z41LOG_SetPieceGetKickTakerIndexFromPlayModeiii) extern int32_t uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(int32_t modo, int32_t time, int32_t id);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_Z16CAM_SetViewPointbi) extern void uvria_CAM_SetViewPoint(bool imediato, int32_t cont);
UVRIA_JOGO(_Z9CAM_Setupii) extern void uvria_CAM_Setup(int32_t modo, int32_t cont);
UVRIA_JOGO(_Z14GFXFADE_FadeIn9EFadeType) extern int32_t uvria_GFXFADE_FadeIn(int32_t tipo);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern bool uvria_GFXFADE_FadeOut(int32_t tipo);
typedef void (*uvria_FimDaCena)(int32_t);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int32_t tipo, uvria_FimDaCena fim, void *inicio, int32_t parametro, bool fila, bool ignora);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z19COMM_StopCommentaryv) extern void uvria_COMM_StopCommentary(void);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int32_t tipo, int32_t prioridade, int32_t variante, bool fila);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z28XSYS_GetCurrentMatchDateTimeP14TMatchDateTime) extern void uvria_XSYS_GetCurrentMatchDateTime(uvria_TMatchDateTime *quando);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);
UVRIA_JOGO(_Z9FE_SwitchibPvS_) extern void uvria_FE_Switch(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int32_t contexto, bool apaga);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int32_t jogador, int32_t lado);
UVRIA_JOGO(_ZN10CGameSetup8GetTeamsERiS0_) extern void uvria_CGameSetup_GetTeams(int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN7CGfxEnv25GenerateTrainingEnvConfigER10TEnvConfigi) extern void uvria_CGfxEnv_GenerateTrainingEnvConfig(uvria_AmbienteDaPartida *config, int32_t time);
UVRIA_JOGO(_ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb) extern void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(uvria_CProfileGameSettings *este, bool sorteia_bola);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int32_t casa, int32_t fora, uvria_CTeamManagement *tecnico_casa, uvria_CTeamManagement *tecnico_fora, bool ajusta, bool a, int32_t b);
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*aviso)(void));
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int32_t lado, const uvria_TControlSettings *controle);
UVRIA_JOGO(_ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri) extern void uvria_CMatchSetup_SetMatchEnvironment(const uvria_TMatchDateTime *data, const uvria_AmbienteDaPartida *ambiente, int32_t clima, int32_t publico);
UVRIA_JOGO(_ZN11CMatchSetup7SetBallE5EBall) extern void uvria_CMatchSetup_SetBall(int32_t bola);
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int32_t modo, int32_t a, bool b, int32_t tipo_jogo, int32_t c, int32_t d, bool e);
UVRIA_JOGO(_ZN11CMatchSetup17RandomiseSettingsEv) extern void uvria_CMatchSetup_RandomiseSettings(void);

enum { UVRIA_TREINO_LIVRE, UVRIA_TREINO_FALTA, UVRIA_TREINO_ESCANTEIO_A, UVRIA_TREINO_ESCANTEIO_B, UVRIA_TREINO_PENALTI, UVRIA_TREINO_DEFESA };    /* ETrainingType */
enum { UVRIA_BOLA_ROLANDO = 1, UVRIA_BOLA_GOL = 2, UVRIA_BOLA_FALTA = 4, UVRIA_BOLA_PENALTI = 5, UVRIA_BOLA_SAIDA = 6, UVRIA_BOLA_ESCANTEIO = 7 };     /* EPlayMode; nomes prováveis */
enum { UVRIA_ESTADO_BOLA_PARADA = 15, UVRIA_PONTO_DO_PENALTI = 0x158000, UVRIA_TODOS = 11, UVRIA_SEGUNDO = 0x3d };

/* _Z16TRAINING_GetModev @0033c9a8 */
int32_t uvria_TRAINING_GetMode(void) { return uvria_treino_pedido; }
/* _Z29TRAINING_SetForceFreeTrainingv @0033ca14 */
void uvria_TRAINING_SetForceFreeTraining(void) { uvria_TRAINING_bForceFreeTraining = true; }
/* _Z32TRAINING_StateInFreeKickTrainingv @0033e8d0
*/
bool uvria_TRAINING_StateInFreeKickTraining(void) { return uvria_treino_pedido == UVRIA_TREINO_FALTA; }
/* _Z31TRAINING_StateInPenaltyTrainingv @0033c97c
*/
bool uvria_TRAINING_StateInPenaltyTraining(void) { return uvria_treino_pedido == UVRIA_TREINO_PENALTI || uvria_treino_pedido == UVRIA_TREINO_DEFESA; }
/* _Z16TRAINING_SetMode13ETrainingType @0033c9c4 : repetir o treino livre recomeça ele
*/
void uvria_TRAINING_SetMode(int32_t tipo)
{
    if (uvria_treino_pedido == tipo && tipo != UVRIA_TREINO_LIVRE) return;
    uvria_TRAINING_bTrainingInitiated = false;
    uvria_treino_pedido = tipo;
}

/* _Z19TRAINING_StateSetupv @0033e95c : prepara a partida de treino */
void uvria_TRAINING_StateSetup(void)
{
    int32_t casa, fora;
    uvria_TMatchDateTime quando;
    uvria_AmbienteDaPartida ambiente;
    const uvria_CProfileGameSettings *op = &uvria_MP_cMyProfile.opcoes;
    uvria_TControlSettings controle = { 0, { op->desconhecido_70, op->desconhecido_71, op->desconhecido_72, op->desconhecido_73 }, op->desconhecido_74, { 0, 0, 0 }, -1 };
    uvria_CGameSetup_SetPlayerSide(0, 0);
    for (int32_t i = 1; i < 4; i++) uvria_CGameSetup_SetPlayerSide(i, UVRIA_LADO_NINGUEM);
    uvria_CGameSetup_GetTeams(&casa, &fora);
    uvria_CMatchSetup_SetMatchTeams(casa, fora, NULL, NULL, true, false, 0);
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(0, &controle);
    uvria_XSYS_GetCurrentMatchDateTime(&quando);
    uvria_CGfxEnv_GenerateTrainingEnvConfig(&ambiente, casa);
    uvria_CMatchSetup_SetMatchEnvironment(&quando, &ambiente, 0, -1);
    uvria_CMatchSetup_SetBall(-1);
    uvria_CMatchSetup_ms_tInfo.desconhecido_1090 = -1;
    uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.opcoes, true);
    uvria_CMatchSetup_RandomiseSettings();
    uvria_TRAINING_bPlayedOpeningNIS = false;
}

/* _Z15TRAINING_FEFlowv @0033eacc : os passos do menu de treino: escolher o time e entrar em campo
*/
void uvria_TRAINING_FEFlow(void)
{
    if (uvria_FE_iFlowStep < 0) { uvria_FE_BackToScreen(true, false, true); return; }
    if (uvria_FE_iFlowStep == 0) {
        uvria_CMatchSetup_MatchReset();
        uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
        uvria_CMatchSetup_SetMatchProperties(7, 0, false, uvria_MP_cMyProfile.teclado.viu_tutorial || uvria_MP_cMyProfile.teclado.viu_botoes ? 0 : 6, -1, -1, false);
        uvria_treino_pedido = UVRIA_TREINO_LIVRE;
        uvria_TRAINING_bTrainingInitiated = false;
        uvria_CFESSingleTeamSelect_ms_eTSFlags = 0;
        uvria_FE_Switch(10, true, NULL, NULL);
    } else if (uvria_FE_iFlowStep == 1) {
        uvria_TRAINING_StateSetup();
        uvria_MP_cMyProfile.teclado.fez_treino = true;
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        uvria_Context_SwitchTo(1, true);
        uvria_FE_ResetFlow();
    }
}

static void esconde(uvria_Atleta_12 *jogador)
{
    jogador->posicao.x = 0x3f0000;
    jogador->expulso = 1;
}
/* _Z23TRAINING_HideAllPlayersv @0033e73c
*/
void uvria_TRAINING_HideAllPlayers(void)
{
    for (int32_t i = 0; i < 22; i++) esconde(uvria_tGame.jogadores[i / 11][i % 11]);
    esconde(uvria_tGame.arbitro);
}

/* 0 = pode jogar, 2 = suspenso: quem não treina fica como suspenso (nomes prováveis) */
static void poe_em_campo(int32_t time, int32_t i, bool joga)
{
    uvria_tGame.times[time].elenco[i].cartao = joga ? 0 : 2;
    if (joga) uvria_CPlayer_Reset(uvria_tGame.jogadores[time][i]);
    uvria_tGame.jogadores[time][i]->expulso = !joga;
}
/* _Z31TRAINING_InitGENTrainingPlayersbbii @0033e458 : quem fica em campo. A contagem inclui o goleiro
*/
void uvria_TRAINING_InitGENTrainingPlayers(bool goleiro_nosso, bool goleiro_deles, int32_t deles, int32_t nossos)
{
    for (int32_t time = 0; time < 2; time++) {
        bool goleiro = uvria_tGame.lado_local == time ? goleiro_nosso : goleiro_deles;
        int32_t postos = goleiro;
        poe_em_campo(time, 0, goleiro);
        for (int32_t i = 10; i > 0; i--) {
            bool joga = postos < (uvria_tGame.lado_local == time ? nossos : deles);
            poe_em_campo(time, i, joga);
            postos += joga;
        }
    }
}

static void mostra(void) { if (uvria_tGame.inverte_uniforme) uvria_GFXFADE_FadeIn(0); }
/* _Z25TRAINING_InitFreeTrainingb @0033e290 : todos do nosso time em campo, sem adversário de linha
*/
void uvria_TRAINING_InitFreeTraining(bool do_meio)
{
    uvria_TPoint onde = { 0, 0 };
    uvria_treino_atual = UVRIA_TREINO_LIVRE;
    uvria_tGame.comando_a = 0;
    uvria_tGame.lado = 0;
    uvria_CBall_Stop(&uvria_cBall);
    uvria_TRAINING_InitGENTrainingPlayers(true, true, 0, UVRIA_TODOS);
    if (do_meio) {
        uvria_GL_NewPlayMode(UVRIA_BOLA_SAIDA, uvria_tGame.lado_local, true);
        uvria_GL_KickOffSetPlayers();
    } else {
        uvria_GL_NewPlayMode(UVRIA_BOLA_ROLANDO, uvria_tGame.lado_local, true);
        uvria_GL_NewPlayModeState(0);
        int32_t numero = uvria_GM_GetPlayerNearestPoint(0, onde, -1, NULL);
        uvria_Atleta_12 *jogador = uvria_tGame.jogadores[0][numero];
        uvria_CPlayer_SetRotExplicit(jogador, 0x2000);
        jogador->posse = 1;
        jogador->queda = 6;
        uvria_GC_SelectPlayerControlSetToPlayer(2, true, uvria_tGame.grupos[0].lista[0], numero);
        onde.x = jogador->posicao.x;
        onde.y = jogador->posicao.y + 0x4000;
        uvria_GL_ClearDribblers();
    }
    uvria_cBall.posicao = (uvria_TPoint3D){ onde.x, onde.y, 0 };
    uvria_cBall.velocidade = (uvria_TPoint3D){ 0, 0, 0 };
    uvria_tGame.lado = 0;
    uvria_LOG_SetPieceMarkerInit();
    if (uvria_tGame.inverte_uniforme) {
        uvria_CAM_SetViewPoint(true, 0);
        uvria_CAM_Setup(uvria_tGame.camera, 0);
        uvria_GFXFADE_FadeIn(0);
    }
    uvria_GC_ControllerZeroAll(true);
}

/* o lado que bate: o nosso, ou o outro quando o treino é de defesa (opções 0x18 e 0x1c, nomes prováveis) */
static bool treina_defesa(void) { return uvria_MP_cMyProfile.opcoes.desconhecido_1c != 0; }
static int32_t adversarios(void) { return uvria_MP_cMyProfile.opcoes.desconhecido_18 ? UVRIA_TODOS : 0; }
static int32_t lado_que_bate(void) { return treina_defesa() ? 1 - uvria_tGame.lado_local : uvria_tGame.lado_local; }

/* _Z19TRAINING_InitCornerb @0033e09c
*/
void uvria_TRAINING_InitCorner(bool direita)
{
    int32_t campo = lado_que_bate();
    if (!uvria_TRAINING_bFaded) uvria_GFXFADE_FadeOut(0);
    int32_t bate = lado_que_bate();
    uvria_tGame.comando_a = 0;
    uvria_GL_NewPlayMode(UVRIA_BOLA_ESCANTEIO, bate, true);
    uvria_GL_NewPlayModeState(0);
    uvria_cBall.posicao = (uvria_TPoint3D){ direita ? 0x128000 : -0x128000, (1 - 2 * campo) * 0x1b8000, 0x1000 };
    uvria_treino_atual = direita ? UVRIA_TREINO_ESCANTEIO_A : UVRIA_TREINO_ESCANTEIO_B;
    uvria_tGame.lado = uvria_tGame.lado_ultimo = uvria_tGame.lado_toque = 1 - uvria_tGame.lado_local;
    uvria_tGame.tempo = 0;
    uvria_CBall_Stop(&uvria_cBall);
    uvria_tGame.comando_b = 0;
    uvria_TRAINING_InitGENTrainingPlayers(true, true, adversarios(), UVRIA_TODOS);
    uvria_CGameLoop_RunLogicUntilNotInInitState();
    mostra();
    if (uvria_XSYS_Random(4) == 0 && !treina_defesa()) uvria_NIS_Start(13, NULL, NULL, -1, false, true);
}

/* deixa só o goleiro e o cobrador do time que bate */
static void prepara_penalti(int32_t bate, bool goleiro_nosso)
{
    uvria_tGame.comando_a = 0;
    uvria_GL_NewPlayMode(UVRIA_BOLA_PENALTI, bate, true);
    uvria_GL_NewPlayModeState(0);
    uvria_tGame.bola_parada = (uvria_TPoint){ 0, UVRIA_PONTO_DO_PENALTI };
    uvria_tGame.ultima_pos_falta = uvria_tGame.bola_parada;
    uvria_tGame.replay_falta = 1;
    uvria_tGame.forcar_falta = 0;
    uvria_tGame.lado = bate;
    uvria_TRAINING_InitGENTrainingPlayers(goleiro_nosso, !goleiro_nosso, 0, 0);
    uint32_t id = uvria_CGameData_GetRolePlayerID(bate, 1);
    int32_t n = 0;
    while (n < 10 && uvria_tGame.times[bate].elenco[n].id != id) n++;      /* guarda: sem cobrador, a original pegava o goleiro do outro time */
    uvria_tGame.times[bate].elenco[n].cartao = 0;
    uvria_Atleta_12 *cobrador = uvria_tGame.jogadores[bate][n];
    cobrador->estado = 4;
    uvria_CPlayer_SetStateStand(cobrador, false);
    cobrador->expulso = 0;
    uvria_CPlayer_SetPos(cobrador, 0, UVRIA_PONTO_DO_PENALTI, cobrador->posicao.z);
    uvria_tGame.tempo = 0x69;
    uvria_CGameLoop_RunLogicUntilNotInInitState();
    uvria_tGame.tempo = 0;
    mostra();
}
/* _Z20TRAINING_InitPenaltyv @0033d530
*/
void uvria_TRAINING_InitPenalty(void)
{
    uvria_treino_atual = UVRIA_TREINO_PENALTI;
    prepara_penalti(uvria_tGame.lado_local, false);
}
/* _Z24TRAINING_InitPenaltySavev @0033d7e4
*/
void uvria_TRAINING_InitPenaltySave(void)
{
    uvria_tGame.grupos[uvria_tGame.lado_local].lista[uvria_tGame.lado_local]->numero = 0;
    uvria_treino_atual = UVRIA_TREINO_DEFESA;
    prepara_penalti(1 - uvria_tGame.lado_local, true);
}

static void marca_falta(void)
{
    uvria_tGame.falta_pos = uvria_tGame.bola_parada;
    uvria_tGame.falta_adversario = uvria_tGame.ultimo_adversario;
    uvria_tGame.falta_lado = (uint8_t)(treina_defesa() ? uvria_tGame.lado : 1 - uvria_tGame.lado);
}
/* _Z21TRAINING_InitFreeKick8TPoint3D @0033dad4 : o ponto vem em TPoint3D, mas a altura não é usada

 *   uvria_MP_cMyProfile.opcoes.desconhecido_1c=0,1 uvria_MP_cMyProfile.opcoes.desconhecido_18=0,1 ret(uvria_XSYS_Random)=0..arg */
void uvria_TRAINING_InitFreeKick(uvria_TPoint onde, int32_t altura)
{
    (void)altura;
    if (uvria_treino_atual != UVRIA_TREINO_FALTA) uvria_vLastBallPos = (uvria_TPoint){ 0, 0x108000 };
    uvria_treino_atual = UVRIA_TREINO_FALTA;
    uvria_TRAINING_bTrainingInitiated = false;
    uvria_tGame.comando_a = 0;
    uvria_tGame.selecao = 0;
    uvria_CBall_Stop(&uvria_cBall);
    uvria_tGame.bola_parada = uvria_vLastBallPos;
    uvria_cBall.posicao = (uvria_TPoint3D){ uvria_vLastBallPos.x, uvria_vLastBallPos.y, 0 };
    marca_falta();
    uvria_TRAINING_HideAllPlayers();
    if (uvria_tGame.fim_de_jogo != 0 || uvria_treino_pedido != UVRIA_TREINO_FALTA) return;
    uvria_tGame.bola_parada = uvria_vLastBallPos = onde;
    uvria_cBall.posicao.x = onde.x;
    uvria_cBall.posicao.y = onde.y;
    uvria_CBall_Stop(&uvria_cBall);
    uvria_TRAINING_InitGENTrainingPlayers(true, true, adversarios(), UVRIA_TODOS);
    uvria_GL_NewPlayMode(UVRIA_BOLA_FALTA, lado_que_bate(), true);
    uvria_tGame.lado = uvria_tGame.lado_local;
    uvria_GL_FreeKickIsDirect(uvria_tGame.bola_parada);
    uvria_tGame.vetor_falta = uvria_tGame.ultima_pos_falta = uvria_tGame.bola_parada;
    uvria_tGame.replay_falta = uvria_tGame.forcar_falta = 0;
    uvria_TRAINING_bTrainingInitiated = true;
    marca_falta();
    uvria_CGameLoop_RunLogicUntilNotInInitState();
    for (int32_t i = 0; i < 22; i++) {
        uvria_Atleta_12 *jogador = uvria_tGame.jogadores[i / 11][i % 11];
        if (!jogador->expulso) uvria_CPlayer_SetPosDest(jogador);
    }
    uvria_LOG_SetPieceMarkerInit();
    mostra();
    if (uvria_XSYS_Random(4) == 0) uvria_NIS_Start(14, NULL, NULL, -1, false, true);
}

static bool falta_preparar(void) { return !uvria_TRAINING_bTrainingInitiated && uvria_TRAINING_bFaded; }
static void ficou_pronto(void)
{
    uvria_TRAINING_bTrainingInitiated = true;
    uvria_TRAINING_bFaded = false;
}
static bool bola_saiu(void) { return uvria_tGame.modo == UVRIA_BOLA_ROLANDO && uvria_tGame.fase == 2; }

static void abre_treino_livre(void)
{
    uvria_TRAINING_InitFreeTraining(uvria_TRAINING_bForceFreeTraining);
    if (uvria_TRAINING_bForceFreeTraining && !uvria_TRAINING_bPlayedOpeningNIS) {
        uvria_TRAINING_bPlayedOpeningNIS = true;
        uvria_NIS_Start(0, NULL, NULL, -1, false, true);
    } else if (uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade == 0 && uvria_G_iTutorialMessageMode != 0x11 && uvria_TRAINING_bForceFreeTraining && uvria_CMatchSetup_ms_tInfo.tipo_jogo == 6) {
        uvria_COMM_StopCommentary();
        uvria_COMM_PlayCommentary(201, 0x40, -1, false);
    }
    ficou_pronto();
}
static void treino_livre(bool recomeca)
{
    if (falta_preparar() && uvria_tGame.modo == UVRIA_BOLA_SAIDA) {
        uvria_GL_NewPlayMode(UVRIA_BOLA_ROLANDO, 0, true);
        uvria_GL_UpdatePlayMode();
    }
    if (uvria_tGame.modo == UVRIA_BOLA_SAIDA) return;
    if (falta_preparar()) abre_treino_livre();
    if (uvria_treino_atual == UVRIA_TREINO_LIVRE) {
        int32_t modo = uvria_tGame.modo;
        bool acabou = (modo == UVRIA_BOLA_GOL || modo == UVRIA_BOLA_ESCANTEIO) && uvria_tGame.tempo > 80;
        if (acabou || modo == UVRIA_BOLA_FALTA || (uvria_tGame.tempo > 0 && bola_saiu())) {
            uvria_TRAINING_bForceFreeTraining = uvria_TRAINING_bTrainingInitiated = false;
            return;
        }
        if (!recomeca) return;
    }
    uvria_TRAINING_bTrainingInitiated = false;
    uvria_TRAINING_bForceFreeTraining = true;
}

/* a jogada acabou: a bola parou há um segundo, está com quem defende ou saiu */
static bool jogada_acabou(bool recomeca)
{
    int32_t bate = lado_que_bate();
    if (recomeca) return true;
    if (uvria_tGame.tempo >= UVRIA_SEGUNDO && (uvria_tGame.modo != UVRIA_BOLA_ROLANDO || (uvria_tGame.lado_ultimo != bate && uvria_tGame.tempo_equipe[bate] >= UVRIA_SEGUNDO))) return true;
    return bola_saiu() && uvria_tGame.tempo > 0;
}
static void treino_de_falta(bool recomeca)
{
    if (uvria_tGame.modo == UVRIA_BOLA_FALTA) return;
    if (falta_preparar()) {
        uvria_TPoint onde;
        if (treina_defesa()) {
            bool esquerda = uvria_XSYS_Random(2) != 0;
            onde.x = uvria_XSYS_Random(0x30000) + 0xe0000;
            if (esquerda) onde.x = -onde.x;
        } else onde.x = uvria_XSYS_Random(0x190000) - 0xc8000;
        onde.y = 0x120000 - uvria_XSYS_Random(0x30000);
        if (treina_defesa()) onde.y = -onde.y;
        uvria_TRAINING_InitFreeKick(onde, 0);
        ficou_pronto();
    }
    if (jogada_acabou(recomeca)) uvria_TRAINING_bTrainingInitiated = false;
}
static void treino_de_escanteio(bool recomeca)
{
    if (uvria_tGame.modo == UVRIA_BOLA_ESCANTEIO) return;
    if (falta_preparar()) {
        uvria_TRAINING_InitCorner(uvria_treino_pedido == UVRIA_TREINO_ESCANTEIO_A);
        ficou_pronto();
    } else if (jogada_acabou(recomeca)) uvria_TRAINING_bTrainingInitiated = false;
}

/* cobrador e goleiro ficam na pose do pênalti enquanto a cena não anda */
static void segura_a_pose(void)
{
    int32_t n = uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(UVRIA_BOLA_PENALTI, uvria_tGame.lado, -1);
    uvria_Atleta_12 *cobrador = uvria_tGame.jogadores[uvria_tGame.lado][n];
    if (cobrador->estado != UVRIA_ESTADO_BOLA_PARADA) uvria_CPlayer_NewPlayerStateData(cobrador, UVRIA_ESTADO_BOLA_PARADA, 2, 0, 0);
    uvria_Atleta_12 *goleiro = uvria_tGame.jogadores[1 - uvria_tGame.lado][0];
    if (goleiro->estado != UVRIA_ESTADO_BOLA_PARADA && uvria_PLY_ACT_OK(goleiro) && goleiro->estado != UVRIA_ESTADO_BOLA_PARADA)
        uvria_CPlayer_NewPlayerStateData(goleiro, UVRIA_ESTADO_BOLA_PARADA, 3, 1, 0);
}
static void treino_de_penalti(bool recomeca)
{
    bool trocou = uvria_treino_pedido + uvria_treino_atual == UVRIA_TREINO_PENALTI + UVRIA_TREINO_DEFESA && (uvria_treino_atual == UVRIA_TREINO_PENALTI || uvria_treino_atual == UVRIA_TREINO_DEFESA);
    if (uvria_tGame.modo == UVRIA_BOLA_PENALTI && !trocou) return;
    if (falta_preparar()) {
        if (uvria_treino_pedido == UVRIA_TREINO_PENALTI) uvria_TRAINING_InitPenalty();
        else uvria_TRAINING_InitPenaltySave();
        ficou_pronto();
    }
    if (bola_saiu()) {
        if (!uvria_NIS_Active(false)) {
            if (uvria_tGame.tempo < 12) segura_a_pose();
            else if (uvria_tGame.tempo >= 90) uvria_TRAINING_bTrainingInitiated = false;
        }
    } else if (uvria_tGame.modo == UVRIA_BOLA_ROLANDO && uvria_tGame.fase == 1 && uvria_tGame.tempo > 60) uvria_TRAINING_bTrainingInitiated = false;
    bool parou = uvria_tGame.tempo >= 90 && uvria_tGame.modo != UVRIA_BOLA_ROLANDO && uvria_tGame.modo != UVRIA_BOLA_PENALTI;
    if (recomeca || parou) uvria_TRAINING_bTrainingInitiated = false;
}

/* _Z13TRAINING_Initb @0033ca64 : a cada quadro, recomeça a jogada quando ela acaba e troca de treino quando o jogador pede

 *   uvria_TRAINING_bTrainingInitiated=0,1 uvria_TRAINING_bFaded=0,1 uvria_TRAINING_bForceFreeTraining=0,1 uvria_TRAINING_bPlayedOpeningNIS=0,1 uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0,0,1 uvria_CMatchSetup_ms_tInfo.tipo_jogo=6,6,0
 *   uvria_G_iTutorialMessageMode=0,1,0x11 uvria_tGame.lado_local=0,1 uvria_tGame.lado=0,1 uvria_tGame.lado_ultimo=0,1 uvria_tGame.tempo_equipe=0..120 uvria_MP_cMyProfile.opcoes.desconhecido_1c=0,1 ret(uvria_XSYS_Random)=0..arg
 *   ret(uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode)=0..10 uvria_tGame.jogadores=! uvria_tGame.jogadores.estado=15,1,2 uvria_tGame.inverte_uniforme=0,1 ignora=uvria_TRAINING_InitFreeKick.altura */
void uvria_TRAINING_Init(bool recomeca)
{
    if (uvria_NIS_Active(true)) return;
    if (!uvria_TRAINING_StateInPenaltyTraining() && uvria_treino_pedido != uvria_treino_atual && (uvria_treino_atual == UVRIA_TREINO_PENALTI || uvria_treino_atual == UVRIA_TREINO_DEFESA)) uvria_tGame.selecao = 0;
    switch (uvria_treino_pedido) {
    case UVRIA_TREINO_LIVRE: treino_livre(recomeca); break;
    case UVRIA_TREINO_FALTA: treino_de_falta(recomeca); break;
    case UVRIA_TREINO_ESCANTEIO_A: case UVRIA_TREINO_ESCANTEIO_B: treino_de_escanteio(recomeca); break;
    case UVRIA_TREINO_PENALTI: case UVRIA_TREINO_DEFESA: treino_de_penalti(recomeca); break;
    }
    if (uvria_TRAINING_bTrainingInitiated || uvria_TRAINING_bFaded) return;
    uvria_CReplay_Reset(false);
    if (uvria_tGame.inverte_uniforme) uvria_GFXFADE_FadeOut(0);
    uvria_TRAINING_bFaded = true;
    uvria_TRAINING_bTrainingInitiated = false;
}
