/* Torneio da carreira: o que muda quando uma rodada termina (classificação, copa, forma dos times, números e avisos). */
#include "uvria_CTournament_11.h"
#include "uvria_CMyProfile.h"
#include "uvria_CTeamManagement.h"
#include "uvria_Partida_12.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(sTournamentRoundString) extern uvria_letra uvria_sTournamentRoundString[256];
UVRIA_JOGO(_ZN12CLeagueTable6UpdateEP20TTournamentRoundInfo) extern void uvria_CLeagueTable_Update(uvria_Classificacao_11 *este, uvria_Rodada_11 *rodada);
UVRIA_JOGO(_ZN12CLeagueTable35IsTeamGuaranteedAtLeastThisPositionEiii) extern bool uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, int32_t lugar);
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(const uvria_Torneio_11 *este, int32_t time, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN11CTournament14GetRoundStringE13ETournamentIDibii) extern const uvria_letra *uvria_CTournament_GetRoundString(int32_t torneio, int32_t total, bool curto, int32_t rodada, int32_t jogo);
UVRIA_JOGO(_ZN11CTournament31UpdateSimulatedGamesPlayerStatsEP19TTournamentTeamStatiiiiiib) extern void uvria_CTournament_UpdateSimulatedGamesPlayerStats(uvria_Torneio_11 *este, uvria_NumerosDoTime_11 *numeros, int32_t lugar, int32_t sobra, int32_t gols, int32_t amarelos, int32_t vermelhos, int32_t adversario, bool sobra_2);
UVRIA_JOGO(_ZN11CTournament16GetHighStatsInfoEiP13THighStatInfoS1_S1_S1_) extern void uvria_CTournament_GetHighStatsInfo(const uvria_Torneio_11 *este, int32_t total, uvria_Destaque_11 *gols, uvria_Destaque_11 *assistencias, uvria_Destaque_11 *amarelos, uvria_Destaque_11 *vermelhos);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern uvria_Torneio_11 *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z18MCU_GetEmailSender16ETournamentIndex) extern int32_t uvria_MCU_GetEmailSender(int32_t torneio);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool atual, int32_t idioma);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_12 *sai, int32_t jogador, int32_t time, bool completo, void *rom, int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_Ficha_12 *jogador, float largura);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t valor, int32_t a, int32_t b, int32_t inicio, int32_t fim);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, void *personalizado, uvria_Ficha_12 *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement13GetBestPlayerER11TPlayerInfoii) extern void uvria_CTeamManagement_GetBestPlayer(uvria_CTeamManagement *este, uvria_Ficha_12 *sai, int32_t a, int32_t b);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_Time_12 *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(const uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
typedef struct { int32_t minuto; uint8_t tipo; } uvria_TempoDoGol_11;       /* TGoalTime; tipo 0 = gol a favor */
UVRIA_JOGO(_Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime) extern void uvria_STAT_GetGoalTimes(int32_t lado, uvria_Ficha_12 *jogador, int32_t *quantidade, uvria_TempoDoGol_11 *gols);
UVRIA_JOGO(_ZN17CManagerModeStats25CheckForPlayerStatRecordsEP21TTournamentPlayerStatP11TPlayerInfo) extern void uvria_CManagerModeStats_CheckForPlayerStatRecords(uvria_NumerosDoTreinador *este, const uvria_NumerosDoJogador_11 *numeros, const uvria_Ficha_12 *jogador);

enum { UVRIA_JOGO_UNICO_11, UVRIA_IDA_11, UVRIA_VOLTA_11 };         /* a fase da copa que acabou */
enum { UVRIA_PASSOU_11 = 1, UVRIA_PASSOU_NOS_PENALTIS_11 = 2 };     /* uvria_Rodada_11.resultado */

static bool na_lista(const uint16_t *times, int32_t total, int32_t time)
{
    for (int32_t i = 0; i < total; i++) if (times[i] == time) return true;
    return false;
}
static bool so_titulo(int32_t id) { return (uint32_t)id - 7 < 3; }      /* 7, 8 e 9: decididos em um jogo, sem e-mail */
static bool sem_nome_da_fase(int32_t id) { return so_titulo(id) || id == 0x1a || (id >= 0x32 && id <= 0x36) || (id >= 0x3b && id <= 0x3e); }

static bool ganhou(const uvria_Torneio_11 *este, int32_t time)
{
    if (!este->liga) return este->atual->total == 1 && este->atual->times[0] == time;
    if (este->rodada < este->rodadas - 1) return false;
    const uvria_Classificacao_11 *tabela = este->tabela;
    for (int32_t g = 0, primeiro = 0; g < tabela->grupos; primeiro += tabela->times_por_grupo[g++])
        if (tabela->linhas[primeiro].time == time) return true;
    return false;
}

/* _ZN11CTournament12UpdateLeagueEP20TTournamentRoundInfoiR21TSeasonMatchOtherInfo @0035067c
*/
void uvria_CTournament_UpdateLeague(uvria_Torneio_11 *este, uvria_Rodada_11 *rodada, int32_t fase, uvria_ResultadoDaSemana_11 *resultado)
{
    (void)fase;
    if (!este->liga) return;
    uvria_CLeagueTable_Update(este->tabela, rodada);
    resultado->eliminado = false;
    este->rodada++;
    resultado->campeao = ganhou(este, uvria_CSeason_GetUserTeamID());
}

/* _ZN11CTournament19StoreTeamsAndScoresEP20TTournamentRoundInfo @003503d4 : a rodada que acabou vira a anterior
*/
void uvria_CTournament_StoreTeamsAndScores(uvria_Torneio_11 *este, const uvria_Rodada_11 *rodada)
{
    uvria_Rodada_11 *anterior = este->anterior;
    anterior->total = rodada->total;
    anterior->grupos = rodada->grupos;
    if (!rodada->total) return;
    for (int32_t i = 0; i < rodada->total; i++) {
        anterior->times[i] = rodada->times[i];
        anterior->gols[i] = rodada->gols[i];
        anterior->resultado[i] = rodada->resultado[i];
        memcpy(anterior->autores[i].gols, rodada->autores[i].gols, UVRIA_GOLS_POR_TIME_11 * sizeof *rodada->autores[i].gols);
    }
    memcpy(anterior->times_por_grupo, rodada->times_por_grupo, rodada->grupos);
}

static uvria_NumerosDoTime_11 *numeros_do(const uvria_Torneio_11 *este, int32_t time)
{
    uvria_NumerosDoTime_11 *achou = NULL;
    for (int32_t i = 0; i < este->total; i++) if (este->numeros[i].time == time) achou = este->numeros + i;
    return achou;
}
static void soma_gols(uvria_NumerosDoTime_11 *time, uint8_t gols, uint8_t levou)
{
    if (!time) return;
    uint8_t forma = (uint8_t)(time->forma + gols * 3);
    time->forma = forma < levou * 2 ? 0 : (uint8_t)(forma - levou * 2);
}
static void soma_forma(uvria_NumerosDoTime_11 *time, int32_t pontos) { if (time) time->forma = (uint8_t)(time->forma + pontos); }

/* _ZN11CTournament15UpdateTeamStatsEP20TTournamentRoundInfob @003514c4 : a forma sobe com gols, defesa sem levar gol e vitória sobre time mais forte
*/
void uvria_CTournament_UpdateTeamStats(uvria_Torneio_11 *este, const uvria_Rodada_11 *rodada, bool simulada)
{
    (void)simulada;
    if (!rodada || !este->conta_numeros || !rodada->times || !rodada->gols) return;
    for (int32_t i = 0; i + 1 < rodada->total; i += 2) {
        if (rodada->times[i] == UVRIA_SEM_TIME_11) continue;
        uvria_NumerosDoTime_11 *casa = numeros_do(este, rodada->times[i]), *fora = numeros_do(este, rodada->times[i + 1]);
        const uvria_Time_16 *time_casa = uvria_CDataBase_GetTeamByID(rodada->times[i]), *time_fora = uvria_CDataBase_GetTeamByID(rodada->times[i + 1]);
        int32_t nota_casa = time_casa ? time_casa->nota : 0, nota_fora = time_fora ? time_fora->nota : 0;
        uint8_t gols_casa = rodada->gols[i], gols_fora = rodada->gols[i + 1];
        soma_gols(casa, gols_casa, gols_fora);
        soma_gols(fora, gols_fora, gols_casa);
        if (!gols_casa) soma_forma(fora, 4);
        if (!gols_fora) soma_forma(casa, 4);
        if (gols_casa == gols_fora) {
            int32_t folga = nota_casa - nota_fora;
            soma_forma(folga < 0 ? casa : fora, uvria_XMATH_InterpolateClamp(folga < 0 ? -folga : folga, 0, 15, 4, 8));
            continue;
        }
        int32_t folga = gols_casa > gols_fora ? nota_casa - nota_fora : nota_fora - nota_casa;
        soma_forma(gols_casa > gols_fora ? casa : fora, folga > 0 ? 12 : uvria_XMATH_InterpolateClamp(-folga, 0, 30, 12, 24));
    }
}

static int32_t lugar_do(const uvria_NumerosDoTime_11 *time, int32_t jogador)
{
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++) if (time->jogadores[i].id == jogador) return i;
    return -1;
}

