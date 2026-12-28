/* O mercado de jogadores da carreira: quem pode entrar e sair, os negócios da semana, os sem clube e a busca. */
#include "uvria_CTransfers.h"
#include "uvria_CDataBase_16.h"

extern void *malloc(size_t bytes);
extern void free(void *memoria);

typedef struct { uint16_t time; uint8_t desconhecido_2[14]; } uvria_LinhaDaTabela;     /* TLeagueTableEntry */
UVRIA_TAMANHO_FIXO(uvria_LinhaDaTabela, 0x10);
UVRIA_JOGO(_ZN10CTransfers12ms_tSortInfoE) extern uvria_TSortInfo uvria_CTransfers_ms_tSortInfo;
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN10CTransfers25ms_tAsyncPlayerSearchInfoE) extern uvria_TAsyncPlayerSearchInfo uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
UVRIA_JOGO(_ZN7CXGSJobD2Ev) extern void *uvria_CXGSJob_destroi(void *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CDataBase20IsTeamMiscellaneaousEi) extern bool uvria_CDataBase_IsTeamMiscellaneaous(int32_t time);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13IsTeamClassicEi) extern bool uvria_CDataBase_IsTeamClassic(int32_t time);
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_TSearchCriteria uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_Elenco_16 *uvria_CDataBase_GetTeamLink(int32_t time, uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_Z26PU_GetPlayerPositionCountsiRiS_S_S_) extern void uvria_PU_GetPlayerPositionCounts(int32_t time, int32_t *goleiros, int32_t *defesas, int32_t *meias, int32_t *atacantes);
UVRIA_JOGO(_ZN7CSeason22GetNumPermanentPlayersERi) extern int32_t uvria_CSeason_GetNumPermanentPlayers(int32_t *quantos);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int a, int b, int c, int d);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(const uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z28XMATH_CreateRandomIndexArrayPii) extern void uvria_XMATH_CreateRandomIndexArray(int32_t *indices, int32_t total);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_Time_16 *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN9CDataBase13GetSourceTeamEib) extern int32_t uvria_CDataBase_GetSourceTeam(int32_t jogador, bool selecao);
UVRIA_JOGO(_ZN7CSeason22GetTransferSummaryInfoER26TSeasonTransferSummaryInfobb) extern bool uvria_CSeason_GetTransferSummaryInfo(uvria_TSeasonTransferSummaryInfo *resumo, bool semana, bool janela);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(const uvria_Ficha_16 *jogador, int32_t nota, bool varia);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CSeason21GetTransferWindowInfoEv) extern uvria_TSeasonTransferWindowInfo *uvria_CSeason_GetTransferWindowInfo(void);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool converter, int32_t time);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern void *uvria_CTournament_GetLeagueTable(void *torneio);
UVRIA_JOGO(_ZN12CLeagueTable11GetNumTeamsEv) extern uint8_t uvria_CLeagueTable_GetNumTeams(void *tabela);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_LinhaDaTabela *uvria_CLeagueTable_GetLeagueTableEntryByIndex(void *tabela, int32_t posicao);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_Z19QSortTransfersPricePKvS0_) extern int32_t uvria_QSortTransfersPrice(const void *a, const void *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_TTransferInfo *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const void *, const void *));
UVRIA_JOGO(_ZN7CSeason23ResetTransferWindowInfoEv) extern void uvria_CSeason_ResetTransferWindowInfo(void);
UVRIA_JOGO(_ZN14CFEEmailReader26DeleteAllPlayerOfferEmailsEv) extern void uvria_CFEEmailReader_DeleteAllPlayerOfferEmails(void);
UVRIA_JOGO(_ZN9CDataBase18GetTeamWeakestAreaEiR10EPlayerPosRi) extern void uvria_CDataBase_GetTeamWeakestArea(int32_t time, int32_t *setor, int32_t *nota);
UVRIA_JOGO(_Z25FESU_GetTeamAreaPosStringi) extern const uvria_letra *uvria_FESU_GetTeamAreaPosString(int32_t area);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uvria_DadosNoTime_16 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t id, const uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase12RemovePlayerEP11TPlayerInfoi23TTeamSpecificPlayerDatabbb) extern int32_t uvria_CDataBase_RemovePlayer(const uvria_Ficha_16 *jogador, int32_t time, uvria_DadosNoTime_16 dados, bool troca, bool sem_clube, bool grava);
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6GetIntEv) extern int32_t uvria_CXGSRandomNumberGenerator_GetInt(void *este);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern int32_t uvria_CDataBase_AddPlayer(const uvria_Ficha_16 *jogador, int32_t destino, int32_t origem, uvria_DadosNoTime_16 dados, bool a, bool b, bool c, int32_t d, bool e);
UVRIA_JOGO(_ZN7CSeason11NewTransferEiiiib) extern void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar);
UVRIA_JOGO(_ZN9CDataBase14GetPlayerCountEv) extern int uvria_CDataBase_GetPlayerCount(void);
UVRIA_JOGO(g_pPlayerSearchSortTemp) extern uvria_TPlayerSearchInfo *uvria_g_pPlayerSearchSortTemp;
UVRIA_JOGO(_ZN10CTransfers16ms_bCancelSearchE) extern bool uvria_CTransfers_ms_bCancelSearch;
UVRIA_JOGO(_ZN7CSeason14GetCurrentWeekEv) extern int32_t uvria_CSeason_GetCurrentWeek(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN9CDataBase17GetFreeMarketLinkEv) extern uvria_ElencoLivre_16 *uvria_CDataBase_GetFreeMarketLink(void);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z31XGSFont_RemoveSpecialCharactersPwb) extern bool uvria_XGSFont_RemoveSpecialCharacters(uvria_letra *texto, bool maiusculas);
UVRIA_JOGO(_Z7xstrstrPKwS0_) extern const uvria_letra *uvria_xstrstr(const uvria_letra *texto, const uvria_letra *trecho);
UVRIA_JOGO(_Z41PU_GetGenericPositionFlagsFromSpecificPos15EPlayerPosition) extern int uvria_PU_GetGenericPositionFlagsFromSpecificPos(int32_t posicao);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(g_pPlayerSearchSort) extern uvria_TPlayerSearchInfo *uvria_g_pPlayerSearchSort;
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z29MCU_InsertionSortPlayerRatingPiiPFiiE) extern void uvria_MCU_InsertionSortPlayerRating(int32_t *jogadores, int32_t quantos, int32_t (*nota)(int32_t));

UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int32_t uvria_xsnprintf(uvria_letra *destino, uint32_t cabe, const uvria_letra *formato, ...);

