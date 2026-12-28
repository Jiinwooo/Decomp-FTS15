/* A partida que vai ser jogada: times, uniformes, clima, regras e controles. */
#include "uvria_CMatchSetup.h"

typedef struct { int32_t ano, mes, dia, hora, minuto, desconhecido_14; } uvria_TMatchDateTime;

typedef struct {
    uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(35)];
    uvria_TPlayerInfo jogadores[2][32];         /* 0x94 */
    uvria_TPlayerInfo fixos[2];                 /* 0x1d94 */
    uint8_t desconhecido_1e7c[0x2840 - 0x1e7c];
    uvria_CTeam times[2];                       /* 0x2840 */
    uint8_t desconhecido_4a30[0x86d4 - 0x4a30 + UVRIA_PONTEIROS(35)];
    bool sem_abertura;                          /* 0x86d4 */
    uint8_t desconhecido_86d5[0x89fc - 0x86d5 + UVRIA_PONTEIROS(17)];
    struct {
        uint8_t desconhecido_89fc[4];
        int32_t modo_de_jogo;                   /* 0x8a00 */
        uint8_t desconhecido_8a04[0x3c];
        int32_t lado_bola;                      /* 0x8a40 */
        uint8_t desconhecido_8a44[0x67];
        uint8_t lado_esquerdo;                  /* 0x8aab, qual dos dois times é o primeiro */
        uint8_t desconhecido_8aac[0x12];
        bool em_rede, comecou;                  /* 0x8abe */
        uint8_t desconhecido_8ac0[0x38 + UVRIA_PONTEIROS(2)];
        uint8_t lado_saida;                     /* 0x8af8, quem dá a saída */
        uint8_t desconhecido_8af9[3];
    } sessao;                                   /* 0x89fc */
    uint8_t desconhecido_8afc[0x952c - 0x8afc + UVRIA_PONTEIROS(13)];
} uvria_TGame_montagem;
UVRIA_LAYOUT32(uvria_TGame_montagem, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_montagem, sessao, 0x89fc);
UVRIA_LAYOUT32(uvria_TGame_montagem, sessao.lado_bola, 0x8a40);
UVRIA_LAYOUT32(uvria_TGame_montagem, sessao.lado_esquerdo, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_montagem, sessao.em_rede, 0x8abe);
UVRIA_LAYOUT32(uvria_TGame_montagem, sessao.lado_saida, 0x8af8);
UVRIA_TAMANHO32(uvria_TGame_montagem, 0x952c);
typedef struct { uint8_t desconhecido_0[0xe4]; } uvria_CBall_montagem;
typedef struct { uint8_t desconhecido_0[0x90]; int32_t nota; uint8_t desconhecido_94[0x1480 - 0x94 + UVRIA_PONTEIROS(1)]; } uvria_TXNetTeam;
typedef struct { float l, a, b; } uvria_TLab;
typedef void uvria_Aviso(void);

UVRIA_JOGO(tGame) extern uvria_TGame_montagem uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_montagem uvria_cBall;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(XNET_cTeams) extern uvria_TXNetTeam uvria_XNET_cTeams[2];
UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup12fpEndOfMatchE) extern uvria_Aviso *uvria_CMatchSetup_fpEndOfMatch;
UVRIA_JOGO(_ZN11CMatchSetup10fpFullTimeE) extern uvria_Aviso *uvria_CMatchSetup_fpFullTime;
UVRIA_JOGO(_ZN11CMatchSetup16fpMatchStateInitE) extern uvria_Aviso *uvria_CMatchSetup_fpMatchStateInit;
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool a);
UVRIA_JOGO(_Z8RGBtoLabj) extern uvria_TLab uvria_RGBtoLab(uint32_t cor);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t x, int32_t x0, int32_t x1, int32_t y0, int32_t y1);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int32_t uvria_CGameSetup_GetPlayerSide(int32_t jogador);
UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time, uvria_TPlayerInfo *jogadores, uvria_TPlayerInfo *fixo, int32_t id, uvria_CTeamManagement *tecnico, int32_t lado, bool a, int32_t b);
UVRIA_JOGO(_ZN5CTeam10SetTeamManEP15CTeamManagement) extern void uvria_CTeam_SetTeamMan(uvria_CTeam *este, uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagementC1ERKS_) extern uvria_CTeamManagement *uvria_CTeamManagement_cria_copia(uvria_CTeamManagement *este, const uvria_CTeamManagement *outro);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, void *personalizado, uvria_TPlayerInfo *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement15SetLineupAdjustE13ELineupAdjust) extern void uvria_CTeamManagement_SetLineupAdjust(uvria_CTeamManagement *este, int32_t ajuste);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup12AdjustLineupEP5CTeam) extern void uvria_CTeamLineup_AdjustLineup(uvria_CTeamLineup *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);

#define info uvria_CMatchSetup_ms_tInfo
void uvria_CMatchSetup_SetupGKKits(int32_t *uniformes);
int32_t uvria_CMatchSetup_GetRefKits(void);
void uvria_CMatchSetup_KitsSetupDefault(uvria_CTeam *casa, uvria_CTeam *fora);

/* ---- fim e volta ao zero ---- */

/* _ZN11CMatchSetup8MatchEndEhh @00305f38 : o bit 7 do segundo fica como estava */
void uvria_CMatchSetup_MatchEnd(uint8_t a, uint8_t b)
{
    info.fim_a = a;
    info.fim_b = (info.fim_b & 0x80) | (b & 0x7f);
    if (uvria_CMatchSetup_fpEndOfMatch) uvria_CMatchSetup_fpEndOfMatch();
}

/* _ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE @00305fbc */
void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_Aviso *aviso)
{
    uvria_CMatchSetup_fpEndOfMatch = aviso;
}

/* _ZN11CMatchSetup8FullTimeEv @00305ffc */
void uvria_CMatchSetup_FullTime(void)
{
    if (uvria_CMatchSetup_fpFullTime) uvria_CMatchSetup_fpFullTime();
}

