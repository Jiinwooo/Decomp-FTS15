/* Partida em andamento guardada em arquivo: monta, desloca os ponteiros e carrega de volta. */
#include "uvria_CTeamManagement.h"
#include "uvria_CXGSFile.h"
#include "uvria_Partida_12.h"

typedef struct { int32_t dados[6]; } uvria_NumerosPartida_12;
typedef struct { int32_t dados[0x554 / 4]; } uvria_NumerosTimes_12;
typedef struct { int32_t dados[0xad00 / 4]; } uvria_NumerosAtletas_12;
typedef struct {
    int32_t bytes_jogo, modo, vaga, versao, desconhecido_10, banco;
    uvria_Preparo_12 preparo;
    uvria_CTeamManagement tecnicos[2];
    uvria_Partida_12 jogo;
    uvria_Trajetoria_12 trajetoria;
    uvria_Bola_12 bola;
    uvria_NumerosPartida_12 numeros;
    uvria_NumerosTimes_12 numeros_times;
    uvria_NumerosAtletas_12 numeros_atletas;
} uvria_PartidaSalva_12;
UVRIA_LAYOUT32(uvria_PartidaSalva_12, tecnicos, 0x1120);
UVRIA_LAYOUT32(uvria_PartidaSalva_12, jogo, 0x21f8);
UVRIA_LAYOUT32(uvria_PartidaSalva_12, trajetoria, 0xb724);
UVRIA_LAYOUT32(uvria_PartidaSalva_12, bola, 0xea14);
UVRIA_LAYOUT32(uvria_PartidaSalva_12, numeros_atletas, 0xf064);
UVRIA_TAMANHO32(uvria_PartidaSalva_12, 0x19d64);
typedef struct { uint8_t desconhecido_0[0x18]; int32_t numero; } uvria_BancoAtual_12;

/* A sobra no fim da estrutura não é copiada. */
#define UVRIA_BYTES_PREPARO_12 __builtin_offsetof(uvria_Preparo_12, desconhecido_1106)
/* Número que identifica o arquivo da partida parada no meio, igual nas duas ABIs. O arquivo em si é maior em 64 bits: a partida leva
 * o jogo inteiro, com ponteiros que são corrigidos na volta. Um arquivo da outra ABI não tem o tamanho certo e é recusado. */
enum { UVRIA_BYTES_JOGO_SALVO_12 = 0x952c };

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_PartidaSalva_12 uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(STAT_tData) extern uvria_NumerosPartida_12 uvria_STAT_tData;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_NumerosTimes_12 uvria_STAT_tTeamStats;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_NumerosAtletas_12 uvria_STAT_tPlayerStats;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN9CDataBase12ms_pInstanceE) extern uvria_BancoAtual_12 *uvria_CDataBase_ms_pInstance;
/* Os pacotes abertos do jogo. A função não os usa: é um deles que o teste devolve no lugar do arquivo. */
typedef struct { uvria_CXGSFile *arquivos[100]; } uvria_PacotesAbertos_12;
UVRIA_JOGO(g_pPakFile) extern uvria_PacotesAbertos_12 uvria_g_pPakFile;

UVRIA_JOGO(_Z8NIS_Killv) extern void uvria_NIS_Kill(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason11GetSaveSlotEv) extern int32_t uvria_CSeason_GetSaveSlot(void);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_Time_12 *este);
UVRIA_JOGO(_ZN5TGameaSERKS_) extern uvria_Partida_12 *uvria_TGame_atribui(uvria_Partida_12 *este, const uvria_Partida_12 *origem);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Z20CM_MatchStateIsValidv) extern bool uvria_CM_MatchStateIsValid(void);
UVRIA_JOGO(_ZN11CMatchSetup10SetResumedEb) extern void uvria_CMatchSetup_SetResumed(bool retomada);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int32_t casa, int32_t fora, uvria_CTeamManagement *tecnico_casa, uvria_CTeamManagement *tecnico_fora, bool ajusta, bool a, int32_t b);
UVRIA_JOGO(_ZN11CMatchSetup23SetInGameTeamManagementEv) extern void uvria_CMatchSetup_SetInGameTeamManagement(void);

static void *deslocado(void *ponteiro, intptr_t desloca) { return &((uint8_t *)ponteiro)[desloca]; }

/* O ponteiro nulo continua nulo. */
#define UVRIA_DESLOCA_12(ponteiro) do { if (ponteiro) (ponteiro) = deslocado((ponteiro), desloca); } while (0)

/* _Z21CM_ApplyGamePtrOffsetP5TGamei @00319e80 : guarda: total de controles acima de 5 sairia da lista do grupo
 * No arquivo os ponteiros ficam contados a partir de tGame. Somar esse deslocamento é o que a função faz, então aqui não dá
 * para trocar por um campo. A original recebe um int; aqui é intptr_t, para caber o endereço de 64 bits.
*/
void uvria_CM_ApplyGamePtrOffset(uvria_Partida_12 *jogo, intptr_t desloca)
{
    for (int t = 0; t < 2; ++t) {
        uvria_Grupo_12 *grupo = &jogo->grupos[t];
        UVRIA_DESLOCA_12(jogo->goleiros[t]);
        for (int i = 0; i < 11; ++i) UVRIA_DESLOCA_12(jogo->jogadores[t][i]);
        for (int i = 0; i < grupo->total && i < 5; ++i) UVRIA_DESLOCA_12(grupo->lista[i]);
        UVRIA_DESLOCA_12(grupo->cpu);
        UVRIA_DESLOCA_12(jogo->times[t].elenco);
        UVRIA_DESLOCA_12(jogo->times[t].ponteiro_10f0);
        UVRIA_DESLOCA_12(jogo->oficiais[t]);
        for (int i = 0; i < 4; ++i) UVRIA_DESLOCA_12(jogo->extras[t][i]);
    }
    for (int i = 0; i < 6; ++i) UVRIA_DESLOCA_12(jogo->controles[i].jogador);
    UVRIA_DESLOCA_12(jogo->arbitro);
    UVRIA_DESLOCA_12(jogo->local);
    UVRIA_DESLOCA_12(jogo->dono_bola);
}

