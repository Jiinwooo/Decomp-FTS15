/* Recordes do treinador na carreira, guardados no perfil. */
#include "uvria_CMyProfile.h"
#include "uvria_CTournament_11.h"
#include "uvria_Partida_12.h"

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool converte, int32_t time);

/* _ZN17CManagerModeStats25CheckForLargestInvestmentEi @001cad68 */
void uvria_CManagerModeStats_CheckForLargestInvestment(uvria_NumerosDoTreinador *este, int32_t valor)
{
    if (este->maior_investimento < valor) este->maior_investimento = valor;
}

/* _ZN17CManagerModeStats17IncTournamentWinsE13ETournamentIDi @001cabb0
*/
void uvria_CManagerModeStats_IncTournamentWins(uvria_NumerosDoTreinador *este, int32_t torneio, int32_t time)
{
    uvria_letra texto[256];
    este->valores[torneio]++;
    uvria_xsprintf_c(texto, "Tournament %i, Team %i", torneio, time);
    uvria_FootballAnalytics_LogEvent_valor(0x5d, false, texto, uvria_aEvents[0x5d]);
}

/* _ZN17CManagerModeStats25CheckForPlayerStatRecordsEP21TTournamentPlayerStatP11TPlayerInfo @001caa4c : mexe direto no perfil, não em "este"
 * Defeitos originais: o recorde de passes no jogo guarda os gols, e o de passes na liga é comparado com os gols.
*/
void uvria_CManagerModeStats_CheckForPlayerStatRecords(uvria_NumerosDoTreinador *este, const uvria_NumerosDoJogador_11 *numeros, const uvria_Ficha_12 *jogador)
{
    uvria_NumerosDoTreinador *perfil = &uvria_MP_cMyProfile.estatisticas.treinador;
    int16_t time = (int16_t)uvria_CSeason_GetUserTeamID();
    (void)este;
    if (perfil->gols_no_jogo.valor < jogador->gols) perfil->gols_no_jogo = (uvria_RecordeDoJogador){numeros->id, time, jogador->gols};
    if (perfil->passes_no_jogo.valor < jogador->assistencias) perfil->passes_no_jogo = (uvria_RecordeDoJogador){numeros->id, time, jogador->gols};
    if (uvria_CSeason_GetActiveTournamentIndex() != 0) return;
    if (perfil->gols_na_liga.valor < numeros->gols) perfil->gols_na_liga = (uvria_RecordeDoJogador){numeros->id, time, numeros->gols};
    if (perfil->passes_na_liga.valor < numeros->gols) perfil->passes_na_liga = (uvria_RecordeDoJogador){numeros->id, time, numeros->assistencias};
}

/* _ZN17CManagerModeStats32CheckForMostExpensiveTransactionEP17THighStatInfoName17EHighStatNameType @001cac1c
*/
void uvria_CManagerModeStats_CheckForMostExpensiveTransaction(uvria_NumerosDoTreinador *este, const uvria_RecordeDaCompra *recorde, int32_t tipo)
{
    static const int32_t limites[10] = {1, 500000, 1000000, 3000000, 6000000, 10000000, 15000000, 20000000, 30000000, 60000000};
    static const uvria_letra faixas[11][16] = {u"Free", u"< 0.5M", u"0.5M - 1M", u"1M - 3M", u"3M - 6M", u"6M - 10M", u"10M - 15M", u"15M - 20M", u"20M - 30M", u"40M - 60M", u"60M +"};
    if (recorde->valor <= este->compras[tipo].valor) return;
    este->compras[tipo] = *recorde;
    if (tipo != 0) return;
    int32_t valor = uvria_CCompFinance_GetConvertedMoneyValue(recorde->valor, true, -1), faixa = valor != 0;
    while (faixa > 0 && faixa < 10 && valor >= limites[faixa]) faixa++;
    uvria_FootballAnalytics_LogEvent_valor(0x5c, false, faixas[faixa], uvria_aEvents[0x5c]);
}