/* o que a partida jogada soma nos números de um time */
static void soma_partida(uvria_NumerosDoTime_11 *time, const uvria_CTeamLineup *escalados, int32_t lado, int32_t por_gol, int32_t por_passe, int32_t id)
{
    if (!time || !escalados) return;
    for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(escalados); i++) {
        int32_t lugar = lugar_do(time, uvria_CTeamLineup_GetID(escalados, i));
        uvria_Ficha_12 *ficha = uvria_tGame.times[lado].elenco + i;
        if (lugar < 0 || !ficha) continue;
        uvria_NumerosDoJogador_11 *n = time->jogadores + lugar;
        uvria_TempoDoGol_11 gols[64];
        int32_t total = 0;
        if ((i < 11 && !(ficha->substituicao & 4)) || (ficha->substituicao & 8)) { n->jogos++; n->forma++; }
        if (ficha->substituicao & 4) n->entrou++;
        memset(gols, 0, sizeof gols);
        uvria_STAT_GetGoalTimes(lado, ficha, &total, gols);
        for (int32_t g = 0; g < total; g++) if (!gols[g].tipo) { n->gols++; n->forma = (uint8_t)(n->forma + por_gol); }
        if (ficha->assistencias) { n->assistencias = (uint8_t)(n->assistencias + ficha->assistencias); n->forma = (uint8_t)(n->forma + por_passe); }
        if (ficha->cartao == 2) { n->vermelhos++; n->forma = (uint8_t)(n->forma - 3); }
        else if (ficha->cartao == 1) { n->amarelos++; n->forma--; }
        if (id == uvria_CSeason_GetUserTeamID()) uvria_CManagerModeStats_CheckForPlayerStatRecords(&uvria_MP_cMyProfile.estatisticas.treinador, n, ficha);
    }
}