/* _Z20CM_SetSaveMatchStatev @003192bc
 * Trecho morto: cBall nunca é o mesmo objeto que a bola guardada, então a cópia para si mesma (0x319400..0x319464) não acontece.
 * O deslocamento é o endereço de tGame, que muda de uma máquina para outra: por isso ele fica fora da comparação.
*/
void uvria_CM_SetSaveMatchState(void)
{
    uvria_PartidaSalva_12 *salva = &uvria_CM_tSaveMatchStatus;
    uvria_NIS_Kill();
    if ((uvria_FE_eMode >= 3 && uvria_FE_eMode <= 5) || uvria_FE_eMode == 12) {
        salva->modo = uvria_CSeason_GetIsManagerMode() ? 2 : 3;
        salva->vaga = uvria_CSeason_GetSaveSlot();
    } else {
        salva->modo = uvria_FE_eMode == 2 ? 1 : 0;
        salva->vaga = 0;
    }
    salva->banco = uvria_CDataBase_ms_pInstance->numero;
    salva->bytes_jogo = UVRIA_BYTES_JOGO_SALVO_12;
    __builtin_memcpy(&salva->preparo, &uvria_CMatchSetup_ms_tInfo, UVRIA_BYTES_PREPARO_12);
    salva->tecnicos[0] = *uvria_CTeam_GetTeamMan(&uvria_tGame.times[0]);
    salva->tecnicos[1] = *uvria_CTeam_GetTeamMan(&uvria_tGame.times[1]);
    uvria_TGame_atribui(&salva->jogo, &uvria_tGame);
    salva->bola = uvria_cBall;
    salva->trajetoria = uvria_cBallProj;
    salva->numeros = uvria_STAT_tData;
    salva->numeros_times = uvria_STAT_tTeamStats;
    salva->numeros_atletas = uvria_STAT_tPlayerStats;
    uvria_CM_ApplyGamePtrOffset(&salva->jogo, -(intptr_t)&uvria_tGame);
}

/* Limpa os dois pares de técnicos guardados: são ponteiros de outra execução do jogo. */
static void restaura_preparo(uvria_PartidaSalva_12 *salva)
{
    for (int i = 0; i < 2; ++i) {
        salva->preparo.tecnicos_antes[i] = 0;
        salva->preparo.tecnicos_no_jogo[i] = 0;
    }
    const int casa = salva->jogo.vez & 1, fora = casa ^ 1;
    __builtin_memcpy(&uvria_CMatchSetup_ms_tInfo, &salva->preparo, UVRIA_BYTES_PREPARO_12);
    uvria_CMatchSetup_SetResumed(true);
    uvria_CMatchSetup_SetMatchTeams(salva->jogo.times[casa].id, salva->jogo.times[fora].id, &salva->tecnicos[casa], &salva->tecnicos[fora], true, false, 0);
    uvria_CMatchSetup_SetInGameTeamManagement();
}

static bool le_partida_salva(void)
{
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("DOCS:CurrentMatch.dat", "rb", 0);
    uvria_SYSCORE_SetGameDirectory(0);
    if (!arquivo) return false;
    int64_t lidos = 0;
    if (arquivo->vt->aberto(arquivo)) lidos = arquivo->vt->Read(arquivo, &uvria_CM_tSaveMatchStatus, sizeof uvria_CM_tSaveMatchStatus);
    arquivo->vt->destroi_e_apaga(arquivo);
    return lidos == sizeof uvria_CM_tSaveMatchStatus;
}

/* _Z24CM_LoadCurrentMatchStateb @0031a760 : guarda: a original pede 1024 bytes além do fim da área de destino
 * Trecho morto: a cópia da bola guardada para si mesma (0x31a910..0x31a978) não acontece.
*/
bool uvria_CM_LoadCurrentMatchState(bool so_confere)
{
    uvria_PartidaSalva_12 *salva = &uvria_CM_tSaveMatchStatus;
    if (!le_partida_salva()) return false;
    const bool valida = uvria_CM_MatchStateIsValid();
    if (so_confere || !valida) return valida;
    restaura_preparo(salva);
    uvria_CM_ApplyGamePtrOffset(&salva->jogo, (intptr_t)&uvria_tGame);
    uvria_TGame_atribui(&uvria_tGame, &salva->jogo);
    uvria_cBall = salva->bola;
    uvria_cBallProj = salva->trajetoria;
    uvria_STAT_tData = salva->numeros;
    uvria_STAT_tTeamStats = salva->numeros_times;
    uvria_STAT_tPlayerStats = salva->numeros_atletas;
    uvria_tGame.inverte_uniforme = 0;
    uvria_SYSCORE_SetGameDirectory(0);
    return true;
}
