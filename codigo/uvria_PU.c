/* Notas e posições dos jogadores (funções soltas PU_). */
#include "uvria_CDataBase.h"

UVRIA_JOGO(PU_iGKWeights) extern const int32_t uvria_PU_iGKWeights[15];
UVRIA_JOGO(PU_iDEFWeights) extern const int32_t uvria_PU_iDEFWeights[15];
UVRIA_JOGO(PU_iMIDWeights) extern const int32_t uvria_PU_iMIDWeights[15];
UVRIA_JOGO(PU_iATTWeights) extern const int32_t uvria_PU_iATTWeights[15];
UVRIA_JOGO(g_iPlayerDetailedRatingStrings) extern const int32_t uvria_g_iPlayerDetailedRatingStrings[15];
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
int32_t uvria_PU_GetPlayerDefenceRating_Old(uvria_TPlayerInfo *jogador);
int32_t uvria_PU_GetPlayerMidfieldRating_Old(uvria_TPlayerInfo *jogador);
int32_t uvria_PU_GetPlayerAttackRating_Old(uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_ZN9CDataBase10GetVersionE9EDataFile) extern int32_t uvria_CDataBase_GetVersion(int32_t arquivo);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai, int32_t jogador, int32_t time, bool completo, uvria_TPlayerROM *rom, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase18GetPlayerMinRatingEib) extern int32_t uvria_CDataBase_GetPlayerMinRating(int32_t setor, bool todos);
UVRIA_JOGO(_ZN9CDataBase18GetPlayerMaxRatingEib) extern int32_t uvria_CDataBase_GetPlayerMaxRating(int32_t setor, bool todos);

/* 0 goleiro, 1 defesa, 2 meio, 3 ataque */
static const int32_t uvria_setor_da_posicao[23] = {0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3};

static int32_t uvria_setor(int32_t posicao)
{
    return (uint32_t)posicao < 23 ? uvria_setor_da_posicao[posicao] : -1;
}

/* _Z18PU_GetStrengthStatP11TPlayerInfo @00318538 */
int uvria_PU_GetStrengthStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->forca;
}

/* _Z17PU_GetStaminaStatP11TPlayerInfo @00318540 */
int uvria_PU_GetStaminaStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->folego;
}

/* _Z15PU_GetSpeedStatP11TPlayerInfo @00318548 */
int uvria_PU_GetSpeedStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->velocidade;
}

/* _Z22PU_GetAccelerationStatP11TPlayerInfo @00318550 */
int uvria_PU_GetAccelerationStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->aceleracao;
}

/* _Z21PU_GetBallControlStatP11TPlayerInfo @00318558 */
int uvria_PU_GetBallControlStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->dominio;
}

/* _Z17PU_GetPassingStatP11TPlayerInfo @00318560 */
int uvria_PU_GetPassingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->passe;
}

/* _Z18PU_GetCrossingStatP11TPlayerInfo @00318568 */
int uvria_PU_GetCrossingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->cruzamento;
}

/* _Z18PU_GetShootingStatP11TPlayerInfo @00318570 */
int uvria_PU_GetShootingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->chute;
}

/* _Z17PU_GetHeadingStatP11TPlayerInfo @00318578 */
int uvria_PU_GetHeadingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->cabeceio;
}

/* _Z18PU_GetTacklingStatP11TPlayerInfo @00318580 */
int uvria_PU_GetTacklingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->desarme;
}

/* _Z18PU_GetSetPieceStatP11TPlayerInfo @00318588 */
int uvria_PU_GetSetPieceStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->bola_parada;
}

/* _Z22PU_GetShotStoppingStatP11TPlayerInfo @00318590 */
int uvria_PU_GetShotStoppingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->defesa;
}

/* _Z18PU_GetHandlingStatP11TPlayerInfo @00318598 */
int uvria_PU_GetHandlingStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->maos;
}

/* _Z18PU_GetPresenceStatP11TPlayerInfo @003185a0 */
int uvria_PU_GetPresenceStat(const uvria_TPlayerInfo *jogador)
{
    return jogador->presenca;
}

/* _Z24PU_GetDistributionRatingP11TPlayerInfo @003185a8 */
int uvria_PU_GetDistributionRating(const uvria_TPlayerInfo *j)
{
    return (j->passe + j->cruzamento) / 2;
}

/* _Z21PU_GetAttackingRatingP11TPlayerInfo @003185bc */
int uvria_PU_GetAttackingRating(const uvria_TPlayerInfo *j)
{
    return (j->dominio + j->chute + j->cabeceio) / 3;
}

