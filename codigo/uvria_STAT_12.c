/* Estatísticas da partida: marca o gol na ficha do atleta e no placar de goleadores. */
#include "uvria_Partida_12.h"

enum { UVRIA_ATLETAS_STAT_12 = 32, UVRIA_GOLS_STAT_12 = 64, UVRIA_FEITO_CINCO_GOLS_12 = 0xb };

typedef struct { int32_t minuto; uint8_t contra, penalti, desconhecido_6[2]; } uvria_GolMarcado_12;
typedef struct {                                            /* TPStats */
    uint32_t id;
    int32_t chutes_no_gol[2], numeros_c[2], numeros_14[2], desconhecido_1c, numeros_20[2];
    int32_t desconhecido_28, gols, gols_de_bola_rolando, gols_de_cabeca, gols_de_falta, gols_contra;
    int32_t desconhecido_40[28], total_gols;
    uvria_GolMarcado_12 lista[UVRIA_GOLS_STAT_12];
} uvria_NumerosAtleta_12;
UVRIA_LAYOUT32(uvria_NumerosAtleta_12, total_gols, 0xb0);
UVRIA_TAMANHO32(uvria_NumerosAtleta_12, 0x2b4);
typedef struct { int32_t id, total; uvria_GolMarcado_12 lista[UVRIA_GOLS_STAT_12]; } uvria_Goleador_12;      /* id -1: vaga livre */
UVRIA_TAMANHO32(uvria_Goleador_12, 0x208);
typedef struct { uint8_t desconhecido_0[0x11ec + UVRIA_PONTEIROS(3)]; const void *feitos; } uvria_PerfilStat_12;

UVRIA_JOGO(STAT_tPlayerStats) extern uvria_NumerosAtleta_12 uvria_STAT_tPlayerStats[2][UVRIA_ATLETAS_STAT_12];
UVRIA_JOGO(STAT_tScoreBoard) extern uvria_Goleador_12 uvria_STAT_tScoreBoard[2][UVRIA_ATLETAS_STAT_12];
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilStat_12 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(const void **feitos, int feito, bool completo, bool avisa);
UVRIA_JOGO(_Z24QSortScoreboardGoalTimesPKvS0_) extern int uvria_QSortScoreboardGoalTimes(const uvria_Goleador_12 *a, const uvria_Goleador_12 *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_Goleador_12 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_Goleador_12 *, const uvria_Goleador_12 *));

/* Põe o gol na linha do goleador, ou na primeira vaga. O lado troca quando os times trocam de campo e no gol contra. */
static void poe_no_placar(int time, int32_t id, uvria_GolMarcado_12 gol)
{
    const int lado = ((uvria_tGame.vez ^ time) & 1) ^ gol.contra;
    if (lado > 1) return;
    for (int i = 0; i < UVRIA_ATLETAS_STAT_12; ++i) {
        uvria_Goleador_12 *linha = &uvria_STAT_tScoreBoard[lado][i];
        if (linha->id != -1 && linha->id != id) continue;
        linha->id = id;
        if (linha->total < 0 || linha->total >= UVRIA_GOLS_STAT_12) return;
        linha->lista[linha->total] = gol;
        ++linha->total;
        return;
    }
}

static uvria_NumerosAtleta_12 *numeros_do_atleta(int time, uint32_t id)
{
    for (int i = 0; i < uvria_tGame.times[time].total_jogadores && i < UVRIA_ATLETAS_STAT_12; ++i)
        if (uvria_STAT_tPlayerStats[time][i].id == id) return &uvria_STAT_tPlayerStats[time][i];
    return 0;
}

/* Os acréscimos contam no último minuto do período. */
static int minuto_do_periodo(int minuto)
{
    static const uint8_t fim[4] = {45, 90, 105, 120};
    return uvria_tGame.periodo < 4 && minuto > fim[uvria_tGame.periodo] ? fim[uvria_tGame.periodo] : minuto;
}

/* O primeiro número do par nunca é menor que o segundo. */
static void cobre(int32_t par[2]) { if (par[0] < par[1]) par[0] = par[1]; }

/* _Z12STAT_IncGoaliP11TPlayerInfobbbbi @00293598 : guarda: mais de 64 gols do mesmo atleta
*/
void uvria_STAT_IncGoal(int time, uvria_Ficha_12 *ficha, bool contra, bool penalti, bool de_falta, bool de_cabeca, int minuto)
{
    uvria_NumerosAtleta_12 *numeros = numeros_do_atleta(time, ficha->id);
    if (!numeros || numeros->total_gols < 0 || numeros->total_gols >= UVRIA_GOLS_STAT_12) return;
    uvria_GolMarcado_12 *gol = &numeros->lista[numeros->total_gols];
    gol->contra = contra;
    gol->penalti = penalti;
    if (contra) {
        ++numeros->gols_contra;
    } else {
        ++numeros->gols;
        if (de_falta) ++numeros->gols_de_falta;
        else if (de_cabeca) ++numeros->gols_de_cabeca;
        else ++numeros->gols_de_bola_rolando;
        if (uvria_tGame.lado_local == time && numeros->gols == 5)
            uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.feitos, UVRIA_FEITO_CINCO_GOLS_12, true, true);
    }
    gol->minuto = minuto_do_periodo(minuto);
    poe_no_placar(time, ficha->id, *gol);
    ++numeros->total_gols;
    cobre(numeros->numeros_20);
    cobre(numeros->numeros_c);
    cobre(numeros->numeros_14);
    cobre(numeros->chutes_no_gol);
}

static void ordena_placar(uvria_Goleador_12 *placar)
{
    uint32_t total = 0;
    while (total < UVRIA_ATLETAS_STAT_12 && placar[total].id >= 0) ++total;
    uvria_qsort(placar, total, sizeof *placar, uvria_QSortScoreboardGoalTimes);
}

/* _Z22STAT_RebuildScoreBoardv @00293b78 : guarda: mais de 64 gols do mesmo atleta
*/
void uvria_STAT_RebuildScoreBoard(void)
{
    for (int time = 0; time < 2; ++time)
        for (int i = 0; i < UVRIA_ATLETAS_STAT_12; ++i) {
            const uvria_NumerosAtleta_12 *numeros = &uvria_STAT_tPlayerStats[time][i];
            for (int j = 0; j < numeros->total_gols && j < UVRIA_GOLS_STAT_12; ++j) poe_no_placar(time, (int32_t)numeros->id, numeros->lista[j]);
        }
    ordena_placar(uvria_STAT_tScoreBoard[0]);
    ordena_placar(uvria_STAT_tScoreBoard[1]);
}
