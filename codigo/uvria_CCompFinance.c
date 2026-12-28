/* Finanças da carreira: receitas, despesas, prêmios e folha. */
#include "uvria_CCompFinance.h"
#include "uvria_CMyProfile.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXmlUtil.h"
#include "uvria_XGSFont.h"

typedef struct uvria_CTournament uvria_CTournament;
typedef struct uvria_ArvoreDeLigas_11 uvria_ArvoreDeLigas_11;
typedef struct {
    uint8_t posicao;
    bool ganhou_copa;
    int32_t rodada_copa;
    bool ganhou_continental;            /* 8 */
    int32_t rodada_continental;
    bool ganhou_segunda;                /* 0x10, a copa continental menor */
    int32_t rodada_segunda;
    bool ganhou_supercopa, ganhou_supercopa_cont;           /* 0x18 */
} uvria_ResumoDoAno_11;
UVRIA_LAYOUT_FIXO(uvria_ResumoDoAno_11, ganhou_supercopa_cont, 0x19);

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern uint32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentWeekEv) extern int32_t uvria_CSeason_GetCurrentWeek(void);
UVRIA_JOGO(_ZN7CSeason11GetWageBillEv) extern int32_t uvria_CSeason_GetWageBill(void);
UVRIA_JOGO(_ZN7CSeason24StadiumAverageAttendanceEv) extern int32_t uvria_CSeason_StadiumAverageAttendance(void);
UVRIA_JOGO(_ZN7CSeason21CalculateGateReceiptsEi) extern int32_t uvria_CSeason_CalculateGateReceipts(int32_t publico);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase16GetTeamMaxRatingEv) extern int32_t uvria_CDataBase_GetTeamMaxRating(void);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai, int32_t id, int32_t time, bool completo, void *rom, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase17GetStarRatingByIDEi) extern float uvria_CDataBase_GetStarRatingByID(int32_t time);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t x, int32_t x0, int32_t x1, int32_t y0, int32_t y1);
UVRIA_JOGO(_Z26FESU_GetCurrencyFromLeague7ELeague) extern int32_t uvria_FESU_GetCurrencyFromLeague(int32_t liga);
UVRIA_JOGO(_ZN12CCompFinance18ms_iNegotiatedWageE) extern int32_t uvria_CCompFinance_ms_iNegotiatedWage;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog19SetDefaultWageOfferEi) extern void uvria_CFEPlayerContractDialog_SetDefaultWageOffer(int32_t salario);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog4InitEP11CMessageBox) extern void uvria_CFEPlayerContractDialog_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ShutdownEv) extern void uvria_CFEPlayerContractDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog6RenderEPv) extern void uvria_CFEPlayerContractDialog_Render(void *dado);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog7ProcessEv) extern int32_t uvria_CFEPlayerContractDialog_Process(void);
UVRIA_JOGO(_ZN10CFESLineup15OfferContractCBEiPv) extern bool uvria_CFESLineup_OfferContractCB(int32_t opcao, void *dado);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(
    uvria_retorno_caixa *resposta, void *dado, void (*abre)(uvria_CMessageBox *), void (*fecha)(void), void (*desenha)(void *),
    int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
extern double pow(double base, double expoente);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x, float x0, float x1, float y0, float y1);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement21IncContractRejectionsEi) extern void uvria_CTeamManagement_IncContractRejections(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement23ClearContractRejectionsEi) extern void uvria_CTeamManagement_ClearContractRejections(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN11CTeamLineup16GetPlayerRankingEP11TPlayerInfob) extern int32_t uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamLineup *este, uvria_TPlayerInfo *jogador, bool mesma_posicao);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersE15EPlayerPosition) extern int32_t uvria_CTeamLineup_GetNumPlayers_posicao(uvria_CTeamLineup *este, int32_t posicao);
UVRIA_JOGO(_ZN7CSeason17GetLeagueTreeInfoE9ESeasonID) extern uvria_ArvoreDeLigas_11 *uvria_CSeason_GetLeagueTreeInfo(int32_t temporada);
UVRIA_JOGO(_ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi) extern int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t temporada, int32_t time);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason18GetWeekHasCupMatchEiRb) extern bool uvria_CSeason_GetWeekHasCupMatch(int32_t turno, bool *participa);
UVRIA_JOGO(_ZN7CSeason14GetWeekHasGameEi) extern bool uvria_CSeason_GetWeekHasGame(int32_t turno);
UVRIA_JOGO(_ZN7CSeason17GetUserPopularityEv) extern float uvria_CSeason_GetUserPopularity(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason20GetSeasonSummaryInfoEv) extern const uvria_ResumoDoAno_11 *uvria_CSeason_GetSeasonSummaryInfo(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason7GetTurnEv) extern int32_t uvria_CSeason_GetTurn(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason16GetIsFirstSeasonEv) extern bool uvria_CSeason_GetIsFirstSeason(void);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z19PU_GetMinMaxRatingsiRiS_b) extern void uvria_PU_GetMinMaxRatings(int32_t setor, int32_t *minima, int32_t *maxima, bool todos);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *nome, const uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t casas, int32_t time, bool sinal);
UVRIA_JOGO(_Z19FESU_GetMonthString6EMonth) extern const uvria_letra *uvria_FESU_GetMonthString(int32_t mes);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcatPwPKw) extern void uvria_xstrcat(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(
    uvria_retorno_caixa *resposta, void *dado, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool pausa);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb, float fator);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente, uint32_t fundo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *formato, ...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN13CXGSXmlReaderC2EPKcbj) extern uvria_CXGSXmlReader *uvria_CXGSXmlReader_cria(uvria_CXGSXmlReader *este, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNode) extern int32_t uvria_CXmlUtil_GetInteger(uvria_CXGSXmlReaderNode no);

