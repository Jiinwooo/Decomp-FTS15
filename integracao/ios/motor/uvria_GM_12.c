/* Cálculos da partida: distância a manter, ponto de encontro com a bola e o passo a passo da carreira. */
#include "uvria_Partida_12.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CSeasonSchedule.h"

typedef struct uvria_CTournament uvria_CTournament;
typedef struct { uint8_t desconhecido_0[0x8be4 + UVRIA_PONTEIROS(6)]; int32_t idioma; } uvria_PerfilIdioma_12;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilIdioma_12 uvria_MP_cMyProfile;
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(GM_iInterceptLookUp) extern int16_t uvria_GM_iInterceptLookUp[129][17];
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot, int dist);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_ZN7CPlayer10IsStandingEv) extern bool uvria_CPlayer_IsStanding(const uvria_Atleta_12 *este);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p, int tamanho);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer18GetAverageRunSpeedEv) extern int uvria_CPlayer_GetAverageRunSpeed(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_Z24BALL_PathGetNearestPoint6TPointPS_Pi) extern void uvria_BALL_PathGetNearestPoint(uvria_TPoint pos, uvria_TPoint *destino, int *tempo);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *info);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_) extern void uvria_CSeason_GetCurTurnTeamFixture(int time, int *jogo, int *lado);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void * uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao, uvria_letra *destino);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t, int32_t, bool, int32_t);
UVRIA_JOGO(_ZN9CDataBase20GetTeamStrongestAreaEiR10EPlayerPosRi) extern void uvria_CDataBase_GetTeamStrongestArea(int32_t time, int32_t *setor, int32_t *nota);
UVRIA_JOGO(_Z25FESU_GetTeamAreaPosStringi) extern const uvria_letra *uvria_FESU_GetTeamAreaPosString(int32_t area);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, void *personalizado, uvria_Ficha_12 *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement13GetBestPlayerER11TPlayerInfoii) extern void uvria_CTeamManagement_GetBestPlayer(uvria_CTeamManagement *este, uvria_Ficha_12 *sai, int32_t a, int32_t b);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool op, const char *nome);
UVRIA_JOGO(_ZN7CSeason24GetShownSeasonObjectivesEv) extern int32_t uvria_CSeason_GetShownSeasonObjectives(void);
UVRIA_JOGO(_ZN7CSeason23AdvanceToNextActiveTurnEv) extern bool uvria_CSeason_AdvanceToNextActiveTurn(void);
UVRIA_JOGO(_ZN7CSeason10NextSeasonEb) extern void uvria_CSeason_NextSeason(bool primeira);
UVRIA_JOGO(_ZN7CSeason24SetShownSeasonObjectivesEb) extern void uvria_CSeason_SetShownSeasonObjectives(bool valor);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_ZN7CSeason16SetSimmingSeasonEb) extern void uvria_CSeason_SetSimmingSeason(bool simula);
UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN20CFESSeasonObjectives15ms_bForwardOnlyE) extern bool uvria_CFESSeasonObjectives_ms_bForwardOnly;
UVRIA_JOGO(_Z9FE_SwitchibPvS_) extern void uvria_FE_Switch(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_ZN7CSeason19GetShownFirstEmailsEv) extern int32_t uvria_CSeason_GetShownFirstEmails(void);
UVRIA_JOGO(_ZN11CCompAgents21GetNumAvailableAgentsEv) extern int32_t uvria_CCompAgents_GetNumAvailableAgents(void *este);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void * uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN11CCompAgents11ProcessWeekEb) extern void uvria_CCompAgents_ProcessWeek(void *agentes, bool especial);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void * uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN12CCompCoaches11ProcessWeekEb) extern void uvria_CCompCoaches_ProcessWeek(void *treinadores, bool especial);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t numero, const int32_t *manter);
UVRIA_JOGO(_ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo) extern void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *turno);
UVRIA_JOGO(_ZN7CSeason24SetActiveTournamentIndexEv) extern void uvria_CSeason_SetActiveTournamentIndex(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_Z24MCU_SetupTournamentMatchiib) extern void uvria_MCU_SetupTournamentMatch(int jogo, int lado, bool simula);
UVRIA_JOGO(_ZN11CMatchSetup17AdjustTeamLineupsEb) extern void uvria_CMatchSetup_AdjustTeamLineups(bool op);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN11CMatchSetup19MatchCpuStatsToUserEv) extern void uvria_CMatchSetup_MatchCpuStatsToUser(void);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN7CSeason12IncHomeGamesEv) extern void uvria_CSeason_IncHomeGames(void);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *info, bool simula);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *info);
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto, bool anima);
UVRIA_JOGO(_Z17MCU_GenerateEmailv) extern void uvria_MCU_GenerateEmail(void);
UVRIA_JOGO(_ZN7CSeason19GetTurnHasUserMatchEiRb) extern bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno, bool *oficial);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason13GetEmailCountEv) extern int32_t uvria_CSeason_GetEmailCount(void);
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_ZN7CSeason19SetShownFirstEmailsEb) extern void uvria_CSeason_SetShownFirstEmails(bool valor);
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_bForwardOnlyE) extern bool uvria_CFESSeasonEmails_ms_bForwardOnly;
UVRIA_JOGO(_ZN7CSeason8ms_cTeamE) extern uvria_Time_12 uvria_CSeason_ms_cTeam;
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void * uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos);
UVRIA_JOGO(_ZN11CTournament22IsTeamAlreadyRelegatedEi) extern bool uvria_CTournament_IsTeamAlreadyRelegated(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN7CSeason9SimSeasonE12EMatchResult9CDateInfo) extern void uvria_CSeason_SimSeason(int32_t escolha, uvria_CDateInfo limite);
UVRIA_JOGO(_ZN7CSeason7GetDateEi) extern uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno);
UVRIA_JOGO(_ZN7CSeason20SetSeasonSummaryInfoEv) extern void uvria_CSeason_SetSeasonSummaryInfo(void);
UVRIA_JOGO(_ZN7CSeason4SackEv) extern bool uvria_CSeason_Sack(void);
UVRIA_JOGO(_ZN7CSeason22SwitchClubAfterSackingEv) extern void uvria_CSeason_SwitchClubAfterSacking(void);
UVRIA_JOGO(FE_iFlowStep) extern int uvria_FE_iFlowStep;
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool b, bool c);
UVRIA_JOGO(_ZN7CSeason15JobCanBeOfferedEv) extern bool uvria_CSeason_JobCanBeOffered(void);
UVRIA_JOGO(_ZN11CCompAgents19SetAgentRandomOfferEv) extern void uvria_CCompAgents_SetAgentRandomOffer(void *este);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_ZN7CPlayer11GetAnimTimeEv) extern int uvria_CPlayer_GetAnimTime(const uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer20GetInterceptRunSpeedEv) extern int uvria_CPlayer_GetInterceptRunSpeed(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN5CBall23s_iPassProjectionLengthE) extern int32_t uvria_CBall_s_iPassProjectionLength[8000];
UVRIA_JOGO(_ZN5CBall31s_iPassProjectionLength_COKTimeE) extern int32_t uvria_CBall_s_iPassProjectionLength_COKTime[80];
UVRIA_JOGO(_ZN5CBall22s_iLobProjectionLengthE) extern int32_t uvria_CBall_s_iLobProjectionLength[8000];
UVRIA_JOGO(_ZN5CBall30s_iLobProjectionLength_COKTimeE) extern int32_t uvria_CBall_s_iLobProjectionLength_COKTime[80];
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_Atleta_12 *j, uvria_TPoint3D p);
UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a, const uvria_TPoint *b, const uvria_TPoint *c, uvria_TPoint *encontro, int *fracao);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_ZN7CPlayer12GetActOKTimeEv) extern int uvria_CPlayer_GetActOKTime(const uvria_Atleta_12 *este);
UVRIA_JOGO(_Z17XMATH_ClipVectorXP6TPointS0_i) extern void uvria_XMATH_ClipVectorX(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_ZN7CPlayer14GetSprintSpeedEv) extern int uvria_CPlayer_GetSprintSpeed(uvria_Atleta_12 *este);
UVRIA_JOGO(_Z24GM_GetPlayerNearestPointi6TPointiPi) extern int uvria_GM_GetPlayerNearestPoint(int time, uvria_TPoint p, int excluido, int *distancia);
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_Trajetoria_12 *este, int tempo);