enum { UVRIA_TEXTO_SEM_CLUBE = 0x66e };
enum { UVRIA_ELENCO_MINIMO = 16, UVRIA_ELENCO_CHEIO = 32, UVRIA_NIVEL_PROXIMO = 15 };
int32_t uvria_CTransfers_SortCompare(int32_t ordem, const uvria_TPlayerSearchInfo *a, const uvria_TPlayerSearchInfo *b, bool contrario);
int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, const uvria_Ficha_16 *jogador);
int32_t uvria_CTransfers_CanAddPlayer(int32_t time, const uvria_Ficha_16 *jogador, int32_t origem);
int32_t uvria_CTransfers_GetOfferValue(const uvria_Ficha_16 *jogador, const uvria_TSeasonPlayerState *estado);
bool uvria_CTransfers_GetOfferInfo(const uvria_Ficha_16 *jogador, const uvria_TSeasonPlayerState *estado, uvria_TTransferOfferInfo *oferta);
bool uvria_CTransfers_SellRandomPlayerFromClub(uvria_Time_16 *time);
bool uvria_CTransfers_AddRandomPlayerToClub(uvria_Time_16 *time);
void uvria_CTransfers_ProcessTransferList(void);
void uvria_CTransfers_ProcessOtherClubTransfers(int32_t semana, uvria_TSeasonTransferWindowInfo *janela);
void uvria_CTransfers_AddFreeMarketPlayer(void);
void uvria_CTransfers_Sort(uvria_TPlayerSearchInfo *lista, int32_t total, int32_t ordem);
uvria_TPlayerSearchInfo *uvria_CTransfers_Search(void);

static bool clube_comum(int32_t time)
{
    return !uvria_CDataBase_IsTeamMiscellaneaous(time) && !uvria_CDataBase_IsTeamInternational(time) && !uvria_CDataBase_IsTeamClassic(time);
}

static int32_t distancia(int32_t a, int32_t b) { return a < b ? b - a : a - b; }

static void negocios_da_janela(uvria_TSeasonTransferSummaryInfo *resumo)
{
    __builtin_memset(resumo->itens, 0xff, sizeof resumo->itens);
    resumo->total = 0;
    uvria_CSeason_GetTransferSummaryInfo(resumo, false, true);
}

/* quem já mudou de clube nesta janela não muda de novo */
static bool ja_negociado(const uvria_TSeasonTransferSummaryInfo *resumo, int32_t jogador)
{
    for (int32_t i = 0; i < resumo->total; i++) if (resumo->itens[i].jogador == jogador) return true;
    return false;
}

static int32_t *ordem_sorteada(int32_t total)
{
    int32_t *indices = uvria_novo_vetor((uint32_t)total * sizeof *indices, 0, 0);
    uvria_XMATH_CreateRandomIndexArray(indices, total);
    return indices;
}

/* ---------------------------------------------------------------- a lista da busca */

/* _ZN10CTransfers9GetSortedEv @001c0978 */
int32_t uvria_CTransfers_GetSorted(void) { return uvria_CTransfers_ms_tSortInfo.sentido; }

static const uvria_letra *nome_do_clube(int32_t time)
{
    return time == UVRIA_SEM_CLUBE_16 ? uvria_FTSstring(UVRIA_TEXTO_SEM_CLUBE) : uvria_CDataBase_GetTeamName(time, 2, true, -1);
}

/* _ZN10CTransfers11SortCompareE9ESortTypePK17TPlayerSearchInfoS3_b @001bd7c0 */
int32_t uvria_CTransfers_SortCompare(int32_t ordem, const uvria_TPlayerSearchInfo *a, const uvria_TPlayerSearchInfo *b, bool contrario)
{
    switch (ordem) {
    case UVRIA_ORDEM_NOME: return contrario ? uvria_xstrcmp(b->nome, a->nome) : uvria_xstrcmp(a->nome, b->nome);
    case UVRIA_ORDEM_TIME: {
        const uvria_letra *de_a = nome_do_clube(a->time), *de_b = nome_do_clube(b->time);
        return contrario ? uvria_xstrcmp(de_b, de_a) : uvria_xstrcmp(de_a, de_b);
    }
    case UVRIA_ORDEM_POSICAO: return contrario ? b->posicao - a->posicao : a->posicao - b->posicao;
    case UVRIA_ORDEM_NOTA: return contrario ? b->nota - a->nota : a->nota - b->nota;
    case UVRIA_ORDEM_VALOR: return contrario ? b->valor - a->valor : a->valor - b->valor;
    default: return 0;
    }
}

/* _ZN10CTransfers13StableSortAscERK17TPlayerSearchInfoS2_ @001bd8f0 */
bool uvria_CTransfers_StableSortAsc(const uvria_TPlayerSearchInfo *a, const uvria_TPlayerSearchInfo *b)
{
    return uvria_CTransfers_SortCompare(uvria_CTransfers_ms_tSortInfo.ordem, a, b, true) > 0;
}

/* _ZN10CTransfers14StableSortDescERK17TPlayerSearchInfoS2_ @001bd934 */
bool uvria_CTransfers_StableSortDesc(const uvria_TPlayerSearchInfo *a, const uvria_TPlayerSearchInfo *b)
{
    return uvria_CTransfers_SortCompare(uvria_CTransfers_ms_tSortInfo.ordem, a, b, false) > 0;
}

/* std::stable_sort da original: blocos de 7 por inserção e depois junções, com uma cópia de apoio */
typedef bool (*uvria_VemAntes)(const uvria_TPlayerSearchInfo *, const uvria_TPlayerSearchInfo *);
enum { UVRIA_BLOCO = 7 };

static void ordena_por_insercao(uvria_TPlayerSearchInfo *v, int32_t n, uvria_VemAntes antes)
{
    for (int32_t i = 1; i < n; i++) {
        uvria_TPlayerSearchInfo x = v[i];
        int32_t k = i;
        if (antes(&v[i], &v[0])) for (; k > 0; k--) v[k] = v[k - 1];
        else for (; k > 0 && antes(&x, &v[k - 1]); k--) v[k] = v[k - 1];
        v[k] = x;
    }
}

static void junta(const uvria_TPlayerSearchInfo *a, int32_t na, const uvria_TPlayerSearchInfo *b, int32_t nb, uvria_TPlayerSearchInfo *sai, uvria_VemAntes antes)
{
    while (na && nb) {
        if (antes(b, a)) *sai++ = *b++, nb--;
        else *sai++ = *a++, na--;
    }
    while (na) *sai++ = *a++, na--;
    while (nb) *sai++ = *b++, nb--;
}

static void junta_blocos(const uvria_TPlayerSearchInfo *v, int32_t n, uvria_TPlayerSearchInfo *sai, int32_t passo, uvria_VemAntes antes)
{
    for (; n >= 2 * passo; v += 2 * passo, sai += 2 * passo, n -= 2 * passo) junta(v, passo, v + passo, passo, sai, antes);
    int32_t primeiro = n < passo ? n : passo;
    junta(v, primeiro, v + primeiro, n - primeiro, sai, antes);
}