enum { UVRIA_RECEITA_TV, UVRIA_RECEITA_PATROCINIO, UVRIA_RECEITA_BILHETERIA, UVRIA_RECEITA_LOJA };          /* EIncomeType */
enum { UVRIA_DESPESA_SALARIOS, UVRIA_DESPESA_ESTADIO = 4 };                                                 /* EExpenseType */
enum { UVRIA_TEXTO_CONTRATO = 256, UVRIA_TEXTO_AVISO = 64 };

int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador, int32_t time);
int32_t uvria_CCompFinance_GetGuaranteedRejectOfferWage(uvria_TPlayerInfo *jogador, int32_t anos);
int32_t uvria_CCompFinance_GetGuaranteedAcceptOfferWage(uvria_TPlayerInfo *jogador, int32_t anos);
void uvria_CCompFinance_LoadXMLVariables(uvria_CCompFinance *este);
int32_t uvria_CCompFinance_GetAnnualSponsorshipIncome(void);
void uvria_CCompFinance_AddMoney(uvria_CCompFinance *este, int32_t tipo, int32_t valor, bool transacao);

static void uvria_zera_ano(uvria_CCompFinance *este)
{
    memset(&este->ano, 0, sizeof este->ano);
}

static void uvria_recebe_cotas(uvria_CCompFinance *este);

/* _ZN12CCompFinanceC1Ev @0034910c */
uvria_CCompFinance *uvria_CCompFinance_cria(uvria_CCompFinance *este)
{
    este->total_transacoes = 0;
    este->transacoes = NULL;
    memset(&este->ano, 0, offsetof(uvria_CCompFinance, saldo_na_tela) - offsetof(uvria_CCompFinance, ano));
    memset(este, 0xff, offsetof(uvria_CCompFinance, ano));
    return este;
}

/* _ZN12CCompFinanceD2Ev @00349170 */
uvria_CCompFinance *uvria_CCompFinance_destroi(uvria_CCompFinance *este)
{
    if (este->transacoes) {
        uvria_apaga_vetor(este->transacoes);
        este->transacoes = NULL;
    }
    return este;
}

/* _ZN12CCompFinance5RoundERi @00349c74 : arredonda para milhar, dezena ou centena de milhar
*/
void uvria_CCompFinance_Round(int32_t *valor)
{
    int32_t passo = *valor < 1000000 ? 1000 : *valor < 10000000 ? 10000 : 100000;
    int32_t resto = *valor % passo;
    if (!resto) return;
    *valor += resto > passo / 2 ? passo - resto : -resto;
}

/* _ZN12CCompFinance16GetCurrentIncomeE11EIncomeType @00349ce0
*/
int uvria_CCompFinance_GetCurrentIncome(const uvria_CCompFinance *este, int32_t tipo)
{
    return este->ano.receitas[tipo];
}

/* _ZN12CCompFinance18GetCurrentExpensesE12EExpenseType @00349cec
*/
int uvria_CCompFinance_GetCurrentExpenses(const uvria_CCompFinance *este, int32_t tipo)
{
    return este->ano.despesas[tipo];
}

/* _ZN12CCompFinance26GetWeeklyMerchandiseIncomeEi @00349db8 : a semente fixa dá o mesmo valor para a mesma semana */
int uvria_CCompFinance_GetWeeklyMerchandiseIncome(uvria_CCompFinance *este, int32_t semana)
{
    (void)este;
    uvria_CDataBase_GetTeamByID(uvria_CSeason_GetUserTeamID());
    int32_t folha = uvria_CSeason_GetWageBill(), semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(semana + 1);
    int32_t sorte = uvria_XSYS_Random(folha / 250 * 2);
    uvria_XSYS_RandomSetSeed(semente);
    return folha / 5 - folha / 250 + sorte;
}

/* _ZN12CCompFinance24GetAnnualTVRevenueIncomeEv @00349e28
*/
int uvria_CCompFinance_GetAnnualTVRevenueIncome(uvria_CCompFinance *este)
{
    int32_t cota = este->cota_tv[uvria_CSeason_GetSeasonID()];
    int32_t nota = uvria_CDataBase_GetTeamRating(uvria_CSeason_GetUserTeamID()) * 100;
    float forca = (float)(nota / uvria_CDataBase_GetTeamMaxRating()) / 100.0f;
    if (uvria_CSeason_GetCurCompMask() & 4) cota += este->cota_tv_continental;
    return (int)(forca * forca * forca * forca * (float)cota);
}

static void uvria_recebe_cotas(uvria_CCompFinance *este)
{
    uvria_CCompFinance_AddMoney(este, 0, uvria_CCompFinance_GetAnnualTVRevenueIncome(este), false);
    uvria_CCompFinance_AddMoney(este, 1, uvria_CCompFinance_GetAnnualSponsorshipIncome(), false);
    memset(&este->mes, 0, sizeof este->mes);
}

/* _ZN12CCompFinance9NewSeasonEv @00349f90 */
void uvria_CCompFinance_NewSeason(uvria_CCompFinance *este)
{
    uvria_CCompFinance_LoadXMLVariables(este);
    uvria_zera_ano(este);
    este->saldo = 0;
    uvria_recebe_cotas(este);
}

/* _ZN12CCompFinance19GetContCup1WinningsE10ECupFinish @0034a174
*/
int uvria_CCompFinance_GetContCup1Winnings(const uvria_CCompFinance *este, int32_t fase)
{
    return este->premio_continental1[fase];
}