/* _ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE @00306be0
*/
void uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_Aviso *aviso)
{
    if (!uvria_tGame.sessao.em_rede) uvria_CMatchSetup_fpMatchStateInit = aviso;
}

/* _ZN11CMatchSetup14ResetSetupInfoEv @00306ae0 */
void uvria_CMatchSetup_ResetSetupInfo(void)
{
    memset(&info, 0, sizeof info);
    info.modo = -1;
}

static void uvria_solta_tecnico(uvria_CTeamManagement **tecnico)
{
    if (*tecnico) uvria_apaga(uvria_CTeamManagement_destroi(*tecnico));
}

/* _ZN11CMatchSetup9MatchKillEv @0030604c */
void uvria_CMatchSetup_MatchKill(void)
{
    for (int i = 0; i < 2; i++) {
        uvria_solta_tecnico(&info.tecnicos_antes[i]);
        info.tecnicos_antes[i] = NULL;
    }
    for (int i = 0; i < 2; i++) {
        uvria_solta_tecnico(&info.tecnicos_no_jogo[i]);
        info.tecnicos_no_jogo[i] = NULL;
    }
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[0], NULL);
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[1], NULL);
    uvria_CMatchSetup_ResetSetupInfo();
}

/* _ZN11CMatchSetup10MatchResetEv @00306c68
*/
void uvria_CMatchSetup_MatchReset(void)
{
    if (uvria_tGame.sessao.em_rede) return;
    uvria_CMatchSetup_MatchKill();
    memset(&info, 0, sizeof info);
    uvria_CMatchSetup_fpEndOfMatch = NULL;
    uvria_CMatchSetup_fpFullTime = NULL;
    uvria_CMatchSetup_fpMatchStateInit = NULL;
    info.times[0] = info.times[1] = -1;
    info.desconhecido_1090 = -1;
    uvria_CGameSetup_SetFixedPlayerControlID(0, -1);
    uvria_CGameSetup_SetFixedPlayerControlID(1, -1);
    info.conquistas = NULL;
    memset(&uvria_tGame, 0, sizeof uvria_tGame);
    memset(&uvria_cBall, 0, sizeof uvria_cBall);
    info.ajusta_dificuldade = true;
}

/* _ZN11CMatchSetup12ReMatchSetupEv @00306b18 : jogar de novo com os mesmos times
*/
void uvria_CMatchSetup_ReMatchSetup(void)
{
    uvria_CGameSetup_SetTeams(uvria_tGame.times[0].id, uvria_tGame.times[1].id);
    memset(&uvria_tGame.sessao, 0, sizeof uvria_tGame.sessao);
    memset(&uvria_cBall, 0, sizeof uvria_cBall);
    uvria_GC_ControllerZeroAll(true);
    info.retomada = false;
    if (!uvria_tGame.sessao.em_rede) uvria_CMatchSetup_fpMatchStateInit = NULL;
}

/* ---- lados e controles ---- */

/* _ZN11CMatchSetup11GetUserSideEi @003064a0
*/
int uvria_CMatchSetup_GetUserSide(int32_t jogador)
{
    return info.controles[jogador].lado;
}

/* _ZN11CMatchSetup15GetOpponentSideEi @003064c4
*/
int uvria_CMatchSetup_GetOpponentSide(int32_t jogador)
{
    return 1 - info.controles[jogador].lado;
}

/* _ZN11CMatchSetup13GetUserTeamIDEi @003064ec
*/
int uvria_CMatchSetup_GetUserTeamID(int32_t jogador)
{
    return info.times[info.controles[jogador].lado == 1];
}

/* _ZN11CMatchSetup17GetOpponentTeamIDEi @00306464
*/
int uvria_CMatchSetup_GetOpponentTeamID(int32_t jogador)
{
    return info.times[info.controles[jogador].lado == 0];
}

/* _ZN11CMatchSetup23GetPlayerControlOptionsEiR16TControlSettings @00306528
*/
void uvria_CMatchSetup_GetPlayerControlOptions(int32_t jogador, uvria_TControlSettings *sai)
{
    *sai = info.controles[jogador];
}

/* _ZN11CMatchSetup24SetMultiplayerPropertiesEbii @00308e50
*/
void uvria_CMatchSetup_SetMultiplayerProperties(bool multijogador, int32_t local, int32_t total)
{
    if (uvria_tGame.sessao.em_rede && uvria_XNET_bAreLinked) return;
    info.multijogador = multijogador;
    info.jogador_local = local;
    info.total_jogadores = total;
}

static void uvria_zera_controles(void)
{
    memset(info.controles, 0, sizeof info.controles);
    for (int i = 0; i < 5; i++) info.controles[i].controle = -1;
}

/* _ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings @00306354 */
void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int32_t lado, const uvria_TControlSettings *controle)
{
    uvria_zera_controles();
    uvria_CMatchSetup_SetMultiplayerProperties(false, 0, 1);
    info.controles[0].lado = lado;
    if (controle) {
        info.controles[0].controle = controle->controle;
        info.controles[0].desconhecido_8 = controle->desconhecido_8;
        memcpy(info.controles[0].opcoes, controle->opcoes, 4);
    } else {
        info.controles[0].controle = -1;
        info.controles[0].opcoes[3] = 1;
    }
    for (int i = 1; i < 5; i++) info.controles[i].lado = uvria_CGameSetup_GetPlayerSide(i);
}

/* _ZN11CMatchSetup27SetMatchControlsMultiPlayerEP16TControlSettings @003061f4 : defeito da original: todos ficam com o controle do primeiro
*/
void uvria_CMatchSetup_SetMatchControlsMultiPlayer(const uvria_TControlSettings *controles)
{
    int32_t total = 0;
    uvria_zera_controles();
    for (int i = 0; i < 5; i++) {
        info.controles[i].lado = controles[i].lado;
        info.controles[i].controle = controles[0].controle;
        if (controles[i].lado != UVRIA_LADO_NINGUEM) total++;
    }
    uvria_CMatchSetup_SetMultiplayerProperties(true, uvria_XNET_iLinkNumber, total);
    for (int i = 0; i < info.total_jogadores; i++) {
        memcpy(info.controles[i].opcoes, controles[i].opcoes, 4);
        info.controles[i].desconhecido_8 = controles[i].desconhecido_8;
    }
}

