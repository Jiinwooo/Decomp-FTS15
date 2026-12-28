/* As propostas do usuário no mercado: comprar, pedir emprestado e a chance de cada oferta. */
#include "uvria_CTransfers.h"
#include "uvria_CDataBase_16.h"
#include "uvria_CTeam.h"
#include "uvria_CMyProfile.h"

enum { TEXTO = 256, VAGAS = 32 };
enum { TITULO_DO_AVISO = 0x68d, TEXTO_NAO_QUER = 0x682, TEXTO_ELENCO_CHEIO = 0x746, TEXTO_NAO_LIBERA = 0x83f, TEXTO_JA_SAIU = 0x90b, TEXTO_RECUSA = 0x9b7, TEXTO_RECUSA_TITULAR = 0x9b8, TEXTO_JA_NEGOCIADO = 0xa10, TEXTO_RECUSA_EMPRESTIMO = 0xa88 };
enum { EVENTO_QUEM = 0x4e, EVENTO_PRECO = 0x5a, EVENTO_PRIMEIRA_COMPRA = 0x61, EVENTO_PRIMEIRO_EMPRESTIMO };
typedef struct {
    uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(35)];
    uvria_TPlayerInfo jogadores[2][32];     /* 0x94 */
    uint8_t desconhecido_1d94[0x2840 - 0x1d94];
    uvria_CTeam times[2];                   /* 0x2840 */
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;                     /* 0x863c */
} uvria_TGame_contratacao;
UVRIA_LAYOUT32(uvria_TGame_contratacao, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_contratacao, lado_local, 0x863c);

UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int a, int b, int c, int d);
UVRIA_JOGO(_ZN9CDataBase13GetSourceTeamEib) extern int32_t uvria_CDataBase_GetSourceTeam(int32_t jogador, bool selecao);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(const uvria_TPlayerInfo *jogador, int32_t nota, bool varia);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason19GetTurnHasUserMatchEiRb) extern bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno, bool *flag);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_) extern bool uvria_CSeason_GetCurTurnTeamFixture(int32_t time, int32_t *casa, int32_t *fora);
UVRIA_JOGO(tGame) extern uvria_TGame_contratacao uvria_tGame;
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time, uvria_TPlayerInfo *jogadores, uvria_TPlayerInfo *fixo, int32_t id, uvria_CTeamManagement *tecnico, int32_t lado, bool a, int32_t b);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_ZN9CDataBase17IsPlayerFirstTeamEii) extern bool uvria_CDataBase_IsPlayerFirstTeam(int32_t jogador, int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN10CTransfers15CanRemovePlayerEiP11TPlayerInfo) extern int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_ZN7CSeason22GetTransferSummaryInfoER26TSeasonTransferSummaryInfobb) extern bool uvria_CSeason_GetTransferSummaryInfo(uvria_TSeasonTransferSummaryInfo *resumo, bool semana, bool janela);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, const uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);
UVRIA_JOGO(_ZN15CTeamManagement13GetBestPlayerER11TPlayerInfo10EPlayerPos) extern bool uvria_CTeamManagement_GetBestPlayer_setor(uvria_CTeamManagement *este, uvria_TPlayerInfo *sai, int32_t setor);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uvria_DadosNoTime_16 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t id, void *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern int32_t uvria_CDataBase_AddPlayer(const uvria_TPlayerInfo *jogador, int32_t destino, int32_t origem, uvria_DadosNoTime_16 dados, bool a, bool b, bool c, int32_t d, bool e);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo14IncNumSigningsEv) extern void uvria_CSeasonMonthlyInfo_IncNumSignings(void *mes);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo23SetSignedStarGoalkeeperEv) extern void uvria_CSeasonMonthlyInfo_SetSignedStarGoalkeeper(void *mes);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t moeda, int32_t precisao, bool sinal);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8SetOfferEi) extern void uvria_CFEPlayerOfferDialog_SetOffer(int32_t valor);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo21SetSignedStarDefenderEv) extern void uvria_CSeasonMonthlyInfo_SetSignedStarDefender(void *mes);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo23SetSignedStarMidfielderEv) extern void uvria_CSeasonMonthlyInfo_SetSignedStarMidfielder(void *mes);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo20SetSignedStarStrikerEv) extern void uvria_CSeasonMonthlyInfo_SetSignedStarStriker(void *mes);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN20CProfileGameSettings23UpdateDynamicDifficultyEi) extern void uvria_CProfileGameSettings_UpdateDynamicDifficulty(uvria_CProfileGameSettings *este, int32_t mudanca);
UVRIA_JOGO(_ZN7CSeason13SubtractMoneyE12EExpenseTypei) extern void uvria_CSeason_SubtractMoney(int32_t tipo, int32_t quantia);
UVRIA_JOGO(_ZN7CSeason11NewTransferEiiiib) extern void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool converter, int32_t time);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN12CCompFinance14GetDesiredWageEP11TPlayerInfoi) extern int32_t uvria_CCompFinance_GetDesiredWage(const uvria_TPlayerInfo *jogador, int32_t anos);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults29PlayerBuyOfferConfirmCallbackEiPv) extern bool uvria_CFESTransfersSearchResults_PlayerBuyOfferConfirmCallback(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog4InitEP11CMessageBox) extern void uvria_CFEPlayerOfferDialog_Init(void *caixa);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ShutdownEv) extern void uvria_CFEPlayerOfferDialog_Shutdown(void);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog6RenderEPv) extern void uvria_CFEPlayerOfferDialog_Render(void *dados);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog7ProcessEv) extern int32_t uvria_CFEPlayerOfferDialog_Process(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults30PlayerLoanOfferConfirmCallbackEiPv) extern bool uvria_CFESTransfersSearchResults_PlayerLoanOfferConfirmCallback(int32_t opcao, void *dados);

