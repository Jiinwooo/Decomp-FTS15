/* Temporada: monta as supercopas, as copas continentais e a reta final da liga dos Estados Unidos. */
#include "uvria_CSeason_16.h"
#include "uvria_Torneio_11.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoTemporada_16 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN11CTournament5ResetEv) extern void uvria_CTournament_Reset(uvria_CTournament *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CTournamentC1Eb13ETournamentIDibbb) extern uvria_CTournament *uvria_CTournament_cria(uvria_CTournament *este, bool liga, int32_t id, int32_t time, bool joga, bool estatistica, bool completo);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(const uvria_CTournament *este);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN11CTournament16SetStartingTeamsEPthibP19TTournamentTeamStathb) extern void uvria_CTournament_SetStartingTeams(uvria_CTournament *este, const uint16_t *times, uint8_t total, int32_t time, bool joga, const uvria_EstatDoTime_16 *estatisticas, uint8_t quantas, bool b);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_Time_16 *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasDaLiga_16 *uvria_CTournament_GetRules(const uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable12GetNumGroupsEv) extern uint8_t uvria_CLeagueTable_GetNumGroups(const uvria_CLeagueTable *);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(const uvria_CLeagueTable *este, int32_t grupo);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_LinhaDaTabela_16 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *este, int32_t lugar);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN9CDataBase23AreLeaguesInSameCountryE7ELeagueS0_) extern bool uvria_CDataBase_AreLeaguesInSameCountry(int32_t a, int32_t b);
UVRIA_JOGO(_ZN11CTournament8GetStatsEv) extern uvria_EstatDoTime_16 *uvria_CTournament_GetStats(const uvria_CTournament *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z16QSortLeagueTablePKvS0_) extern int uvria_QSortLeagueTable(const uvria_LinhaDaTabela_16 *a, const uvria_LinhaDaTabela_16 *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_LinhaDaTabela_16 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_LinhaDaTabela_16 *, const uvria_LinhaDaTabela_16 *));
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_16 uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ev) extern uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_11 *este);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(uvria_CTournament *este, uvria_RodadaBasica_11 *sai);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_11 *este);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
void uvria_CSeason_SetupSuperCup(uvria_Temporada_16 *este, int32_t tipo, uint16_t adversario);
#define T uvria_temporada
enum { UVRIA_CABEM_TIMES_16 = 48, UVRIA_SEM_TIME_16 = 0xffff };

static int32_t uvria_divisao_na_arvore(const uvria_ArvoreLigas *a, int32_t time)
{
    for (int i = 0; i < a->quantas; i++)
        for (int j = 0; j < a->contagens[i]; j++)
            if (a->times[i][j] == time) return i;
    return -1;
}
static int32_t uvria_divisao_do_usuario(void)
{
    if (!T->modo_tecnico) return (uint16_t)T->arvore_avulsa;
    return uvria_divisao_na_arvore(&T->arvores[T->temporada], T->time_do_usuario);
}
/* o torneio que o time do usuário joga neste ano do ciclo de quatro; -1 = nenhum */
static int32_t uvria_torneio_do_ano(const uvria_Temporada_16 *este, int32_t qual)
{
    int32_t divisao = uvria_divisao_do_usuario();
    if (divisao < 0) return -1;
    return uvria_MC_tSeasonInfo[este->temporada].torneios[divisao][(T->temporadas + T->ano_inicial) & 3][qual];
}
static uvria_CTournament *uvria_novo_torneio(const uvria_Temporada_16 *este, bool liga, int32_t id, bool joga, bool completo)
{
    return uvria_CTournament_cria(uvria_novo(sizeof(uvria_CTournament), 0, 0), liga, id, este->time_do_usuario, joga, T->premios_mensais, completo);
}
/* cria o torneio no lugar dele, ou recomeça o que já existe */
static void uvria_abre_torneio(uvria_Temporada_16 *este, int32_t lugar, bool liga, int32_t id, bool joga, bool completo)
{
    uvria_CTournament **t = &este->torneios[lugar];
    if (*t) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, liga, id, joga, completo);
}
static bool uvria_esta_na_lista(const uint16_t *times, int32_t total, int32_t time)
{
    for (int i = 0; i < total; i++)
        if (times[i] == time) return true;
    return false;
}