/* _ZN12CCompFinance19GetContCup2WinningsE10ECupFinish @0034a180
*/
int uvria_CCompFinance_GetContCup2Winnings(const uvria_CCompFinance *este, int32_t fase)
{
    return este->premio_continental2[fase];
}

/* _ZN12CCompFinance17GetDomCupWinningsE10ECupFinish @0034a18c
*/
int uvria_CCompFinance_GetDomCupWinnings(const uvria_CCompFinance *este, int32_t fase)
{
    return este->premio_copa_nacional[fase];
}

/* _ZN12CCompFinance22GetDomSuperCupWinningsE10ECupFinish @0034a198
*/
int uvria_CCompFinance_GetDomSuperCupWinnings(const uvria_CCompFinance *este, int32_t fase)
{
    return este->premio_supercopa_nacional[fase];
}

/* _ZN12CCompFinance23GetContSuperCupWinningsE10ECupFinish @0034a1a4
*/
int uvria_CCompFinance_GetContSuperCupWinnings(const uvria_CCompFinance *este, int32_t fase)
{
    return este->premio_supercopa_continental[fase];
}

/* _ZN12CCompFinance10NextSeasonEv @0034a374 */
void uvria_CCompFinance_NextSeason(uvria_CCompFinance *este)
{
    uvria_zera_ano(este);
    if (este->transacoes) uvria_apaga_vetor(este->transacoes);
    este->total_transacoes = 0;
    este->transacoes = NULL;
    uvria_recebe_cotas(este);
}

/* _ZN12CCompFinance21GetWeeklyRunningCostsEb @0034a4a8 : 45% da bilheteria */
int uvria_CCompFinance_GetWeeklyRunningCosts(uvria_CCompFinance *este, bool previsao)
{
    int32_t bilheteria = este->mes.receitas[2] / 4;
    if (previsao || !bilheteria) bilheteria = uvria_CSeason_CalculateGateReceipts(uvria_CSeason_StadiumAverageAttendance());
    return bilheteria * 45 / 100;
}

/* _ZN12CCompFinance24PlayerRejectedContractCBEiPv @0034a9bc : jogador recusou, abre a proposta de novo */
bool uvria_CCompFinance_PlayerRejectedContractCB(int32_t opcao, void *dado)
{
    (void)opcao, (void)dado;
    uvria_CFEPlayerContractDialog_SetDefaultWageOffer(uvria_CCompFinance_ms_iNegotiatedWage);
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESLineup_OfferContractCB, NULL, uvria_CFEPlayerContractDialog_Init,
        uvria_CFEPlayerContractDialog_Shutdown, uvria_CFEPlayerContractDialog_Render, uvria_CFEPlayerContractDialog_Process, NULL, 0, true);
    return false;
}

/* _ZN12CCompFinance10GetBalanceEv @0034aa48 */
int uvria_CCompFinance_GetBalance(const uvria_CCompFinance *este)
{
    return este->saldo;
}

/* _ZN12CCompFinance14GetRenewChanceEiP11TPlayerInfoi @0034b0ec : chance de 0 a 100 de o jogador renovar */
int uvria_CCompFinance_GetRenewChance(int32_t salario, uvria_TPlayerInfo *jogador, int32_t anos)
{
    int32_t padrao = uvria_CCompFinance_GetDefaultPlayerWage(jogador->id, uvria_CSeason_GetUserTeamID());
    if (salario < padrao)
        return uvria_XMATH_InterpolateClamp(salario, uvria_CCompFinance_GetGuaranteedRejectOfferWage(jogador, anos), padrao, 0, 50);
    return uvria_XMATH_InterpolateClamp(salario, padrao, uvria_CCompFinance_GetGuaranteedAcceptOfferWage(jogador, anos), 50, 100);
}

/* _ZN12CCompFinance27GetPlayerBuyoutReleasePriceEP21TPlayerContractStatus @0034b224 : metade do que falta pagar */
int uvria_CCompFinance_GetPlayerBuyoutReleasePrice(const uvria_TPlayerContractStatus *contrato)
{
    return (contrato->anos * 52 - uvria_CSeason_GetCurrentWeek()) * contrato->salario / 2;
}

/* _ZN12CCompFinance8GetStatsEv @0034b254 */
int32_t *uvria_CCompFinance_GetStats(uvria_CCompFinance *este)
{
    return este->ano.receitas;
}

/* _ZN12CCompFinance15GetTransactionsEv @0034b25c */
uvria_TTransacao *uvria_CCompFinance_GetTransactions(const uvria_CCompFinance *este)
{
    return este->transacoes;
}

/* _ZN12CCompFinance19GetTransactionCountEv @0034b264 */
int uvria_CCompFinance_GetTransactionCount(const uvria_CCompFinance *este)
{
    return este->total_transacoes;
}

/* _ZN12CCompFinance31GetIncrementsFromConvertedValueEi @0034b26c */
int uvria_CCompFinance_GetIncrementsFromConvertedValue(int32_t valor)
{
    return valor < 1000000 ? 10000 : valor < 10000000 ? 50000 : 100000;
}

/* _ZN12CCompFinance30GetIncrementsFromConvertedWageEi @0034b2a0 */
int uvria_CCompFinance_GetIncrementsFromConvertedWage(int32_t salario)
{
    return salario < 1000 ? 100 : 1000;
}