enum { UVRIA_LINHAS_TABELA_12 = 128, UVRIA_BOLA_BAIXA_12 = 0x8000, UVRIA_ANEL_12 = 320, UVRIA_INTERCEPTANDO_12 = 2 };

static const uvria_Amostra_12 *uvria_bola_daqui_a(int tempo)
{
    return &uvria_cBallProj.amostras[(tempo + uvria_cBallProj.primeiro) % UVRIA_ANEL_12];
}

static int uvria_absoluto(int v)
{
    return v < 0 ? -v : v;
}

/* Tempo para um atleta com esta rapidez cobrir a distância: tabela de 128 faixas de 0x4000, com meio-termo entre as faixas. */
static int uvria_tempo_para_cobrir(int distancia, int coluna)
{
    int resto = distancia - 0x4000, linha = resto / 0x4000;
    resto -= linha * 0x4000;
    if (linha < 0) linha = 0;
    if (distancia - 0x4000 >= 0x1fc000) { linha = UVRIA_LINHAS_TABELA_12 - 1; resto = 0; }
    return (uvria_GM_iInterceptLookUp[linha][coluna] * (0x4000 - resto) + uvria_GM_iInterceptLookUp[linha + 1][coluna] * resto) / 0x4000;
}

/* _Z25GM_PlayerLimitDistanceDirP7CPlayeriiP6TPoint @003108b8 */
void uvria_GM_PlayerLimitDistanceDir(uvria_Atleta_12 *jogador, int minimo, int lado, const uvria_TPoint *alvo)
{
    int rot = jogador->rot_destino, distancia;
    uvria_TPoint chegada, ponto, afasta;
    if (rot == -3 || rot == -2) chegada = jogador->destino;
    else {
        uvria_TPoint passo = uvria_XMATH_Project(rot, 0x4000);
        chegada.x = jogador->posicao.x + passo.x;
        chegada.y = jogador->posicao.y + passo.y;
    }
    if (alvo) ponto = *alvo;
    else { ponto.x = uvria_cBall.posicao.x; ponto.y = uvria_cBall.posicao.y; }
    distancia = uvria_XMATH_Distance(&ponto, &chegada);
    if (distancia >= minimo && (distancia >= minimo + 0x8000 || uvria_CPlayer_IsStanding(jogador))) return;
    afasta.x = jogador->posicao.x - ponto.x;
    afasta.y = jogador->posicao.y - ponto.y;
    if (lado != 0 && afasta.y * lado < 0) afasta.y = -afasta.y;
    uvria_XMATH_Normalize(&afasta, minimo + 0x8000);
    afasta.x += ponto.x;
    afasta.y += ponto.y;
    uvria_CPlayer_SetMoveDest_ponto(jogador, afasta);
}

/* A bola corre na direção do gol atacado, baixa e mais rápida que o atleta: procura o primeiro ponto em que ele chega antes. */
static bool uvria_corre_para_cortar(uvria_Atleta_12 *j, const uvria_Atleta_12 *rival, int chegada, uvria_TPoint *perto, uvria_TPoint *destino, int *tempo)
{
    int rapidez = uvria_CPlayer_GetAverageRunSpeed(j), quando = chegada + 0x1e, coluna = (rapidez - 0xc74) / 33;
    const uvria_Amostra_12 *bola;
    if (quando < j->espera_giro) quando = j->espera_giro;
    bola = uvria_bola_daqui_a(quando);
    if ((int)__builtin_sqrt((float)(bola->velocidade.x * bola->velocidade.x + bola->velocidade.y * bola->velocidade.y + bola->velocidade.z * bola->velocidade.z))
        <= rapidez * 3 / 2) return false;
    for (; quando < uvria_cBallProj.total; quando += 2) {
        uvria_TPoint3D ponto = uvria_bola_daqui_a(quando)->posicao;
        uvria_TPoint origem = j->pos_futura, alvo = { ponto.x, ponto.y };
        uvria_XMATH_ArcTan(origem.y - alvo.y, alvo.x - origem.x);
        if (uvria_tempo_para_cobrir(uvria_XMATH_Distance(&origem, &alvo), coluna) <= quando && ponto.z < UVRIA_BOLA_BAIXA_12) break;
    }
    if (quando >= uvria_cBallProj.total) return false;
    if (quando >= rival->espera_giro && rival->espera_giro > 9) return false;
    perto->x = uvria_bola_daqui_a(quando)->posicao.x;
    perto->y = uvria_bola_daqui_a(quando)->posicao.y;
    if (uvria_absoluto(perto->x) >= 0x120000 || uvria_absoluto(perto->y) >= 0x1b0000) return false;
    *destino = *perto;
    *tempo = quando;
    uvria_tGame.reinicio[j->time].interceptacao = UVRIA_INTERCEPTANDO_12;
    j->espera_giro = quando;
    j->ponto_tomada = *destino;
    return true;
}