/* _ZN7CSeason13SetupSuperCupE19ESeasonSuperCupTypei @0032f504 : 0 = nacional, 1 = continental. O usuário enfrenta adversario; sem ele, entram times sorteados
 * Defeito original: a continental decide pelo torneio da nacional se cria ou recomeça, e conta os times por ela */
void uvria_CSeason_SetupSuperCup(uvria_Temporada_16 *este, int32_t tipo, uint16_t adversario)
{
    bool continental = tipo != 0;
    int32_t id = uvria_torneio_do_ano(este, continental ? UVRIA_TORNEIO_9_16 : UVRIA_TORNEIO_8_16);
    uvria_CTournament **t = &este->torneios[continental ? UVRIA_LUGAR_SUPERCOPA_CONTINENTAL_16 : UVRIA_LUGAR_SUPERCOPA_16];
    if (id == -1) {
        *t = NULL;
        return;
    }
    bool joga = (este->competicoes_atuais & (continental ? 0x80 : 0x40)) != 0;
    bool existe = joga && continental ? este->torneios[UVRIA_LUGAR_SUPERCOPA_16] != NULL : *t != NULL;
    if (existe) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, false, id, joga, true);

    /* fica de uma chamada para a outra: a continental vem logo depois da nacional com o mesmo sorteio, e é esta lista que impede os mesmos times nas duas.
       A original consegue isso por acaso, com a sobra da pilha */
    static uint16_t uvria_ultima_lista[UVRIA_CABEM_TIMES_16];
    uint16_t times[UVRIA_CABEM_TIMES_16];
    memcpy(times, uvria_ultima_lista, sizeof times);
    int32_t total = uvria_CTournament_GetNumStartingTeams(este->torneios[UVRIA_LUGAR_SUPERCOPA_16]);
    if (joga) {
        int32_t lado = uvria_XSYS_Random(2);
        times[lado] = este->time_do_usuario;
        times[1 - lado] = adversario;
    } else for (int i = 0; i < total; i++) {
        int32_t time;
        do time = uvria_CDataBase_GetTeam(uvria_XSYS_Random(uvria_CDataBase_GetTeamCount()))->id;
        while (uvria_esta_na_lista(times, total, time) || time == este->time_do_usuario);
        times[i] = time;
    }
    memcpy(uvria_ultima_lista, times, sizeof times);
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, joga, NULL, 0, false);
}