/* _ZN12CCompFinance22GetConvertedMoneyValueEibi @0034b2b4 : 1 = euro, 2 = dólar, 3 = iene; time -1 = o do usuário */
int uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool para_libra, int32_t time)
{
    float taxa;
    if (time == -1) time = uvria_CSeason_GetUserTeamID();
    switch (uvria_FESU_GetCurrencyFromLeague(uvria_CDataBase_GetTeamByID(time)->liga)) {
    case 1: taxa = 1.2f; break;
    case 2: taxa = 1.57f; break;
    case 3: taxa = 153.0f; break;
    default: return valor;
    }
    return (int)(para_libra ? (float)valor / taxa : (float)valor * taxa);
}

/* _ZN12CCompFinance21CalculateGateReceiptsEi @0034a548 : um em cada dez entra de graça
*/
int32_t uvria_CCompFinance_CalculateGateReceipts(uvria_CCompFinance *este, int32_t publico)
{
    (void)este;
    uvria_CDataBase_GetTeamByID(uvria_CSeason_GetUserTeamID());
    int32_t ingresso = (int32_t)uvria_XMATH_InterpolateClampFloat(uvria_CDataBase_GetStarRatingByID(uvria_CSeason_GetUserTeamID()), 0.0f, 5.0f, 8.0f, 30.0f);
    uvria_CDataBase_GetTeamByID(uvria_CSeason_GetUserTeamID());
    return (publico - publico / 10) * ingresso;
}

/* _ZN12CCompFinance20GetDomLeagueWinningsE9ESeasonIDii @0034a26c
 * Defeito original: se o torneio não é do país, usa o prêmio que vem antes na tabela
*/
int32_t uvria_CCompFinance_GetDomLeagueWinnings(const uvria_CCompFinance *este, int32_t pais, int32_t lugar, int32_t times)
{
    int32_t torneio = uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(0));
    int32_t divisao = -1;
    if (pais == 0) divisao = torneio == 4 ? 1 : torneio == 0 ? 0 : -1;
    else if (torneio == 8 + 2 * pais) divisao = 0;
    uvria_PremioDaLiga premio;
    if (divisao >= 0) premio = este->premio_liga[pais][divisao];
    else if (pais > 0) premio = este->premio_liga[pais - 1][1];
    else premio = (uvria_PremioDaLiga){este->cota_tv[UVRIA_PAISES_COM_LIGA - 2], este->cota_tv[UVRIA_PAISES_COM_LIGA - 1]};
    return uvria_XMATH_InterpolateClamp(lugar, 0, times, premio.primeiro, premio.ultimo);
}

/* _ZN12CCompFinance24GetWeeklyTVRevenueIncomeEi @00349cf8 : 35% da folha, com sorte fixa por turno; as consultas à liga são sobra da original */
int32_t uvria_CCompFinance_GetWeeklyTVRevenueIncome(uvria_CCompFinance *este, int32_t turno)
{
    bool participa;
    (void)este;
    uvria_CSeason_GetLeagueTreeInfo(uvria_CSeason_GetSeasonID());
    int32_t temporada = uvria_CSeason_GetSeasonID();
    uvria_CSeason_GetTeamLeagueInTree(temporada, uvria_CSeason_GetUserTeamID());
    const uvria_CTournament *liga = uvria_CSeason_GetSpecificTournament(0);
    uvria_CTournament_GetTeamLeaguePos(liga, uvria_CSeason_GetUserTeamID());
    uvria_CSeason_GetWeekHasCupMatch(turno, &participa);
    int32_t folha = (int32_t)((uint32_t)uvria_CSeason_GetWageBill() * 35u), semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(turno);
    int32_t sorte = uvria_XSYS_Random(folha / 5000 * 2);
    uvria_XSYS_RandomSetSeed(semente);
    return folha / 100 - folha / 5000 + sorte;
}

/* _ZN12CCompFinance26GetAnnualSponsorshipIncomeEv @00349ea8 : a popularidade é calculada, mas o valor sai só da folha
*/
int32_t uvria_CCompFinance_GetAnnualSponsorshipIncome(void)
{
    float popularidade = uvria_CSeason_GetUserPopularity();
    float extra = (float)uvria_CDataBase_GetTeamByID(uvria_CSeason_GetUserTeamID())->desconhecido_f0 * 0.02f;
    if (uvria_CSeason_GetSeasonCount() > 0) {
        const uvria_ResumoDoAno_11 *ano = uvria_CSeason_GetSeasonSummaryInfo();
        if (ano->ganhou_copa) extra += 0.02f;
        if (ano->ganhou_continental) extra += 0.05f;
        if (ano->ganhou_segunda) extra += 0.03f;
        if (ano->ganhou_supercopa) extra += 0.01f;
        if (ano->ganhou_supercopa_cont) extra += 0.01f;
    }
    uvria_XMATH_ClampFloat(popularidade + extra, 0.0f, 1.0f);
    return (int32_t)((float)(int32_t)((uint32_t)uvria_CSeason_GetWageBill() * 52u) * 0.4f);
}

/* mais uma linha no extrato, com a data de hoje */
static void uvria_anota(uvria_CCompFinance *este, int32_t valor, int32_t receita, int32_t despesa)
{
    int32_t antes = este->total_transacoes++;
    uvria_TTransacao *lista = uvria_novo_vetor((uint32_t)este->total_transacoes * sizeof *lista, 0, 0);
    if (este->transacoes) memcpy(lista, este->transacoes, (uint32_t)antes * sizeof *lista);
    lista[antes].valor = valor;
    lista[antes].receita = receita;
    lista[antes].despesa = despesa;
    lista[antes].data = uvria_CSeason_GetCurrentDate();
    if (este->transacoes) uvria_apaga_vetor(este->transacoes);
    este->transacoes = lista;
}
/* _ZN12CCompFinance8AddMoneyE11EIncomeTypeib @0034a020
*/
void uvria_CCompFinance_AddMoney(uvria_CCompFinance *este, int32_t tipo, int32_t valor, bool transacao)
{
    (void)transacao;
    if (!valor) return;
    este->mes.receitas[tipo] += valor;
    este->ano.receitas[tipo] += valor;
    este->saldo += valor;
    uvria_anota(este, valor, tipo, -1);
}
/* _ZN12CCompFinance13SubtractMoneyE12EExpenseTypei @0034a7c4
*/
void uvria_CCompFinance_SubtractMoney(uvria_CCompFinance *este, int32_t tipo, int32_t valor)
{
    if (!valor) return;
    este->mes.despesas[tipo] += valor;
    este->ano.despesas[tipo] += valor;
    este->saldo -= valor;
    uvria_anota(este, valor, -1, tipo);
}