UVRIA_JOGO(dado_006a0b88) extern const uvria_letra *const uvria_CTransfers_faixas_de_preco[11];
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *, const char *, ...);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

/* Descobre de que lado o clube do usuário joga nesta rodada e enche o time e o elenco dele na partida. */
static uvria_CTeam *prepara_clube_do_usuario(void)
{
    int32_t casa = -2, fora = -2; bool oficial;
    if (uvria_CSeason_GetTurnHasUserMatch(uvria_CSeason_GetCurrentTurn(), &oficial))
        uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(), &casa, &fora);
    int32_t lado = casa != uvria_CSeason_GetUserTeamID();
    uvria_tGame.lado_local = (uint8_t)lado;
    int32_t usuario = uvria_CSeason_GetUserTeamID();
    uvria_CDataBase_ExpandTeam(&uvria_tGame.times[lado], uvria_tGame.jogadores[lado], NULL, usuario, uvria_CSeason_GetTeamManagement(), -1, false, 0);
    return &uvria_tGame.times[uvria_tGame.lado_local];
}
static void avisa(const uvria_letra *texto, bool (*resposta)(int32_t, void *))
{
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, 0, uvria_FTSstring(TITULO_DO_AVISO), texto, 0, NULL, 0, 0x80, false);
}
static bool avisa_com_nome(int32_t qual, const uvria_TPlayerInfo *jogador)
{
    uvria_letra nome[TEXTO], texto[TEXTO]; const uvria_letra *formato = uvria_FTSstring(qual);
    uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetPlayerName(nome, jogador, uvria_CContext_s_fViewportWidth));
    avisa(texto, NULL);
    return false;
}
/* o clube não pode ficar sem ele */
static bool avisa_que_nao_libera(int32_t origem, const uvria_TPlayerInfo *jogador)
{
    uvria_letra nome[TEXTO], texto[TEXTO]; const uvria_letra *formato = uvria_FTSstring(TEXTO_NAO_LIBERA), *clube = uvria_CDataBase_GetTeamName(origem, 2, true, -1);
    uvria_xsnprintf(texto, TEXTO, formato, clube, uvria_FESU_GetPlayerName(nome, jogador, uvria_CContext_s_fViewportWidth));
    avisa(texto, NULL);
    return false;
}
static bool avisa_que_encheu(void)
{
    uvria_letra texto[TEXTO];
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(TEXTO_ELENCO_CHEIO), VAGAS);
    avisa(texto, NULL);
    return false;
}
static bool ja_foi_negociado(int32_t jogador)
{
    uvria_TSeasonTransferSummaryInfo resumo;
    __builtin_memset(&resumo, 0xff, sizeof resumo); resumo.total = 0;
    uvria_CSeason_GetTransferSummaryInfo(&resumo, false, true);
    for (int32_t i = 0; i < resumo.total && i < 32; i++) if (resumo.itens[i].jogador == jogador) return true;
    return false;
}
static int32_t nota_do_melhor(int32_t setor)
{
    uvria_TPlayerInfo melhor;
    return uvria_CTeamManagement_GetBestPlayer_setor(uvria_CSeason_GetTeamManagement(), &melhor, setor) ? uvria_PU_GetPlayerRating_ficha(&melhor) : 0;
}
/* Só a primeira contratação e o primeiro empréstimo de cada conta. */
static void registra_a_primeira(int32_t evento)
{
    uvria_letra quando[TEXTO]; int32_t temporada = uvria_CSeason_GetSeasonCount() + 1;
    uvria_xsnprintf(quando, TEXTO, u"Season %i, Domestic Week %i", temporada, uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(0)));
    uvria_FootballAnalytics_LogEvent_valor(evento, false, quando, uvria_aEvents[evento]);
}