/* o primeiro de cada grupo contra o segundo de outro. Devolve quantos times entraram */
static int32_t uvria_cruza_os_grupos(const uvria_CLeagueTable *tabela, uint16_t *times)
{
    int32_t grupos = uvria_CLeagueTable_GetNumGroups(tabela), no_grupo = uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, 0), n = 0;
    for (int i = 0; i < grupos / 2; i++) {
        times[n++] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, no_grupo * i)->time;
        times[n++] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, no_grupo * (grupos - 1 - i) + 1)->time;
    }
    for (int i = 0; i < grupos / 2; i++) {
        times[n++] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, no_grupo * (grupos / 2 - 1 - i) + 1)->time;
        times[n++] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, no_grupo * (grupos / 2 + i))->time;
    }
    return n;
}
/* na primeira metade dos jogos, troca quem começa em casa */
static void uvria_troca_o_mando(uint16_t *times, int32_t total)
{
    for (int i = 0; i < total / 2; i += 2) {
        uint16_t casa = times[i];
        times[i] = times[i + 1];
        times[i + 1] = casa;
    }
}
typedef struct { uint8_t liga[2]; int32_t grupo[2]; } uvria_Origem_11;
/* de que liga e de que grupo vieram dois times; -1 = não jogou aquele torneio */
static uvria_Origem_11 uvria_origem_do_jogo(uvria_CTournament *grupos, bool pode_faltar, int32_t a, int32_t b)
{
    uvria_Origem_11 o = {{0, 0}, {-1, -1}};
    int32_t times[2] = {a, b};
    for (int i = 0; i < 2; i++) o.liga[i] = uvria_CDataBase_GetTeamByID(times[i])->liga;
    for (int i = 0; i < 2; i++)
        if (!pode_faltar || uvria_CTournament_IsTeamInTournament(grupos, times[i])) o.grupo[i] = uvria_CTournament_GetTeamGroup(grupos, times[i]);
    return o;
}
/* evita jogo entre times do mesmo país ou do mesmo grupo, trocando os visitantes entre dois jogos */
static void uvria_separa_conhecidos(uvria_CTournament *grupos, bool pode_faltar, uint16_t *times, int32_t total)
{
    bool trocou = true;
    for (int volta = 0; volta < 5 && trocou; volta++) {
        trocou = false;
        for (int i = 0; i < total; i += 2) {
            uvria_Origem_11 o = uvria_origem_do_jogo(grupos, pode_faltar, times[i], times[i + 1]);
            bool vizinhos = uvria_CDataBase_AreLeaguesInSameCountry((int8_t)o.liga[0], (int8_t)o.liga[1]);
            if (!vizinhos && o.grupo[0] != o.grupo[1] && o.liga[0] != o.liga[1]) continue;
            for (int j = total - 2; j >= 0; j -= 2) {
                if (i == j) continue;
                uvria_Origem_11 outro = uvria_origem_do_jogo(grupos, pode_faltar, times[j + 1], times[j]);
                if (outro.liga[0] == o.liga[0] || outro.liga[1] == o.liga[0] || outro.grupo[0] == o.grupo[0] || outro.grupo[1] == o.grupo[0]) continue;
                uint16_t visitante = times[i + 1];
                times[i + 1] = times[j + 1];
                times[j + 1] = visitante;
                trocou = true;
                break;
            }
        }
    }
}
static void uvria_comeca_copa_continental(uvria_Temporada_16 *este, bool segunda, const uint16_t *times, int32_t total, bool joga)
{
    int32_t lugar = segunda ? UVRIA_LUGAR_CONTINENTAL_B_16 : UVRIA_LUGAR_CONTINENTAL_16, origem = segunda ? UVRIA_LUGAR_LIGA_CONTINENTAL_B_16 : UVRIA_LUGAR_LIGA_CONTINENTAL_16;
    if (joga) {
        este->competicoes_totais |= segunda ? 0x20 : 0x10;
        este->competicoes_atuais |= segunda ? 0x20 : 0x10;
    }
    if (este->torneios[lugar]) uvria_CTournament_Reset(este->torneios[lugar]);
    else este->torneios[lugar] = uvria_novo_torneio(este, false, uvria_torneio_do_ano(este, segunda ? UVRIA_CONTINENTAL_B_16 : UVRIA_CONTINENTAL_16), joga, false);
    const uvria_EstatDoTime_16 *estatisticas = uvria_CTournament_GetStats(T->torneios[origem]);
    uint8_t quantas = uvria_CTournament_GetNumStartingTeams(T->torneios[origem]);
    uvria_CTournament_SetStartingTeams(este->torneios[lugar], times, total, este->time_do_usuario, joga, estatisticas, quantas, false);
}

/* _ZN7CSeason12SetupContCupEv @00327dd0 : os dois primeiros de cada grupo da liga continental */
void uvria_CSeason_SetupContCup(uvria_Temporada_16 *este)
{
    uvria_CTournament *grupos = este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16];
    if (!grupos) return;
    const uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(grupos);
    (void)uvria_CTournament_GetRules(grupos);
    uint16_t times[UVRIA_CABEM_TIMES_16];
    for (int i = 0; i < UVRIA_CABEM_TIMES_16; i++) times[i] = 0xfffe;
    int32_t total = uvria_cruza_os_grupos(tabela, times);
    if (uvria_CTournament_GetID(grupos) == 2) {
        uvria_troca_o_mando(times, total);
        uvria_separa_conhecidos(grupos, false, times, total);
    }
    uvria_comeca_copa_continental(este, false, times, total, uvria_esta_na_lista(times, total, este->time_do_usuario));
}