/* _ZN12CCompFinance16ProcessWeekBasicEv @0034a8f0 : a semana simulada, sem bilheteria nem aviso
*/
void uvria_CCompFinance_ProcessWeekBasic(uvria_CCompFinance *este)
{
    uvria_CCompFinance_SubtractMoney(este, UVRIA_DESPESA_SALARIOS, uvria_CSeason_GetWageBill());
    if (uvria_CSeason_GetWeekHasGame(uvria_CSeason_GetCurrentTurn()))
        uvria_CCompFinance_AddMoney(este, UVRIA_RECEITA_TV, uvria_CCompFinance_GetWeeklyTVRevenueIncome(este, uvria_CSeason_GetCurrentTurn()), false);
    uvria_CCompFinance_AddMoney(este, UVRIA_RECEITA_LOJA, uvria_CCompFinance_GetWeeklyMerchandiseIncome(este, uvria_CSeason_GetCurrentTurn()), false);
}
/* _ZN12CCompFinance11ProcessWeekEv @0034a5c0 : a cada quatro semanas o balanço do mês chega por e-mail
*/
void uvria_CCompFinance_ProcessWeek(uvria_CCompFinance *este)
{
    uvria_CCompFinance_SubtractMoney(este, UVRIA_DESPESA_SALARIOS, uvria_CSeason_GetWageBill());
    uvria_CCompFinance_SubtractMoney(este, UVRIA_DESPESA_ESTADIO, uvria_CCompFinance_GetWeeklyRunningCosts(este, false));
    int32_t turno = uvria_CSeason_GetCurrentTurn(), semana = uvria_CSeason_GetCurrentWeek();
    if (uvria_CSeason_GetWeekHasGame(turno))
        uvria_CCompFinance_AddMoney(este, UVRIA_RECEITA_TV, uvria_CCompFinance_GetWeeklyTVRevenueIncome(este, turno), false);
    uvria_CCompFinance_AddMoney(este, UVRIA_RECEITA_LOJA, uvria_CCompFinance_GetWeeklyMerchandiseIncome(este, turno), false);
    if (semana & 3) return;

    struct { uvria_Balanco mes; int32_t saldo; } fechamento;
    uvria_letra assunto[UVRIA_TEXTO_AVISO];
    uvria_CDateInfo hoje = uvria_CSeason_GetCurrentDate();
    const uvria_letra *titulo = uvria_FTSstring(0x795);
    uvria_xsprintf_c(assunto, "%s - %s", titulo, uvria_FESU_GetMonthString(hoje.mes));
    fechamento.mes = este->mes;
    fechamento.saldo = este->saldo;
    if (semana != 4 || !uvria_CSeason_GetIsFirstSeason()) uvria_CSeason_NewEmail(4, 0xf, 0, assunto, &fechamento);
    memset(&este->mes, 0, sizeof este->mes);
}

/* _ZN12CCompFinance4LoadEP8CXGSFile @00349198
*/
void uvria_CCompFinance_Load(uvria_CCompFinance *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, &este->ano, sizeof este->ano);
    arquivo->vt->Read(arquivo, &este->saldo, sizeof este->saldo);
    arquivo->vt->Read(arquivo, &este->mes, sizeof este->mes);
    arquivo->vt->Read(arquivo, &este->total_transacoes, sizeof este->total_transacoes);
    if (este->total_transacoes) {
        uint32_t bytes = (uint32_t)este->total_transacoes * sizeof *este->transacoes;
        este->transacoes = uvria_novo_vetor(bytes, 0, 0);
        arquivo->vt->Read(arquivo, este->transacoes, bytes);
    }
    uvria_CCompFinance_LoadXMLVariables(este);
}
/* _ZN12CCompFinance4SaveEP8CXGSFile @00349ae8 : o saldo é arredondado ao salvar
*/
bool uvria_CCompFinance_Save(uvria_CCompFinance *este, uvria_CXGSFile *arquivo)
{
    uvria_CCompFinance_Round(&este->saldo);
    bool certo = arquivo->vt->Write(arquivo, &este->ano, sizeof este->ano) == sizeof este->ano;
    certo &= arquivo->vt->Write(arquivo, &este->saldo, sizeof este->saldo) == sizeof este->saldo;
    certo &= arquivo->vt->Write(arquivo, &este->mes, sizeof este->mes) == sizeof este->mes;
    certo &= arquivo->vt->Write(arquivo, &este->total_transacoes, sizeof este->total_transacoes) == sizeof este->total_transacoes;
    if (este->transacoes) {
        uint32_t bytes = (uint32_t)este->total_transacoes * sizeof *este->transacoes;
        certo &= arquivo->vt->Write(arquivo, este->transacoes, bytes) == bytes;
    }
    return certo;
}
/* _ZN12CCompFinanceC2EPS_ @0034b354 : Defeito original: sem transações, o ponteiro da lista fica com o que estava na memória
*/
uvria_CCompFinance *uvria_CCompFinance_cria_copia(uvria_CCompFinance *este, const uvria_CCompFinance *outro)
{
    este->ano = outro->ano;
    este->mes = outro->mes;
    este->saldo = outro->saldo;
    este->total_transacoes = outro->total_transacoes;
    if (este->total_transacoes) {
        uint32_t bytes = (uint32_t)este->total_transacoes * sizeof *este->transacoes;
        este->transacoes = uvria_novo_vetor(bytes, 0, 0);
        memcpy(este->transacoes, outro->transacoes, bytes);
    }
    uvria_CCompFinance_LoadXMLVariables(este);
    return este;
}

