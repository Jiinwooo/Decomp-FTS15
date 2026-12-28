/* Grade de escolha de times: monta a lista de times da liga ou do torneio aberto. */
#include "uvria_CFETeamSelectGrid.h"
#include "uvria_CTeam.h"

enum { LISTA = 100, LIGA_EM_ORDEM_FIXA = 17, TIMES_DA_LIGA_FIXA = 18, MOSTRA_INATIVOS = 0x80, VAGAS_DOS_ATIVOS = 3 };
typedef struct {
    uvria_CFEComponent peca;
    uvria_Item_grade *itens;
    int32_t total, liga, torneio, time;         /* 0xa8; -1 = nenhum */
    bool selecionar;
    int32_t modo;
    int32_t ligas[33], torneios[33];
    int32_t times[LISTA];                       /* 0x1c8 */
    int32_t ligas_inativas, times_inativos;
    int32_t total_ligas, total_times;
    uint8_t opcoes;
    uint8_t desconhecido_369[3];
    bool arrastando;
    float toque_x, toque_y;
} uvria_Grade_de_times_15;
UVRIA_LAYOUT32(uvria_Grade_de_times_15, time, 0xb4);
UVRIA_LAYOUT32(uvria_Grade_de_times_15, times, 0x1c8);
UVRIA_LAYOUT32(uvria_Grade_de_times_15, times_inativos, 0x35c);
UVRIA_LAYOUT32(uvria_Grade_de_times_15, opcoes, 0x368);
UVRIA_TAMANHO32(uvria_Grade_de_times_15, 0x378);
typedef struct { uvria_letra nome[34]; int32_t id; } uvria_Time_da_grade_15;
UVRIA_TAMANHO_FIXO(uvria_Time_da_grade_15, 0x48);
typedef struct { uint8_t desconhecido_0[8]; int32_t total; uint8_t desconhecido_c[4]; uint16_t times[144]; } uvria_Torneio_da_grade_15;
UVRIA_TAMANHO_FIXO(uvria_Torneio_da_grade_15, 0x130);

UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_Torneio_da_grade_15 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(dado_00607038) extern const int32_t uvria_ordem_da_liga_fixa[TIMES_DA_LIGA_FIXA];
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_Time_da_grade_15 *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const void *, const void *));
UVRIA_JOGO(_Z17QSortTeamNameInfoPKvS0_) extern int32_t uvria_QSortTeamNameInfo(const void *a, const void *b);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_CTeam *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi) extern bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t time);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z31XGSFont_RemoveSpecialCharactersPwb) extern bool uvria_XGSFont_RemoveSpecialCharacters(uvria_letra *texto, bool maiusculas);
UVRIA_JOGO(_ZN17CFETeamSelectGrid14GetIsTeamValidEi) extern bool uvria_CFETeamSelectGrid_GetIsTeamValid(void *este, int32_t equipe);

static int32_t times_da_liga(int32_t liga, uint16_t *ids)
{
    int32_t total = 0;
    const int32_t todos = uvria_CDataBase_GetTeamCount();
    for (int32_t i = 0; i < todos; ++i) {
        const uvria_CTeam *time = uvria_CDataBase_GetTeam(i);
        if (!uvria_CDataBase_IsTeamExcludedFromExhibitionMode(time->id) && time->liga == liga && total < LISTA) ids[total++] = (uint16_t)time->id;
    }
    return total;
}

/* a liga 17 segue uma ordem própria em vez da alfabética */
static void poe_na_ordem_fixa(uvria_Time_da_grade_15 *lista, int32_t total)
{
    uvria_Time_da_grade_15 ordenada[LISTA] = { 0 };
    for (int32_t i = 0; i < total && i < TIMES_DA_LIGA_FIXA; ++i)
        for (int32_t j = 0; j < total; ++j) if (lista[j].id == uvria_ordem_da_liga_fixa[i]) {
            ordenada[i] = lista[j];
            break;
        }
    memcpy(lista, ordenada, sizeof ordenada);
}

/* _ZN17CFETeamSelectGrid10SetupTeamsEv @0021d920 : na ordem fixa, um time fora da tabela deixaria lixo na lista da original; por isso o teste usa os quatro primeiros da tabela, fora de ordem, com um time proibido e um de outra liga no meio
*/
void uvria_CFETeamSelectGrid_SetupTeams(uvria_Grade_de_times_15 *este)
{
    uvria_Time_da_grade_15 lista[LISTA];
    uint16_t da_liga[LISTA];
    const uint16_t *ids = da_liga;
    int32_t total, ativos = 0;
    bool achou = false;
    este->times_inativos = 0;
    if (este->torneio == -1) total = times_da_liga(este->liga, da_liga);
    else {
        ids = uvria_MC_tTournamentGeneratedInfo[este->torneio].times;
        total = uvria_MC_tTournamentGeneratedInfo[este->torneio].total;
    }
    for (int32_t i = 0; i < total; ++i) {
        lista[i].id = ids[i];
        uvria_xstrlcpy(lista[i].nome, uvria_CDataBase_GetTeamName(ids[i], 2, 1, -1), 34);
        uvria_XGSFont_RemoveSpecialCharacters(lista[i].nome, 1);
    }
    if (este->torneio == -1 && este->liga == LIGA_EM_ORDEM_FIXA) poe_na_ordem_fixa(lista, total);
    else uvria_qsort(lista, (uint32_t)total, sizeof lista[0], uvria_QSortTeamNameInfo);

    for (int32_t i = 0; i < total; ++i) {
        const int32_t id = lista[i].id;
        if (uvria_CFETeamSelectGrid_GetIsTeamValid(este, id) == 1) {
            este->times[ativos++] = id;
            if (id == este->time) achou = true;
        } else if (este->opcoes & MOSTRA_INATIVOS) este->times[VAGAS_DOS_ATIVOS + este->times_inativos++] = id;
    }
    if (!achou && este->time != -1) este->time = este->times[0];
    este->total_times = este->opcoes & MOSTRA_INATIVOS ? este->times_inativos + ativos : ativos;
}