/* ---- clima, horário e estádio ---- */

/* _ZN11CMatchSetup14SetTemperatureEv @00306a40
*/
void uvria_CMatchSetup_SetTemperature(void)
{
    switch (info.clima) {
    case UVRIA_CLIMA_NEVE: info.temperatura = uvria_XSYS_Random(10); break;
    case UVRIA_CLIMA_CHUVA: info.temperatura = uvria_XSYS_Random(15) + 5; break;
    case UVRIA_CLIMA_SOL: info.temperatura = uvria_XSYS_Random(20) + 15; break;
    }
}

/* _ZN11CMatchSetup17RandomiseSettingsEv @0030686c
*/
void uvria_CMatchSetup_RandomiseSettings(void)
{
    if (uvria_tGame.sessao.em_rede) return;
    if (info.clima == UVRIA_CLIMA_SORTEIA) {
        int32_t sorte = uvria_XSYS_Random(10);
        info.clima = sorte < 6 ? UVRIA_CLIMA_SOL : sorte < 9 ? UVRIA_CLIMA_CHUVA : UVRIA_CLIMA_NEVE;
    }
    if (info.dia == -1) {
        bool tarde = uvria_XSYS_Random(100) < 66;
        info.hora = tarde ? 15 : 19;
        info.minuto = tarde ? 0 : 45;
    }
    uvria_CMatchSetup_SetTemperature();
}

/* _ZN11CMatchSetup17GetPitchWearLevelEv @003090cc : 0 a 100
*/
int uvria_CMatchSetup_GetPitchWearLevel(void)
{
    int32_t clima = info.clima;
    int32_t gasto = uvria_XMATH_InterpolateClamp(info.publico, 10000, 100000, 90, 10);
    gasto += uvria_XSYS_Random(21) - 10;
    if (clima == UVRIA_CLIMA_NEVE || clima == UVRIA_CLIMA_CHUVA) gasto += uvria_XSYS_Random(21);
    return uvria_XMATH_Clamp(gasto, 0, 100);
}

/* _ZN11CMatchSetup10SetResumedEb @00306bc0 */
void uvria_CMatchSetup_SetResumed(bool retomada)
{
    info.retomada = retomada;
}

/* _ZN11CMatchSetup11SetFloodLitEb @00306c28 */
void uvria_CMatchSetup_SetFloodLit(bool liga)
{
    info.refletores = liga;
}

/* _ZN11CMatchSetup12SetTimeOfDayE10ETimeOfDay @00306c48 */
void uvria_CMatchSetup_SetTimeOfDay(int32_t hora)
{
    info.hora_do_dia = hora;
}

/* _ZN11CMatchSetup13SetAttendanceEi @00308820 */
void uvria_CMatchSetup_SetAttendance(int32_t publico)
{
    info.publico = publico;
}

/* _ZN11CMatchSetup9SetSunDirERK12CXGSVector32 @00308844 */
void uvria_CMatchSetup_SetSunDir(const float direcao[3])
{
    memcpy(info.sol, direcao, sizeof info.sol);
}

/* _ZN11CMatchSetup7SetBallE5EBall @00309720 : -1 escolhe, e na neve é a bola 1
*/
void uvria_CMatchSetup_SetBall(int32_t bola)
{
    if (bola == -1) bola = info.clima == UVRIA_CLIMA_NEVE;
    info.bola = bola;
}

/* ---- uniformes ---- */

/* _ZN11CMatchSetup12SetMatchKitsEii @00306dd4
*/
void uvria_CMatchSetup_SetMatchKits(int32_t casa, int32_t fora)
{
    if (uvria_tGame.sessao.em_rede) return;
    info.uniformes[0] = casa;
    info.uniformes[1] = fora;
    uvria_CMatchSetup_SetupGKKits(info.uniformes);
    info.uniforme_juiz = uvria_CMatchSetup_GetRefKits();
}

/* _ZN11CMatchSetup9SetGKKitsEii @00307720 */
void uvria_CMatchSetup_SetGKKits(int32_t casa, int32_t fora)
{
    info.uniformes_goleiro[0] = casa;
    info.uniformes_goleiro[1] = fora;
}

/* a mesma conta de KitRGBDiff, que a original embute nas outras */
static int32_t uvria_diferenca(uint32_t cor_a, uint32_t cor_b)
{
    uvria_TLab x = uvria_RGBtoLab(cor_a), y = uvria_RGBtoLab(cor_b);
    float l = x.l - y.l, a = x.a - y.a, b = x.b - y.b;
    return (int32_t)(sqrtf(l * l + a * a + b * b) * 4.0f);
}

/* _ZN11CMatchSetup10KitRGBDiffEjj @003079ac : distância entre duas cores no espaço Lab */
int uvria_CMatchSetup_KitRGBDiff(uint32_t cor_a, uint32_t cor_b)
{
    return uvria_diferenca(cor_a, cor_b);
}

/* 7 partes da primeira cor e 1 da segunda, canal a canal */
static uint32_t uvria_mistura(uint32_t a, uint32_t b)
{
    uint32_t sai = 0xff000000;
    for (int i = 0; i < 24; i += 8) sai |= (((a >> i & 0xff) * 224 + (b >> i & 0xff) * 32) >> 8) << i;
    return sai;
}