/* _ZN11CTournament17UpdatePlayerStatsEP20TTournamentRoundInfob @00351738 : a partida jogada conta de verdade; as outras são sorteadas
*/
void uvria_CTournament_UpdatePlayerStats(uvria_Torneio_11 *este, const uvria_Rodada_11 *rodada, bool simulada)
{
    int32_t mandante = uvria_tGame.times[0].id, visitante = uvria_tGame.times[1].id;
    if (!este->conta_numeros) return;
    for (int32_t i = 0; i < rodada->total; i += 2) {
        if (i + 1 >= rodada->total || rodada->times[i] == UVRIA_SEM_TIME_11) continue;
        int32_t id_casa = rodada->times[i], id_fora = rodada->times[i + 1];
        uvria_NumerosDoTime_11 *casa = numeros_do(este, id_casa), *fora = id_fora == id_casa ? NULL : numeros_do(este, id_fora);
        if (id_casa != mandante || simulada || id_fora != visitante) {
            int32_t gols_casa = rodada->gols[i], gols_fora = rodada->gols[i + 1];
            uvria_XSYS_Random(4);       /* sobra da original */
            int32_t amarelos_casa = uvria_XSYS_Random(3), amarelos_fora = uvria_XSYS_Random(3);
            int32_t vermelhos_casa = uvria_XSYS_Random(10) == 0, vermelhos_fora = uvria_XSYS_Random(10) == 0;
            if (!casa || !fora) continue;
            uvria_CTournament_UpdateSimulatedGamesPlayerStats(este, casa, i, 0, gols_casa, amarelos_casa, vermelhos_casa, fora->time, false);
            uvria_CTournament_UpdateSimulatedGamesPlayerStats(este, fora, i + 1, 0, gols_fora, amarelos_fora, vermelhos_fora, casa->time, false);
            continue;
        }
        int32_t usuario = uvria_CSeason_GetUserTeamID();
        int32_t nota = uvria_CDataBase_GetTeamRating(mandante == usuario ? mandante : visitante);
        int32_t folga = nota - uvria_CDataBase_GetTeamRating(mandante == usuario ? visitante : mandante);
        int32_t por_gol = uvria_XMATH_InterpolateClamp(folga, 0, 15, 2, 5), por_passe = uvria_XMATH_InterpolateClamp(folga, 0, 15, 1, 3);
        uvria_XMATH_InterpolateClamp(folga, 0, 15, 2, 4);       /* sobra da original */
        const uvria_CTeamLineup *escala_casa = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(uvria_tGame.times));
        const uvria_CTeamLineup *escala_fora = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(uvria_tGame.times + 1));
        soma_partida(casa, escala_casa, 0, por_gol, por_passe, mandante);
        soma_partida(fora, escala_fora, 1, por_gol, por_passe, visitante);
    }
}

