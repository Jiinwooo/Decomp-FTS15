/* Torneio da carreira: quem pode disputar cada torneio e quem fica de reserva. */
#include "uvria_CTournament_11.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_Time_16 *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase18GetLeagueTeamCountE7ELeague) extern int uvria_CDataBase_GetLeagueTeamCount(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi) extern bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t time);
UVRIA_JOGO(_Z20MCU_IsDomesticLeague13ETournamentID) extern bool uvria_MCU_IsDomesticLeague(int32_t torneio);
UVRIA_JOGO(_Z17MCU_IsDomesticCup13ETournamentID) extern bool uvria_MCU_IsDomesticCup(int32_t torneio);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_11 uvria_MC_tTournamentHardCodedInfo[UVRIA_TORNEIOS_11];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_11 uvria_MC_tTournamentGeneratedInfo[UVRIA_TORNEIOS_11];

/* de que ligas (ELeague) saem os participantes e os reservas; total 0 = todos os times da liga */
#define L(liga) (1u << (liga))
typedef struct { int32_t total; uint32_t ligas, ligas_dos_reservas; } uvria_Vagas_11;
static const uvria_Vagas_11 vagas[UVRIA_TORNEIOS_11] = {
    [0x00] = {0, L(0), 0},
    [0x01] = {32, L(0)|L(1), L(0)|L(1)},
    [0x02] = {32, 0, L(0)|L(2)|L(3)|L(4)|L(5)|L(18)|L(20)},
    [0x03] = {16, 0, L(0)|L(2)|L(3)|L(4)|L(5)|L(18)|L(20)},
    [0x04] = {0, L(1), 0},
    [0x05] = {4, 0, L(1)},
    [0x06] = {48, 0, L(0)|L(2)|L(3)|L(4)|L(5)|L(18)|L(20)},
    [0x07] = {2, 0, 0},
    [0x08] = {2, 0, L(0)|L(2)|L(3)|L(4)|L(5)|L(18)|L(20)},
    [0x09] = {20, L(0)|L(1)|L(2)|L(3)|L(4)|L(5)|L(6)|L(7)|L(8)|L(24), L(0)|L(2)|L(3)|L(4)|L(5)|L(6)|L(7)|L(8)|L(24)},
    [0x0a] = {0, L(2), 0},
    [0x0b] = {16, L(2), L(2)},
    [0x0c] = {0, L(3), 0},
    [0x0d] = {16, L(3), L(3)},
    [0x0e] = {0, L(5), 0},
    [0x0f] = {16, L(5), L(5)},
    [0x10] = {0, L(4), 0},
    [0x11] = {16, L(4), L(4)},
    [0x12] = {0, L(24), 0},
    [0x13] = {16, L(24), L(24)},
    [0x14] = {12, L(7), 0},
    [0x15] = {8, L(7), L(7)},
    [0x16] = {0, L(6), 0},
    [0x17] = {16, L(6), L(6)},
    [0x18] = {20, L(8), 0},
    [0x19] = {16, L(8), L(8)},
    [0x1a] = {8, 0, L(8)},
    [0x1b] = {8, 0, L(8)},
    [0x1c] = {3, L(19), 0},
    [0x1d] = {3, L(20), 0},
    [0x1e] = {3, L(22), 0},
    [0x1f] = {3, L(21), 0},
    [0x20] = {3, L(25), 0},
    [0x21] = {1, L(23), 0},
    [0x22] = {3, L(26), 0},
    [0x23] = {3, L(18), 0},
    [0x24] = {20, L(9), 0},
    [0x25] = {16, L(9), L(9)},
    [0x26] = {8, L(9), L(9)},
    [0x27] = {9, L(10), 0},
    [0x28] = {8, L(10), L(10)},
    [0x29] = {0, L(11), 0},
    [0x2a] = {8, L(11), L(11)},
    [0x2b] = {0, L(12), 0},
    [0x2c] = {8, L(12), L(12)},
    [0x2d] = {0, L(13), 0},
    [0x2e] = {8, L(13), L(13)},
    [0x2f] = {32, L(9)|L(10)|L(11)|L(12)|L(13), L(9)|L(10)|L(11)|L(12)|L(13)},
    [0x30] = {16, 0, L(9)|L(10)|L(11)|L(12)|L(13)},
    [0x31] = {32, 0, L(0)|L(2)|L(3)|L(4)|L(5)|L(18)|L(20)},
    [0x32] = {48, L(9), L(9)},
    [0x33] = {8, L(10), L(10)},
    [0x34] = {8, L(11), L(11)},
    [0x35] = {8, L(12), L(12)},
    [0x36] = {8, L(13), L(13)},
    [0x37] = {4, L(10), L(10)},
    [0x38] = {4, L(11), L(11)},
    [0x39] = {4, L(12), L(12)},
    [0x3a] = {4, L(13), L(13)},
    [0x3b] = {48, L(9), L(9)},
    [0x3c] = {16, L(10), L(10)},
    [0x3d] = {16, L(12), L(12)},
    [0x3e] = {16, L(13), L(13)},
    [0x3f] = {16, L(17), L(17)},
};
#undef L