static void ordena_metade(uvria_TPlayerSearchInfo *v, int32_t n, uvria_TPlayerSearchInfo *apoio, uvria_VemAntes antes)
{
    for (int32_t i = 0; i <= n; i += UVRIA_BLOCO) ordena_por_insercao(v + i, n - i < UVRIA_BLOCO ? n - i : UVRIA_BLOCO, antes);
    for (int32_t passo = UVRIA_BLOCO; passo < n; passo *= 4) {
        junta_blocos(v, n, apoio, passo, antes);
        junta_blocos(apoio, n, v, 2 * passo, antes);
    }
}

static void ordena_estavel(uvria_TPlayerSearchInfo *lista, int32_t n, uvria_VemAntes antes)
{
    uvria_TPlayerSearchInfo *v = malloc(2 * (size_t)n * sizeof *v), *apoio = v + n;
    if (!v) { ordena_por_insercao(lista, n, antes); return; }
    __builtin_memcpy(v, lista, (size_t)n * sizeof *v);
    int32_t meio = (n + 1) / 2, resto = n - meio;
    ordena_metade(v, meio, apoio, antes);
    ordena_metade(v + meio, resto, apoio, antes);
    if (meio <= resto) {
        __builtin_memcpy(apoio, v, (size_t)meio * sizeof *v);
        junta(apoio, meio, v + meio, resto, v, antes);
    } else if (resto) {                 /* de trás para a frente, com a segunda metade fora do caminho */
        __builtin_memcpy(apoio, v + meio, (size_t)resto * sizeof *v);
        int32_t a = meio - 1, b = resto - 1, k = n - 1;
        while (a >= 0 && b >= 0) v[k--] = antes(&apoio[b], &v[a]) ? v[a--] : apoio[b--];
        while (b >= 0) v[k--] = apoio[b--];
    }
    __builtin_memcpy(lista, v, (size_t)n * sizeof *v);
    free(v);
}

/* _ZN10CTransfers4SortEP17TPlayerSearchInfoi9ESortType @001c02d4 : repetir a coluna inverte o sentido; na primeira vez, nome e clube sobem e o resto desce */
void uvria_CTransfers_Sort(uvria_TPlayerSearchInfo *lista, int32_t total, int32_t ordem)
{
    if (!total) return;
    uvria_TSortInfo *s = &uvria_CTransfers_ms_tSortInfo;
    if (s->ordem == ordem) {
        s->sentido = s->ordem && s->sentido != -1 ? -1 : 1;
    } else {
        if (s->ordem) {
            s->ordem_antes = s->ordem;
            s->sentido_antes = s->sentido;
        }
        s->ordem = ordem;
        s->sentido = -1;
    }
    bool texto = ordem == UVRIA_ORDEM_NOME || ordem == UVRIA_ORDEM_TIME;
    if (total > 0) ordena_estavel(lista, total, (s->sentido == 1) == texto ? uvria_CTransfers_StableSortDesc : uvria_CTransfers_StableSortAsc);
}

/* _ZN10CTransfers21DefaultSearchCriteriaEv @001bf7c0 */
uvria_TSearchCriteria uvria_CTransfers_DefaultSearchCriteria(void)
{
    uvria_TSearchCriteria *c = &uvria_CTransfers_ms_tSearchCriteria;
    c->tipo = UVRIA_BUSCA_NOS_CLUBES;
    c->setores = 0;
    c->posicao = c->nota_minima = c->nota_maxima = c->valor_minimo = c->valor_maximo = 0;
    c->interesse = 2;
    c->time = -2;
    c->desconhecido_48 = -1;
    uvria_xstrcpy(c->nome, u"");
    return *c;
}

/* _ZN10CTransfers17IsValidSearchTeamEi @001bdba0 */
bool uvria_CTransfers_IsValidSearchTeam(int32_t time) { return clube_comum(time); }

/* o jogador atende ao que foi pedido na tela de busca? */
static bool atende(const uvria_Ficha_16 *j, int32_t time, int32_t nota, int32_t valor, const uvria_TSearchCriteria *pedido)
{
    const uvria_TSearchCriteria *c = &uvria_CTransfers_ms_tSearchCriteria;
    if (c->tipo == UVRIA_BUSCA_EMPRESTIMOS || c->interesse != 2) {
        int32_t resposta = uvria_CTransfers_CanAddPlayer(uvria_CSeason_GetUserTeamID(), j, time);
        if (c->interesse == 1 && resposta != UVRIA_CONTRATA_OK && resposta != UVRIA_CONTRATA_CHEIO && resposta != UVRIA_CONTRATA_SOBRA) return false;
        if (c->interesse == 0 && resposta != UVRIA_CONTRATA_NAO_QUER && resposta != UVRIA_CONTRATA_CHEIO) return false;
    }
    if (pedido->valor_minimo != -1 && (valor < pedido->valor_minimo || valor > pedido->valor_maximo)) return false;
    if (pedido->nota_minima != -1 && (nota < pedido->nota_minima || nota > pedido->nota_maxima)) return false;
    if (c->setores && !(c->setores >> (j->setor & 31) & 1)) return false;
    return !c->posicao || ((uint32_t)uvria_PU_GetGenericPositionFlagsFromSpecificPos(j->posicao) >> (c->posicao & 31) & 1);
}

static bool tem_o_nome(const uvria_Ficha_16 *j)
{
    uvria_letra pedido[17], nomes[2][17];
    uvria_FESU_Capitalize(pedido, uvria_CTransfers_ms_tSearchCriteria.nome, 17);
    uvria_FESU_Capitalize(nomes[0], j->nomes[0], 17);
    uvria_FESU_Capitalize(nomes[1], j->nomes[1], 17);
    uvria_XGSFont_RemoveSpecialCharacters(nomes[0], true);
    uvria_XGSFont_RemoveSpecialCharacters(nomes[1], true);
    const uvria_letra *primeiro = uvria_xstrstr(nomes[0], pedido), *segundo = uvria_xstrstr(nomes[1], pedido);
    return primeiro || segundo;
}

/* só um em cada 200 é emprestado, e é sempre o mesmo durante a temporada */
static bool clube_empresta(int32_t time, const uvria_Ficha_16 *j, int32_t temporada)
{
    uvria_XSYS_RandomSetSeed(temporada + j->id);
    return !uvria_XSYS_Random(200) && uvria_CTransfers_CanRemovePlayer(time, j) != UVRIA_LIBERA_POUCOS;
}