/* quem ficou em terceiro na primeira copa desce para a segunda, e os quartos ficam de reserva. Devolve se o usuário desceu */
static bool uvria_separa_eliminados(const uvria_Temporada_16 *este, const uvria_CLeagueTable *tabela, uvria_LinhaDaTabela_16 *terceiros, uvria_LinhaDaTabela_16 *quartos)
{
    bool desceu = false;
    int32_t t = 0, q = 0;
    for (int g = 0; g < uvria_CLeagueTable_GetNumGroups(tabela); g++) {
        int32_t no_grupo = uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, g);
        for (int i = 0; i < no_grupo; i++) {
            const uvria_LinhaDaTabela_16 *linha = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, no_grupo * g + i);
            bool do_usuario = linha->time == este->time_do_usuario;
            if (i == 3) {
                quartos[q++] = *linha;
                if (do_usuario) desceu = false;
            } else if (i == 2) {
                terceiros[t++] = *linha;
                if (!do_usuario) continue;
                desceu = true;
                if (T->avisou_troca_de_copa) continue;
                uvria_letra texto[256];
                const uvria_letra *formato = uvria_FTSstring(0xad9), *para = uvria_FESU_GetTournamentName_id(2, false), *de = uvria_FESU_GetTournamentName_id(0x31, false);
                uvria_xsnprintf(texto, 256, formato, para, de);
                uvria_CSeason_NewEmail(0, 6, 0, uvria_FTSstring(0x83b), texto);
                T->avisou_troca_de_copa = true;
            }
        }
    }
    return desceu;
}
/* a segunda aparição de um time dá lugar ao primeiro reserva que ainda não entrou */
static void uvria_troca_repetidos(uint16_t *times, int32_t total, const uvria_LinhaDaTabela_16 *reservas)
{
    for (int a = 0; a < total; a++) {
        uint16_t time = times[a];
        int32_t vezes = 0;
        for (int b = 0; b < total; b++) {
            if (times[b] != time || !vezes++) continue;
            for (int r = 0; r < 8; r++) {
                if (uvria_esta_na_lista(times, total, reservas[r].time)) continue;
                times[b] = reservas[r].time;
                break;
            }
        }
    }
}

/* _ZN7CSeason13SetupContCup2Ev @00328594 : os dois primeiros de cada grupo e os oito terceiros da outra liga continental */
void uvria_CSeason_SetupContCup2(uvria_Temporada_16 *este)
{
    static const uint8_t uvria_ordem_dos_terceiros[8] = {4, 0, 5, 1, 6, 2, 7, 3};
    uvria_CTournament *grupos = este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16];
    if (!grupos) return;
    const uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(grupos);
    (void)uvria_CTournament_GetRules(grupos);
    uint16_t times[UVRIA_CABEM_TIMES_16];
    for (int i = 0; i < UVRIA_CABEM_TIMES_16; i++) times[i] = UVRIA_SEM_TIME_16;
    int32_t total = uvria_cruza_os_grupos(tabela, times);

    uvria_CTournament *outra = este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16];
    uvria_LinhaDaTabela_16 terceiros[UVRIA_CABEM_TIMES_16] = {0}, quartos[UVRIA_CABEM_TIMES_16] = {0};
    tabela = uvria_CTournament_GetLeagueTable(outra);
    bool joga = uvria_CTournament_GetRules(outra)->terceiros_trocam_de_copa && uvria_separa_eliminados(este, tabela, terceiros, quartos);
    uvria_qsort(terceiros, 8, sizeof *terceiros, uvria_QSortLeagueTable);
    for (int i = 0; i < 8; i++) times[total++] = terceiros[uvria_ordem_dos_terceiros[i]].time;
    uvria_qsort(quartos, 8, sizeof *quartos, uvria_QSortLeagueTable);

    uvria_troca_repetidos(times, total, quartos);
    uvria_troca_o_mando(times, total);
    uvria_separa_conhecidos(outra, true, times, total);
    uvria_comeca_copa_continental(este, true, times, total, joga || uvria_esta_na_lista(times, total, este->time_do_usuario));
}