/* O controle pede outra coisa: algum botão apertado ou a alavanca apontada para onde a bola seria tomada. */
static bool uvria_controle_mantem_ponto(uvria_Atleta_12 *j, const uvria_Controle_12 *controle)
{
    int desvio;
    if (controle->botoes[1].ativo || controle->botoes[0].ativo || controle->botoes[2].ativo) return true;
    if ((int16_t)controle->eixo == -1) return false;
    desvio = ((0x2000 - uvria_CPlayer_GetRotPoint(j, j->ponto_tomada) + controle->eixo) & 0x3fff) - 0x2000;
    return uvria_absoluto(desvio) < 0x1000;
}

/* _Z26GM_UpdateInterceptionPointP6TPointPiP7CPlayerP11TController @0030ab50 : guarda: distância zero usa a primeira faixa da tabela, e não a memória antes dela */
void uvria_GM_UpdateInterceptionPoint(uvria_TPoint *destino, int *tempo, uvria_Atleta_12 *j, uvria_Controle_12 *controle)
{
    const uvria_Atleta_12 *rival = uvria_tGame.marcador[1 - j->time];
    int sentido = 1 - 2 * j->time, chegada, vy = uvria_cBall.velocidade.y;
    uvria_TPoint perto;
    if (uvria_tGame.tempo_d <= 7) {
        int falta = 8 - uvria_tGame.tempo_d;
        destino->x = j->posicao.x + j->velocidade.x * falta;
        destino->y = j->posicao.y + j->velocidade.y * falta;
        return;
    }
    if (uvria_cBall.rapidez_plana <= 0x10af && uvria_cBall.posicao.z < 0x4000) {
        *destino = j->ponto_tomada;
        *tempo = j->espera_giro;
        if (j->tempo_bola < 0x20000) {
            int partes = j->tempo_bola > 0x7ff ? (int)(j->tempo_bola >> 10) : 1;
            destino->x = j->posicao.x + (j->ponto_tomada.x - j->posicao.x) * 128 / partes;
            destino->y = j->posicao.y + (j->ponto_tomada.y - j->posicao.y) * 128 / partes;
        }
        return;
    }
    if (uvria_tGame.reinicio[j->time].interceptacao == UVRIA_INTERCEPTANDO_12 && --*tempo >= 0x1f) {
        j->espera_giro = *tempo;
        j->ponto_tomada = *destino;
        return;
    }
    uvria_BALL_PathGetNearestPoint((uvria_TPoint){ j->posicao.x, j->posicao.y }, &perto, &chegada);
    if (*tempo >= 0x1e && vy * sentido >= 1 && uvria_absoluto(vy) > uvria_absoluto(uvria_cBall.velocidade.x)
        && j->posicao.y * sentido > -0x50000 && uvria_cBall.posicao.z < UVRIA_BOLA_BAIXA_12
        && uvria_corre_para_cortar(j, rival, chegada, &perto, destino, tempo)) return;
    if (chegada >= j->espera_giro) {
        if (rival->espera_giro <= chegada) {
            chegada = j->espera_giro - 8;
            if (chegada < rival->espera_giro) chegada = rival->espera_giro;
            if (chegada < 0) chegada = 0;
            perto.x = uvria_bola_daqui_a(chegada)->posicao.x;
            perto.y = uvria_bola_daqui_a(chegada)->posicao.y;
        }
        if (!uvria_controle_mantem_ponto(j, controle)) {
            *destino = perto;
            *tempo = chegada;
            return;
        }
    }
    *destino = j->ponto_tomada;
    *tempo = j->espera_giro;
}

typedef struct { int32_t time; uvria_Ficha_12 destaques[3]; uvria_letra texto[256]; } uvria_CartaDoRival_12;

static void uvria_avanca_turno(void)
{
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
}

/* O auxiliar escreve sobre o próximo adversário: posição, melhor setor e três destaques. */
static void uvria_carta_do_rival(int idioma)
{
    int casa = 0, fora = 0, rival;
    int32_t setor, nota, id;
    uint16_t lugar;
    uvria_CTournament *torneio;
    uvria_letra posicao[256];
    const uvria_letra *nome_torneio, *nome_time, *nome_setor;
    uvria_CartaDoRival_12 carta;
    uvria_CTeamManagement gestao;
    uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(), &casa, &fora);
    rival = casa == uvria_CSeason_GetUserTeamID() ? fora : casa;
    torneio = uvria_CSeason_GetActiveTournament();
    id = uvria_CTournament_GetID(torneio);
    lugar = (uint16_t)(uvria_CTournament_GetTeamLeaguePos(torneio, rival) + 1);
    uvria_FESU_GetTeamPositionText(lugar, posicao);
    nome_torneio = uvria_FESU_GetTournamentName_id(id, false);
    nome_time = uvria_CDataBase_GetTeamName(rival, 2, true, -1);
    uvria_CDataBase_GetTeamStrongestArea(rival, &setor, &nota);
    nome_setor = uvria_FESU_GetTeamAreaPosString(setor);
    carta.time = rival;
    if (idioma == 5 || idioma == 8) uvria_xsprintf(carta.texto, uvria_FTSstring(0x86f), nome_torneio, posicao, nome_time, nome_setor);
    else uvria_xsprintf(carta.texto, uvria_FTSstring(0x86f), nome_time, posicao, nome_torneio, nome_setor);
    uvria_CTeamManagement_cria(&gestao);
    uvria_CTeamManagement_SetDefaults(&gestao, rival, 0, NULL, NULL, NULL);
    for (int i = 0; i < 3; i++) uvria_CTeamManagement_GetBestPlayer(&gestao, &carta.destaques[i], -1, i);
    uvria_CSeason_NewEmail(3, 0x12, 0, uvria_FTSstring(0x879), &carta);
    uvria_CTeamManagement_destroi(&gestao);
}