/* _ZN10CTransfers13GetSignChanceEii16EAddPlayerResultibRiS1_ @001be4ac : a chance, de 0 a 100, de o clube aceitar a oferta, e quanto dela se deve a ele ser titular e a ser melhor que o time do usuário.
*/
int32_t uvria_CTransfers_GetSignChance(int32_t oferta, int32_t valor, int32_t resposta, int32_t diferenca, bool titular, int32_t *por_titular, int32_t *por_diferenca)
{
    int32_t chance = 0, extra = 0, bonus = titular ? 10 : 0;
    if (oferta >= valor) {
        if (resposta == UVRIA_CONTRATA_OK) extra = uvria_XMATH_InterpolateClamp(diferenca, 5, 15, 5, 15);
        chance = uvria_XMATH_InterpolateClamp(oferta, valor, (50 + extra + bonus) * (valor / 100) + valor, resposta == UVRIA_CONTRATA_OK ? 10 : 50, 100);
    } else if (resposta == UVRIA_CONTRATA_OK) bonus = 0;
    else chance = uvria_XMATH_InterpolateClamp(oferta, (int32_t)((uint32_t)(50 + bonus) * (uint32_t)valor) / 100, valor, 0, 50);
    *por_titular = chance * bonus / 100;
    *por_diferenca = chance * extra / 100;
    return chance;
}

/* _ZN10CTransfers23ClubBuyRejectedCallbackEiPv @001bf09c : o clube recusou a compra: abre a janela para melhorar a oferta.
*/
bool uvria_CTransfers_ClubBuyRejectedCallback(int32_t opcao, void *dados)
{
    (void)opcao;
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSearchResults_PlayerBuyOfferConfirmCallback, dados, uvria_CFEPlayerOfferDialog_Init, uvria_CFEPlayerOfferDialog_Shutdown, uvria_CFEPlayerOfferDialog_Render, uvria_CFEPlayerOfferDialog_Process, NULL, 1, false);
    return false;
}

/* _ZN10CTransfers26PlayerLoanRejectedCallbackEiPv @001bf748 : o mesmo para o empréstimo.
*/
bool uvria_CTransfers_PlayerLoanRejectedCallback(int32_t opcao, void *dados)
{
    (void)opcao;
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSearchResults_PlayerLoanOfferConfirmCallback, dados, uvria_CFEPlayerOfferDialog_Init, uvria_CFEPlayerOfferDialog_Shutdown, uvria_CFEPlayerOfferDialog_Render, uvria_CFEPlayerOfferDialog_Process, NULL, 1, false);
    return false;
}

