/* Estatísticas do perfil: jogos, vitórias, gols e maiores placares por tipo de partida. */
#include "uvria_CMatchSetup.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFile.h"

typedef struct { uint8_t desconhecido_0[0x302]; } uvria_CMultiplayerInfo;
enum { UVRIA_EVENTO_JOGOS = 0x1e, UVRIA_TIME_VAZIO = -2 };

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MP_iFlurryEventsCounts) extern const int32_t uvria_MP_iFlurryEventsCounts[20];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN20CLeaderboardDownload12InitDownloadE20ELeaderboardDownload) extern void uvria_CLeaderboardDownload_InitDownload(int32_t qual);
UVRIA_JOGO(_ZN7CConfig18GetMultiplayerInfoEv) extern uvria_CMultiplayerInfo *uvria_CConfig_GetMultiplayerInfo(void);
UVRIA_JOGO(_ZN16CMultiplayerInfo10GetEnabledEv) extern bool uvria_CMultiplayerInfo_GetEnabled(uvria_CMultiplayerInfo *este);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

enum { UVRIA_EVENTO_GOLS_PRO = 0x1f, UVRIA_EVENTO_GOLS_CONTRA, UVRIA_MODO_SEM_ESTATISTICA = 10, UVRIA_MARCOS = 20 };
enum { UVRIA_ESTATISTICA_AMISTOSO = 1, UVRIA_ESTATISTICA_FIXO, UVRIA_ESTATISTICA_MODO1, UVRIA_ESTATISTICA_TECNICO, UVRIA_ESTATISTICA_CARREIRA, UVRIA_ESTATISTICA_LOCAL };   /* nomes prováveis */
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(FE_sOppoGameCenterName) extern uvria_letra uvria_FE_sOppoGameCenterName[0x100];
UVRIA_JOGO(STAT_tTeamStats) extern int32_t uvria_STAT_tTeamStats[2][25];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CXNetworkGame12ms_eGameTypeE) extern int32_t uvria_CXNetworkGame_ms_eGameType;
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN10CGameSetup21GetFixedPlayerControlEi) extern bool uvria_CGameSetup_GetFixedPlayerControl(int32_t lado);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(const uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(_ZN21CMultiplayerTeamsUsed8AddMatchEi) extern void uvria_CMultiplayerTeamsUsed_AddMatch(uvria_CMultiplayerTeamsUsed *este, int32_t time);
UVRIA_JOGO(_ZN21CMultiplayerMatchInfo8AddMatchEPw) extern void uvria_CMultiplayerMatchInfo_AddMatch(uvria_CMultiplayerMatchInfo *este, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CMyProfile13UpdateFromAWSEv) extern void uvria_CMyProfile_UpdateFromAWS(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN22CFESOnlineLeaderboards23SetLeaderboardsToRefeshEb) extern void uvria_CFESOnlineLeaderboards_SetLeaderboardsToRefesh(bool online);

static int32_t modulo(int32_t x) { return x < 0 ? -x : x; }
static int32_t maior(int32_t a, int32_t b) { return a > b ? a : b; }
static int32_t menor(int32_t a, int32_t b) { return a < b ? a : b; }

/* _ZN10CUserStats7CombineEPS_ @001cad78 : soma tudo e fica com os maiores placares. O último resultado não muda

 *   este.maior_derrota.casa=0..4 este.maior_derrota.fora=0..4 outra.maior_derrota.casa=0..4 outra.maior_derrota.fora=0..4 */
void uvria_CUserStats_Combine(uvria_CUserStats *este, const uvria_CUserStats *outra)
{
    este->iniciados += outra->iniciados;
    este->jogos += outra->jogos;
    este->abandonados += outra->abandonados;
    este->vitorias += outra->vitorias;
    este->empates += outra->empates;
    este->derrotas += outra->derrotas;
    este->gols_pro += outra->gols_pro;
    este->gols_contra += outra->gols_contra;
    este->sem_sofrer += outra->sem_sofrer;
    este->desconhecido_24 += outra->desconhecido_24;
    este->desconhecido_28 += outra->desconhecido_28;
    uvria_TMatchInfo n = outra->maior_vitoria, a = este->maior_vitoria;
    int32_t dn = modulo(n.casa - n.fora), da = modulo(a.casa - a.fora);
    if (dn > da || (dn == da && maior(n.casa, n.fora) > maior(a.casa, a.fora))) este->maior_vitoria = n;
    n = outra->maior_derrota, a = este->maior_derrota;
    dn = modulo(n.casa - n.fora), da = modulo(a.casa - a.fora);
    if (dn > da || (dn == da && menor(n.casa, n.fora) > menor(a.casa, a.fora))) este->maior_derrota = n;
}
/* _ZN13CProfileStatsC2Ev @001cb934 : defeito da original: escreve "Default" nas partidas on-line e logo em seguida zera tudo */
uvria_CProfileStats *uvria_CProfileStats_cria(uvria_CProfileStats *este)
{
    memset(este->online, 0, sizeof este->online);
    for (int32_t i = 0; i < UVRIA_PARTIDAS_ONLINE; i++) uvria_xstrcpy(este->online[i].nome, u"Default");
    memset(este, 0, sizeof *este);
    return este;
}
/* _ZN13CProfileStatsD1Ev @001cb9ec */
uvria_CProfileStats *uvria_CProfileStats_destroi(uvria_CProfileStats *este)
{
    if (este->treinador.valores) {
        uvria_apaga_vetor(este->treinador.valores);
        este->treinador.valores = 0;
    }
    este->times_usados.quantos = 0;
    if (este->times_usados.lista) {
        uvria_apaga(este->times_usados.lista);
        este->times_usados.lista = 0;
    }
    este->adversarios.quantos = 0;
    if (este->adversarios.lista) {
        uvria_apaga(este->adversarios.lista);
        este->adversarios.lista = 0;
    }
    return este;
}
/* _ZN13CProfileStats4SaveEP8CXGSFile @001cba5c */
bool uvria_CProfileStats_Save(uvria_CProfileStats *este, uvria_CXGSFile *arquivo)
{
    if (este->treinador.quantos_valores) arquivo->vt->Write(arquivo, este->treinador.valores, este->treinador.quantos_valores * 4);
    if (este->adversarios.quantos) arquivo->vt->Write(arquivo, este->adversarios.lista, este->adversarios.quantos * 0x204);
    if (este->times_usados.quantos) arquivo->vt->Write(arquivo, este->times_usados.lista, este->times_usados.quantos * 8);
    return true;
}
/* _ZN13CProfileStats4LoadEP8CXGSFile @001cbafc : defeitos da original: não aumenta quantos_valores depois de completar a lista
 * e lê grandes e pequenos para os ponteiros que vieram do arquivo
*/
bool uvria_CProfileStats_Load(uvria_CProfileStats *este, uvria_CXGSFile *arquivo)
{
    este->treinador.valores = uvria_novo_vetor(UVRIA_VALORES_ESTATISTICA * 4, 0, 0);
    if (este->treinador.quantos_valores) arquivo->vt->Read(arquivo, este->treinador.valores, este->treinador.quantos_valores * 4);
    for (int32_t i = este->treinador.quantos_valores; i < UVRIA_VALORES_ESTATISTICA; i++) este->treinador.valores[i] = 0;
    if (este->adversarios.quantos) arquivo->vt->Read(arquivo, este->adversarios.lista, este->adversarios.quantos * 0x204);
    if (este->times_usados.quantos) arquivo->vt->Read(arquivo, este->times_usados.lista, este->times_usados.quantos * 8);
    return true;
}
/* _ZN13CProfileStats14SetAllDefaultsEv @001cbbe0 */
void uvria_CProfileStats_SetAllDefaults(uvria_CProfileStats *este)
{
    memset(este->total, 0, sizeof este->total);
    memset(este->periodo, 0, sizeof este->periodo);
    este->quantas_online = 0;
    for (int32_t i = 0; i < UVRIA_PARTIDAS_ONLINE; i++) este->online[i].time_casa = este->online[i].time_fora = UVRIA_TIME_VAZIO;
    memset(&este->treinador.gols_no_jogo, 0, sizeof este->treinador.gols_no_jogo * 4);
    memset(este->treinador.compras, 0, sizeof este->treinador.compras);
    este->treinador.maior_investimento = este->treinador.obras = 0;
    este->treinador.quantos_valores = UVRIA_VALORES_ESTATISTICA;
    este->treinador.valores = uvria_novo_vetor(UVRIA_VALORES_ESTATISTICA * 4, 0, 0);
    for (int32_t i = 0; i < este->treinador.quantos_valores; i++) este->treinador.valores[i] = 0;
}
/* _ZN13CProfileStats20GetStatsFromStatTypeE10EStatsType @001cbcbc */
uvria_CUserStats *uvria_CProfileStats_GetStatsFromStatType(uvria_CProfileStats *este, int32_t tipo)
{
    return tipo >= 0 && tipo < UVRIA_ESTATISTICAS ? &este->total[tipo] : 0;
}
/* _ZN13CProfileStats32UpdateBiggestWinLossLatestResultEP10CUserStats10TMatchInfobPKi @001cbd48 : 0 a 1 troca outro 0 a 1 que já estava guardado
*/
void uvria_CProfileStats_UpdateBiggestWinLossLatestResult(uvria_CProfileStats *este, uvria_CUserStats *quem, uvria_TMatchInfo jogo, bool em_casa, const int32_t *resto)
{
    (void)este, (void)resto;
    int32_t saldo = jogo.casa - jogo.fora;
    quem->ultimo = jogo;
    if (saldo == 0) return;
    if (em_casa ? saldo > 0 : saldo < 0) {
        uvria_TMatchInfo a = quem->maior_vitoria;
        int32_t gols = maior(jogo.casa, jogo.fora), antes = maior(a.casa, a.fora), da = modulo(a.casa - a.fora);
        if (modulo(saldo) > da || (modulo(saldo) == da && gols > antes)) quem->maior_vitoria = jogo;
    } else {
        uvria_TMatchInfo a = quem->maior_derrota;
        int32_t gols = menor(jogo.casa, jogo.fora), antes = menor(a.casa, a.fora), da = modulo(a.casa - a.fora);
        if (modulo(saldo) > da || (modulo(saldo) == da && (gols > antes || (gols == 0 && antes == 0)))) quem->maior_derrota = jogo;
    }
}
/* _ZN13CProfileStats18UpdatePreGameStatsEv @001cbea0 */
void uvria_CProfileStats_UpdatePreGameStats(uvria_CProfileStats *este)
{
    if (!uvria_XNET_bAreLinked || !uvria_CXNetworkGame_GameIsOnline()) return;
    este->total[UVRIA_ESTATISTICA_ONLINE].iniciados++;
    este->periodo[UVRIA_ESTATISTICA_ONLINE].iniciados++;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}
/* _ZN13CProfileStats11UpdateStatsE10EStatsTypeiiiiiib @001cc728 : devolve 0 vitória, 1 derrota, 2 empate
*/
int32_t uvria_CProfileStats_UpdateStats(uvria_CProfileStats *este, int32_t tipo, int32_t pro, int32_t contra, int32_t b, int32_t c, int32_t d, int32_t e, bool abandonou)
{
    (void)b, (void)c;
    uvria_letra texto[32];
    uvria_CUserStats *t = &este->total[tipo], *p = &este->periodo[tipo];
    int32_t resultado = pro > contra ? 0 : pro < contra ? 1 : 2;
    if (abandonou) {
        t->abandonados++, p->abandonados++;
        return resultado;
    }
    t->jogos++, p->jogos++;
    for (int32_t i = 0; i < 20; i++)
        if (t->jogos == uvria_MP_iFlurryEventsCounts[i]) {
            uvria_xsprintf_c(texto, "%i", t->jogos);
            uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_JOGOS, false, texto, uvria_aEvents[UVRIA_EVENTO_JOGOS]);
        }
    switch (resultado) {
    case 0: t->vitorias++, p->vitorias++; break;
    case 1: t->derrotas++, p->derrotas++; break;
    default: t->empates++, p->empates++;
    }
    t->gols_pro += pro, p->gols_pro += pro;
    t->gols_contra += contra, p->gols_contra += contra;
    if (contra == 0) t->sem_sofrer++, p->sem_sofrer++;
    t->desconhecido_28 += d, p->desconhecido_28 += d;
    t->desconhecido_24 += e, p->desconhecido_24 += e;
    return resultado;
}
static uvria_CUserStats combinadas(const uvria_CProfileStats *este)
{
    uvria_CUserStats r = este->total[1], gente;
    for (int32_t i = 2; i <= 5; i++) uvria_CUserStats_Combine(&r, &este->total[i]);
    gente = este->total[6];
    uvria_CUserStats_Combine(&gente, &este->total[7]);
    uvria_CUserStats_Combine(&gente, &este->total[8]);
    uvria_CUserStats_Combine(&r, &gente);
    return r;
}
/* _ZN13CProfileStats16GetCombinedStatsEv @001cc97c */
uvria_CUserStats uvria_CProfileStats_GetCombinedStats(uvria_CProfileStats *este) { return combinadas(este); }
/* _ZN13CProfileStats13UpdateFromAWSEv @001ccd6c */
void uvria_CProfileStats_UpdateFromAWS(uvria_CProfileStats *este)
{
    (void)este;
    uvria_CLeaderboardDownload_InitDownload(7);
    uvria_CLeaderboardDownload_InitDownload(9);
    if (uvria_CMultiplayerInfo_GetEnabled(uvria_CConfig_GetMultiplayerInfo())) uvria_CLeaderboardDownload_InitDownload(8);
}
/* _ZN13CProfileStats12FreePointersEv @001cce80 : não zera as quantidades */
void uvria_CProfileStats_FreePointers(uvria_CProfileStats *este)
{
    if (este->treinador.valores) {
        uvria_apaga_vetor(este->treinador.valores);
        este->treinador.valores = 0;
    }
    if (este->adversarios.lista) {
        uvria_apaga_vetor(este->adversarios.lista);
        este->adversarios.lista = 0;
    }
    if (este->times_usados.lista) {
        uvria_apaga(este->times_usados.lista);
        este->times_usados.lista = 0;
    }
}
/* _ZN13CProfileStats20GetSinglePlayerStatsEv @001ccedc */
uvria_CUserStats uvria_CProfileStats_GetSinglePlayerStats(uvria_CProfileStats *este)
{
    uvria_CUserStats r = este->total[1];
    for (int32_t i = 2; i <= 5; i++) uvria_CUserStats_Combine(&r, &este->total[i]);
    return r;
}

