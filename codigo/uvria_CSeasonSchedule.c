/* O calendário da temporada: turnos, datas e janela de transferências. */
#include "uvria_CSeasonSchedule.h"

typedef struct uvria_CTournament uvria_CTournament;
typedef struct {
    uint8_t desconhecido_0[0x2d0];
    int32_t semana_inicial, dia_meio, dia_fim;  /* 0x2d0 */
    uint8_t desconhecido_2dc[8];
} uvria_TSeasonInfo_datas;
UVRIA_LAYOUT_FIXO(uvria_TSeasonInfo_datas, semana_inicial, 0x2d0);
UVRIA_TAMANHO_FIXO(uvria_TSeasonInfo_datas, 0x2e4);

UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TSeasonInfo_datas uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_ZN7CSeason12GetStartYearEv) extern int32_t uvria_CSeason_GetStartYear(void);
UVRIA_JOGO(_ZN7CSeason11ProcessWeekEv) extern void uvria_CSeason_ProcessWeek(void);
UVRIA_JOGO(_ZN7CSeason16ProcessWeekBasicEv) extern void uvria_CSeason_ProcessWeekBasic(void);
UVRIA_JOGO(_ZN7CSeason12ProcessMonthEb) extern void uvria_CSeason_ProcessMonth(bool avisar);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t qual);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_Z22GetDateFromYearWeekDayi4EDayR9CDateInfo) extern void uvria_GetDateFromYearWeekDay(int32_t semana, int32_t dia_semana, uvria_CDateInfo *data);
UVRIA_JOGO(_ZN15CSeasonSchedule16GenerateScheduleE9ESeasonIDii) extern void uvria_CSeasonSchedule_GenerateSchedule(uvria_CSeasonSchedule *este, int32_t temporada, int32_t b, int32_t ano);

/* _ZN15CSeasonScheduleC2Ev @003471f0 */
uvria_CSeasonSchedule *uvria_CSeasonSchedule_cria(uvria_CSeasonSchedule *este)
{
    este->turno = 0;
    return este;
}

/* _ZN15CSeasonScheduleD1Ev @003471fc */
uvria_CSeasonSchedule *uvria_CSeasonSchedule_destroi(uvria_CSeasonSchedule *este)
{
    return este;
}

/* _ZN15CSeasonSchedule4InitE9ESeasonIDii @00347200 */
void uvria_CSeasonSchedule_Init(uvria_CSeasonSchedule *este, int32_t temporada, int32_t b, int32_t ano)
{
    este->ano = ano;
    este->temporada = temporada;
    este->turno = 0;
    uvria_CSeasonSchedule_GenerateSchedule(este, temporada, b, ano);
}

/* _ZN15CSeasonSchedule7GetDateEi @0034808c : turno par é no meio da semana, ímpar no fim
*/
uvria_CDateInfo uvria_CSeasonSchedule_GetDate(const uvria_CSeasonSchedule *este, int32_t turno)
{
    const uvria_TSeasonInfo_datas *info = &uvria_MC_tSeasonInfo[este->temporada];
    int32_t semana = info->semana_inicial + turno / 2;
    uvria_CDateInfo data;
    data.ano = este->ano + uvria_CSeason_GetStartYear();

    int32_t dias = data.ano - 1899;     /* dia da semana em que o ano começa */
    for (int32_t a = 1900; a < data.ano; a++)
        if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0) dias++;
    int32_t dia = dias % 7, vira = 0;
    for (int i = 0; i < 7; i++) {       /* se o fim vem antes do meio, ele é da semana seguinte */
        if (dia == info->dia_fim) { vira = 1; break; }
        if (dia == info->dia_meio) break;
        if (++dia == 7) dia = 0;
    }
    data.dia_semana = info->dia_meio;
    if (turno & 1) {
        semana += vira;
        data.dia_semana = info->dia_fim;
    }
    uvria_GetDateFromYearWeekDay(semana, data.dia_semana, &data);
    return data;
}

/* _ZN15CSeasonSchedule14GetCurrentDateEv @003482ec */
uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este)
{
    return uvria_CSeasonSchedule_GetDate(este, este->turno);
}

/* _ZN15CSeasonSchedule7IncTurnEb @00347f20
*/
void uvria_CSeasonSchedule_IncTurn(uvria_CSeasonSchedule *este, bool avisar)
{
    int32_t antes = este->turno++;
    bool mudou_mes = false;
    if (antes >= 0) {
        int32_t mes = uvria_CSeasonSchedule_GetDate(este, antes).mes;
        uvria_CDateInfo agora = uvria_CSeasonSchedule_GetDate(este, antes + 1);
        mudou_mes = agora.mes != mes || (antes == 0 && agora.dia < 7);
    }
    if (este->turno % 2 == 0) uvria_CSeason_ProcessWeek();
    if (!uvria_MC_bSearchJobs && !uvria_CSeason_GetIsInternational() && mudou_mes) uvria_CSeason_ProcessMonth(avisar);
}