static int32_t uvria_inteiro(const uvria_CXGSXmlReaderNode *pai, const char *nome)
{
    return uvria_CXmlUtil_GetInteger(uvria_CXGSXmlReaderNode_GetFirstChild(pai, nome));
}
static uvria_PremioDaLiga uvria_premio(const uvria_CXGSXmlReaderNode *no)
{
    uvria_PremioDaLiga premio;
    premio.primeiro = uvria_inteiro(no, "FirstPlace");
    premio.ultimo = uvria_inteiro(no, "LastPlace");
    return premio;
}
/* _ZN12CCompFinance16LoadXMLVariablesEv @00349278 : a tabela de economia da carreira; a última fase da copa nacional não tem nome e repete a primeira
*/
void uvria_CCompFinance_LoadXMLVariables(uvria_CCompFinance *este)
{
    static const char *const paises[UVRIA_PAISES_COM_LIGA] = {"English", "French", "Italian", "Spanish", "German", "Dutch", "Scottish", "Japanese", "US"};
    static const char *const divisoes[2] = {"TopDiv", "SecondDiv"};
    static const char *const fases[UVRIA_FASES_CONTINENTAIS] = {"FirstPlace", "SecondPlace", "SemiFinal", "QuarterFinal", "LastSixteen", "LastThirtyTwo", "GroupStage"};
    static const char *const fases_nacionais[UVRIA_FASES_NACIONAIS] = {"FirstPlace", "SecondPlace", "SemiFinal", "QuarterFinal", NULL};
    static const char *const torcidas[UVRIA_NIVEIS_DE_TORCIDA] = {"FanbaseVHigh", "FanbaseHigh", "FanbaseMedium", "FanbaseLow", "FanbaseVLow"};
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, "PKG:/Data/Game/managermode_economy.dat", true, 0x53d392af);
    uvria_CXGSXmlReaderNode receitas = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "Income");
    uvria_CXGSXmlReaderNode anual = uvria_CXGSXmlReaderNode_GetFirstChild(&receitas, "Annual");
    uvria_CXGSXmlReaderNode semanal = uvria_CXGSXmlReaderNode_GetFirstChild(&receitas, "Weekly");

    uvria_CXGSXmlReaderNode no = uvria_CXGSXmlReaderNode_GetFirstChild(&anual, "Sponsorship");
    este->patrocinio.minimo = uvria_inteiro(&no, "Min");
    este->patrocinio.maximo = uvria_inteiro(&no, "Max");

    uvria_CXGSXmlReaderNode tv = uvria_CXGSXmlReaderNode_GetFirstChild(&anual, "TVRevenue");
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&tv, "LeagueRevenue");
    for (int32_t i = 0; i < UVRIA_PAISES_COM_LIGA; i++) este->cota_tv[i] = uvria_inteiro(&no, paises[i]);
    este->cota_tv_continental = uvria_inteiro(&tv, "ContCupRevenue");

    uvria_CXGSXmlReaderNode premios = uvria_CXGSXmlReaderNode_GetFirstChild(&anual, "CompetitionWinnings");
    uvria_CXGSXmlReaderNode ligas = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "LeagueWinnings");
    for (int32_t i = 0; i < UVRIA_PAISES_COM_LIGA; i++) {
        uvria_CXGSXmlReaderNode pais = uvria_CXGSXmlReaderNode_GetFirstChild(&ligas, paises[i]);
        for (int32_t d = 0; d < 2; d++) {
            no = uvria_CXGSXmlReaderNode_GetFirstChild(&pais, divisoes[d]);
            if (uvria_CXGSXmlReaderNode_IsValid(&no)) este->premio_liga[i][d] = uvria_premio(&no);
        }
    }
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "DomCupWinnings");
    for (int32_t i = 0; i < UVRIA_FASES_NACIONAIS; i++) este->premio_copa_nacional[i] = uvria_inteiro(&no, fases_nacionais[i]);
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "ContCup1Winnings");
    for (int32_t i = 0; i < UVRIA_FASES_CONTINENTAIS; i++) este->premio_continental1[i] = uvria_inteiro(&no, fases[i]);
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "ContCup2Winnings");
    for (int32_t i = 0; i < UVRIA_FASES_CONTINENTAIS; i++) este->premio_continental2[i] = uvria_inteiro(&no, fases[i]);
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "ContSuperCupWinnings");
    este->premio_supercopa_continental[0] = uvria_inteiro(&no, "Winner");
    este->premio_supercopa_continental[1] = uvria_inteiro(&no, "RunnerUp");
    no = uvria_CXGSXmlReaderNode_GetFirstChild(&premios, "DomSuperCupWinnings");
    este->premio_supercopa_nacional[0] = uvria_inteiro(&no, "Winner");
    este->premio_supercopa_nacional[1] = uvria_inteiro(&no, "RunnerUp");

    uvria_CXGSXmlReaderNode loja = uvria_CXGSXmlReaderNode_GetFirstChild(&semanal, "Merchandise");
    for (int32_t i = 0; i < UVRIA_NIVEIS_DE_TORCIDA; i++) {
        no = uvria_CXGSXmlReaderNode_GetFirstChild(&loja, torcidas[i]);
        este->loja[i].maximo = uvria_inteiro(&no, "Max");
        este->loja[i].minimo = uvria_inteiro(&no, "Min");
    }
    tv = uvria_CXGSXmlReaderNode_GetFirstChild(&semanal, "TVRevenue");
    uvria_CXGSXmlReaderNode primeira = uvria_CXGSXmlReaderNode_GetFirstChild(&tv, "TopDivisions");
    uvria_CXGSXmlReaderNode segunda = uvria_CXGSXmlReaderNode_GetFirstChild(&tv, "SecondDivisions");
    este->cota_semanal[0] = uvria_premio(&primeira);
    este->cota_semanal[1] = uvria_premio(&segunda);
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
}