/* _ZN11CMatchSetup28KitsGetShirtReferenceColoursEP5CTeambiPjS2_PiS3_ @0030774c : as duas cores que valem na comparação, quanto da primeira aparece e o contraste entre elas
*/
void uvria_CMatchSetup_KitsGetShirtReferenceColours(const uvria_CTeam *time, bool goleiro, int32_t kit, uint32_t *cor_a, uint32_t *cor_b, int32_t *contraste, int32_t *parte)
{
    const uint32_t *cores = goleiro ? time->uniformes_goleiro[kit].cores : time->uniformes[kit].cores;
    switch (goleiro ? time->modelos_goleiro[kit] : time->modelos[kit]) {
    case 0: case 1: case 8:
        *cor_a = cores[0];
        *cor_b = cores[1];
        *parte = 65;
        break;
    case 5: case 6: case 7: case 9: case 12: case 15:
        *cor_a = cores[0];
        *cor_b = cores[1];
        *parte = 75;
        break;
    case 2: case 13: case 14:
        *cor_a = cores[0];
        *cor_b = cores[1];
        *parte = 50;
        break;
    case 3:
        *cor_a = uvria_mistura(cores[0], cores[1]);
        *cor_b = uvria_mistura(cores[1], cores[0]);
        *parte = 50;
        break;
    default:
        *cor_a = *cor_b = cores[0];
        *parte = 50;
        break;
    }
    int32_t dif = uvria_diferenca(*cor_a, *cor_b);
    int32_t menor = 100 - *parte < *parte ? 100 - *parte : *parte;
    *contraste = menor * dif / 50;
}

/* _ZN11CMatchSetup7MatchFnEjjijji @00307f00 : diferença entre duas camisas de duas cores; "parte" é quanto a primeira cor ocupa
*/
int uvria_CMatchSetup_MatchFn(uint32_t cor_a1, uint32_t cor_a2, int32_t parte_a, uint32_t cor_b1, uint32_t cor_b2, int32_t parte_b)
{
    int32_t primeira = parte_a > parte_b ? parte_b : parte_a;
    int32_t segunda = 100 - parte_a > 100 - parte_b ? 100 - parte_b : 100 - parte_a;
    int32_t soma = uvria_diferenca(cor_a1, cor_b1) * primeira;
    soma += (parte_a > parte_b ? uvria_diferenca(cor_a1, cor_b2) : uvria_diferenca(cor_a2, cor_b1)) * (100 - primeira - segunda);
    soma += uvria_diferenca(cor_a2, cor_b2) * segunda;
    return soma / 100;
}

/* _ZN11CMatchSetup18KitsDefaultProcessEP5CTeamS1_PiS2_ @00308170 : escolhe os uniformes mais diferentes; para cedo quando já servem
*/
void uvria_CMatchSetup_KitsDefaultProcess(const uvria_CTeam *casa, const uvria_CTeam *fora, int32_t *kit_casa, int32_t *kit_fora)
{
    int32_t melhor = 0, limite = 1;
    for (int i = 0; i < limite; i++) {
        for (int j = 0; j < 2; j++) {
            uint32_t a1, a2, b1, b2;
            int32_t contraste_a, contraste_b, parte_a, parte_b;
            uvria_CMatchSetup_KitsGetShirtReferenceColours(casa, false, i, &a1, &a2, &contraste_a, &parte_a);
            uvria_CMatchSetup_KitsGetShirtReferenceColours(fora, false, j, &b1, &b2, &contraste_b, &parte_b);
            int32_t direto = uvria_CMatchSetup_MatchFn(a1, a2, parte_a, b1, b2, parte_b);
            int32_t trocado = uvria_CMatchSetup_MatchFn(a1, a2, parte_a, b2, b1, 100 - parte_b);
            int32_t dif = uvria_diferenca(casa->uniformes[i].cor_calcao, fora->uniformes[j].cor_calcao);
            int32_t contraste = contraste_a - contraste_b;
            if (contraste < 0) contraste = -contraste;
            int32_t valor = (trocado < direto ? trocado : direto) + dif / 16 + contraste / 16;
            if (valor > melhor) {
                *kit_casa = i;
                *kit_fora = j;
                melhor = valor;
            }
            if (melhor >= 280) break;
        }
        if (melhor < 225) limite = 2;
    }
    if (casa->id == fora->id && !uvria_XNET_bAreLinked) {
        *kit_casa = 0;
        *kit_fora = 1;
    }
}

UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t cor, uint32_t fundo, float proporcao);
typedef struct { uint32_t cor; uint8_t desconhecido_4[8]; } uvria_UniformeDoJuiz;
UVRIA_JOGO(g_tRefKitProperty) extern const uvria_UniformeDoJuiz uvria_g_tRefKitProperty[8];
enum { UVRIA_COR_BEM_DIFERENTE = 350, UVRIA_COR_ACEITAVEL = 200 };

/* a menor distância entre uma cor e as quatro que ela não pode imitar */
static int32_t uvria_mais_parecida(uint32_t cor, const uint32_t outras[4])
{
    int32_t menor = uvria_diferenca(cor, outras[0]);
    for (int i = 1; i < 4; i++) {
        int32_t dif = uvria_diferenca(cor, outras[i]);
        if (dif < menor) menor = dif;
    }
    return menor;
}

/* _ZN11CMatchSetup10GetRefKitsEv @003072d0 : o uniforme do juiz que menos se confunde com os dos dois times; o ponto de partida vem do número do time
*/
int32_t uvria_CMatchSetup_GetRefKits(void)
{
    const uvria_CTeam *times[2] = { &uvria_tGame.times[uvria_tGame.sessao.lado_esquerdo], &uvria_tGame.times[uvria_tGame.sessao.lado_esquerdo ^ 1] };
    uint32_t cores[4];
    for (int goleiro = 0; goleiro < 2; goleiro++) {
        const int32_t *kits = goleiro ? info.uniformes_goleiro : info.uniformes;
        uint32_t a[2], b[2];
        int32_t contraste, parte[2];
        for (int i = 0; i < 2; i++) uvria_CMatchSetup_KitsGetShirtReferenceColours(times[i], goleiro, kits[i], &a[i], &b[i], &contraste, &parte[i]);
        for (int i = 0; i < 2; i++) cores[goleiro * 2 + i] = uvria_XMixCol(b[i], a[i], (float)parte[i] / 100.0f);
    }
    int32_t primeiro = times[0]->id % 8, escolha = 0, melhor = 0;
    for (int i = 0; i < 9; i++) {
        int32_t qual = (primeiro + i) % 8, dif = uvria_mais_parecida(uvria_g_tRefKitProperty[qual].cor, cores);
        if (dif > UVRIA_COR_BEM_DIFERENTE) return qual;
        if (dif > melhor) {
            escolha = qual;
            melhor = dif;
        }
    }
    return escolha;
}