/* _Z21PU_GetDefensiveRatingP11TPlayerInfo @003185e4 */
int uvria_PU_GetDefensiveRating(const uvria_TPlayerInfo *j)
{
    return (j->desarme + j->forca + j->cabeceio) / 3;
}

/* _Z19PU_GetFitnessRatingP11TPlayerInfo @0031860c */
int uvria_PU_GetFitnessRating(const uvria_TPlayerInfo *j)
{
    return (j->aceleracao + j->velocidade + j->folego) / 3;
}

/* _Z19PU_GetKeepingRatingP11TPlayerInfo @00318974 */
int uvria_PU_GetKeepingRating(const uvria_TPlayerInfo *j)
{
    return (j->presenca + j->maos + j->defesa) / 3;
}

/* _Z23PU_GetStatValueFromEnumPK11TPlayerInfo15EPlayerStatTypeRi @0031899c
*/
int uvria_PU_GetStatValueFromEnum(const uvria_TPlayerInfo *j, int32_t qual, int32_t *nome)
{
    *nome = uvria_g_iPlayerDetailedRatingStrings[qual + 1];
    if (!j) return 0;
    switch (qual) {
    case 0: return j->forca;
    case 1: return j->folego;
    case 2: return j->velocidade;
    case 3: return j->aceleracao;
    case 4: return j->dominio;
    case 5: return j->passe;
    case 6: return j->cruzamento;
    case 7: return j->chute;
    case 8: return j->cabeceio;
    case 9: return j->desarme;
    case 10: return j->bola_parada;
    case 11: return j->defesa;
    case 12: return j->maos;
    case 13: return j->presenca;
    }
    return -1;
}

/* _Z16PU_GetStatsTotalP11TPlayerInfof @00318ac8 : média com peso por setor; o 15º peso vale para o melhor atributo
*/
int uvria_PU_GetStatsTotal(const uvria_TPlayerInfo *j, float fator)
{
    static const int32_t *const pesos_do_setor[4] = {uvria_PU_iGKWeights, uvria_PU_iDEFWeights, uvria_PU_iMIDWeights, uvria_PU_iATTWeights};
    const int32_t *pesos = (uint8_t)j->setor < 4 ? pesos_do_setor[j->setor] : NULL;
    int32_t soma = 0, soma_pesos = 0, melhor = 0, nome;
    for (int i = 0; i < 14; i++) {
        int32_t valor = uvria_PU_GetStatValueFromEnum(j, i, &nome), peso = pesos ? pesos[i] : 0;
        soma += peso * valor;
        soma_pesos += peso;
        if (valor > melhor) melhor = valor;
    }
    int32_t peso = pesos ? pesos[14] : 0;
    return uvria_XMATH_Clamp((int32_t)((float)(soma + peso * melhor) * fator / (float)(soma_pesos + peso)), 0, 100);
}

/* _Z25PU_GetPlayerKeepingRatingP11TPlayerInfo @00318bb8 */
int uvria_PU_GetPlayerKeepingRating(uvria_TPlayerInfo *jogador)
{
    return uvria_PU_GetStatsTotal(jogador, 1.05f);
}

/* _Z25PU_GetPlayerDefenceRatingP11TPlayerInfo @00318bc4 */
int uvria_PU_GetPlayerDefenceRating(uvria_TPlayerInfo *jogador)
{
    return uvria_PU_GetStatsTotal(jogador, 1.05f);
}

/* _Z26PU_GetPlayerMidfieldRatingP11TPlayerInfo @00318bd0 */
int uvria_PU_GetPlayerMidfieldRating(uvria_TPlayerInfo *jogador)
{
    return uvria_PU_GetStatsTotal(jogador, 1.05f);
}

/* _Z24PU_GetPlayerAttackRatingP11TPlayerInfo @00318bdc */
int uvria_PU_GetPlayerAttackRating(uvria_TPlayerInfo *jogador)
{
    return uvria_PU_GetStatsTotal(jogador, 1.05f);
}