enum { UVRIA_SETORES = 4 };
/* de 0 a 1, onde a nota está entre a pior e a melhor do setor */
static float uvria_lugar_no_setor(int32_t nota, int32_t setor)
{
    int32_t minima, maxima;
    uvria_PU_GetMinMaxRatings(setor, &minima, &maxima, false);
    return (float)(nota - minima) / (float)(maxima - minima);
}
/* _ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib @0034aa50 : nota -1 = calcula; "varia" soma um pouco de sorte, fixa por turno
*/
int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador, int32_t nota, bool varia)
{
    static const int32_t piores[UVRIA_SETORES] = {250000, 350000, 450000, 500000}, melhores[UVRIA_SETORES] = {35000000, 40000000, 75000000, 100000000};
    if (nota == -1) nota = uvria_PU_GetPlayerRating_ficha(jogador);
    float lugar = uvria_lugar_no_setor(nota, jogador->setor);
    int32_t pior = 0, melhor = 0, sorte = 0;
    if ((uint32_t)jogador->setor < UVRIA_SETORES) {
        pior = piores[jogador->setor];
        melhor = melhores[jogador->setor];
    }
    int32_t valor = (int32_t)((float)pior + (float)(melhor - pior) * (float)pow((double)lugar, 5.0));
    if (varia) {
        uvria_XSYS_RandomSetSeed(uvria_CSeason_GetTurn() * 100 + jogador->id);
        sorte = uvria_XSYS_Random(valor / 20) - valor / 40;
    }
    return uvria_XMATH_Clamp(sorte + valor, 0, 100000000) / 10000 * 10000;
}
/* _ZN12CCompFinance20GetDefaultPlayerWageEii @0034adb4 : em milhares, pela nota; time fraco paga até 20% menos
*/
int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador, int32_t time)
{
    static const int32_t piores[UVRIA_SETORES] = {6, 8, 8, 9}, melhores[UVRIA_SETORES] = {120, 170, 210, 230};
    uvria_TPlayerInfo ficha;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador, -2, true, NULL, -1)) return 0;
    float lugar = uvria_lugar_no_setor(uvria_PU_GetPlayerRating_ficha(&ficha), ficha.setor);
    int32_t pior = 0, melhor = 0;
    if ((uint32_t)ficha.setor < UVRIA_SETORES) {
        pior = piores[ficha.setor];
        melhor = melhores[ficha.setor];
    }
    float milhares = (float)pior + (float)(melhor - pior) * (float)pow((double)lugar, 4.0);
    int32_t forca = uvria_CDataBase_GetTeamRating(time) * 100;
    float fator = uvria_XMATH_InterpolateClampFloat((float)(forca / uvria_CDataBase_GetTeamMaxRating()) / 100.0f, 0.0f, 1.0f, 0.8f, 1.0f);
    return (int32_t)(fator * (float)((int32_t)milhares * 1000));
}

/* o melhor do time pede mais, reserva pede menos; cada ano a mais no contrato desconta 2% */
static int32_t uvria_salario_garantido(uvria_TPlayerInfo *jogador, int32_t anos, int32_t estrela, int32_t titular, int32_t reserva)
{
    int32_t padrao = uvria_CCompFinance_GetDefaultPlayerWage(jogador->id, uvria_CSeason_GetUserTeamID());
    uvria_CTeamManagement *tecnico = uvria_CSeason_GetTeamManagement();
    int32_t no_time = uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamManagement_GetLineup(tecnico), jogador, false);
    int32_t na_posicao = uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamManagement_GetLineup(tecnico), jogador, true);
    int32_t por_cento = !no_time ? estrela : no_time > 4 && na_posicao ? reserva : titular;
    const uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), jogador->id);
    return (por_cento - (anos - estado->contrato.temporadas) * 2) * (padrao / 100);
}
/* _ZN12CCompFinance28GetGuaranteedAcceptOfferWageEP11TPlayerInfoi @0034b170
*/
int32_t uvria_CCompFinance_GetGuaranteedAcceptOfferWage(uvria_TPlayerInfo *jogador, int32_t anos) { return uvria_salario_garantido(jogador, anos, 160, 154, 150); }
/* _ZN12CCompFinance28GetGuaranteedRejectOfferWageEP11TPlayerInfoi @0034b608
*/
int32_t uvria_CCompFinance_GetGuaranteedRejectOfferWage(uvria_TPlayerInfo *jogador, int32_t anos) { return uvria_salario_garantido(jogador, anos, 60, 54, 50); }