/* _ZN11CMatchSetup11SetupGKKitsEPi @00306e38 : os uniformes dos goleiros, depois dos da linha; o terceiro só entra se os dois primeiros se confundem com os times
*/
void uvria_CMatchSetup_SetupGKKits(int32_t *uniformes)
{
    const uvria_CTeam *times[2] = { &uvria_tGame.times[uvria_tGame.sessao.lado_esquerdo], &uvria_tGame.times[uvria_tGame.sessao.lado_esquerdo ^ 1] };
    const bool primeiro_kit[2] = { uniformes[0] == 0, uniformes[1] == 0 };
    uint32_t linha[4], goleiros[2][3], sobra;
    int32_t contraste, parte;
    for (int i = 0; i < 2; i++) uvria_CMatchSetup_KitsGetShirtReferenceColours(times[i], false, uniformes[i], &linha[i * 2], &linha[i * 2 + 1], &contraste, &parte);
    for (int i = 0; i < 2; i++)
        for (int kit = 0; kit < 3; kit++) uvria_CMatchSetup_KitsGetShirtReferenceColours(times[i], true, kit, &goleiros[i][kit], &sobra, &contraste, &parte);
    for (int i = 0; i < 2; i++) {
        const int32_t ordem[3] = { !primeiro_kit[i], primeiro_kit[i], 2 };
        int32_t limite = 2, melhor = 0, escolha = 0;
        for (int n = 0; n < limite; n++) {
            int32_t dif = uvria_mais_parecida(goleiros[i][ordem[n]], linha);
            if (dif > UVRIA_COR_BEM_DIFERENTE) {
                escolha = ordem[n];
                break;
            }
            if (dif > melhor) {
                escolha = ordem[n];
                melhor = dif;
            }
            if (n == 1 && melhor < UVRIA_COR_ACEITAVEL) limite = 3;
        }
        uniformes[2 + i] = escolha;
    }
}

/* _ZN11CMatchSetup16KitsSetupDefaultEP5CTeamS1_ @003083d8 : escolhe todos os uniformes, se ninguém escolheu antes
*/
void uvria_CMatchSetup_KitsSetupDefault(uvria_CTeam *casa, uvria_CTeam *fora)
{
    int32_t kit_casa = 0, kit_fora = 0;
    uvria_CMatchSetup_KitsDefaultProcess(casa, fora, &kit_casa, &kit_fora);
    info.uniformes_padrao[0] = kit_casa;
    info.uniformes_padrao[1] = kit_fora;
    if ((info.uniformes[0] & info.uniformes[1]) != -1 || uvria_tGame.sessao.em_rede) return;
    info.uniformes[0] = kit_casa;
    info.uniformes[1] = kit_fora;
    uvria_CMatchSetup_SetupGKKits(info.uniformes);
    info.uniforme_juiz = uvria_CMatchSetup_GetRefKits();
}

/* ---- regras ---- */

/* _ZN11CMatchSetup11SetInjuriesEb @00308494 : só vale no amistoso
*/
void uvria_CMatchSetup_SetInjuries(bool liga)
{
    if (!uvria_tGame.sessao.em_rede && info.modo == UVRIA_MODO_AMISTOSO) info.lesoes = liga;
}

/* _ZN11CMatchSetup11SetBookingsEb @003084e8
*/
void uvria_CMatchSetup_SetBookings(bool liga)
{
    if (!uvria_tGame.sessao.em_rede && info.modo == UVRIA_MODO_AMISTOSO) info.cartoes = liga;
}

/* _ZN11CMatchSetup11SetOffsidesEb @00308584
*/
void uvria_CMatchSetup_SetOffsides(bool liga)
{
    if (!uvria_tGame.sessao.em_rede && info.modo == UVRIA_MODO_AMISTOSO) info.impedimentos = liga;
}

/* _ZN11CMatchSetup13SetHalfLengthEi @0030853c
*/
void uvria_CMatchSetup_SetHalfLength(int32_t duracao)
{
    if (!uvria_tGame.sessao.em_rede) info.duracao_tempo = duracao;
}

/* _ZN11CMatchSetup16SetCPUDifficultyEi @003085d8 */
void uvria_CMatchSetup_SetCPUDifficulty(int32_t dificuldade)
{
    info.dificuldade = dificuldade;
}

/* _ZN11CMatchSetup32SetAdjustDifficultyForTeamRatingEb @003085f8 */
void uvria_CMatchSetup_SetAdjustDifficultyForTeamRating(bool liga)
{
    info.ajusta_dificuldade = liga;
}

/* _ZN11CMatchSetup18SetAutoReplayShotsEb @00308618 */
void uvria_CMatchSetup_SetAutoReplayShots(bool liga)
{
    info.replay_chutes = liga;
}

/* _ZN11CMatchSetup18SetAutoReplayFoulsEb @00308638 */
void uvria_CMatchSetup_SetAutoReplayFouls(bool liga)
{
    info.replay_faltas = liga;
}

/* _ZN11CMatchSetup18GetAutoReplayShotsEv @00308ec4
*/
bool uvria_CMatchSetup_GetAutoReplayShots(void)
{
    return info.modo != UVRIA_MODO_TREINO && info.replay_chutes;
}

/* _ZN11CMatchSetup18GetAutoReplayFoulsEv @00308f0c
*/
bool uvria_CMatchSetup_GetAutoReplayFouls(void)
{
    return info.modo != UVRIA_MODO_TREINO && info.replay_faltas;
}