static void uvria_vai_ao_passo(int passo)
{
    uvria_FE_SetFlowStep(passo);
    uvria_FE_FlowForward();
}

static void uvria_salva_carreira(void)
{
    uvria_CSeason_Save(false, NULL);
}

static void uvria_mostra_objetivos(void)
{
    if (!uvria_CSeason_GetShownSeasonObjectives()) {
        if (!uvria_CSeason_AdvanceToNextActiveTurn()) {
            uvria_CSeason_NextSeason(true);
            uvria_salva_carreira();
            uvria_vai_ao_passo(1);
        }
        uvria_CSeason_SetShownSeasonObjectives(true);
        uvria_CSeason_SetActive(true);
        uvria_avanca_turno();
        uvria_CSeason_SetSimmingSeason(false);
        uvria_salva_carreira();
        if (uvria_CSeason_GetNumSeasonObjectives() != 0) {
            uvria_CFESSeasonObjectives_ms_bForwardOnly = true;
            uvria_FE_Switch(0x2c, true, NULL, NULL);
            return;
        }
    } else if (uvria_CSeason_GetShownFirstEmails()) uvria_FE_SetFlowStep(3);
    uvria_FE_FlowForward();
}

static void uvria_comeca_turno(void)
{
    uvria_CSeason_SetActive(true);
    uvria_CSeason_SetSimmingSeason(false);
    if (uvria_CCompAgents_GetNumAvailableAgents(uvria_CSeason_GetAgents()) == 0)
        uvria_CCompAgents_ProcessWeek(uvria_CSeason_GetAgents(), true);
    if (uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CSeason_GetCoaches()) == 0)
        uvria_CCompCoaches_ProcessWeek(uvria_CSeason_GetCoaches(), true);
    uvria_avanca_turno();
    if (uvria_CSeason_AdvanceToNextActiveTurn()) {
        int32_t manter = 1;
        uvria_TTurnInfo turno;
        uvria_FE_DeleteScreenStack(1, &manter);
        uvria_CSeason_GetCurrentTurnMatchInfo(&turno);
        if (turno.jogos != 0) uvria_CSeason_SetActiveTournamentIndex();
        uvria_avanca_turno();
        uvria_salva_carreira();
        uvria_FE_ForwardToScreen(0x2a, true, NULL, NULL);
    } else uvria_vai_ao_passo(9);
}

static void uvria_prepara_jogo(void)
{
    int casa = -1, fora = 1;
    uvria_CMatchSetup_MatchReset();
    uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(), &casa, &fora);
    uvria_MCU_SetupTournamentMatch(casa, fora, false);
    uvria_CMatchSetup_AdjustTeamLineups(uvria_CSeason_GetActiveTournamentIndex() == 10);
    uvria_FE_ForwardToScreen(0x22, true, NULL, NULL);
}

static void uvria_entra_em_campo(void)
{
    int casa = -1, fora = 1;
    if (uvria_CSeason_GetActiveTournamentIndex() == 10) uvria_CMatchSetup_MatchCpuStatsToUser();
    uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(), &casa, &fora);
    if (!uvria_CMatchSetup_ms_tInfo.retomada && casa == uvria_CSeason_GetUserTeamID()) uvria_CSeason_IncHomeGames();
    uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo, false);
    uvria_CSeason_GenerateCurrentTurnScores(NULL);
    uvria_CCredits_ms_bDuringMatchCredits = false;
    uvria_Context_SwitchTo(1, true);
}

static void uvria_depois_do_jogo(void)
{
    int idioma = uvria_MP_cMyProfile.idioma;
    bool oficial;
    uvria_avanca_turno();
    uvria_CSeason_AdvanceToNextActiveTurn();
    uvria_MCU_GenerateEmail();
    if (uvria_CSeason_GetTurnHasUserMatch(uvria_CSeason_GetCurrentTurn(), &oficial) && uvria_CSeason_GetActiveTournamentIndex() == 0
        && uvria_CTournament_GetCurRound(uvria_CSeason_GetActiveTournament()) >= 2) uvria_carta_do_rival(idioma);
    if (uvria_CSeason_GetEmailCount() == 0 && !uvria_MC_bSearchJobs) {
        uvria_FE_FlowForward();
        return;
    }
    uvria_CSeason_SetShownFirstEmails(true);
    uvria_CFESSeasonEmails_ms_bForwardOnly = true;
    uvria_FE_ForwardToScreen(0x2f, true, &uvria_CSeason_ms_cTeam, NULL);
}

static void uvria_fecha_temporada(void)
{
    bool continua;
    uvria_CTournament *liga;
    uvria_avanca_turno();
    continua = uvria_CSeason_AdvanceToNextActiveTurn();
    liga = uvria_CSeason_GetSpecificTournament_partida(1);
    if (uvria_CTournament_IsTeamAlreadyRelegated(liga, uvria_CSeason_GetUserTeamID()))
        uvria_CSeason_SimSeason(1, uvria_CSeason_GetDate(0x67));
    else if (continua) {
        uvria_vai_ao_passo(1);
        return;
    }
    uvria_CSeason_SetSeasonSummaryInfo();
    uvria_salva_carreira();
    uvria_FE_FlowForward();
}

static void uvria_resumo_dos_objetivos(void)
{
    int32_t manter = 1;
    uvria_FE_DeleteScreenStack(1, &manter);
    if (uvria_CSeason_GetNumSeasonObjectives() != 0) uvria_FE_ForwardToScreen(0x2d, true, NULL, NULL);
    else uvria_FE_FlowForward();
}

static void uvria_vira_temporada(void)
{
    bool demitido = uvria_CSeason_Sack();
    uvria_CSeason_NextSeason(false);
    uvria_salva_carreira();
    if (demitido) uvria_CSeason_SwitchClubAfterSacking();
    else uvria_vai_ao_passo(1);
}

