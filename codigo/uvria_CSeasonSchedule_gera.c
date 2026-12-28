/* Calendário da carreira: em que meia semana cai cada torneio da temporada. */
#include "uvria_CSeasonSchedule.h"
#include "uvria_CTournament_11.h"

enum { UVRIA_TORNEIOS_DA_TEMPORADA_11 = 14 };   /* ETournamentIndex */
typedef struct {
    int32_t desconhecido_0[5];
    int32_t torneios[3][4][UVRIA_TORNEIOS_DA_TEMPORADA_11];     /* 0x14: por divisão e ano do ciclo; -1 = não há */
    int32_t desconhecido_2b4[10];
    int32_t ano_inicial, jogos_da_fase_previa;                  /* 0x2dc */
} uvria_InfoDaTemporada_11;             /* MC_tSeasonInfo, por ESeasonID */
UVRIA_LAYOUT_FIXO(uvria_InfoDaTemporada_11, ano_inicial, 0x2dc);
UVRIA_TAMANHO_FIXO(uvria_InfoDaTemporada_11, 0x2e4);

UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoDaTemporada_11 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_Torneio_11 *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_Torneio_11 *este);
UVRIA_JOGO(_Z16MCU_GetMatchType16ETournamentIndex) extern uint32_t uvria_MCU_GetMatchType(int32_t torneio);

enum {                                  /* uvria_TTurnInfo.jogos, com o ETournamentIndex de cada bit */
    JOGO_LIGA = 1, JOGO_3 = 2, JOGO_1 = 4, JOGO_2 = 8, JOGO_4 = 0x10, JOGO_5 = 0x20, JOGO_6 = 0x40, JOGO_7 = 0x80,
    JOGO_8 = 0x100, JOGO_FINAL = 0x400, JOGO_ACESSO = 0x800, JOGO_PREVIA = 0x1000
};
enum { UNICO, IDA, VOLTA };             /* uvria_TTurnInfo.desconhecido_4 */
enum { ULTIMO_TURNO = 0x66 };

typedef struct { uvria_TTurnInfo *turnos; bool ocupado[UVRIA_TURNOS]; } uvria_Agenda_11;

static void marca(uvria_Agenda_11 *agenda, int32_t turno, uint32_t jogos, int32_t fase)
{
    agenda->turnos[turno].jogos = jogos;
    agenda->turnos[turno].desconhecido_4 = fase;
    agenda->ocupado[turno] = true;
}
/* o turno livre mais perto, para trás; as copas ficam nos ímpares (meio de semana) e o torneio 3 nos pares */
static int32_t livre_antes(const uvria_Agenda_11 *agenda, int32_t turno, int32_t resto)
{
    while (turno > 0 && (agenda->ocupado[turno] || turno % 2 != resto)) turno--;
    return turno;
}
static int32_t livre(const uvria_Agenda_11 *agenda, int32_t turno)
{
    while (turno > 0 && agenda->ocupado[turno]) turno--;
    return turno;
}
static int32_t rodadas_do(int32_t torneio) { return uvria_CTournament_GetNumRounds(uvria_CSeason_GetSpecificTournament(torneio)); }

/* copa de jogo único, com as rodadas espalhadas por igual; "sorteio" é o evento do turno depois da final */
static void espalha(uvria_Agenda_11 *agenda, uint32_t jogos, int32_t inicio, int32_t espaco, int32_t rodadas, int32_t resto, int32_t sorteio)
{
    marca(agenda, inicio, jogos, UNICO);
    for (int32_t r = 1; r < rodadas; r++) {
        int32_t turno = livre_antes(agenda, inicio + r * (espaco / (rodadas - 1)), resto);
        marca(agenda, turno, jogos, UNICO);
        if (r == rodadas - 1 && sorteio) agenda->turnos[turno + 1].evento = sorteio;
    }
}

static int32_t rodadas_da_continental(int32_t temporada)
{
    uvria_Torneio_11 *torneio = uvria_CSeason_GetSpecificTournament(4);
    int32_t rodadas = uvria_CTournament_GetNumRounds(torneio);
    if (temporada <= 8) return 7;
    switch (uvria_CTournament_GetID(torneio)) {
    case 0x26: return 3;
    case 0x28: case 0x2a: case 0x2c: case 0x2e: return 2;
    case 0x30: return 4;
    default: return rodadas;
    }
}

/* os jogos da liga nos turnos livres que são múltiplos de "passo"; devolve quantos ainda faltam */
static int32_t preenche(uvria_Agenda_11 *agenda, int32_t inicio, int32_t fim, int32_t passo, int32_t faltam)
{
    for (int32_t t = inicio; t < fim && faltam; t++)
        if (t % passo == 0 && !agenda->ocupado[t]) { marca(agenda, t, JOGO_LIGA, UNICO); faltam--; }
    return faltam;
}