/* _ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib @00308658
*/
void uvria_CMatchSetup_SetMatchProperties(int32_t modo, int32_t a, bool b, int32_t tipo_jogo, int32_t c, int32_t d, bool e)
{
    if (uvria_tGame.sessao.em_rede) return;
    info.modo = modo;
    info.tipo_jogo = tipo_jogo;
    info.desconhecido_14 = e;
    if (modo == 6) info.desconhecido_20 = true;
    if (modo == 4 || modo == 6 || modo == 11 || info.desconhecido_20) {
        info.desconhecido_24 = 1;
        info.desconhecido_28 = true;
    } else {
        info.desconhecido_24 = a;
        info.desconhecido_28 = b;
    }
    info.desconhecido_1c = d;
    info.desconhecido_18 = c;
    info.desconhecido_30 = 0;
    if (modo == 3 || modo == 5 || modo == UVRIA_MODO_TREINO) {
        info.desconhecido_24 = 0;
        info.desconhecido_28 = false;
    } else if (modo == 10) {
        info.desconhecido_24 = 1;
        info.desconhecido_28 = true;
        info.desconhecido_30 = 4;
    } else if ((modo == 0 || modo == 1) && a != 0) info.desconhecido_28 = true;
    info.lesoes = info.cartoes = info.impedimentos = true;
}

/* _ZN11CMatchSetup14IsAnyTournModeEv @00308ff0
*/
bool uvria_CMatchSetup_IsAnyTournMode(void)
{
    return info.modo >= 2 && info.modo <= 6;
}

/* _ZN11CMatchSetup15IsTournCupMatchEv @00309020
*/
bool uvria_CMatchSetup_IsTournCupMatch(void)
{
    if (info.modo >= 4 && info.modo <= 6) return true;
    return info.modo == UVRIA_MODO_CARREIRA && info.tipo_jogo == 3;
}

/* _ZN11CMatchSetup24InTrainingMessageBoxFlowEv @0030907c
*/
bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void)
{
    return info.modo == UVRIA_MODO_TREINO && uvria_G_iTutorialMessageMode >= 1 && uvria_G_iTutorialMessageMode <= 16;
}

/* ---- times e técnicos ---- */

static uvria_CTeamManagement *uvria_copia_tecnico(const uvria_CTeamManagement *tecnico)
{
    return uvria_CTeamManagement_cria_copia(uvria_novo(sizeof(uvria_CTeamManagement), 0, 0), tecnico);
}

/* _ZN11CMatchSetup24SetPreGameTeamManagementEiP15CTeamManagementi @00309234
*/
void uvria_CMatchSetup_SetPreGameTeamManagement(int32_t lado, uvria_CTeamManagement *tecnico, int32_t time)
{
    uvria_CTeamManagement **vaga = &info.tecnicos_antes[lado];
    uvria_solta_tecnico(vaga);
    if (tecnico) {
        *vaga = uvria_copia_tecnico(tecnico);
        return;
    }
    *vaga = uvria_CTeamManagement_cria(uvria_novo(sizeof(uvria_CTeamManagement), 0, 0));
    uvria_CTeamManagement_SetDefaults(*vaga, time, 0, NULL, NULL, NULL);
}

/* _ZN11CMatchSetup23SetInGameTeamManagementEv @0030915c
*/
void uvria_CMatchSetup_SetInGameTeamManagement(void)
{
    for (int i = 0; i < 2; i++) {
        uvria_solta_tecnico(&info.tecnicos_no_jogo[i]);
        info.tecnicos_no_jogo[i] = uvria_copia_tecnico(info.tecnicos_antes[i]);
    }
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[0], info.tecnicos_no_jogo[0]);
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[1], info.tecnicos_no_jogo[1]);
}

/* _ZN11CMatchSetup23GetInGameTeamManagementEi @003096d0
*/
uvria_CTeamManagement *uvria_CMatchSetup_GetInGameTeamManagement(int32_t lado)
{
    return info.tecnicos_no_jogo[lado];
}

/* _ZN11CMatchSetup24GetPreGameTeamManagementEi @003096f8
*/
uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t lado)
{
    return info.tecnicos_antes[lado];
}

/* _ZN11CMatchSetup17AdjustTeamLineupsEb @00309528 : o time do computador poupa titulares conforme a vantagem na nota
*/
void uvria_CMatchSetup_AdjustTeamLineups(bool sempre)
{
    if (uvria_CSeason_GetActive() == 1 && uvria_CSeason_GetIsManagerMode() == 1 && uvria_CSeason_GetSimmingSeason()) return;
    int32_t usuario = uvria_CMatchSetup_GetUserSide(0), cpu = usuario ^ 1;
    int32_t vantagem = uvria_tGame.times[cpu].nota - uvria_tGame.times[usuario].nota;
    if (vantagem < 11 && !sempre) return;
    uvria_CTeamManagement_SetLineupAdjust(info.tecnicos_antes[cpu], sempre || vantagem > 20 ? 3 : vantagem > 15 ? 2 : 1);
    uvria_CTeamLineup_AdjustLineup(uvria_CTeamManagement_GetLineup(info.tecnicos_antes[cpu]), &uvria_tGame.times[cpu]);
}

/* _ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi @003092f0
*/
void uvria_CMatchSetup_SetMatchTeams(int32_t casa, int32_t fora, uvria_CTeamManagement *tecnico_casa, uvria_CTeamManagement *tecnico_fora, bool ajusta, bool a, int32_t b)
{
    if (uvria_tGame.sessao.em_rede) return;
    info.times[0] = casa;
    info.times[1] = fora;
    const uvria_CTeam *ficha_casa = uvria_CDataBase_GetTeamByID(casa);
    const uvria_CTeam *ficha_fora = uvria_CDataBase_GetTeamByID(info.times[1]);
    uvria_tGame.times[0].id = ficha_casa->id;
    uvria_tGame.times[0].nota = ficha_casa->nota;
    uvria_tGame.times[1].id = ficha_fora->id;
    uvria_tGame.times[1].nota = ficha_fora->nota;
    if (uvria_XNET_bAreLinked)
        for (int i = 0; i < 2; i++) uvria_tGame.times[i].nota = uvria_XNET_cTeams[i].nota;
    uvria_CMatchSetup_SetPreGameTeamManagement(0, tecnico_casa, casa);
    uvria_CMatchSetup_SetPreGameTeamManagement(1, tecnico_fora, fora);
    for (int i = 0; i < 2; i++)
        uvria_CDataBase_ExpandTeam(&uvria_tGame.times[i], uvria_tGame.jogadores[i], &uvria_tGame.fixos[i], uvria_tGame.times[i].id, info.tecnicos_antes[i], i, a, b);
    if (ajusta) uvria_CMatchSetup_AdjustTeamLineups(false);
    uvria_CMatchSetup_GetUserSide(uvria_XNET_iLinkNumber);
    if (!info.retomada) {
        info.uniformes[0] = info.uniformes[1] = -1;
        uvria_CMatchSetup_KitsSetupDefault(&uvria_tGame.times[0], &uvria_tGame.times[1]);
    }
}