/* examina um jogador; devolve true quando ele entra na lista */
static bool examina(int32_t id, int32_t time, int32_t tipo, bool um_time, int32_t letras, int32_t temporada, const uvria_TSearchCriteria *pedido, const uvria_Elenco_16 *meu)
{
    uvria_TAsyncPlayerSearchInfo *info = &uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
    uvria_TPlayerSearchInfo *lista = uvria_g_pPlayerSearchSortTemp;
    int32_t total = info->total;
    for (int32_t i = 0; i < total; i++) if (lista[i].id == id) return false;
    uvria_Ficha_16 j;
    if (!uvria_CDataBase_GetPlayerInfo(&j, id, -2, true, NULL, -1) || j.desconhecido_66 || j.desconhecido_67) return false;
    int32_t nota = uvria_PU_GetPlayerRating_ficha(&j);
    int32_t valor = uvria_CCompFinance_GetPlayerValue(&j, nota, true);
    int32_t na_moeda = uvria_CCompFinance_GetConvertedMoneyValue(valor, false, -1);
    if (letras && !tem_o_nome(&j)) return false;
    for (int32_t i = 0; i < meu->total; i++) if (meu->ids[i] == j.id) return false;
    if (!letras && !um_time && !atende(&j, time, nota, na_moeda, pedido)) return false;
    if (uvria_CTransfers_ms_tSearchCriteria.tipo == UVRIA_BUSCA_EMPRESTIMOS && !clube_empresta(time, &j, temporada)) return false;
    uvria_TPlayerSearchInfo *e = &lista[total];
    e->id = j.id;
    e->time = tipo == UVRIA_BUSCA_SEM_CLUBE ? UVRIA_SEM_CLUBE_16 : time;
    uvria_xsnprintf(e->nome, 17, u"%s", j.nomes[1]);
    e->nome[17] = 0;
    e->posicao = (uint8_t)j.posicao;
    e->nota = (uint8_t)nota;
    e->valor = valor;
    info->total++;
    info->progresso = uvria_XMATH_Clamp(info->total / 5, 0, 100);
    return true;
}

/* _ZN10CTransfers6SearchEv @001bf8e8 : a lista nova já sai em ordem de valor. Defeito original: sem ninguém, info.lista fica apontando para a lista que foi apagada */
uvria_TPlayerSearchInfo *uvria_CTransfers_Search(void)
{
    uvria_TAsyncPlayerSearchInfo *info = &uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
    info->vazia = false;
    uvria_g_pPlayerSearchSortTemp = uvria_novo_vetor((uint32_t)uvria_CDataBase_GetPlayerCount() * sizeof *info->lista, 0, 0);
    const uvria_Elenco_16 *meu = uvria_CDataBase_GetTeamLink(uvria_CSeason_GetUserTeamID(), NULL, 0);
    uvria_TSearchCriteria pedido = uvria_CTransfers_ms_tSearchCriteria;
    uvria_CTransfers_ms_tSortInfo = (uvria_TSortInfo){ 0 };
    info->estado = UVRIA_BUSCANDO;
    info->total = 0;
    info->progresso = 0;
    uvria_CTransfers_ms_bCancelSearch = false;
    int32_t semente = uvria_XSYS_RandomGetSeed();
    int32_t semana = uvria_CSeason_GetCurrentWeek(), temporada = uvria_CSeason_GetSeasonCount();
    int32_t letras = uvria_xstrlen(uvria_CTransfers_ms_tSearchCriteria.nome);
    int32_t times = uvria_CDataBase_GetTeamCount();
    int32_t *ordem = uvria_novo_vetor((uint32_t)times * sizeof *ordem, 0, 0);
    uvria_XMATH_CreateRandomIndexArray(ordem, uvria_CDataBase_GetTeamCount());
    if (semana > 26) temporada++;
    if (!pedido.nota_minima && !pedido.nota_maxima) pedido.nota_minima = pedido.nota_maxima = -1;
    if ((!pedido.valor_minimo && !pedido.valor_maximo) || pedido.tipo == UVRIA_BUSCA_EMPRESTIMOS) pedido.valor_minimo = pedido.valor_maximo = -1;
    bool livres = pedido.tipo == UVRIA_BUSCA_SEM_CLUBE;

    for (int32_t t = 0; t < uvria_CDataBase_GetTeamCount(); t++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(ordem[t]);
        bool comum = clube_comum(time->id);
        if (!livres && !comum) continue;
        if (pedido.time >= 0 && uvria_CTransfers_ms_tSearchCriteria.time != time->id) continue;
        const int32_t *ids;
        int32_t total;
        if (livres) {
            const uvria_ElencoLivre_16 *e = uvria_CDataBase_GetFreeMarketLink();
            ids = e->ids; total = e->total;
        } else {
            const uvria_Elenco_16 *e = uvria_CDataBase_GetTeamLink(time->id, NULL, 0);
            ids = e->ids; total = e->total;
        }
        for (int32_t i = 0; i < total; i++) {
            if (!examina(ids[i], time->id, pedido.tipo, pedido.time >= 0, letras, temporada, &pedido, meu)) continue;
            if (info->total >= UVRIA_MAXIMO_NA_BUSCA) uvria_CTransfers_ms_bCancelSearch = true;
            if (uvria_CTransfers_ms_bCancelSearch) break;
        }
        if (uvria_CTransfers_ms_bCancelSearch || livres) break;
    }

    if (!info->total) info->vazia = true;
    uvria_XSYS_RandomSetSeed(semente);
    if (ordem) uvria_apaga_vetor(ordem);
    if (uvria_g_pPlayerSearchSort) {
        uvria_apaga_vetor(uvria_g_pPlayerSearchSort);
        uvria_g_pPlayerSearchSort = NULL;
    }
    if (info->total) {
        uvria_g_pPlayerSearchSort = uvria_novo_vetor((uint32_t)info->total * sizeof *info->lista, 0, 0);
        __builtin_memcpy(uvria_g_pPlayerSearchSort, uvria_g_pPlayerSearchSortTemp, (size_t)info->total * sizeof *info->lista);
        info->lista = uvria_g_pPlayerSearchSort;
    }
    if (uvria_g_pPlayerSearchSortTemp) uvria_apaga_vetor(uvria_g_pPlayerSearchSortTemp);
    uvria_g_pPlayerSearchSortTemp = NULL;
    uvria_CTransfers_Sort(info->lista, info->total, UVRIA_ORDEM_VALOR);
    uvria_CFELoadingDialog_TriggerShutdown();
    info->estado = UVRIA_BUSCA_TERMINADA;
    return uvria_g_pPlayerSearchSort;
}

/* _ZN10CTransfers22StartAsyncPlayerSearchEP7CXGSJobPv @001bf8a4 : a tarefa da fila; apaga a si mesma no fim */
void uvria_CTransfers_StartAsyncPlayerSearch(void *trabalho, void *dados)
{
    (void)dados;
    uvria_CTransfers_ms_tAsyncPlayerSearchInfo.lista = uvria_CTransfers_Search();
    if (!trabalho) return;
    uvria_CXGSJob_destroi(trabalho);
    uvria_apaga(trabalho);
}

/* ---------------------------------------------------------------- quem pode entrar e sair */