/* os classificados de cada uma das nove ligas; na do usuário vale a tabela, nas outras a ordem da árvore */
static void uvria_junta_classificados(const uvria_Temporada_16 *este, uint16_t *times, bool segunda)
{
    int32_t do_usuario = uvria_CTournament_GetID(T->torneios[UVRIA_LUGAR_LIGA_16]), n = 0;
    for (int i = 0; i < 9; i++) {
        int32_t liga = uvria_MC_tSeasonInfo[i].torneios[0][(T->temporadas + T->ano_inicial) & 3][UVRIA_LIGA_16];
        const uvria_RegrasDaLiga_16 *regras = &uvria_MC_tTournamentHardCodedInfo[liga].regras;
        int32_t antes = segunda ? regras->vagas_continental : 0, vagas = segunda ? regras->vagas_continental_b : regras->vagas_continental;
        const uvria_CLeagueTable *tabela = liga == do_usuario ? uvria_CTournament_GetLeagueTable(T->torneios[UVRIA_LUGAR_LIGA_16]) : NULL;
        for (int j = 0; j < vagas && n < UVRIA_CABEM_TIMES_16; j++)
            times[n++] = liga == do_usuario ? uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, antes + j)->time : este->arvores[i].times[0][antes + j];
    }
}
static int32_t uvria_quantas_vezes(const uvria_RodadaBasica_11 *r, int32_t time)
{
    int32_t vezes = 0;
    for (int i = 0; i < r->total; i++) vezes += r->times[i] == time;
    return vezes;
}
/* quem aparece mais de uma vez nas duas ligas dá lugar a outro time do mesmo país
 * Defeito original: cada troca recomeça da lista antiga, então só a última fica */
static void uvria_troca_quem_repetiu(uvria_Temporada_16 *este, int32_t lugar, const uvria_RodadaBasica_11 *rodada, const uvria_RodadaBasica_11 *a, const uvria_RodadaBasica_11 *b, bool joga)
{
    for (int i = 0; i < rodada->total; i++) {
        int32_t repetido = rodada->times[i];
        if (uvria_quantas_vezes(a, repetido) + uvria_quantas_vezes(b, repetido) < 2) continue;
        int8_t liga = uvria_CDataBase_GetTeamByID(repetido)->liga;
        for (int j = 0; j < uvria_CDataBase_GetTeamCount(); j++) {
            const uvria_Time_16 *novo = uvria_CDataBase_GetTeam(j);
            if (novo->liga != liga || uvria_esta_na_lista(a->times, a->total, novo->id) || uvria_esta_na_lista(b->times, b->total, novo->id) || novo->id == T->time_do_usuario) continue;
            uint16_t times[UVRIA_CABEM_TIMES_16];
            int32_t total = uvria_CTournament_GetNumStartingTeams(este->torneios[lugar]);
            for (int k = 0; k < total; k++) times[k] = rodada->times[k];
            times[i] = novo->id;
            uvria_CTournament_SetStartingTeams(este->torneios[lugar], times, total, este->time_do_usuario, joga, NULL, 0, false);
            break;
        }
    }
}