/* os vencedores de um jogo único passam; na final, o perdedor fica em segundo na lista */
static void passa_vencedores(uvria_RodadaBasica_11 *atual, const uvria_Rodada_11 *rodada)
{
    int32_t pares = rodada->total >> 1;
    for (int32_t i = 0, k = 0; i < rodada->total; i += 2, k++) {
        uint16_t casa = rodada->times[i], fora = rodada->times[i + 1];
        uint8_t gols_casa = rodada->gols[i], gols_fora = rodada->gols[i + 1];
        bool passa_casa = gols_casa > gols_fora || (gols_casa == gols_fora && (rodada->resultado[i] & UVRIA_PASSOU_NOS_PENALTIS_11));
        bool guarda_vice = pares == 1;
        if (!passa_casa && gols_casa == gols_fora && !(rodada->resultado[i + 1] & UVRIA_PASSOU_NOS_PENALTIS_11)) {
            guarda_vice &= uvria_CSeason_GetActiveTournament()->id == 9;    /* empate sem pênaltis: sorteio */
            passa_casa = uvria_XSYS_Random(2) == 0;
        }
        atual->times[k] = passa_casa ? casa : fora;
        if (guarda_vice) atual->times[1] = passa_casa ? fora : casa;
    }
    atual->total = (uint8_t)pares;
}

/* na volta os mandos estão trocados: o time i jogou a ida no lugar i + 1. Empate no total: gols fora, depois pênaltis */
static void passa_na_volta(uvria_RodadaBasica_11 *atual, const uvria_Rodada_11 *ida, const uvria_Rodada_11 *volta)
{
    uint8_t total = volta->total;
    for (int32_t i = 0, k = 0; i < volta->total; i += 2) {
        int32_t fora = ida->gols[i] + volta->gols[i + 1], casa = ida->gols[i + 1] + volta->gols[i], passa = -1;
        if (casa != fora) passa = casa > fora ? i : i + 1;
        else if (volta->resultado[i] & UVRIA_PASSOU_11) passa = i;
        else if (volta->resultado[i + 1] & UVRIA_PASSOU_11) passa = i + 1;
        else if (volta->resultado[i] & UVRIA_PASSOU_NOS_PENALTIS_11) passa = i;
        else if (volta->resultado[i + 1] & UVRIA_PASSOU_NOS_PENALTIS_11) passa = i + 1;
        if (passa >= 0) atual->times[k++] = volta->times[passa];
    }
    atual->total = total >> 1;
}

typedef struct {                        /* vai junto com o e-mail da próxima fase */
    uvria_letra fase[64], texto[512];
    int32_t torneio, adversario;        /* 0x480 */
    uvria_Ficha_12 destaques[3];        /* 0x488 */
} uvria_ProximaFase_11;
UVRIA_LAYOUT_FIXO(uvria_ProximaFase_11, destaques, 0x488);