static bool e_da_liga(const uvria_Time_16 *time, uint32_t ligas) { return time->liga != UVRIA_SEM_CLUBE_16 && (ligas >> time->liga & 1); }

/* na ordem da lista dada: copas nacionais e as estaduais do Brasil */
static void escolhe_da_lista(uvria_TorneioGerado_11 *este, uint32_t ligas, const int32_t *ids)
{
    int32_t n = 0;
    for (int32_t i = 0; i < uvria_CDataBase_GetTeamCount(); i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(ids[i]);
        if (!e_da_liga(time, ligas) || uvria_CDataBase_IsTeamExcludedFromExhibitionMode(time->id)) continue;
        este->times[n++] = (uint16_t)time->id;
        if (n == UVRIA_CANDIDATOS_11) break;
    }
    este->candidatos = n;
}

/* na ordem do banco. Nas ligas de seleções (0x27 a 0x2e) quem está fora dos amistosos também está fora daqui */
static void escolhe_do_banco(uvria_TorneioGerado_11 *este, uint32_t ligas)
{
    int32_t n = 0;
    for (int32_t i = 0; i < uvria_CDataBase_GetTeamCount(); i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(i);
        if (!e_da_liga(time, ligas)) continue;
        if (este->id >= 0x27 && este->id <= 0x2e && uvria_CDataBase_IsTeamExcludedFromExhibitionMode(time->id)) {
            if (este->id == 0x29 || este->id == 0x2b || este->id == 0x2d) este->total--;
        } else este->times[n++] = (uint16_t)time->id;
        if (n == UVRIA_CANDIDATOS_11) break;
    }
    este->candidatos = n;
}

static void escolhe_marcados(uvria_TorneioGerado_11 *este, int32_t marca)
{
    int32_t n = 0;
    for (int32_t i = 0; i < uvria_CDataBase_GetTeamCount(); i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeam(i);
        if ((time->copas & marca) && n < UVRIA_CANDIDATOS_11) este->times[n++] = (uint16_t)time->id;
    }
    este->candidatos = n;
}