/* _Z20GM_ManagerModeFEFlowv @003590c4 : guarda: os dois times da rodada começam em 0 se a busca não os escrever */
void uvria_GM_ManagerModeFEFlow(void)
{
    if (uvria_FE_iFlowStep < 0) {
        uvria_CSeason_SetActive(false);
        uvria_FE_BackToScreen(true, false, true);
        return;
    }
    switch (uvria_FE_iFlowStep) {
    case 0: uvria_FE_Switch(0x29, true, NULL, NULL); break;
    case 1: uvria_FE_Switch(0x37, true, NULL, NULL); break;
    case 2: uvria_mostra_objetivos(); break;
    case 3:
        if (!uvria_CSeason_GetShownFirstEmails()) uvria_FE_SetFlowStep(8);
        uvria_FE_FlowForward();
        break;
    case 4: uvria_comeca_turno(); break;
    case 5: uvria_prepara_jogo(); break;
    case 6: uvria_entra_em_campo(); break;
    case 7: uvria_FE_FlowForward(); break;
    case 8:
        uvria_MC_bSearchJobs = uvria_CSeason_JobCanBeOffered();
        if (uvria_MC_bSearchJobs) uvria_CCompAgents_SetAgentRandomOffer(uvria_CSeason_GetAgents());
        uvria_FE_FlowForward();
        break;
    case 9: uvria_depois_do_jogo(); break;
    case 10: uvria_fecha_temporada(); break;
    case 11: uvria_resumo_dos_objetivos(); break;
    case 12: uvria_vira_temporada(); break;
    default: break;
    }
}

enum { UVRIA_AMOSTRAS_PASSE_12 = 100, UVRIA_TOTAL_AMOSTRAS_12 = 8000 };
extern float sinf(float);
extern float cosf(float);

/* Quanto a bola já andou na amostra pedida: 80 rapidezes com 100 amostras, uma a cada dois quadros. */
static int uvria_alcance_do_passe(const int32_t *alcances, int faixa, int amostra)
{
    int i = faixa * UVRIA_AMOSTRAS_PASSE_12 + amostra;
    return alcances[i < UVRIA_TOTAL_AMOSTRAS_12 ? i : UVRIA_TOTAL_AMOSTRAS_12 - 1];
}

static float uvria_radianos(int dobro)
{
    return (float)dobro * 3.14159274f * 6.10351562e-05f;
}

static uvria_TPoint uvria_ponto_no_rumo(uvria_TPoint de, int rot, int distancia)
{
    int seno = (int)((double)sinf(uvria_radianos(rot * 2)) * 16384.0) / 16;
    int cosseno = (int)((double)cosf(uvria_radianos(rot * 2)) * 16384.0) / 16;
    return (uvria_TPoint){ de.x + distancia * seno / 1024, de.y + distancia * -cosseno / 1024 };
}

static bool uvria_atleta_chega(const uvria_Atleta_12 *j, uvria_TPoint alvo, int coluna, int prazo)
{
    uvria_TPoint origem = j->pos_futura;
    uvria_XMATH_ArcTan(origem.y - alvo.y, alvo.x - origem.x);
    return uvria_tempo_para_cobrir(uvria_XMATH_Distance(&origem, &alvo), coluna) <= prazo;
}

/* Em quantos quadros o atleta corta a bola que sai de um ponto num rumo: -1 se não corta antes do limite. */
static int uvria_tempo_de_corte(uvria_Atleta_12 *j, uvria_TPoint de, int rot, int rapidez, uvria_TPoint *destino, int limite, const int32_t *alcances, const int32_t *primeiros)
{
    int faixa, minimo, espera = 0, corrida, distancia, direto, alvo, i = 0, quando, coluna, meio, fim;
    bool chega = false;
    rapidez = uvria_XMATH_Clamp(rapidez, 0, 0x5265);
    faixa = (rapidez + 133) / 267;
    minimo = 10 + 2 * primeiros[faixa];
    if (minimo > limite) return -1;
    if (!uvria_PLY_RUN_OK(j)) espera = uvria_CPlayer_GetAnimTime(j);
    corrida = uvria_CPlayer_GetInterceptRunSpeed(j);
    {
        int dx = (de.x - j->posicao.x) / 256, dy = (de.y - j->posicao.y) / 256;
        distancia = (int)__builtin_sqrt((float)(dx * dx + dy * dy)) * 256;
    }
    direto = distancia / (corrida + rapidez);
    if (direto > minimo) minimo = direto;
    if (minimo >= limite) return -1;
    {
        int abertura = ((rot - uvria_CPlayer_GetRotPoint(j, de)) * 2 & 0x7ffe) - 0x4000;
        alvo = (int)((double)cosf(uvria_radianos(abertura)) * 16384.0) / 128 * distancia / 128;
    }
    while (i < UVRIA_AMOSTRAS_PASSE_12 && alcances[faixa * UVRIA_AMOSTRAS_PASSE_12 + i] <= alvo) i++;
    quando = 10 + 2 * i;
    coluna = (corrida - 0xc74) / 33;
    if (quando < limite) {
        uvria_TPoint ponto = uvria_ponto_no_rumo(de, rot, uvria_alcance_do_passe(alcances, faixa, i));
        if (quando > minimo && uvria_atleta_chega(j, ponto, coluna, quando - espera)) {
            chega = true;
            limite = quando;
        } else if (quando > minimo) minimo = quando;
    }
    if (minimo < espera) minimo = espera;
    fim = limite;
    meio = (fim + minimo + 1) / 2;
    do {
        uvria_TPoint ponto = uvria_ponto_no_rumo(de, rot, uvria_alcance_do_passe(alcances, faixa, (meio - 10) / 2));
        if (uvria_atleta_chega(j, ponto, coluna, meio - espera)) fim = meio;
        else minimo = meio;
        meio = (fim + minimo + 1) / 2;
    } while (fim - minimo > 1);
    if (meio >= limite) {
        if (!chega) return -1;
        meio = limite;
    }
    *destino = uvria_ponto_no_rumo(de, rot, uvria_alcance_do_passe(alcances, faixa, (meio - 10) / 2));
    return meio;
}

/* _Z23GM_GetPassInterceptTimeP7CPlayer6TPointiiPS1_i @0030dfe0 : guarda: amostra além da tabela usa a última; distância zero usa a primeira faixa */
int uvria_GM_GetPassInterceptTime(uvria_Atleta_12 *j, uvria_TPoint de, int rot, int rapidez, uvria_TPoint *destino, int limite)
{
    return uvria_tempo_de_corte(j, de, rot, rapidez, destino, limite, uvria_CBall_s_iPassProjectionLength, uvria_CBall_s_iPassProjectionLength_COKTime);
}