/* _ZN10CTransfers15CanRemovePlayerEiP11TPlayerInfo @001bef8c : o clube não fica com menos de 16 nem sem goleiro; quem está emprestado sempre pode ir */
int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, const uvria_Ficha_16 *jogador)
{
    int32_t goleiros = 0, defesas = 0, meias = 0, atacantes = 0;
    if (uvria_CSeason_GetUserTeamID() == time) {
        const uvria_TSeasonPlayerState *e = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), jogador->id);
        if (time == UVRIA_SEM_CLUBE_16 || e->contrato.emprestado) return UVRIA_LIBERA_SIM;
    }
    if (time == UVRIA_SEM_CLUBE_16) return UVRIA_LIBERA_SIM;
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
    uvria_PU_GetPlayerPositionCounts(elenco->time, &goleiros, &defesas, &meias, &atacantes);
    int32_t total = elenco->total;
    if (uvria_CSeason_GetUserTeamID() == time) total = uvria_CSeason_GetNumPermanentPlayers(&goleiros);
    if (total <= UVRIA_ELENCO_MINIMO) {
        if (uvria_CSeason_GetUserTeamID() != time) return UVRIA_LIBERA_POUCOS;
        if (!uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), jogador->id)->contrato.emprestado) return UVRIA_LIBERA_POUCOS;
    }
    return goleiros > 1 || jogador->posicao ? UVRIA_LIBERA_SIM : UVRIA_LIBERA_UNICO_GOLEIRO;
}

/* _ZN10CTransfers12CanAddPlayerEiP11TPlayerInfoi @001be1d8 : bom demais para o clube (16 pontos ou mais) não vem; quem já saiu dele nesta janela não volta */
int32_t uvria_CTransfers_CanAddPlayer(int32_t time, const uvria_Ficha_16 *jogador, int32_t origem)
{
    if (time == UVRIA_SEM_CLUBE_16) return UVRIA_CONTRATA_SOBRA;
    if (origem == -2) uvria_CDataBase_GetSourceTeam(jogador->id, false);
    if (uvria_CDataBase_GetTeamLink(time, NULL, 0)->total >= UVRIA_ELENCO_CHEIO) return UVRIA_CONTRATA_CHEIO;
    uvria_TSeasonTransferSummaryInfo resumo;
    negocios_da_janela(&resumo);
    for (int32_t i = 0; i < resumo.total; i++)
        if (resumo.itens[i].jogador == jogador->id && resumo.itens[i].origem == time) return UVRIA_CONTRATA_JA_SAIU;
    int32_t nota_do_time = uvria_CDataBase_GetTeamRating(time);
    int32_t sobra = uvria_PU_GetPlayerRating_ficha(jogador) - nota_do_time;
    if (sobra >= 16) return UVRIA_CONTRATA_NAO_QUER;
    if (sobra >= 6) return UVRIA_CONTRATA_OK;
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
    for (int32_t i = 0; i < elenco->total; i++) if (elenco->ids[i] == jogador->id) return UVRIA_CONTRATA_JA_E_DELE;
    return UVRIA_CONTRATA_SOBRA;
}

/* ---------------------------------------------------------------- propostas pelos nossos jogadores */

/* quanto oferecem, em % do valor; 0 = o valor cheio. Quem está à venda ou no fim do contrato sai mais barato */
static int32_t valor_oferecido(int32_t valor, const uvria_ContratoDoJogador *c)
{
    int32_t pct;
    if (c->a_venda) {
        if (c->temporadas < 2) {
            int32_t base = uvria_CSeason_GetTransferWindowInfo()->qual ? 35 : 50;
            pct = base + uvria_XSYS_Random(40);
        } else pct = uvria_XSYS_Random(100) < 5 ? uvria_XSYS_Random(15) + 85 : uvria_XSYS_Random(25) + 60;
    } else if (c->temporadas < 2) {
        pct = uvria_CSeason_GetTransferWindowInfo()->qual ? uvria_XSYS_Random(30) + 30 : uvria_XSYS_Random(20) + 60;
    } else {
        int32_t sorte = uvria_XSYS_Random(100) + 1;
        if (sorte > 75) return valor;
        float mudanca = sorte < 26 ? (float)(uvria_XSYS_Random(15) + 1) / -100.0f : (float)(uvria_XSYS_Random(50) + 1) / 100.0f;
        return (int32_t)((float)valor + (float)valor * mudanca);
    }
    return (int32_t)((float)valor * ((float)pct / 100.0f));
}

/* _ZN10CTransfers13GetOfferValueEP11TPlayerInfoP18TSeasonPlayerState @001bde9c : arredonda para cima, de 10 em 10 mil na moeda do usuário */
int32_t uvria_CTransfers_GetOfferValue(const uvria_Ficha_16 *jogador, const uvria_TSeasonPlayerState *estado)
{
    int32_t valor = valor_oferecido(uvria_CCompFinance_GetPlayerValue(jogador, -1, false), &estado->contrato);
    int32_t sobra = uvria_CCompFinance_GetConvertedMoneyValue(valor, false, -1) % 10000;
    if (sobra) valor += uvria_CCompFinance_GetConvertedMoneyValue(10000 - sobra, true, -1);
    return valor;
}

/* _ZN10CTransfers12GetOfferInfoEP11TPlayerInfoP18TSeasonPlayerStateR18TTransferOfferInfo @001be034 : um clube do nível dele (de 6 pontos abaixo a 2 acima) e com vaga */
bool uvria_CTransfers_GetOfferInfo(const uvria_Ficha_16 *jogador, const uvria_TSeasonPlayerState *estado, uvria_TTransferOfferInfo *oferta)
{
    int32_t nota = uvria_PU_GetPlayerRating_ficha(jogador), total = uvria_CDataBase_GetTeamCount();
    *oferta = (uvria_TTransferOfferInfo){ -1, jogador->id, -1, 0 };
    int32_t *ordem = ordem_sorteada(total);
    for (int32_t i = 0; i < total; i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(ordem[i]);
        if (!clube_comum(time->id) || time->total_jogadores >= UVRIA_ELENCO_CHEIO || time->id == uvria_CSeason_GetUserTeamID()) continue;
        if (time->nota > nota + 2 || time->nota < nota - 6) continue;
        oferta->time = time->id;
        oferta->valor = uvria_CTransfers_GetOfferValue(jogador, estado);
        break;
    }
    if (ordem) uvria_apaga_vetor(ordem);
    return oferta->time != -1;
}

enum { UVRIA_TEXTO_PROPOSTA = 0x7fb, UVRIA_TEXTO_SONDAGEM = 0x7b7 };
enum { UVRIA_EMAIL_PROPOSTA = 5, UVRIA_DO_OUTRO_CLUBE = 16 };

static void avisa_proposta(const uvria_Ficha_16 *jogador, uvria_TTransferOfferInfo *oferta)
{
    uvria_letra texto[256];
    uvria_xsnprintf(texto, 256, uvria_FTSstring(UVRIA_TEXTO_PROPOSTA), jogador->nomes[1]);
    uvria_CSeason_NewEmail(UVRIA_EMAIL_PROPOSTA, UVRIA_DO_OUTRO_CLUBE, 1, texto, oferta);
}