/* _ZN24TTournamentGeneratedInfo4InitE13ETournamentIDPi @0035535c
 * guarda: a original não limita os times marcados para as copas 2 e 6 (cabem 96); torneio desconhecido não faz nada
*/
void uvria_TTournamentGeneratedInfo_Init(uvria_TorneioGerado_11 *este, int32_t torneio, const int32_t *ids)
{
    static const uint16_t mls[] = {152, 153, 154, 349, 156, 157, 500, 501, 257, 158, 160, 161, 162, 163, 298, 164, 165, 166, 155, 297};
    if ((uint32_t)torneio >= UVRIA_TORNEIOS_11) return;
    const uvria_Vagas_11 *vaga = vagas + torneio;
    const uvria_TorneioFixo_11 *fixo = uvria_MC_tTournamentHardCodedInfo + torneio;
    este->id = torneio;
    este->candidatos = 0;
    este->total = vaga->total;
    if (!vaga->total) {
        int32_t liga = 0;
        while (!(vaga->ligas >> liga & 1)) liga++;
        este->total = uvria_CDataBase_GetLeagueTeamCount(liga);
        if (este->total > UVRIA_TIMES_NO_TORNEIO_11) este->total = UVRIA_TIMES_NO_TORNEIO_11;
    }
    if (torneio == 2 || torneio == 6) escolhe_marcados(este, torneio == 2 ? 1 : 2);
    else if (torneio == 0x18) { memcpy(este->times, mls, sizeof mls); este->candidatos = (int32_t)(sizeof mls / sizeof *mls); }
    else if (vaga->ligas) {
        if (uvria_MCU_IsDomesticCup(torneio) == 1 || torneio == 0x24 || torneio == 0x25 || torneio == 0x2f) escolhe_da_lista(este, vaga->ligas, ids);
        else escolhe_do_banco(este, vaga->ligas);
    }

    if (!fixo->liga) {
        este->rodadas = 1;
        if (torneio != 0x1a) for (int32_t n = este->total; n > 2; n /= 2) este->rodadas++;
    } else if (torneio == 0x27) este->rodadas = 18;
    else if (torneio == 0x18) este->rodadas = 34;
    else if (torneio == 0x14) este->rodadas = 38;
    else este->rodadas = (este->total / fixo->grupos - 1) * fixo->turnos;
    if (torneio == 0x18) este->times_por_grupo[0] = este->times_por_grupo[1] = 10;
    else for (int32_t g = 0; g < fixo->grupos; g++) este->times_por_grupo[g] = este->total / fixo->grupos;
}

static bool nos_participantes(const uvria_TorneioGerado_11 *torneio, int32_t time)
{
    for (int32_t i = 0; i < torneio->total; i++) if (torneio->times[i] == time) return true;
    return false;
}
static bool nos_reservas(const uvria_TorneioGerado_11 *torneio, int32_t time)
{
    for (int32_t i = 0; i < UVRIA_RESERVAS_11; i++) if (torneio->reservas[i] == time) return true;
    return false;
}

/* _ZN24TTournamentGeneratedInfo21SetReplacementTeamIDsE13ETournamentIDPi @00356a08 : as copas 2 e 6 não repetem time entre si
*/
void uvria_TTournamentGeneratedInfo_SetReplacementTeamIDs(uvria_TorneioGerado_11 *este, int32_t torneio, const int32_t *ids)
{
    const uvria_TorneioGerado_11 *copa = uvria_MC_tTournamentGeneratedInfo + 2, *outra = uvria_MC_tTournamentGeneratedInfo + 6;
    este->id = torneio;
    if (uvria_MCU_IsDomesticLeague(torneio) || torneio == 7) return;
    uint32_t ligas = (uint32_t)torneio < UVRIA_TORNEIOS_11 ? vagas[torneio].ligas_dos_reservas : 0;
    for (int32_t i = 0, n = 0; i < uvria_CDataBase_GetTeamCount() && n < UVRIA_RESERVAS_11; i++) {
        const uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(ids[i]);
        if (!e_da_liga(time, ligas) || uvria_CDataBase_IsTeamExcludedFromExhibitionMode(time->id)) continue;
        bool usado = torneio == 2 || torneio == 6
            ? nos_participantes(copa, time->id) || nos_reservas(copa, time->id) || nos_participantes(outra, time->id) || nos_reservas(outra, time->id)
            : nos_participantes(este, time->id);
        if (!usado) este->reservas[n++] = (uint16_t)time->id;
    }
}