/* _ZN7CSeason26SetupNextSeasonContLeaguesEv @0032de44 : os classificados do ano que acabou, mais os times fixos de fora das nove ligas */
void uvria_CSeason_SetupNextSeasonContLeagues(uvria_Temporada_16 *este)
{
    static const uint16_t uvria_fixos[10] = {0x157, 0x156, 0xc3, 0x15a, 0xbc, 0xbd, 0xbf, 0xc0, 0x15b, 0xbe}, uvria_fixos_b[6] = {0xba, 0xbb, 0xc1, 0xc2, 0x159, 0x158};
    uint16_t times[UVRIA_CABEM_TIMES_16] = {0};
    bool jogam[2] = {(este->competicoes_atuais & 4) != 0, (este->competicoes_atuais & 8) != 0};
    for (int i = 0; i < 2; i++) {
        int32_t lugar = i ? UVRIA_LUGAR_LIGA_CONTINENTAL_B_16 : UVRIA_LUGAR_LIGA_CONTINENTAL_16;
        int32_t id = uvria_torneio_do_ano(este, i ? UVRIA_TORNEIO_2_16 : UVRIA_SUPERCOPA_16);
        if (id == -1) continue;
        uvria_abre_torneio(este, lugar, true, id, true, true);
        uint8_t total = uvria_CTournament_GetNumStartingTeams(este->torneios[lugar]);
        uvria_junta_classificados(este, times, i);
        if (i) for (int j = 0; j < 6; j++) times[42 + j] = uvria_fixos_b[j];
        else for (int j = 0; j < 10; j++) times[22 + j] = uvria_fixos[j];
        uvria_CTournament_SetStartingTeams(este->torneios[lugar], times, total, este->time_do_usuario, jogam[i], NULL, 0, false);
    }
    if (!este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16] || !este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16]) return;

    uvria_RodadaBasica_11 a, b;
    uvria_TTournamentRoundInfoBasic_cria_vazia(&a);
    uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16], &a);
    uvria_TTournamentRoundInfoBasic_cria_vazia(&b);
    uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16], &b);
    uvria_troca_quem_repetiu(este, UVRIA_LUGAR_LIGA_CONTINENTAL_B_16, &b, &a, &b, jogam[1]);
    uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16], &b);
    uvria_troca_quem_repetiu(este, UVRIA_LUGAR_LIGA_CONTINENTAL_16, &a, &a, &b, jogam[0]);
    uvria_TTournamentRoundInfoBasic_destroi(&b);
    uvria_TTournamentRoundInfoBasic_destroi(&a);
}

/* a semifinal da liga dos Estados Unidos: os primeiros de cada conferência contra quem passou da rodada anterior */
static void uvria_monta_semifinal_da_mls(uvria_Temporada_16 *este, bool de_2014)
{
    uvria_RodadaBasica_11 liga, repescagem;
    uvria_TTournamentRoundInfoBasic_cria_vazia(&liga);
    uvria_CTournament_GetCurRoundInfo(T->torneios[UVRIA_LUGAR_LIGA_16], &liga);
    uvria_TTournamentRoundInfoBasic_cria_vazia(&repescagem);
    uvria_CTournament_GetCurRoundInfo(T->torneios[UVRIA_LUGAR_MLS_16], &repescagem);
    const uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(este->torneios[UVRIA_LUGAR_LIGA_16]);
    int32_t total = uvria_CTournament_GetNumStartingTeams(T->torneios[UVRIA_LUGAR_MLS_B_16]);

    uint16_t primeiros[2][3];           /* por conferência */
    for (int c = 0; c < 2; c++)
        for (int i = 0; i < 3; i++) primeiros[c][i] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, (c ? liga.times_por_grupo[0] : 0) + i)->time;
    uint16_t times[8];
    const uint16_t *passou = repescagem.times;
    for (int c = 0; c < 2; c++) {
        uint16_t *t = times + c * 4;
        const uint16_t *p = primeiros[c];
        if (de_2014) t[0] = passou[c], t[1] = p[0], t[2] = p[2], t[3] = p[1];
        else t[0] = p[0], t[1] = passou[c * 2], t[2] = p[1], t[3] = passou[c * 2 + 1];
    }
    bool joga = uvria_esta_na_lista(times, total, este->time_do_usuario);
    if (joga) {
        este->competicoes_totais |= 0x800;
        este->competicoes_atuais |= 0x800;
    }
    uvria_CTournament **t = &este->torneios[UVRIA_LUGAR_MLS_B_16];
    if (!*t) *t = uvria_novo_torneio(este, false, uvria_torneio_do_ano(este, UVRIA_MLS_B_16), joga, true);
    else if (!joga) uvria_CTournament_Reset(*t);
    const uvria_EstatDoTime_16 *estatisticas = uvria_CTournament_GetStats(T->torneios[UVRIA_LUGAR_MLS_16]);
    uint8_t quantas = uvria_CTournament_GetNumStartingTeams(T->torneios[UVRIA_LUGAR_MLS_16]);
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, joga, estatisticas, quantas, false);
    uvria_TTournamentRoundInfoBasic_destroi(&repescagem);
    uvria_TTournamentRoundInfoBasic_destroi(&liga);
}