/* conta a Flurry quando o total passou por um dos marcos (10, 50, 100...) */
static void conta_marcos(int32_t total, int32_t novos, int32_t marco, int32_t evento, int32_t valor)
{
    uvria_letra texto[32];
    if (novos <= 0) return;
    for (int32_t i = total - novos; i < total; i++)
        if (i == marco) {
            uvria_xsprintf_c(texto, "%i", valor);
            uvria_FootballAnalytics_LogEvent_valor(evento, false, texto, uvria_aEvents[evento]);
        }
}
static void guarda_online(uvria_CProfileStats *este, const uvria_TPartidaOnline *nova)
{
    for (int32_t i = UVRIA_PARTIDAS_ONLINE - 1; i > 0; i--) este->online[i] = este->online[i - 1];
    uvria_xstrcpy(este->online[0].nome, uvria_FE_sOppoGameCenterName);
    este->online[0].time_casa = nova->time_casa;
    este->online[0].time_fora = nova->time_fora;
    este->online[0].gols_casa = nova->gols_casa;
    este->online[0].gols_fora = nova->gols_fora;
    este->online[0].resultado = nova->resultado;
    este->online[0].tipo = nova->tipo;
    este->online[0].meu_time = nova->meu_time;
    int8_t quantas = (int8_t)(este->quantas_online + 1);
    este->quantas_online = quantas > UVRIA_PARTIDAS_ONLINE ? UVRIA_PARTIDAS_ONLINE : quantas;
}
/* _ZN13CProfileStats16ProcessPostMatchEiiiiiib @001cbf38 : defeito da original: nos marcos de gols sofridos manda o total de jogos

 *   uvria_MP_cMyProfile.estatisticas.total.jogos=0..3 uvria_MP_cMyProfile.estatisticas.total.gols_pro=0..3 uvria_MP_cMyProfile.estatisticas.total.gols_contra=0..3
 *   ignora=uvria_CProfileStats_UpdateStats.b,uvria_CProfileStats_UpdateStats.c,uvria_CProfileStats_UpdateBiggestWinLossLatestResult.este,uvria_CProfileStats_UpdateBiggestWinLossLatestResult.resto */