/* _ZN10CTransfers17SignPlayerAttemptEP11TPlayerInfoi @001be67c : tenta comprar o jogador; diz se ele veio.
*/
bool uvria_CTransfers_SignPlayerAttempt(uvria_TPlayerInfo *jogador, int32_t oferta)
{
    int32_t origem = uvria_CDataBase_GetSourceTeam(jogador->id, false), valor = uvria_CCompFinance_GetPlayerValue(jogador, -1, true);
    uvria_CTeam *time = prepara_clube_do_usuario(); uvria_letra nome[TEXTO], texto[TEXTO];
    uvria_PU_GetPlayerRating_ficha(jogador);        /* a original calcula e não usa */
    bool titular = origem != -1 && uvria_CDataBase_IsPlayerFirstTeam(jogador->id, origem);
    int32_t nota_do_time = uvria_CDataBase_GetTeamRating(time->id), diferenca = uvria_PU_GetPlayerRating_ficha(jogador) - nota_do_time;
    if (diferenca > 15) return avisa_com_nome(TEXTO_NAO_QUER, jogador);

    int32_t resposta = diferenca > 5 ? UVRIA_CONTRATA_OK : UVRIA_CONTRATA_SOBRA, por_titular, por_diferenca;
    int32_t chance = uvria_CTransfers_GetSignChance(oferta, valor, resposta, diferenca, titular, &por_titular, &por_diferenca);
    int32_t sorte = uvria_XSYS_Random(100), pode = uvria_CTransfers_CanRemovePlayer(origem, jogador);
    bool ja = ja_foi_negociado(jogador->id);
    if (pode < UVRIA_LIBERA_SIM) return avisa_que_nao_libera(origem, jogador);
    if (pode != UVRIA_LIBERA_SIM) return false;
    if (origem != -1 && (chance < sorte || ja)) {
        int32_t aumento = 50;
        if (resposta == UVRIA_CONTRATA_OK) aumento += uvria_XMATH_InterpolateClamp(diferenca, 5, 15, 5, 15);
        if (titular) aumento += 10;
        int32_t pedido = aumento * (valor / 100) + valor;
        const uvria_letra *formato = uvria_FTSstring(ja ? TEXTO_JA_NEGOCIADO : por_titular ? TEXTO_RECUSA_TITULAR : TEXTO_RECUSA), *clube = uvria_CDataBase_GetTeamName(origem, 2, true, -1);
        if (ja) uvria_xsnprintf(texto, TEXTO, formato, clube);
        else {
            const uvria_letra *quem = uvria_FESU_GetPlayerName(nome, jogador, uvria_CContext_s_fViewportWidth);
            uvria_xsnprintf(texto, TEXTO, formato, clube, quem, uvria_FESU_GetMoneyString(pedido, 3, 1, -1, true));
        }
        uvria_CFEPlayerOfferDialog_SetOffer(pedido);
        avisa(texto, uvria_CTransfers_ClubBuyRejectedCallback);
        return false;
    }
    int32_t setor = jogador->setor, melhor = nota_do_melhor(setor);
    switch (uvria_CDataBase_AddPlayer(jogador, time->id, origem, *uvria_CDataBase_GetTeamSpecificData(origem, jogador->id, NULL, 0), true, true, false, -1, true)) {
    case UVRIA_CONTRATA_OK: case UVRIA_CONTRATA_SOBRA: break;
    case UVRIA_CONTRATA_NAO_QUER: return avisa_com_nome(TEXTO_NAO_QUER, jogador);
    case UVRIA_CONTRATA_JA_SAIU: return avisa_com_nome(TEXTO_JA_SAIU, jogador);
    case UVRIA_CONTRATA_CHEIO: return avisa_que_encheu();
    default: return false;
    }
    uvria_CSeasonMonthlyInfo_IncNumSignings(uvria_CSeason_GetMonthlyInfo());
    if (uvria_PU_GetPlayerRating_ficha(jogador) > melhor) {     /* chegou o melhor do setor */
        void *mes = uvria_CSeason_GetMonthlyInfo();
        switch (setor) {
        case 0: uvria_CSeasonMonthlyInfo_SetSignedStarGoalkeeper(mes); break;
        case 1: uvria_CSeasonMonthlyInfo_SetSignedStarDefender(mes); break;
        case 2: uvria_CSeasonMonthlyInfo_SetSignedStarMidfielder(mes); break;
        case 3: uvria_CSeasonMonthlyInfo_SetSignedStarStriker(mes); break;
        }
        uvria_CProfileGameSettings_UpdateDynamicDifficulty(&uvria_MP_cMyProfile.opcoes, -10);
    }
    uvria_CSeason_SubtractMoney(3, oferta);
    uvria_CSeason_NewTransfer(jogador->id, origem, time->id, oferta, true);
    uvria_CDataBase_ExpandTeam(time, time->jogadores, NULL, time->id, uvria_CTeam_GetTeamMan(time), -1, false, 0);
    uvria_xsnprintf(texto, TEXTO, u"%i", jogador->id);
    uvria_FootballAnalytics_LogEvent_valor(EVENTO_QUEM, false, texto, uvria_aEvents[EVENTO_QUEM]);
    static const int32_t acima_de[10] = { 1, 500000, 1000000, 3000000, 6000000, 10000000, 15000000, 20000000, 30000000, 60000000 };
    int32_t em_libras = uvria_CCompFinance_GetConvertedMoneyValue(oferta, true, -1), faixa = em_libras != 0;
    while (faixa && faixa < 10 && em_libras >= acima_de[faixa]) faixa++;
    uvria_FootballAnalytics_LogEvent_valor(EVENTO_PRECO, false, uvria_CTransfers_faixas_de_preco[faixa], uvria_aEvents[EVENTO_PRECO]);
    if (!uvria_MP_cMyProfile.contratou) { registra_a_primeira(EVENTO_PRIMEIRA_COMPRA); uvria_MP_cMyProfile.contratou = true; }
    return true;
}