/* _ZN15CSeasonSchedule16GenerateScheduleE9ESeasonIDii @00347214 : 104 meias semanas; transferências abertas nos turnos 10 a 27 e 61 a 68
 * guarda: a final (0x400) sem o acesso (0x800) procurava turno antes do começo da lista; copa de uma rodada só dividia por zero
*/
void uvria_CSeasonSchedule_GenerateSchedule(uvria_CSeasonSchedule *este, int32_t temporada, int32_t divisao)
{
    const uvria_InfoDaTemporada_11 *info = uvria_MC_tSeasonInfo + temporada;
    uvria_Agenda_11 agenda = {este->turnos, {false}};
    uint32_t jogos = 0;
    memset(este->turnos, 0, sizeof este->turnos);
    const int32_t *torneios = info->torneios[divisao][uvria_CSeason_GetCycleYearIndex()];
    for (int32_t i = 0; i < UVRIA_TORNEIOS_DA_TEMPORADA_11; i++) if (torneios[i] != -1) jogos |= uvria_MCU_GetMatchType(i);
    for (int32_t t = 0; t < UVRIA_TURNOS; t++) if ((t >= 10 && t <= 27) || (t >= 61 && t <= 68)) este->turnos[t].janela |= 1;

    int32_t inicio = jogos & JOGO_8 ? 10 : 14;
    if (jogos & JOGO_PREVIA)
        for (int32_t i = 0; i < info->jogos_da_fase_previa; i++) {
            int32_t turno = inicio + i * 2;
            este->turnos[turno - 1].evento = 1;
            marca(&agenda, turno, JOGO_PREVIA, UNICO);
            este->turnos[turno].evento = 0;
        }
    inicio += 4;
    if (jogos & JOGO_6) { inicio += 2; este->turnos[inicio] = (uvria_TTurnInfo){JOGO_6, UNICO, 0, este->turnos[inicio].janela}; }
    if (jogos & JOGO_1) espalha(&agenda, JOGO_1, 27, 20, rodadas_do(1), 1, 5);
    if (jogos & JOGO_2) espalha(&agenda, JOGO_2, 29, 20, rodadas_do(2), 1, 6);
    if (jogos & JOGO_4) {
        int32_t rodadas = rodadas_da_continental(temporada), ultima = rodadas - 1;
        bool ida_e_volta = temporada <= 8;
        marca(&agenda, 71, JOGO_4, ida_e_volta ? IDA : UNICO);
        for (int32_t r = 1; r <= ultima; r++)
            marca(&agenda, livre_antes(&agenda, 71 + r * ((jogos & JOGO_8 ? 28 : 31) / ultima), 1), JOGO_4, !ida_e_volta || r == ultima ? UNICO : r % 2 ? VOLTA : IDA);
    }
    if (jogos & JOGO_5) {
        rodadas_do(5);
        marca(&agenda, 61, JOGO_5, IDA);
        for (int32_t r = 1; r <= 8; r++) marca(&agenda, livre_antes(&agenda, 61 + r * (jogos & JOGO_8 ? 4 : 5), 1), JOGO_5, r == 8 ? UNICO : r % 2 ? VOLTA : IDA);
    }
    if (jogos & JOGO_3) espalha(&agenda, JOGO_3, 68, jogos & JOGO_FINAL ? 32 : 34, rodadas_do(3), 0, 0);

    /* os últimos turnos da temporada; estes não ficam marcados como ocupados */
    int32_t fim = jogos & JOGO_FINAL ? 94 : jogos & JOGO_8 ? 98 : 100, antes_do_acesso = 0;
    if (jogos & JOGO_8) {
        static const int32_t fases[] = {UNICO, VOLTA, IDA};
        este->turnos[fim | 1].evento = 7;
        for (int32_t i = 0, turno = ULTIMO_TURNO; i < 3; i++, turno--) {
            turno = livre(&agenda, turno);
            este->turnos[turno].jogos = JOGO_8;
            este->turnos[turno].desconhecido_4 = fases[i];
        }
    }
    if (jogos & JOGO_ACESSO) {
        int32_t rodadas = rodadas_do(12), turno = ULTIMO_TURNO;
        este->turnos[fim].evento = 7;
        for (int32_t r = rodadas - 1; r >= 0; r--) {
            bool ultima = r == rodadas - 1;
            for (int32_t j = 0; j < (ultima ? 1 : 2); j++) {
                turno = livre(&agenda, turno);
                este->turnos[turno].jogos = JOGO_ACESSO;
                este->turnos[turno].desconhecido_4 = ultima ? UNICO : j ? IDA : VOLTA;
                if (r || !j) turno--;
            }
        }
        antes_do_acesso = turno - 1;
    }
    if (jogos & JOGO_FINAL) {
        int32_t turno = livre(&agenda, antes_do_acesso);
        este->turnos[fim | 1].evento = 3;
        este->turnos[turno].jogos = JOGO_FINAL;
        este->turnos[turno].desconhecido_4 = UNICO;
        este->turnos[turno + 1].evento = 2;
    }
    if (jogos & JOGO_7) {
        int32_t turno = inicio + 5;
        while (agenda.ocupado[turno]) turno += 2;
        marca(&agenda, turno, JOGO_7, UNICO);
    }
    if (jogos & JOGO_LIGA) {
        int32_t faltam = rodadas_do(0);
        faltam = preenche(&agenda, inicio + 2, fim, 2, faltam);     /* fins de semana, depois um turno em cada três, depois qualquer um */
        faltam = preenche(&agenda, inicio + 2, fim, 3, faltam);
        faltam = preenche(&agenda, inicio + 2, fim, 1, faltam);
        preenche(&agenda, 0, ULTIMO_TURNO + 1, 1, faltam);
    }
    este->turnos[UVRIA_TURNOS - 1].evento = 9;
}