/* _Z22GM_GetLobInterceptTimeP7CPlayer6TPointiiPS1_i @0030e8e0 : guarda: amostra além da tabela usa a última; distância zero usa a primeira faixa */
int uvria_GM_GetLobInterceptTime(uvria_Atleta_12 *j, uvria_TPoint de, int rot, int rapidez, uvria_TPoint *destino, int limite)
{
    return uvria_tempo_de_corte(j, de, rot, rapidez, destino, limite, uvria_CBall_s_iLobProjectionLength, uvria_CBall_s_iLobProjectionLength_COKTime);
}

enum { UVRIA_SEM_CORTE_12 = 0x140, UVRIA_CAIDO_12 = 0xb, UVRIA_LATERAL_X_12 = 0x128000, UVRIA_FUNDO_Y_12 = 0x1b8000 };
enum { UVRIA_ALTURA_PE_12 = 0xc000, UVRIA_ALTURA_CABECA_12 = 0x12666, UVRIA_ALTURA_MAOS_12 = 0x18000 };

/* Entre que quadros a bola fica ao alcance do pé, da cabeça e das mãos do goleiro. */
typedef struct { int de, ate; } uvria_Faixa_12;
typedef struct { uvria_Faixa_12 pe, cabeca, maos; int rapida, total; } uvria_JanelaDaBola_12;

/* Percorre a trajetória prevista: quando a bola sai do campo, quando cruza a linha do gol e quando está ao alcance. */
static uvria_JanelaDaBola_12 uvria_le_trajetoria(void)
{
    int total = uvria_cBallProj.total < UVRIA_ANEL_12 ? uvria_cBallProj.total : UVRIA_ANEL_12;
    uvria_JanelaDaBola_12 janela = { { 0, total }, { 0, total }, { 0, total }, 0, total };
    uvria_cBall.tempo_previsao = UVRIA_SEM_CORTE_12;
    uvria_cBall.tempo_chute = UVRIA_SEM_CORTE_12;
    for (int i = 0; i <= total; i++) {
        const uvria_Amostra_12 *a = uvria_bola_daqui_a(i);
        int z = a->posicao.z, vx = a->velocidade.x / 32, vy = a->velocidade.y / 32;
        int x = uvria_absoluto(a->posicao.x), y = uvria_absoluto(a->posicao.y);
        bool ligeira = a->restante[3] >= 0x2ef0;
        if (ligeira || z > UVRIA_ALTURA_PE_12) janela.pe.de = i + 1;
        else if (i < janela.pe.ate) janela.pe.ate = i;
        if (ligeira || z > UVRIA_ALTURA_CABECA_12) janela.cabeca.de = i + 1;
        else if (i < janela.cabeca.ate) janela.cabeca.ate = i;
        if (ligeira || z > UVRIA_ALTURA_MAOS_12) janela.maos.de = i + 1;
        else if (i < janela.maos.ate) janela.maos.ate = i;
        if (vx * vx + vy * vy > 0x6184) janela.rapida = i;
        if (i < uvria_cBall.tempo_previsao && (x > 0x129866 || y > 0x1b9866)) {
            uvria_cBall.tempo_previsao = i;
            uvria_cBall.ponto_saida = a->posicao;
        }
        if (i < uvria_cBall.tempo_chute && x < 0x40000 && y > 0x1b9866) {
            uvria_cBall.tempo_chute = i;
            uvria_cBall.ponto_chute = a->posicao;
        }
    }
    return janela;
}

/* O atleta em corrida para a bola: rapidez, coluna da tabela e quadros até ficar livre. */
typedef struct { uvria_Atleta_12 *j; int rapidez, coluna, espera; } uvria_Corredor_12;

static bool uvria_chega_no_quadro(const uvria_Corredor_12 *c, int quando)
{
    uvria_TPoint3D bola = uvria_bola_daqui_a(quando)->posicao;
    return uvria_atleta_chega(c->j, (uvria_TPoint){ bola.x, bola.y }, c->coluna, quando - c->espera);
}

static int uvria_distancia_plana(uvria_TPoint a, uvria_TPoint3D b)
{
    int dx = (a.x - b.x) / 256, dy = (a.y - b.y) / 256;
    return (int)__builtin_sqrt((float)(dx * dx + dy * dy)) * 256;
}

/* Pode subir de cabeça? Só de frente para a bola e livre de marcação, ou perto de um gol. */
static bool uvria_pode_cabecear(uvria_Atleta_12 *j, int time)
{
    int giro;
    if (j->ajuste_disputa >= 0x1000 && j->ajuste_disputa >> 14 > 8) return false;
    if (j->ajuste_disputa >= 0x1000 && uvria_tGame.distancia_gol[1 - time] >= 0x80000 && uvria_tGame.distancia_gol[time] >= 0x40000) return false;
    giro = ((uvria_CPlayer_GetRotPoint_3d(j, uvria_cBall.posicao) + 0x2000 - j->rot) & 0x3fff) - 0x2000;
    return giro < 0x1000;
}

/* Quando a bola vinha com pouca mudança, o corte de antes ainda serve: confere só os quadros vizinhos. */
static int uvria_corte_anterior(const uvria_Corredor_12 *c, int altura)
{
    static const int8_t vizinhos[4] = { -1, -2, 0, 1 };
    int antes = c->j->espera_giro;
    if (uvria_tGame.transicao_equipe < 2 || antes < 2 || antes > 0x3b || antes >= uvria_cBallProj.total) return -1;
    if (antes < 0xf) return antes - 1;
    for (int i = 0; i < 4; i++)
        if (uvria_bola_daqui_a(antes + vizinhos[i])->posicao.z <= altura && uvria_chega_no_quadro(c, antes + vizinhos[i])) return antes + vizinhos[i];
    return -1;
}