/* _ZN12CCompFinance14GetDesiredWageEP11TPlayerInfoi @0034abb8 : quanto o jogador pede, com sorte fixa por jogador
*/
int32_t uvria_CCompFinance_GetDesiredWage(uvria_TPlayerInfo *jogador, int32_t anos)
{
    int32_t padrao = uvria_CCompFinance_GetDefaultPlayerWage(jogador->id, uvria_CSeason_GetUserTeamID()), pedido;
    uvria_CTeamManagement *tecnico = uvria_CSeason_GetTeamManagement();
    int32_t elenco = uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(tecnico));
    int32_t concorrentes = uvria_CTeamLineup_GetNumPlayers_posicao(uvria_CTeamManagement_GetLineup(tecnico), jogador->posicao);
    int32_t no_time = uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamManagement_GetLineup(tecnico), jogador, false);
    int32_t na_posicao = uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamManagement_GetLineup(tecnico), jogador, true);
    int32_t semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(jogador->id);
    if (!no_time) pedido = padrao + padrao / 10 + uvria_XSYS_Random(padrao / 10);
    else if (no_time < 5 || !na_posicao) pedido = padrao + padrao / 20 + uvria_XSYS_Random(padrao / 20);
    else if (no_time == elenco - 1) pedido = padrao - padrao / 10 - uvria_XSYS_Random(padrao / 10);
    else if (no_time < elenco - 5 && na_posicao != concorrentes - 1) pedido = padrao - padrao / 50 + uvria_XSYS_Random(padrao / 25);
    else pedido = padrao - padrao / 20 - uvria_XSYS_Random(padrao / 20);
    const uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, jogador->id);
    int32_t anos_a_mais = anos - (estado ? estado->contrato.temporadas : 1), desconto = uvria_XSYS_Random(padrao / 50);
    uvria_XSYS_RandomSetSeed(semente);
    return pedido - anos_a_mais * (padrao / 25) / 2 - desconto * anos_a_mais;
}

/* _ZN12CCompFinance20RenewContractAttemptEP11TPlayerInfoiii @0034af38 : se recusar, avisa quanto ele quer e reabre a proposta
*/
bool uvria_CCompFinance_RenewContractAttempt(uvria_TPlayerInfo *jogador, int32_t salario, int32_t anos, int32_t recusas)
{
    uvria_letra mensagem[UVRIA_TEXTO_CONTRATO], nome[UVRIA_TEXTO_CONTRATO];
    (void)recusas;
    int32_t chance = uvria_CCompFinance_GetRenewChance(salario, jogador, anos), temporada = uvria_CSeason_GetSeasonCount();
    uvria_XSYS_RandomSetSeed(uvria_CSeason_GetCurrentWeek() + temporada + jogador->id);
    int32_t sorte = uvria_XSYS_Random(100);
    uvria_CTeamManagement *tecnico = uvria_CSeason_GetTeamManagement();
    if (sorte <= chance) {
        uvria_CTeamManagement_ClearContractRejections(tecnico, jogador->id);
        return true;
    }
    uvria_CTeamManagement_IncContractRejections(tecnico, jogador->id);
    int32_t aceita = uvria_CCompFinance_GetGuaranteedAcceptOfferWage(jogador, anos);
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    const uvria_letra *formato = uvria_FTSstring(0xa65), *quem = uvria_FESU_GetPlayerName(nome, jogador, 256.0f);
    const uvria_letra *dinheiro = uvria_FESU_GetMoneyString(aceita, -1, -1, -1, true);
    if (idioma == 2) uvria_xsprintf(mensagem, formato, quem, anos, dinheiro);      /* neste idioma o prazo vem antes */
    else uvria_xsprintf(mensagem, formato, quem, dinheiro, anos);
    uvria_xstrcat(mensagem, u"\n\n");
    uvria_xstrcat(mensagem, uvria_FTSstring(0xa97));
    uvria_CCompFinance_ms_iNegotiatedWage = aceita;
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CCompFinance_PlayerRejectedContractCB, NULL, 0, uvria_FTSstring(0x7ef), mensagem, 0, NULL, 0, 0x80, true);
    return false;
}

static void uvria_cor_do_saldo(int32_t saldo, uint32_t cor, float alfa)
{
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(saldo < 0 ? 0xffff0000 : cor, alfa), 0);
}
/* _ZN12CCompFinance13RenderFinanceEffbf @0034b434 : o saldo no alto da tela, vermelho se negativo
*/
void uvria_CCompFinance_RenderFinance(uvria_CCompFinance *este, float x, float y, bool claro, float alfa)
{
    uvria_letra numero[128];
    uvria_XGSColour_AddPercentileAlpha(0xffffffff, alfa);
    int32_t saldo = este->saldo;
    uvria_xsprintf_c(numero, "%i", saldo);
    const uvria_letra *texto = uvria_FESU_GetMoneyString(saldo, -1, -1, -1, true);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(uvria_CContext_s_fViewportWidth * 0.25f - 1.0f - 2.0f), -1.0f);
    texto = uvria_FESU_GetMoneyString(saldo, -1, -1, -1, true);
    uvria_cor_do_saldo(saldo, 0xff242424, alfa);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_MedidasFonte medidas = uvria_XGSFont_GetUnicodeTextDimensionsf(numero);
    if (claro) uvria_cor_do_saldo(saldo, 0xffffffff, alfa);
    uvria_XGSFont_PrintfUnicode((uvria_CContext_s_fViewportWidth * 0.25f - 1.0f) * 0.5f + x, (20.0f - medidas.altura) * 0.5f + y, texto);
    este->saldo_na_tela[0] = (int32_t)((uvria_CContext_s_fViewportWidth * 0.25f - 1.0f) * 0.5f + x);
    este->saldo_na_tela[1] = (int32_t)y;
}