enum { UVRIA_IDIOMA_5_11 = 5, UVRIA_IDIOMA_8_11 = 8 };              /* a ordem das palavras muda */
static void avisa_proxima_fase(const uvria_Torneio_11 *este, int32_t adversario)
{
    uvria_ProximaFase_11 aviso;
    const uvria_letra *formato, *torneio, *time;
    if (sem_nome_da_fase(este->id)) uvria_xsprintf(uvria_sTournamentRoundString, u"");
    else uvria_CTournament_GetRoundString(este->id, este->atual->total, false, este->rodada, 0);
    uvria_xsprintf(aviso.fase, uvria_sTournamentRoundString);
    aviso.torneio = este->id;
    aviso.adversario = adversario;
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    formato = uvria_FTSstring(0x83c);
    if (idioma == UVRIA_IDIOMA_8_11) {
        time = uvria_CDataBase_GetTeamName(adversario, 2, true, -1);
        torneio = uvria_FESU_GetTournamentName_id(aviso.torneio, false);
        uvria_xsprintf(aviso.texto, formato, time, torneio, aviso.fase);
    } else {
        torneio = uvria_FESU_GetTournamentName_id(aviso.torneio, false);
        time = uvria_CDataBase_GetTeamName(adversario, 2, true, -1);
        if (idioma == UVRIA_IDIOMA_5_11) uvria_xsprintf(aviso.texto, formato, torneio, aviso.fase, time);
        else uvria_xsprintf(aviso.texto, formato, aviso.fase, torneio, time);
    }
    uvria_CTeamManagement elenco;
    uvria_CTeamManagement_cria(&elenco);
    uvria_CTeamManagement_SetDefaults(&elenco, adversario, 0, NULL, NULL, NULL);
    for (int32_t i = 0; i < 3; i++) uvria_CTeamManagement_GetBestPlayer(&elenco, aviso.destaques + i, -1, i);
    uvria_CSeason_NewEmail(14, 16, 0, uvria_FTSstring(0x83b), &aviso);
    uvria_CTeamManagement_destroi(&elenco);
}

/* _ZN11CTournament9UpdateCupEP20TTournamentRoundInfoiR21TSeasonMatchOtherInfo @00350750
*/
void uvria_CTournament_UpdateCup(uvria_Torneio_11 *este, uvria_Rodada_11 *rodada, int32_t fase, uvria_ResultadoDaSemana_11 *resultado)
{
    uvria_RodadaBasica_11 *atual = este->atual;
    bool estava = na_lista(atual->times, atual->total, uvria_CSeason_GetUserTeamID()), avancou = fase == UVRIA_JOGO_UNICO_11 || fase == UVRIA_VOLTA_11;
    if (fase == UVRIA_JOGO_UNICO_11) passa_vencedores(atual, rodada);
    else if (fase == UVRIA_VOLTA_11) passa_na_volta(atual, este->anterior, rodada);
    else if (fase == UVRIA_IDA_11)
        for (int32_t i = 0; i < rodada->total; i += 2) { uint16_t casa = atual->times[i]; atual->times[i] = atual->times[i + 1]; atual->times[i + 1] = casa; }
    if (avancou) atual->times_por_grupo[0] = atual->total;
    resultado->eliminado = false;
    if (estava) resultado->eliminado = !na_lista(atual->times, atual->total, uvria_CSeason_GetUserTeamID());
    if (avancou && ++este->rodada < este->rodadas) {
        int32_t casa = -2, fora = -2;
        if (uvria_CTournament_GetCurTeamFixture(este, uvria_CSeason_GetUserTeamID(), &casa, &fora) && !so_titulo(este->id))
            avisa_proxima_fase(este, casa == uvria_CSeason_GetUserTeamID() ? fora : casa);
    }
    if (resultado->eliminado && !so_titulo(este->id)) {
        uvria_letra texto[256];
        const uvria_letra *formato = uvria_FTSstring(0x12e);
        uvria_xsprintf(texto, formato, uvria_FESU_GetTournamentName_id(este->id, false));
        int32_t remetente = uvria_MCU_GetEmailSender(uvria_CSeason_GetActiveTournamentIndex());
        uvria_CSeason_NewEmail(0, remetente, 0, uvria_FTSstring(0x83b), texto);
    }
    resultado->campeao = ganhou(este, uvria_CSeason_GetUserTeamID());
}

typedef struct { uvria_letra titulo[64], artilheiro[64], passes[64], craque[64]; int32_t torneio; } uvria_AvisoDeTitulo_11;

static void escreve_destaque(uvria_letra *saida, int32_t rotulo, const uvria_Destaque_11 *destaque)
{
    if (destaque->valor < 1) {
        const uvria_letra *nome = uvria_FTSstring(rotulo);
        uvria_xsprintf_c(saida, "%s: %s", nome, uvria_FTSstring(0x717));
        return;
    }
    uvria_Ficha_12 ficha;
    uvria_letra nome[256];
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, destaque->jogador, (int16_t)destaque->time, true, NULL, -1)) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    uvria_xsprintf_c(saida, "%s: %s (%i)", uvria_FTSstring(rotulo), nome, destaque->valor);
}