/* Antes de a bola perder força: cruza a linha dela com o atleta e procura de dois em dois quadros. */
static int uvria_corte_na_bola_rapida(const uvria_Corredor_12 *c, int de, int rapida)
{
    uvria_TPoint3D inicio, fim;
    uvria_TPoint encontro;
    int fracao, ate;
    if (rapida == 0 || rapida <= de || de >= uvria_cBall.tempo_previsao) return -1;
    inicio = uvria_bola_daqui_a(de)->posicao;
    fim = uvria_bola_daqui_a(rapida)->posicao;
    uvria_XMATH_LineIntersect((const uvria_TPoint *)&inicio, (const uvria_TPoint *)&fim, (const uvria_TPoint *)&c->j->posicao, &encontro, &fracao);
    if (fracao < 0) return uvria_chega_no_quadro(c, de) ? de : -1;
    if (fracao > 0x400) {
        if (!uvria_chega_no_quadro(c, rapida)) return -1;
    } else {
        int meio = de + fracao * (rapida - de) / 1024;
        if (uvria_distancia_plana(encontro, c->j->posicao) >= meio * c->rapidez && !uvria_chega_no_quadro(c, meio)) return -1;
    }
    ate = rapida < uvria_cBall.tempo_previsao ? rapida : uvria_cBall.tempo_previsao;
    for (int q = de; q < ate; q += 2)
        if (uvria_chega_no_quadro(c, q)) return q;
    return -1;
}

/* O primeiro quadro em que o atleta alcança a bola. */
static int uvria_quando_corta(uvria_Atleta_12 *j, int time, int k, const uvria_JanelaDaBola_12 *janela)
{
    uvria_Corredor_12 c = { j, 0, 0, 0 };
    uvria_Faixa_12 faixa;
    int altura, minima, limite, quando, meio, baixo;
    if (k == 0 && uvria_tGame.lado_posse != time) { faixa = janela->maos; minima = UVRIA_ALTURA_MAOS_12; }
    else if (uvria_pode_cabecear(j, time)) { faixa = janela->cabeca; minima = UVRIA_ALTURA_CABECA_12; }
    else { faixa = janela->pe; minima = UVRIA_ALTURA_PE_12; }
    altura = j->dist_tomada > minima ? j->dist_tomada : minima;
    c.rapidez = uvria_CPlayer_GetInterceptRunSpeed(j);
    c.coluna = (c.rapidez - 0xc74) / 33;
    if (!uvria_PLY_ACT_OK(j)) {
        if (j->acao.bloqueada && uvria_CPlayer_GetActionTime(j) >= 0) return uvria_CPlayer_GetActionTime(j);
        c.espera = uvria_CPlayer_GetActOKTime(j);
        if (faixa.ate != 0 && faixa.ate < c.espera) faixa.ate = c.espera;
    }
    quando = uvria_corte_anterior(&c, altura);
    if (quando >= 0) return quando;
    limite = uvria_cBall.tempo_previsao < janela->total ? uvria_cBall.tempo_previsao : janela->total;
    if (faixa.ate != 0 && uvria_chega_no_quadro(&c, faixa.ate)) return faixa.ate;
    quando = uvria_cBall.tempo_quique;
    if (quando < UVRIA_SEM_CORTE_12 && faixa.de > quando && uvria_chega_no_quadro(&c, quando)) return quando;
    quando = uvria_corte_na_bola_rapida(&c, faixa.de, janela->rapida);
    if (quando >= 0) return quando;
    baixo = janela->rapida > faixa.de ? janela->rapida : faixa.de;
    quando = (int)(j->tempo_bola / (uint32_t)(uvria_cBall.rapidez_plana | 1));
    if (quando < baixo) quando = baixo;
    if (quando < limite && uvria_chega_no_quadro(&c, quando)) meio = (baixo + quando + 1) / 2;
    else meio = quando = limite;
    do {
        if (uvria_chega_no_quadro(&c, meio)) quando = meio;
        else baixo = meio;
        meio = (quando + baixo + 1) / 2;
    } while (quando - baixo > 2);
    return quando;
}

/* Guarda no atleta onde e quando ele toma a bola, sem sair do campo. */
static void uvria_anota_corte(uvria_Atleta_12 *j, int quando, int total)
{
    uvria_TPoint3D ponto;
    const uvria_TPoint *origem = (const uvria_TPoint *)&uvria_cBall.posicao;
    if (quando < uvria_cBallProj.total && quando < uvria_cBall.tempo_previsao) {
        j->espera_giro = quando;
        if (j->posse && uvria_PLY_ACT_OK(j) && j->tempo_bola < 0x10000) j->espera_giro /= 2;
    } else j->espera_giro = UVRIA_SEM_CORTE_12;
    ponto = uvria_bola_daqui_a(quando < total ? quando : total)->posicao;
    j->ponto_tomada.x = ponto.x;
    j->ponto_tomada.y = ponto.y;
    j->dist_tomada = ponto.z;
    if (ponto.x > UVRIA_LATERAL_X_12) uvria_XMATH_ClipVectorX(origem, &j->ponto_tomada, UVRIA_LATERAL_X_12);
    else if (ponto.x < -UVRIA_LATERAL_X_12) uvria_XMATH_ClipVectorX(origem, &j->ponto_tomada, -UVRIA_LATERAL_X_12);
    if (j->ponto_tomada.y > UVRIA_FUNDO_Y_12) uvria_XMATH_ClipVectorY(origem, &j->ponto_tomada, UVRIA_FUNDO_Y_12);
    else if (j->ponto_tomada.y < -UVRIA_FUNDO_Y_12) uvria_XMATH_ClipVectorY(origem, &j->ponto_tomada, -UVRIA_FUNDO_Y_12);
}

static void uvria_cortes_da_bola_solta(int primeiro, int depois)
{
    uvria_JanelaDaBola_12 janela = uvria_le_trajetoria();
    for (int t = primeiro; t < depois; t++)
        for (int k = 0; k < 11; k++) {
            uvria_Atleta_12 *j = uvria_tGame.jogadores[t][k];
            if (j->expulso || j->estado == UVRIA_CAIDO_12) {
                j->espera_giro = 10000;
                j->ponto_tomada = (uvria_TPoint){ 0, 0 };
            } else uvria_anota_corte(j, uvria_quando_corta(j, t, k, &janela), janela.total);
        }
}

static void uvria_sem_corte(uvria_Atleta_12 *j)
{
    uvria_TPoint3D ponto = uvria_bola_daqui_a(uvria_cBallProj.total)->posicao;
    j->espera_giro = UVRIA_SEM_CORTE_12;
    j->ponto_tomada.x = ponto.x;
    j->ponto_tomada.y = ponto.y;
    j->dist_tomada = ponto.z;
}