/* o texto montado com o nosso nome é jogado fora: só o da proposta vai no e-mail */
static void avisa_sondagem(const uvria_Ficha_16 *jogador, uvria_TTransferOfferInfo *oferta)
{
    uvria_letra sem_uso[256];
    const uvria_letra *formato = uvria_FTSstring(UVRIA_TEXTO_SONDAGEM);
    uvria_xsnprintf(sem_uso, 256, formato, uvria_CDataBase_GetTeamName(uvria_CSeason_GetUserTeamID(), 2, true, -1));
    avisa_proposta(jogador, oferta);
}

/* _ZN10CTransfers19ProcessTransferListEv @001c0bf0 : as propostas da semana: por quem está à venda (30%), por um qualquer (15%) e pelo melhor do elenco (8%) */
void uvria_CTransfers_ProcessTransferList(void)
{
    uvria_CTeamManagement *tecnico = uvria_CSeason_GetTeamManagement();
    uvria_CTeamLineup *elenco = uvria_CTeamManagement_GetLineup(tecnico);
    uvria_XSYS_Random(100);
    int32_t goleiros;
    if (uvria_CSeason_GetNumPermanentPlayers(&goleiros) == UVRIA_ELENCO_MINIMO) return;
    uvria_TSeasonTransferSummaryInfo resumo;
    negocios_da_janela(&resumo);
    uvria_Ficha_16 ficha;
    uvria_TTransferOfferInfo oferta;
    for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(elenco); i++) {
        int32_t id = uvria_CTeamLineup_GetID(elenco, i);
        uvria_TSeasonPlayerState *e = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, id);
        int32_t sorte = uvria_XSYS_Random(100);
        if (ja_negociado(&resumo, id) || sorte >= (e->contrato.a_venda ? 30 : 0)) continue;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1) && uvria_CTransfers_GetOfferInfo(&ficha, e, &oferta)) avisa_proposta(&ficha, &oferta);
    }

    int32_t vagas = uvria_CTeamLineup_GetNumPlayers(elenco);
    int32_t *ordem = uvria_novo_vetor((uint32_t)vagas * sizeof *ordem, 0, 0);
    uvria_XMATH_CreateRandomIndexArray(ordem, uvria_CTeamLineup_GetNumPlayers(elenco));
    if (uvria_XSYS_Random(100) < 15) {
        for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(elenco); i++) {
            int32_t id = uvria_CTeamLineup_GetID(elenco, ordem[i]);
            uvria_TSeasonPlayerState *e = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, id);
            int32_t sorte = uvria_XSYS_Random(100);
            if (ja_negociado(&resumo, id) || e->contrato.emprestado || e->contrato.a_venda) continue;
            if (sorte >= (e->moral < 50 || e->contrato.temporadas < 2 ? 75 : 25)) continue;
            if (!uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1) || !uvria_CTransfers_GetOfferInfo(&ficha, e, &oferta)) continue;
            avisa_sondagem(&ficha, &oferta);
            break;
        }
    }
    if (uvria_XSYS_Random(100) < 8) {
        int32_t ids[UVRIA_VAGAS_16], total = uvria_CTeamLineup_GetNumPlayers(elenco);
        for (int32_t i = 0; i < total && i < UVRIA_VAGAS_16; i++) ids[i] = uvria_CTeamLineup_GetID(elenco, i);
        uvria_MCU_InsertionSortPlayerRating(ids, total, uvria_PU_GetPlayerRating_id);
        uvria_TSeasonPlayerState *e = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, ids[0]);
        if (uvria_CDataBase_GetPlayerInfo(&ficha, ids[0], -2, true, NULL, -1) && !ja_negociado(&resumo, ids[0]) && !e->contrato.emprestado
            && uvria_CTransfers_GetOfferInfo(&ficha, e, &oferta)) avisa_sondagem(&ficha, &oferta);
    }
    if (ordem) uvria_apaga_vetor(ordem);
}

/* ---------------------------------------------------------------- negócios entre os outros clubes */

/* valor -1 = de graça (nome provável) */
static void fecha_negocio(uvria_Ficha_16 *j, const uvria_Time_16 *de, const uvria_Time_16 *para, int32_t time_dos_dados)
{
    uvria_DadosNoTime_16 dados = *uvria_CDataBase_GetTeamSpecificData(time_dos_dados, j->id, NULL, 0);
    uvria_CDataBase_AddPlayer(j, para->id, de->id, dados, true, false, false, -1, true);
    int32_t preco = uvria_XSYS_Random(2) ? uvria_CCompFinance_GetPlayerValue(j, -1, false) : -1;
    uvria_CSeason_NewTransfer(j->id, de->id, para->id, preco, false);
}

/* _ZN10CTransfers24SellRandomPlayerFromClubEP5CTeam @001c15b0 : defeito original: para cada jogador ela tenta sempre o mesmo clube, uma vez por clube do jogo */
bool uvria_CTransfers_SellRandomPlayerFromClub(uvria_Time_16 *time)
{
    int32_t nota = time->nota, times = uvria_CDataBase_GetTeamCount();
    uvria_TSeasonTransferSummaryInfo resumo;
    negocios_da_janela(&resumo);
    int32_t *sorteio = uvria_novo_vetor((uint32_t)times * sizeof *sorteio, 0, 0);
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time->id, NULL, 0);
    int32_t *ordem = uvria_novo_vetor((uint32_t)elenco->total * sizeof *ordem, 0, 0);
    uvria_XMATH_CreateRandomIndexArray(sorteio, times);
    uvria_XMATH_CreateRandomIndexArray(ordem, elenco->total);
    bool vendeu = false;
    for (int32_t i = 0; i < elenco->total && !vendeu; i++) {
        uvria_Ficha_16 j;
        int32_t id = elenco->ids[ordem[i]];
        if (!uvria_CDataBase_GetPlayerInfo(&j, id, time->id, true, NULL, -1) || !clube_comum(time->id) || ja_negociado(&resumo, id)) continue;
        if (uvria_CTransfers_CanRemovePlayer(time->id, &j) != UVRIA_LIBERA_SIM) continue;
        for (int32_t k = 0; k < times && !vendeu; k++) {
            const uvria_Time_16 *para = uvria_CDataBase_GetTeam(sorteio[i]);
            if (time->id == para->id || !clube_comum(para->id) || para->id == uvria_CSeason_GetUserTeamID()) continue;
            if (uvria_CTransfers_CanAddPlayer(para->id, &j, -2) != UVRIA_CONTRATA_SOBRA || distancia(nota, para->nota) >= UVRIA_NIVEL_PROXIMO) continue;
            if (uvria_CTransfers_CanAddPlayer(para->id, &j, -2) != UVRIA_CONTRATA_SOBRA) continue;
            fecha_negocio(&j, time, para, elenco->time);
            vendeu = true;
        }
    }
    if (ordem) uvria_apaga_vetor(ordem);
    if (sorteio) uvria_apaga_vetor(sorteio);
    return vendeu;
}