/* _ZN10CTransfers17LoanPlayerAttemptEP11TPlayerInfoi @001bf114 : tenta trazer o jogador por empréstimo, pagando o salário oferecido; diz se ele veio.
*/
bool uvria_CTransfers_LoanPlayerAttempt(uvria_TPlayerInfo *jogador, int32_t oferta)
{
    int32_t origem = uvria_CDataBase_GetSourceTeam(jogador->id, false), salario = uvria_CCompFinance_GetDesiredWage(jogador, 1);
    uvria_CTeam *time = prepara_clube_do_usuario(); uvria_letra nome[TEXTO], texto[TEXTO];
    uvria_PU_GetPlayerRating_ficha(jogador);        /* a original calcula as duas e não usa */
    if (origem != -1) uvria_CDataBase_IsPlayerFirstTeam(jogador->id, origem);
    int32_t nota_do_time = uvria_CDataBase_GetTeamRating(time->id), diferenca = uvria_PU_GetPlayerRating_ficha(jogador) - nota_do_time;
    if (diferenca > 15) return avisa_com_nome(TEXTO_NAO_QUER, jogador);

    int32_t maximo = (uvria_XMATH_InterpolateClamp(diferenca, 5, 15, 0, 25) + 25) * (salario / 100) + salario;
    int32_t minimo = (uvria_XMATH_InterpolateClamp(diferenca, 5, 15, 0, 25) + 75) * salario / 100;
    int32_t chance = uvria_XMATH_InterpolateClamp(oferta, minimo, maximo, 0, 100);
    int32_t semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(jogador->id / 1000);   /* a sorte é sempre a mesma para o jogador: insistir não adianta */
    int32_t sorte = uvria_XSYS_Random(100);
    uvria_XSYS_RandomSetSeed(semente);
    int32_t pode = uvria_CTransfers_CanRemovePlayer(origem, jogador);
    bool ja = ja_foi_negociado(jogador->id);
    if (pode < UVRIA_LIBERA_SIM) return avisa_que_nao_libera(origem, jogador);
    if (pode != UVRIA_LIBERA_SIM) return false;
    if (origem != -1 && (chance < sorte || ja)) {
        int32_t pedido = (uvria_XMATH_InterpolateClamp(diferenca, 5, 15, 0, 25) + 25) * (salario / 100) + salario;
        const uvria_letra *formato = uvria_FTSstring(TEXTO_RECUSA_EMPRESTIMO), *quem = uvria_FESU_GetPlayerName(nome, jogador, uvria_CContext_s_fViewportWidth);
        uvria_xsnprintf(texto, TEXTO, formato, quem, uvria_FESU_GetMoneyString(pedido, 0, 1, -1, true));
        uvria_CFEPlayerOfferDialog_SetOffer(pedido);
        avisa(texto, uvria_CTransfers_PlayerLoanRejectedCallback);
        return false;
    }
    nota_do_melhor(jogador->setor);                 /* a original calcula e não usa */
    switch (uvria_CDataBase_AddPlayer(jogador, time->id, origem, *uvria_CDataBase_GetTeamSpecificData(origem, jogador->id, NULL, 0), true, true, true, oferta, true)) {
    case UVRIA_CONTRATA_OK: case UVRIA_CONTRATA_SOBRA: break;
    case UVRIA_CONTRATA_NAO_QUER: return avisa_com_nome(TEXTO_NAO_QUER, jogador);
    case UVRIA_CONTRATA_JA_SAIU: return avisa_com_nome(TEXTO_JA_SAIU, jogador);
    case UVRIA_CONTRATA_CHEIO: return avisa_que_encheu();
    default: return false;
    }
    if (!uvria_MP_cMyProfile.emprestou) { registra_a_primeira(EVENTO_PRIMEIRO_EMPRESTIMO); uvria_MP_cMyProfile.emprestou = true; }
    return true;
}