/* Quando o atleta alcança a bola conduzida, que segue reta: resolve a equação do segundo grau do encontro. */
static void uvria_corta_a_conducao(uvria_Atleta_12 *j, uvria_TPoint passo)
{
    float dx = (float)passo.x, dy = (float)passo.y, x = (float)j->pos_futura.x, y = (float)j->pos_futura.y;
    float bx, by, ritmo, a, b, c, resto, raiz, menor, maior;
    int espera = 0, quando;
    if (!uvria_PLY_ACT_OK(j)) espera = uvria_CPlayer_GetActOKTime(j);
    bx = (float)(uvria_cBall.posicao.x + espera * passo.x);
    by = (float)(uvria_cBall.posicao.y + espera * passo.y);
    quando = uvria_CPlayer_GetAverageRunSpeed(j);
    ritmo = (float)(uvria_CPlayer_GetSprintSpeed(j) + quando) * 0.5f;
    a = (dx * dx + dy * dy) - ritmo * ritmo;
    b = ((by + by) * dy + (dx * (bx + bx) - dx * (x + x))) - dy * (y + y);
    c = (y * y + (by * by + ((bx * bx + x * x) - (bx + bx) * x))) - (by + by) * y;
    resto = b * b + c * (a * -4.0f);
    if (resto < 0.0f) {
        uvria_sem_corte(j);
        return;
    }
    raiz = __builtin_sqrtf(resto);
    menor = (raiz - b) / (a + a);
    maior = (-b - raiz) / (a + a);
    if (menor > maior) { float troca = menor; menor = maior; maior = troca; }
    if (menor < 0.0f) menor = maior;
    if (menor < 0.0f) {
        uvria_sem_corte(j);
        return;
    }
    quando = espera + (int)menor + 0xf;
    j->espera_giro = quando;
    j->ponto_tomada.x = uvria_cBall.posicao.x + quando * passo.x;
    j->ponto_tomada.y = uvria_cBall.posicao.y + quando * passo.y;
}

/* Alguém conduz a bola: ela segue no ritmo dele, um pouco abaixo da corrida. */
static void uvria_cortes_da_conducao(uvria_Atleta_12 *dono, int primeiro, int depois)
{
    int ritmo = uvria_CPlayer_GetAverageRunSpeed(dono) * 7 / (uvria_cBall.rapidez_plana > 0x536 ? 8 : 16), quando;
    uvria_TPoint passo = uvria_ponto_no_rumo((uvria_TPoint){ 0, 0 }, uvria_XMATH_ArcTan(-uvria_cBall.velocidade.y, uvria_cBall.velocidade.x), ritmo);
    for (int t = primeiro; t < depois; t++)
        for (int k = 0; k < 11; k++) {
            uvria_Atleta_12 *j = uvria_tGame.jogadores[t][k];
            if (j->expulso) j->espera_giro = UVRIA_SEM_CORTE_12;
            else uvria_corta_a_conducao(j, passo);
        }
    quando = (int)(dono->tempo_bola / (uint32_t)ritmo);
    dono->espera_giro = quando;
    dono->ponto_tomada.x = uvria_cBall.posicao.x + uvria_cBall.velocidade.x * quando;
    dono->ponto_tomada.y = uvria_cBall.posicao.y + uvria_cBall.velocidade.y * quando;
    uvria_cBall.tempo_previsao = UVRIA_SEM_CORTE_12;
    uvria_cBall.tempo_chute = UVRIA_SEM_CORTE_12;
}

/* Quem do time chega primeiro à bola. O controlado leva vantagem de um quarto do tempo. */
static void uvria_escolhe_mais_perto(int time)
{
    uvria_Atleta_12 *const *equipe = uvria_tGame.jogadores[time];
    int primeiro = uvria_tGame.grupos[time].lista[0]->numero, menor, segundo = uvria_tGame.segundo[time];
    menor = equipe[primeiro]->espera_giro * 3 / 4;
    for (int k = 0; k < 11; k++)
        if (equipe[k]->espera_giro < menor) { menor = equipe[k]->espera_giro; primeiro = k; }
    for (int k = 1; k < 11; k++)
        if (equipe[k]->espera_giro < uvria_tGame.tempo_segundo[time]) segundo = k;
    if (menor >= uvria_cBallProj.total) primeiro = uvria_GM_GetPlayerNearestPoint(time, uvria_cBall.parada, -1, NULL);
    uvria_tGame.candidato[time] = primeiro;
    uvria_tGame.segundo[time] = segundo;
    uvria_tGame.tempo_bola_equipe[time] = equipe[primeiro]->espera_giro;
    uvria_tGame.tempo_segundo[time] = equipe[segundo]->espera_giro;
    uvria_tGame.marcador[time] = equipe[primeiro];
}

/* _Z30GM_CalcPlayerBallInterceptionsi @0030bc40 : guarda: distância zero usa a primeira faixa da tabela
 * Com time -1 refaz os dois times; senão refaz um, e o outro só desconta um quadro. */
void uvria_GM_CalcPlayerBallInterceptions(int time)
{
    uvria_Atleta_12 *dono;
    int primeiro = time == -1 ? 0 : time, depois = time == -1 ? 2 : time + 1, lado;
    uvria_CBallProj_EnsureProj(&uvria_cBallProj, 0x1e);
    dono = uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    if (dono->posse && dono->dist_bola >> 10 <= 8) uvria_cortes_da_conducao(dono, primeiro, depois);
    else uvria_cortes_da_bola_solta(primeiro, depois);
    if (time != -1)
        for (int k = 0; k < 11; k++) {
            uvria_Atleta_12 *j = uvria_tGame.jogadores[1 - time][k];
            if (j->espera_giro != 0 && j->espera_giro < UVRIA_SEM_CORTE_12) j->espera_giro--;
        }
    for (int t = 0; t < 2; t++) uvria_escolhe_mais_perto(t);
    lado = uvria_tGame.tempo_bola_equipe[0] >= uvria_tGame.tempo_bola_equipe[1];
    uvria_tGame.lado_mais_perto = lado;
    uvria_tGame.bola_livre = uvria_tGame.jogadores[lado][uvria_tGame.candidato[lado]]->ponto_tomada;
    for (int i = 22; i < uvria_tGame.total; i++) uvria_tGame.atletas[i].espera_giro = 0x7fffffff;
}