/* traz para `time` um jogador do nível do clube `de` */
static bool compra_de(uvria_Time_16 *time, const uvria_Time_16 *de, const uvria_TSeasonTransferSummaryInfo *resumo)
{
    int32_t nota = de->nota;
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(de->id, NULL, 0);
    int32_t *ordem = ordem_sorteada(elenco->total);
    bool comprou = false;
    for (int32_t i = 0; i < elenco->total && !comprou; i++) {
        uvria_Ficha_16 j;
        int32_t id = elenco->ids[ordem[i]];
        if (!uvria_CDataBase_GetPlayerInfo(&j, id, de->id, true, NULL, -1)) continue;
        if (distancia(nota, uvria_PU_GetPlayerRating_ficha(&j)) >= UVRIA_NIVEL_PROXIMO || ja_negociado(resumo, id)) continue;
        int32_t sai = uvria_CTransfers_CanRemovePlayer(de->id, &j), entra = uvria_CTransfers_CanAddPlayer(time->id, &j, -2);
        if (sai != UVRIA_LIBERA_SIM || (entra != UVRIA_CONTRATA_OK && entra != UVRIA_CONTRATA_SOBRA)) continue;
        fecha_negocio(&j, de, time, de->id);
        comprou = true;
    }
    if (ordem) uvria_apaga_vetor(ordem);
    return comprou;
}

/* _ZN10CTransfers21AddRandomPlayerToClubEP5CTeam @001c1280 */
bool uvria_CTransfers_AddRandomPlayerToClub(uvria_Time_16 *time)
{
    int32_t nota = time->nota, times = uvria_CDataBase_GetTeamCount();
    uvria_TSeasonTransferSummaryInfo resumo;
    negocios_da_janela(&resumo);
    int32_t *sorteio = ordem_sorteada(times);
    bool comprou = false;
    for (int32_t i = 0; i < times && !comprou; i++) {
        const uvria_Time_16 *de = uvria_CDataBase_GetTeam(sorteio[i]);
        if (!clube_comum(de->id) || de->id == uvria_CSeason_GetUserTeamID() || de->id == time->id) continue;
        if (distancia(de->nota, nota) < UVRIA_NIVEL_PROXIMO) comprou = compra_de(time, de, &resumo);
    }
    if (sorteio) uvria_apaga_vetor(sorteio);
    return comprou;
}

enum { UVRIA_TENTATIVAS = 10000 };

/* _ZN10CTransfers25ProcessOtherClubTransfersEiP25TSeasonTransferWindowInfo @001c10ec : três a cinco negócios na nossa liga. guarda: a original procura um clube para sempre */
void uvria_CTransfers_ProcessOtherClubTransfers(int32_t semana, uvria_TSeasonTransferWindowInfo *janela)
{
    (void)semana; (void)janela;
    void *tabela = uvria_CTournament_GetLeagueTable(uvria_CSeason_GetSpecificTournament(0));
    int32_t times = uvria_CLeagueTable_GetNumTeams(tabela), negocios = uvria_XSYS_Random(3) + 3;
    for (int32_t n = 0; n < negocios; n++) {
        bool compra = uvria_XSYS_Random(2) != 0, da_certo = false;
        for (int32_t i = 0; i < times && !da_certo; i++) {
            const uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, i)->time);
            if (time->id == uvria_CSeason_GetUserTeamID()) continue;
            da_certo = compra ? time->total_jogadores < UVRIA_ELENCO_CHEIO : time->total_jogadores > UVRIA_ELENCO_MINIMO;
        }
        if (!da_certo) compra = !compra;        /* ninguém pode: faz o contrário */
        for (int32_t tentativa = 0; tentativa < UVRIA_TENTATIVAS; tentativa++) {
            uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, uvria_XSYS_Random(times))->time);
            if (time->id == uvria_CSeason_GetUserTeamID()) continue;
            if (time->total_jogadores == (compra ? UVRIA_ELENCO_CHEIO : UVRIA_ELENCO_MINIMO)) continue;
            if (compra) uvria_CTransfers_AddRandomPlayerToClub(time);
            else uvria_CTransfers_SellRandomPlayerFromClub(time);
            break;
        }
    }
    uvria_CDataBase_Save(NULL);
    uvria_CSeason_Save(false, NULL);
    if (uvria_CSeason_GetSimmingSeason()) return;
    uvria_TSeasonTransferSummaryInfo sem_uso;
    __builtin_memset(sem_uso.itens, 0xff, sizeof sem_uso.itens);
    sem_uso.total = 0;
    uvria_CSeason_GetTransferSummaryInfo(&sem_uso, true, false);
}

enum {
    UVRIA_TEXTO_JANELA = 0x7c0, UVRIA_TEXTO_JANELA_ABRIU = 0x7cf, UVRIA_TEXTO_JANELA_FALTAM = 0x7d0, UVRIA_TEXTO_JANELA_FECHOU = 0x7da,
    UVRIA_TEXTO_JANELA_RESUMO = 0x838, UVRIA_TEXTO_SETOR_FRACO = 0x875, UVRIA_TEXTO_SETOR_TITULO = 0x876
};
enum { UVRIA_EMAIL_TEXTO, UVRIA_EMAIL_RESUMO_JANELA = 7 };
enum { UVRIA_DA_LIGA = 1, UVRIA_DO_AUXILIAR = 0x13 };

static void fecha_a_janela(uvria_TSeasonTransferWindowInfo *info)
{
    const uvria_letra *titulo = uvria_FTSstring(UVRIA_TEXTO_JANELA), *corpo = uvria_FTSstring(UVRIA_TEXTO_JANELA_FECHOU);
    uvria_CSeason_NewEmail(UVRIA_EMAIL_TEXTO, UVRIA_DA_LIGA, 1, (uvria_letra *)titulo, corpo);
    info->aberta = false;
    if (!uvria_CSeason_GetSimmingSeason()) {
        uvria_TSeasonTransferSummaryInfo resumo;
        __builtin_memset(resumo.itens, 0xff, sizeof resumo.itens);
        resumo.total = 0;
        if (uvria_CSeason_GetTransferSummaryInfo(&resumo, false, true)) {
            uvria_qsort(resumo.itens, (uint32_t)resumo.total, sizeof *resumo.itens, uvria_QSortTransfersPrice);
            uvria_CSeason_NewEmail(UVRIA_EMAIL_RESUMO_JANELA, UVRIA_DA_LIGA, 0, (uvria_letra *)uvria_FTSstring(UVRIA_TEXTO_JANELA_RESUMO), &resumo);
            uvria_CSeason_ResetTransferWindowInfo();
        }
    }
    uvria_CFEEmailReader_DeleteAllPlayerOfferEmails();
}