/* _ZN11CTournament22SendTournamentWinEmailEv @00350f3c : uma vez por torneio, com artilheiro, garçom e craque do time
 * guarda: sem os números do time do usuário lia de um endereço nulo; texto de jogador não encontrado ia com lixo
*/
void uvria_CTournament_SendTournamentWinEmail(uvria_Torneio_11 *este)
{
    static const uint8_t mudos[] = {2, 6, 9, 0x25, 0x28, 0x2a, 0x2c, 0x2e, 0x2f};
    for (uint32_t i = 0; i < sizeof mudos; i++) if (este->id == mudos[i]) return;
    if (este->avisou_titulo) return;
    int32_t usuario = uvria_CSeason_GetUserTeamID();
    if (este->liga) {
        if (!uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(este->tabela, usuario, este->id == 0x18 ? 34 : este->rodadas, 0)) return;
    } else if ((este->atual->total == 1 ? este->atual->times[0] : UVRIA_SEM_TIME_11) != usuario) return;
    este->avisou_titulo = true;

    uvria_AvisoDeTitulo_11 aviso;
    uvria_Destaque_11 gols, passes, amarelos, vermelhos;
    aviso.torneio = este->id;
    aviso.artilheiro[0] = aviso.passes[0] = 0;
    uvria_CTournament_GetHighStatsInfo(este, 1, &gols, &passes, &amarelos, &vermelhos);
    escreve_destaque(aviso.artilheiro, 0x6df, &gols);
    escreve_destaque(aviso.passes, 0x81a, &passes);

    usuario = uvria_CSeason_GetUserTeamID();
    const uvria_NumerosDoTime_11 *time = NULL;
    for (int32_t i = 0; i < este->total && !time; i++) if (este->numeros[i].time == usuario) time = este->numeros + i;
    if (!time) return;
    uvria_NumerosDoJogador_11 craque = {0};
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++)
        if (craque.gols + craque.assistencias <= time->jogadores[i].gols + time->jogadores[i].assistencias) craque = time->jogadores[i];
    usuario = uvria_CSeason_GetUserTeamID();
    uvria_Ficha_12 ficha;
    uvria_letra nome[256];
    if (craque.gols + craque.assistencias == 0) {
        if (!uvria_CDataBase_GetPlayerInfo(&ficha, uvria_CDataBase_GetTeamByID(usuario)->papeis[0], -2, true, NULL, -1)) return;
    } else if (!uvria_CDataBase_GetPlayerInfo(&ficha, craque.id, usuario, true, NULL, -1)) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    const uvria_letra *rotulo = uvria_FTSstring(0x532), *rotulo_gols = uvria_FTSstring(0x242), *rotulo_passes = uvria_FTSstring(0x243);
    uvria_xsprintf_c(aviso.craque, "%s: %s\n%s: %i %s: %i", rotulo, nome, rotulo_gols, craque.gols, rotulo_passes, craque.assistencias);
    const uvria_letra *formato = uvria_FTSstring(0x2da);
    uvria_xsprintf(aviso.titulo, formato, uvria_FESU_GetTournamentName_id(este->id, false));
    int32_t remetente = uvria_MCU_GetEmailSender(uvria_CSeason_GetActiveTournamentIndex());
    uvria_CSeason_NewEmail(15, remetente, 0, uvria_FTSstring(0x9ec), &aviso);
}

/* _ZN11CTournament6UpdateEP20TTournamentRoundInfoibR21TSeasonMatchOtherInfo @003504c0
*/
void uvria_CTournament_Update(uvria_Torneio_11 *este, uvria_Rodada_11 *rodada, int32_t fase, bool simulada, uvria_ResultadoDaSemana_11 *resultado)
{
    if (este->id == 3 || este->id == 0x31) {
        este->penultima->total = este->anterior->total;
        este->penultima->grupos = este->anterior->grupos;
        for (int32_t i = 0; i < este->anterior->total; i++) {
            este->penultima->times[i] = este->anterior->times[i];
            este->penultima->gols[i] = este->anterior->gols[i];
        }
    }
    if (este->liga) uvria_CTournament_UpdateLeague(este, rodada, fase, resultado);
    else uvria_CTournament_UpdateCup(este, rodada, fase, resultado);
    if (este->conta_numeros) {
        uvria_CTournament_UpdateTeamStats(este, rodada, false);
        uvria_CTournament_UpdatePlayerStats(este, rodada, simulada);
    }
    uvria_CTournament_StoreTeamsAndScores(este, rodada);
    if (uvria_CSeason_GetIsManagerMode()) uvria_CTournament_SendTournamentWinEmail(este);
}