/* _ZN11CMatchSetup19MatchCpuStatsToUserEv @003095fc : os 11 do outro time recebem os atributos dos 11 do usuário
*/
void uvria_CMatchSetup_MatchCpuStatsToUser(void)
{
    int32_t usuario = uvria_CGameSetup_GetPlayerSide(0);
    for (int i = 0; i < 11; i++) {
        const uvria_TPlayerInfo *de = &uvria_tGame.jogadores[usuario][i];
        uvria_TPlayerInfo *para = &uvria_tGame.jogadores[1 - usuario][i];
        para->aceleracao = de->aceleracao;
        para->velocidade = de->velocidade;
        para->folego = de->folego;
        para->forca = de->forca;
        para->desarme = de->desarme;
        para->dominio = de->dominio;
        para->chute = de->chute;
        para->cruzamento = de->cruzamento;
        para->passe = de->passe;
        para->bola_parada = de->bola_parada;
        para->cabeceio = de->cabeceio;
        para->defesa = de->defesa;
        para->maos = de->maos;
        para->presenca = de->presenca;
    }
}

/* ---- data, sol e clima ---- */
UVRIA_JOGO(_Z14XSYS_GetSunPosiiiiiffRfS_) extern void uvria_XSYS_GetSunPos(int32_t minuto, int32_t hora, int32_t dia, int32_t mes, int32_t ano, float longitude, float latitude, float *altura, float *direcao);
UVRIA_JOGO(_Z22XSYS_GetSunSetRiseTimebiiiffiRiS_) extern void uvria_XSYS_GetSunSetRiseTime(bool a, int32_t dia, int32_t mes, int32_t ano, float longitude, float latitude, int32_t fuso, int32_t *nascer, int32_t *por);
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_AmbienteDaPartida *config);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);
UVRIA_JOGO(cosf) extern float uvria_cosf(float x);

/* onde fica o sol na cena; de noite e no fim da tarde a luz cai reta, dos refletores */
static void uvria_posiciona_sol(float altura, float direcao)
{
    int32_t agora = info.hora * 60 + info.minuto;
    if (agora >= 0x3fd) {
        uvria_CMatchSetup_SetTimeOfDay(agora >= 0x475 ? 2 : 1);
        uvria_CMatchSetup_SetFloodLit(true);
        info.sol[0] = 0.0f;
        info.sol[1] = -1.0f;
        info.sol[2] = 0.0f;
        return;
    }
    uvria_CMatchSetup_SetTimeOfDay(0);
    uvria_CMatchSetup_SetFloodLit(false);
    altura = uvria_XMATH_ClampFloat((altura + altura) / 3.0f, 0.0f, 60.0f) * 3.1415927f / 180.0f;
    direcao = direcao * 3.1415927f / 180.0f;
    float x = uvria_sinf(direcao) * -100.0f, y = uvria_cosf(altura) * -100.0f, z = uvria_cosf(direcao) * -100.0f;
    if (x < 0.0f) {
        z = -z;
        x = -x;
    }
    info.sol[0] = x;
    info.sol[1] = y;
    info.sol[2] = z;
}

/* o desenho do céu para a hora e o clima */
static int32_t uvria_escolhe_ceu(void)
{
    static const int32_t FIM_DE_TARDE[3] = { 1, 0, 0 };
    if (info.hora_do_dia == 1) return (uint32_t)info.clima < 3 ? FIM_DE_TARDE[info.clima] : -1;
    int32_t limpo = info.hora_do_dia == 2 ? 3 : 6;
    if (info.clima == UVRIA_CLIMA_CHUVA || info.clima == UVRIA_CLIMA_NEVE) return limpo - 1;
    if (info.clima != UVRIA_CLIMA_SOL) return -1;
    return uvria_XSYS_Random(2) ? limpo + 1 : limpo;
}

/* _ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri @00308968 : sem lugar no estádio, vale Oxford; público -1 sorteia até 5% de cadeiras vazias
*/
void uvria_CMatchSetup_SetMatchEnvironment(const uvria_TMatchDateTime *data, const uvria_AmbienteDaPartida *ambiente, int32_t clima, int32_t publico)
{
    if (uvria_tGame.sessao.em_rede) return;
    info.ano = data->ano;
    info.mes = data->mes;
    info.dia = data->dia;
    info.hora = data->hora;
    info.minuto = data->minuto;
    info.desconhecido_1080 = data->desconhecido_14;
    info.ambiente = *ambiente;
    if (info.ambiente.longitude == 0.0f) info.ambiente.longitude = -1.26564896f;
    if (info.ambiente.latitude == 0.0f) info.ambiente.latitude = 51.7527847f;
    float altura, direcao;
    uvria_XSYS_GetSunPos(data->minuto, data->hora, data->dia, data->mes, data->ano, info.ambiente.longitude, info.ambiente.latitude, &altura, &direcao);
    direcao -= (float)info.ambiente.giro;
    if (publico == -1) {
        publico = uvria_CGfxEnv_GetStadiumCapacity(ambiente);
        publico -= uvria_XSYS_Random(publico / 20);
    }
    info.publico = publico;
    if (clima == UVRIA_CLIMA_SORTEIA) {
        int32_t sorte = uvria_XSYS_Random(20);
        clima = sorte == 0 ? UVRIA_CLIMA_NEVE : (uint32_t)sorte - 1 < 3 ? UVRIA_CLIMA_CHUVA : UVRIA_CLIMA_SOL;
    }
    info.clima = clima;
    uvria_XSYS_GetSunSetRiseTime(true, info.dia, info.mes, info.ano, info.ambiente.longitude, info.ambiente.latitude, info.desconhecido_1080, &info.nascer_do_sol, &info.por_do_sol);
    uvria_posiciona_sol(altura, direcao);
    info.ceu = uvria_escolhe_ceu();
    uvria_CMatchSetup_SetTemperature();
}