/* _Z18PU_GetPlayerRatingP11TPlayerInfo @00318440 : bancos antigos usam a conta antiga
*/
int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *j)
{
    int32_t versao = uvria_CDataBase_GetVersion(3), setor = uvria_setor(j->posicao);
    if (versao > 1010) return uvria_PU_GetStatsTotal(j, 1.05f);
    if (setor == 0) return ((j->maos + j->presenca + j->defesa) / 3 * 8 + j->passe + (j->aceleracao + j->velocidade) / 2) / 10;
    if (setor == 1) return uvria_PU_GetPlayerDefenceRating_Old(j);
    if (setor == 2) return uvria_PU_GetPlayerMidfieldRating_Old(j);
    return uvria_PU_GetPlayerAttackRating_Old(j);
}

/* _Z18PU_GetPlayerRatingi @00318cc8 */
int uvria_PU_GetPlayerRating_id(int32_t jogador)
{
    uvria_TPlayerInfo ficha;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador, -2, true, NULL, -1)) return 0;
    return uvria_PU_GetPlayerRating_ficha(&ficha);
}

/* _Z23PU_GetGeneralPosFromPosi @00318c9c
*/
int uvria_PU_GetGeneralPosFromPos(int32_t posicao)
{
    return uvria_setor(posicao);
}

/* _Z41PU_GetGenericPositionFlagsFromSpecificPos15EPlayerPosition @00318d1c : 2 direita, 4 centro, 8 esquerda
*/
int uvria_PU_GetGenericPositionFlagsFromSpecificPos(int32_t posicao)
{
    static const int32_t lados[23] = {4, 2, 8, 2, 8, 4, 4, 4, 4, 4, 4, 4, 6, 12, 2, 8, 8, 2, 4, 4, 6, 12, 4};
    return (uint32_t)posicao < 23 ? lados[posicao] : 0;
}

/* _Z23PU_IsPositionEquivalent15EPlayerPositionS_ @00318d48
*/
bool uvria_PU_IsPositionEquivalent(int32_t a, int32_t b)
{
    switch (a) {
    case 0: return b == 0;
    case 1: case 3: return b == 1 || b == 3;
    case 2: case 4: return b == 2 || b == 4;
    case 5: case 6: case 7: return b >= 5 && b <= 7;
    case 8: case 9: case 10: case 11: case 12: case 13: case 18: return (b >= 8 && b <= 13) || b == 18;
    case 14: case 17: return b == 10 || b == 14 || b == 17;
    case 15: case 16: return b == 9 || b == 15 || b == 16;
    case 19: case 20: case 21: case 22: return b >= 19 && b <= 22;
    }
    return false;
}

/* _Z26PU_GetPlayerPositionCountsiRiS_S_S_ @00318f28 : soma ao que já estiver nos contadores
*/
void uvria_PU_GetPlayerPositionCounts(int32_t time, int32_t *goleiros, int32_t *defesas, int32_t *meias, int32_t *atacantes)
{
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
    for (int i = 0; i < elenco->total; i++) {
        switch (uvria_setor(elenco->jogadores[i].posicao)) {
        case 0: (*goleiros)++; break;
        case 1: (*defesas)++; break;
        case 2: (*meias)++; break;
        case 3: (*atacantes)++; break;
        }
    }
}

/* _Z19PU_GetMinMaxRatingsiRiS_b @00318ffc */
void uvria_PU_GetMinMaxRatings(int32_t setor, int32_t *minima, int32_t *maxima, bool todos)
{
    *minima = uvria_CDataBase_GetPlayerMinRating(setor, todos);
    *maxima = uvria_CDataBase_GetPlayerMaxRating(setor, todos);
}

/* ---- ordenar ---- */
enum { UVRIA_ORDENA_ATE = 32 };
typedef struct { uvria_TPlayerInfo jogador; int32_t nota, antes; } uvria_JogadorNota;
UVRIA_TAMANHO_FIXO(uvria_JogadorNota, 0x7c);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_JogadorNota *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const uvria_JogadorNota *, const uvria_JogadorNota *));

/* LAB_00329244 @00319244 : maior nota primeiro; no empate vale a ordem em que estavam
*/
int32_t uvria_PU_compara_nota(const uvria_JogadorNota *a, const uvria_JogadorNota *b)
{
    if (a->nota != b->nota) return a->nota > b->nota ? -1 : 1;
    return a->antes < b->antes ? -1 : 1;
}