void uvria_CProfileStats_ProcessPostMatch(uvria_CProfileStats *este, int32_t time_casa, int32_t time_fora, int32_t gols_casa, int32_t gols_fora, int32_t penaltis_casa, int32_t penaltis_fora, bool em_casa)
{
    int32_t modo = uvria_CMatchSetup_ms_tInfo.modo;
    if (modo == UVRIA_MODO_SEM_ESTATISTICA) return;
    int32_t pro = em_casa ? gols_casa : gols_fora, contra = em_casa ? gols_fora : gols_casa, meu_time = em_casa ? time_casa : time_fora;
    int32_t d = uvria_STAT_tTeamStats[!em_casa][14], e = uvria_STAT_tTeamStats[!em_casa][15];
    int32_t tipo = 0, outro = -1;
    if (uvria_XNET_bAreLinked) {
        if (uvria_CXNetworkGame_GameIsOnline()) tipo = UVRIA_ESTATISTICA_ONLINE;
        else if ((uvria_CXNetworkGame_ms_eGameType | 2) == 2) tipo = UVRIA_ESTATISTICA_LOCAL;
        else return;
    } else if (uvria_CMatchSetup_IsAnyTournMode()) outro = uvria_CSeason_GetIsManagerMode() ? UVRIA_ESTATISTICA_TECNICO : UVRIA_ESTATISTICA_CARREIRA;
    else if (modo == 1) outro = UVRIA_ESTATISTICA_MODO1;
    else if (modo == UVRIA_MODO_AMISTOSO) outro = uvria_CGameSetup_GetFixedPlayerControl(uvria_CMatchSetup_GetUserSide(0)) ? UVRIA_ESTATISTICA_FIXO : UVRIA_ESTATISTICA_AMISTOSO;

    uvria_TMatchInfo jogo = {(int16_t)time_casa, (int16_t)time_fora, (int16_t)gols_casa, (int16_t)gols_fora, (int16_t)penaltis_casa, (int16_t)penaltis_fora};
    bool simulado = uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo);
    int32_t resultado = uvria_CProfileStats_UpdateStats(este, tipo, pro, contra, 0, 0, d, e, simulado);
    uvria_CProfileStats_UpdateBiggestWinLossLatestResult(este, &este->total[tipo], jogo, em_casa, NULL);
    if (outro >= 0) {
        resultado = uvria_CProfileStats_UpdateStats(este, outro, pro, contra, 0, 0, d, e, simulado);
        uvria_CProfileStats_UpdateBiggestWinLossLatestResult(este, &este->total[outro], jogo, em_casa, NULL);
    }

    uvria_CUserStats total = combinadas(&uvria_MP_cMyProfile.estatisticas);
    for (int32_t i = 0; i < UVRIA_MARCOS; i++) {
        int32_t marco = uvria_MP_iFlurryEventsCounts[i];
        if (total.jogos == marco) conta_marcos(marco + 1, 1, marco, UVRIA_EVENTO_JOGOS, marco);
        conta_marcos(total.gols_pro, pro, marco, UVRIA_EVENTO_GOLS_PRO, marco);
        conta_marcos(total.gols_contra, contra, marco, UVRIA_EVENTO_GOLS_CONTRA, total.jogos);
    }

    if (uvria_XNET_bAreLinked) {
        uvria_CXNetworkGame_GameIsOnline();
        if (uvria_XNET_bAreLinked) {
            uvria_CMultiplayerTeamsUsed_AddMatch(&este->times_usados, meu_time);
            uvria_CMultiplayerMatchInfo_AddMatch(&este->adversarios, uvria_FE_sOppoGameCenterName);
            guarda_online(este, &(uvria_TPartidaOnline){.time_casa = time_casa, .time_fora = time_fora, .gols_casa = gols_casa, .gols_fora = gols_fora, .resultado = resultado, .tipo = tipo, .meu_time = meu_time});
        }
    }
    if (!uvria_MP_cMyProfile.estatisticas.nao_atualiza_do_servidor) uvria_CMyProfile_UpdateFromAWS(&uvria_MP_cMyProfile);
    if (tipo != UVRIA_ESTATISTICA_ONLINE && tipo != 0) return;
    uvria_CLeaderboardDownload_InitDownload(tipo ? 11 : outro == UVRIA_ESTATISTICA_MODO1 ? 12 : 10);
    uvria_CFESOnlineLeaderboards_SetLeaderboardsToRefesh(tipo != 0);
}