/* ---- começo ---- */
typedef struct uvria_CNISScene uvria_CNISScene;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(TRAINING_bFaded) extern bool uvria_TRAINING_bFaded;
UVRIA_JOGO(_ZN9CGameLoop4InitEv) extern void uvria_CGameLoop_Init(void);
UVRIA_JOGO(_ZN9CGameLoop27RunLogicUntilNotInInitStateEv) extern void uvria_CGameLoop_RunLogicUntilNotInInitState(void);
UVRIA_JOGO(_ZN14CLoadingScreen11SetupTablesEv) extern void uvria_CLoadingScreen_SetupTables(void);
UVRIA_JOGO(_ZN7CReplay4InitEv) extern void uvria_CReplay_Init(void);
UVRIA_JOGO(_Z8CAM_Initv) extern void uvria_CAM_Init(void);
UVRIA_JOGO(_Z20CAM_SetAllViewPointsb) extern void uvria_CAM_SetAllViewPoints(bool liga);
UVRIA_JOGO(_Z10COMM_Resetv) extern void uvria_COMM_Reset(void);
UVRIA_JOGO(_Z9STAT_Initv) extern void uvria_STAT_Init(void);
UVRIA_JOGO(_Z8NIS_Initv) extern void uvria_NIS_Init(void);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo, void (*inicio)(int), void (*processa)(uvria_CNISScene *, int), int indice, bool a, bool b);
UVRIA_JOGO(_Z24NISCallback_IntroProcessP9CNISScenei) extern void uvria_NISCallback_IntroProcess(uvria_CNISScene *cena, int quadro);
UVRIA_JOGO(_Z20AITEAM_FormationIniti) extern void uvria_AITEAM_FormationInit(int time);
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool novo);
UVRIA_JOGO(_Z21CTRL_SetupControllersv) extern void uvria_CTRL_SetupControllers(void);
UVRIA_JOGO(_Z17GL_OfficialsSetupv) extern void uvria_GL_OfficialsSetup(void);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int time, bool novo);
UVRIA_JOGO(_Z20GL_KickOffSetPlayersv) extern void uvria_GL_KickOffSetPlayers(void);
UVRIA_JOGO(_Z18MCU_MatchStateInitv) extern void uvria_MCU_MatchStateInit(void);
enum { UVRIA_JOGADA_SAIDA = 6, UVRIA_JOGADA_TREINO = 0x11 };

static void uvria_prepara_cena(void)
{
    uvria_CReplay_Init();
    uvria_CAM_Init();
    uvria_CAM_SetAllViewPoints(true);
}

/* sorteia quem dá a saída e mostra a entrada dos times */
static void uvria_da_a_saida(void)
{
    uvria_tGame.sessao.lado_saida = (uint8_t)(uvria_XSYS_Random(16) / 8);
    uvria_GL_OfficialsSetup();
    uvria_GL_NewPlayMode(UVRIA_JOGADA_SAIDA, uvria_tGame.sessao.lado_saida, true);
    uvria_tGame.sessao.lado_bola = uvria_tGame.sessao.lado_saida;
    uvria_GL_KickOffSetPlayers();
    if (info.modo != 10 && !info.retomada && !uvria_MR_bReplayViewer) uvria_NIS_Start(0, NULL, uvria_NISCallback_IntroProcess, -1, false, true);
}

/* _ZN11CMatchSetup10MatchStartEv @00306554 : liga tudo o que a partida usa. São três começos: retomada, replay e jogo novo
*/
void uvria_CMatchSetup_MatchStart(void)
{
    uvria_CMatchSetup_GetInGameTeamManagement(0);
    uvria_CMatchSetup_GetInGameTeamManagement(1);
    bool replay = uvria_MR_bReplayViewer;
    if (info.retomada) {
        uvria_CGameLoop_Init();
        uvria_prepara_cena();
        uvria_COMM_Reset();
        uvria_STAT_Init();
    } else if (replay) {
        uvria_CGameLoop_Init();
        uvria_CLoadingScreen_SetupTables();
        uvria_prepara_cena();
        uvria_CTRL_SetupControllers();
        uvria_STAT_Init();
    } else {
        uvria_CGameLoop_Init();
        uvria_prepara_cena();
        uvria_NIS_Init();
        uvria_STAT_Init();
        uvria_COMM_Reset();
        uvria_AITEAM_FormationInit(0);
        uvria_AITEAM_FormationInit(1);
        if (info.modo == 12 || info.modo == 8) {
            uvria_tGame.sessao.modo_de_jogo = UVRIA_JOGADA_TREINO;
        } else if (info.modo == UVRIA_MODO_TREINO) {
            uvria_tGame.sessao.modo_de_jogo = UVRIA_JOGADA_TREINO;
            uvria_TRAINING_bFaded = true;
            uvria_TRAINING_Init(true);
        } else {
            uvria_da_a_saida();
        }
        uvria_CTRL_SetupControllers();
    }
    if (uvria_CMatchSetup_fpMatchStateInit) uvria_CMatchSetup_fpMatchStateInit();
    if (info.desconhecido_29) uvria_CGameLoop_RunLogicUntilNotInInitState();
    uvria_tGame.sessao.comecou = true;
    if (!info.retomada && info.modo != 10) return;
    uvria_tGame.sem_abertura = true;
    if (info.retomada && uvria_CMatchSetup_IsAnyTournMode()) uvria_MCU_MatchStateInit();
}