/* _Z27PU_InsertionSortTPlayerInfoP11TPlayerInfoiPFiS0_E @00319160 : defeito da original: só há lugar para 32 jogadores
*/
void uvria_PU_InsertionSortTPlayerInfo(uvria_TPlayerInfo *jogadores, int32_t quantos, int32_t (*nota)(uvria_TPlayerInfo *jogador))
{
    uvria_JogadorNota lista[UVRIA_ORDENA_ATE];
    for (int32_t i = 0; i < quantos; i++) {
        lista[i].jogador = jogadores[i];
        lista[i].nota = nota(&jogadores[i]);
        lista[i].antes = i;
    }
    uvria_qsort(lista, (uint32_t)quantos, sizeof *lista, uvria_PU_compara_nota);
    for (int32_t i = 0; i < quantos; i++) jogadores[i] = lista[i].jogador;
}

UVRIA_JOGO(_ZN9CDataBase14GetMaxPlayerIDEv) extern int32_t uvria_CDataBase_GetMaxPlayerID(void);
/* _Z18PU_IsPlayerIDValidi @00318efc
*/
bool uvria_PU_IsPlayerIDValid(int32_t jogador)
{
    return jogador >= 0 && jogador <= uvria_CDataBase_GetMaxPlayerID();
}

/* As notas antigas por setor valem quando o banco de jogadores baixado é velho. */
static uint32_t maior(uint32_t a, uint32_t b) { return a > b ? a : b; }
static uint32_t ritmo(const uvria_TPlayerInfo *j) { return ((uint32_t)j->aceleracao + j->velocidade) >> 1; }

/* _Z29PU_GetPlayerDefenceRating_OldP11TPlayerInfo @00318648
*/
int32_t uvria_PU_GetPlayerDefenceRating_Old(uvria_TPlayerInfo *j)
{
    uint32_t corpo = (maior(ritmo(j), j->folego) * 7 + ((j->folego + ritmo(j)) >> 1)) >> 3;
    uint32_t bola = maior(maior(j->dominio, j->chute), j->passe) * 7 + ((uint32_t)j->dominio + j->passe + j->chute) / 3;
    uint32_t marca = (maior(maior(j->desarme, j->forca), j->cabeceio) * 7 + ((uint32_t)j->forca + j->desarme + j->cabeceio) / 3) >> 3;
    uint32_t nota;
    if ((uint32_t)(j->posicao - 1) < 4) {
        bola >>= 3;
        nota = (bola < marca ? bola : marca) + corpo * 2 + maior(bola, marca) * 5;
    } else nota = marca * 7 + (corpo * 3 >> 2) + (bola >> 5);
    return (int32_t)nota >> 3;
}

/* _Z30PU_GetPlayerMidfieldRating_OldP11TPlayerInfo @00318738
*/
int32_t uvria_PU_GetPlayerMidfieldRating_Old(uvria_TPlayerInfo *j)
{
    uint32_t marca = maior(j->desarme, j->forca) * 7 + (((uint32_t)j->forca + j->desarme) >> 1);
    uint32_t bola = maior(maior(j->chute, j->dominio), j->passe) * 7 + ((uint32_t)j->chute + j->passe + j->dominio) / 3;
    uint32_t corpo = (maior(maior(ritmo(j), j->folego), j->cabeceio) * 7 + ((uint32_t)j->cabeceio + j->folego + ritmo(j)) / 3) >> 3;
    uint32_t nota;
    if ((uint32_t)(j->posicao - 14) < 5) nota = (corpo * 3 >> 2) + (marca >> 5) + (bola >> 3) * 7;
    else {
        marca >>= 3;
        if ((uint32_t)(j->posicao - 8) < 3) nota = marca * 7 + (bola >> 5) + (corpo * 3 >> 2);
        else {
            bola >>= 3;
            nota = ((marca < bola ? marca : bola) >> 2) + (corpo * 3 >> 2) + maior(marca, bola) * 7;
        }
    }
    return (int32_t)nota >> 3;
}

/* _Z28PU_GetPlayerAttackRating_OldP11TPlayerInfo @00318850
*/
int32_t uvria_PU_GetPlayerAttackRating_Old(uvria_TPlayerInfo *j)
{
    uint32_t bola = (maior(maior(maior(j->dominio, j->chute), j->passe), j->cabeceio) * 7 + (((uint32_t)j->dominio + j->passe + j->chute + j->cabeceio) >> 2)) >> 3;
    uint32_t corpo = (maior(maior(ritmo(j), j->folego), j->forca) * 7 + ((uint32_t)j->forca + j->folego + ritmo(j)) / 3) >> 3;
    if ((uint32_t)(j->posicao - 19) < 4) return (int32_t)((bola * 7 + corpo) >> 3);
    return (int32_t)((corpo + (bola * 3 >> 1) + (j->desarme >> 1)) / 3);
}