/* _ZN7CSeason21SetupMLSPlayoffsPart2Ev @0032a3d4 */
void uvria_CSeason_SetupMLSPlayoffsPart2(uvria_Temporada_16 *este)
{
    uvria_monta_semifinal_da_mls(este, false);
}

/* _ZN7CSeason26SetupMLSPlayoffsPart2_2014Ev @00329efc : em 2014 só um time de cada conferência vinha da rodada anterior */
void uvria_CSeason_SetupMLSPlayoffsPart2_2014(uvria_Temporada_16 *este)
{
    uvria_monta_semifinal_da_mls(este, true);
}

typedef struct { uint8_t qual, lugar; uint16_t jogo; bool liga, completo, espera_vaga; } uvria_TorneioNovo_11;    /* espera_vaga: quem se classificou ganha o torneio depois */

/* _ZN7CSeason25SetupNewSeasonTournamentsEv @003211c8 */
void uvria_CSeason_SetupNewSeasonTournaments(uvria_Temporada_16 *este)
{
    static const uvria_TorneioNovo_11 uvria_novos[11] = {
        {UVRIA_LIGA_16, UVRIA_LUGAR_LIGA_16, 1, true, true, false}, {UVRIA_COPA_16, UVRIA_LUGAR_COPA_16, 2, false, true, false},
        {UVRIA_SUPERCOPA_16, UVRIA_LUGAR_LIGA_CONTINENTAL_16, 4, true, true, false}, {UVRIA_TORNEIO_2_16, UVRIA_LUGAR_LIGA_CONTINENTAL_B_16, 8, true, true, false},
        {UVRIA_CONTINENTAL_16, UVRIA_LUGAR_CONTINENTAL_16, 0x10, false, false, true}, {UVRIA_CONTINENTAL_B_16, UVRIA_LUGAR_CONTINENTAL_B_16, 0x20, false, false, true},
        {UVRIA_PLAYOFF_16, UVRIA_LUGAR_PLAYOFF_16, 0x100, false, true, true}, {UVRIA_PLAYOFF_B_16, UVRIA_LUGAR_PLAYOFF_B_16, 0x200, false, true, true},
        {UVRIA_MLS_16, UVRIA_LUGAR_MLS_16, 0x400, false, true, true}, {UVRIA_MLS_B_16, UVRIA_LUGAR_MLS_B_16, 0x800, false, true, true},
        {UVRIA_ELIMINATORIAS_16, UVRIA_LUGAR_ELIMINATORIAS_16, 0x2000, true, true, false},
    };
    for (int i = 0; i < 11; i++) {
        const uvria_TorneioNovo_11 *n = &uvria_novos[i];
        int32_t id = uvria_torneio_do_ano(este, n->qual);
        bool joga = (este->competicoes_atuais & n->jogo) != 0;
        if (id == -1 || !joga || !n->espera_vaga) este->torneios[n->lugar] = id == -1 ? NULL : uvria_novo_torneio(este, n->liga, id, joga, n->completo);
        if (i != 3) continue;
        if (este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16] && este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16]) {
            uvria_RodadaBasica_11 a, b;         /* lidas e jogadas fora */
            uvria_TTournamentRoundInfoBasic_cria_vazia(&a);
            uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_16], &a);
            uvria_TTournamentRoundInfoBasic_cria_vazia(&b);
            uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LUGAR_LIGA_CONTINENTAL_B_16], &b);
            uvria_TTournamentRoundInfoBasic_destroi(&b);
            uvria_TTournamentRoundInfoBasic_destroi(&a);
        }
        uvria_CSeason_SetupSuperCup(este, 0, 0xfffe);
        uvria_CSeason_SetupSuperCup(este, 1, 0xfffe);
    }
}