/* _ZN10CTransfers11ProcessWeekEbii @001c09c8 : a original chama ProcessOtherClubTransfers sem preencher os argumentos, que ela não usa */
void uvria_CTransfers_ProcessWeek(bool janela, int32_t qual, int32_t semanas)
{
    uvria_TSeasonTransferWindowInfo *info = uvria_CSeason_GetTransferWindowInfo();
    if (!janela) {
        if (info->aberta) fecha_a_janela(info);
        return;
    }
    info->semana++;
    uvria_letra texto[256];
    if (!info->aberta) {
        const uvria_letra *titulo = uvria_FTSstring(UVRIA_TEXTO_JANELA), *corpo = uvria_FTSstring(UVRIA_TEXTO_JANELA_ABRIU);
        uvria_CSeason_NewEmail(UVRIA_EMAIL_TEXTO, UVRIA_DA_LIGA, 1, (uvria_letra *)titulo, corpo);
        info->aberta = true;
        info->qual = (uint8_t)qual;
        info->semana = 0;
        int32_t setor, nota;
        uvria_CDataBase_GetTeamWeakestArea(uvria_CSeason_GetUserTeamID(), &setor, &nota);
        const uvria_letra *nome = uvria_FESU_GetTeamAreaPosString(setor);
        uvria_xsnprintf(texto, 256, uvria_FTSstring(UVRIA_TEXTO_SETOR_FRACO), nome);
        uvria_CSeason_NewEmail(UVRIA_EMAIL_TEXTO, UVRIA_DO_AUXILIAR, 0, (uvria_letra *)uvria_FTSstring(UVRIA_TEXTO_SETOR_TITULO), texto);
    } else if (!uvria_CSeason_GetSimmingSeason() && semanas < 2) {
        uvria_xsnprintf(texto, 256, uvria_FTSstring(UVRIA_TEXTO_JANELA_FALTAM), semanas);
        uvria_CSeason_NewEmail(UVRIA_EMAIL_TEXTO, UVRIA_DA_LIGA, 1, (uvria_letra *)uvria_FTSstring(UVRIA_TEXTO_JANELA), texto);
    }
    if (uvria_CSeason_GetSimmingSeason()) return;
    uvria_CTransfers_ProcessTransferList();
    uvria_CTransfers_ProcessOtherClubTransfers(semanas, info);
    uvria_CTransfers_AddFreeMarketPlayer();
}

/* ---------------------------------------------------------------- os sem clube */

typedef struct { uvria_Ficha_16 ficha; uvria_DadosNoTime_16 dados; int32_t time; } uvria_Dispensado;
enum { UVRIA_NOVOS_SEM_CLUBE = 5, UVRIA_JOGADOR_ESPECIAL = 13364 };

static void dispensa(uvria_Dispensado *d) { uvria_CDataBase_RemovePlayer(&d->ficha, d->time, d->dados, false, true, false); }

/* _ZN10CTransfers19AddFreeMarketPlayerEv @001bd978 : em metade das semanas, um clube dispensa alguém de até 62 (uma vez em dez, até 75). guarda: a original procura para sempre */
void uvria_CTransfers_AddFreeMarketPlayer(void)
{
    if (uvria_XSYS_Random(2)) return;
    int32_t maximo = uvria_XSYS_Random(10) < 1 ? 75 : 62;
    for (int32_t tentativa = 0; tentativa < UVRIA_TENTATIVAS; tentativa++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(uvria_XSYS_Random(uvria_CDataBase_GetTeamCount()));
        bool comum = clube_comum(time->id);
        if (time->id == uvria_CSeason_GetUserTeamID() || !comum) continue;
        if (uvria_CDataBase_GetTeamLink(time->id, NULL, 0)->total == UVRIA_ELENCO_MINIMO) continue;
        const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time->id, NULL, 0);
        int32_t total = elenco->total, *ordem = ordem_sorteada(total);
        uvria_Dispensado d = { 0 };
        bool achou = false;
        for (int32_t i = 0; i < total && !achou; i++)
            achou = uvria_CDataBase_GetPlayerInfo(&d.ficha, elenco->ids[ordem[i]], time->id, true, NULL, -1) && uvria_PU_GetPlayerRating_ficha(&d.ficha) <= maximo;
        if (achou) {
            d.time = time->id;
            d.dados = *uvria_CDataBase_GetTeamSpecificData(time->id, d.ficha.id, NULL, 0);
        }
        if (ordem) uvria_apaga_vetor(ordem);
        if (!achou) continue;
        dispensa(&d);
        uvria_CDataBase_Save(NULL);
        uvria_CSeason_Save(true, NULL);
        return;
    }
}

/* _ZN10CTransfers14InitFreeMarketEv @001bdbdc : carreira nova: o jogador 13364 e até cinco dispensados, um por clube. guarda: com o nosso clube no fim da ordem, a original lê além da lista */
void uvria_CTransfers_InitFreeMarket(void)
{
    int32_t times = uvria_CDataBase_GetTeamCount();
    int32_t *ordem = uvria_novo_vetor((uint32_t)times * sizeof *ordem, 0, 0);
    int32_t semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(uvria_CXGSRandomNumberGenerator_GetInt(uvria_CXGSRandom_s_pDefaultRNG));
    uvria_XMATH_CreateRandomIndexArray(ordem, times);
    uvria_XSYS_RandomSetSeed(semente);
    uvria_Ficha_16 especial;
    if (uvria_CDataBase_GetPlayerInfo(&especial, UVRIA_JOGADOR_ESPECIAL, -2, true, NULL, -1)) {
        uvria_CDataBase_AddPlayer(&especial, UVRIA_SEM_CLUBE_16, UVRIA_SEM_CLUBE_16, (uvria_DadosNoTime_16){ 28, 11, 0 }, false, false, false, -1, true);
        uvria_CSeason_NewTransfer(especial.id, UVRIA_SEM_CLUBE_16, UVRIA_SEM_CLUBE_16, 0, false);
    }
    uvria_Dispensado saem[UVRIA_NOVOS_SEM_CLUBE];
    int32_t total = 0;
    for (int32_t i = 0; i < times && total < UVRIA_NOVOS_SEM_CLUBE; i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(ordem[i]);
        if (time->id == uvria_CSeason_GetUserTeamID() || uvria_CDataBase_IsTeamInternational(time->id)) continue;
        const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time->id, NULL, 0);
        int32_t id = elenco->ids[uvria_XSYS_Random(elenco->total)];
        bool repetido = false;
        for (int32_t k = 0; k < total; k++) if (saem[k].ficha.id == id) repetido = true;
        uvria_Dispensado d;
        if (repetido || !uvria_CDataBase_GetPlayerInfo(&d.ficha, id, time->id, true, NULL, -1)) continue;
        if (uvria_PU_GetPlayerRating_ficha(&d.ficha) >= 66 || d.ficha.desconhecido_66 || d.ficha.desconhecido_67) continue;
        d.time = time->id;
        d.dados = *uvria_CDataBase_GetTeamSpecificData(time->id, d.ficha.id, NULL, 0);
        saem[total++] = d;
    }
    if (ordem) uvria_apaga_vetor(ordem);
    for (int32_t i = 0; i < total; i++) dispensa(&saem[i]);
    uvria_CDataBase_Save(NULL);
    uvria_CSeason_Save(true, NULL);
}