/* _ZN15CSeasonSchedule12IncTurnBasicEv @0034806c */
void uvria_CSeasonSchedule_IncTurnBasic(uvria_CSeasonSchedule *este)
{
    este->turno++;
    if (este->turno % 2 == 0) uvria_CSeason_ProcessWeekBasic();
}

/* _ZN15CSeasonSchedule14GetCurrentTurnEv @00348084 */
int uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este)
{
    return este->turno;
}

/* _ZN15CSeasonSchedule16InTransferWindowEi @003482b0 : -1 é o turno atual
*/
bool uvria_CSeasonSchedule_InTransferWindow(const uvria_CSeasonSchedule *este, int32_t turno)
{
    if (turno == -1) turno = este->turno;
    return este->turnos[turno].janela & 1;
}

/* _ZN15CSeasonSchedule18GetCurrentTurnInfoEv @003482c8
*/
uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este)
{
    return &este->turnos[este->turno];
}

/* _ZN15CSeasonSchedule11GetTurnInfoEi @003482d4
*/
uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno)
{
    return &este->turnos[turno];
}

/* _ZN15CSeasonSchedule19GetPreviousTurnInfoEv @003482dc
*/
uvria_TTurnInfo *uvria_CSeasonSchedule_GetPreviousTurnInfo(uvria_CSeasonSchedule *este)
{
    return &este->turnos[este->turno - 1];
}

/* _ZN15CSeasonSchedule24GetTransferWindowEndTurnEPi @00348d7c : o turno em que cada uma das duas janelas acaba, ou -1
*/
void uvria_CSeasonSchedule_GetTransferWindowEndTurn(const uvria_CSeasonSchedule *este, int32_t *fim)
{
    int32_t primeira = -1;
    bool abriu = false, segunda = false;
    fim[0] = -1;
    fim[1] = -1;
    for (int i = 0; i < UVRIA_TURNOS; i++) {
        uint32_t janela = este->turnos[i].janela;
        if (!abriu && !(janela & 1)) continue;
        abriu = true;
        if (primeira == -1) {
            if (janela == 0) fim[0] = primeira = i;
        } else if (!(janela & 1) && !segunda) {
            continue;
        } else {
            segunda = true;
            if (janela == 0) {
                fim[1] = i;
                return;
            }
        }
    }
}

/* _ZN15CSeasonSchedule12GetStartTurnEv @00348e20
*/
int uvria_CSeasonSchedule_GetStartTurn(const uvria_CSeasonSchedule *este)
{
    for (int i = 0; i < UVRIA_TURNOS; i++)
        if (este->turnos[i].jogos) return i;
    return 0;
}

/* _ZN15CSeasonSchedule10GetEndTurnEv @00348e54
*/
int uvria_CSeasonSchedule_GetEndTurn(const uvria_CSeasonSchedule *este)
{
    for (int i = UVRIA_TURNOS - 1; i >= 0; i--)
        if (este->turnos[i].evento == 9) return i;
    return UVRIA_TURNOS - 1;
}

static void uvria_limpa_calendario(uvria_CSeasonSchedule *este, int32_t temporada)
{
    este->temporada = temporada;
    este->turno = 0;
    memset(este->turnos, 0, sizeof este->turnos);
    este->turnos[UVRIA_TURNOS - 1].evento = 9;
}

/* 3 rodadas de grupos (4) e o mata-mata (16) logo depois do sorteio */
static void uvria_marca_copa(uvria_CSeasonSchedule *este, int32_t comeco, int32_t mata_mata)
{
    for (int i = 0; i < 3; i++) este->turnos[comeco + 2 * i].jogos = 4;
    este->turnos[comeco + 6].evento = 5;
    for (int i = 0; i < mata_mata; i++) este->turnos[comeco + 6 + i].jogos = 16;
}

/* _ZN15CSeasonSchedule20InitInternationalCupE9ESeasonID @00348e90
*/
void uvria_CSeasonSchedule_InitInternationalCup(uvria_CSeasonSchedule *este, int32_t temporada)
{
    uvria_limpa_calendario(este, temporada);
    switch (temporada) {
    case 9:
        if (uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(1)) == 47) uvria_marca_copa(este, 90, 4);
        else uvria_marca_copa(este, 92, 3);
        break;
    case 10: case 13: uvria_marca_copa(este, 45, 2); break;
    case 11: uvria_marca_copa(este, 92, 2); break;
    case 12: uvria_marca_copa(este, 95, 2); break;
    case 19: uvria_marca_copa(este, 92, 3); break;
    }
}

/* _ZN15CSeasonSchedule14InitAllstarCupE9ESeasonID @00348fec */
void uvria_CSeasonSchedule_InitAllstarCup(uvria_CSeasonSchedule *este, int32_t temporada)
{
    uvria_limpa_calendario(este, temporada);
    for (int i = 92; i <= 98; i += 2) este->turnos[i].jogos = 2;
}
