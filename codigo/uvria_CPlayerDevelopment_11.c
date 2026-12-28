/* Evolução dos jogadores: o que cada um ganhou nos treinos da carreira. */
#include "uvria_CDataBase_16.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSFileSystem.h"
#include "uvria_Contratados_11.h"

enum { ATRIBUTOS = 14, ATRIBUTOS_DE_LINHA = 11, GANHO_MAXIMO = 20, VERSAO = 0x82a, TIPOS_DE_TREINO = 5, NOTAS = 6 };
enum { PRIMEIRO_DE_GOLEIRO = 11, TREINO_LIVRE = 0, TREINO_DE_GOLEIRO = 5, LINHAS_DO_TIME = 20, TENTATIVAS = 500 };
enum { UM_JOGADOR = 0, EQUIPE = 1 };                        /* ms_eMode */
enum { EVENTO_TREINO = 0x4d, EVENTO_PRIMEIRO_TREINO = 0x5f };
enum { MODO_CARREIRA = 3, MODO_TREINO = 0xb };              /* FE_eMode */

/* Ganhos: 0 força, 1 fôlego, 2 velocidade, 3 aceleração, 4 domínio, 5 passe, 6 cruzamento, 7 chute, 8 cabeceio, 9 desarme,
 * 10 bola parada, 11 defesa, 12 mãos, 13 presença. Vai assim para o arquivo da carreira. */
typedef struct { int32_t id; uint8_t ganhos[ATRIBUTOS], sobra[2]; } uvria_Treino_11;            /* TPlayerStatDeltas */
UVRIA_TAMANHO_FIXO(uvria_Treino_11, 0x14);
typedef struct { int32_t id; uint8_t notas[NOTAS], sobra[2]; } uvria_NotasTreino_11;
UVRIA_TAMANHO_FIXO(uvria_NotasTreino_11, 0xc);
typedef struct { int32_t total; uvria_Treino_11 *linhas; uvria_NotasTreino_11 *notas; } uvria_ResultadoTreino_11;
typedef int32_t (*uvria_NotaDoJogador_11)(const uvria_Ficha_16 *);
typedef struct { int32_t indices[ATRIBUTOS]; } uvria_OrdemTreino_11;        /* o elenco usa quantos precisar */

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(sprintf) extern int sprintf(char *destino, const char *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z12XSYS_RandomFf) extern float uvria_XSYS_RandomF(float limite);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6GetIntEv) extern int32_t uvria_CXGSRandomNumberGenerator_GetInt(void *este);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v, float a, float b, float inicio, float fim);
UVRIA_JOGO(_Z28XMATH_CreateRandomIndexArrayPii) extern void uvria_XMATH_CreateRandomIndexArray(uvria_OrdemTreino_11 *ordem, int32_t total);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(g_pPlayerSimpleRatingFuncs) extern uvria_NotaDoJogador_11 uvria_g_pPlayerSimpleRatingFuncs[NOTAS];
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *saida, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_Elenco_16 *uvria_CDataBase_GetTeamLink(int32_t time, uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *raiz);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(PD_sFlurryStrings) extern const uvria_letra *uvria_PD_sFlurryStrings[TIPOS_DE_TREINO + 1];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN10CMyProfile22IncNumTrainingSessionsEv) extern void uvria_CMyProfile_IncNumTrainingSessions(uvria_CMyProfile *este);
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_ZN22CFESCoachingSelectType22ms_bAskToRenewContractE) extern bool uvria_CFESCoachingSelectType_ms_bAskToRenewContract;
UVRIA_JOGO(_ZN12CCompCoaches16GetSelectedCoachEv) extern uvria_Treinador_11 *uvria_CCompCoaches_GetSelectedCoach(const uvria_CCompCoaches *este);
UVRIA_JOGO(_ZN12CCompCoaches27GetCoachRenewalPriceCreditsEP10TCoachInfo) extern int32_t uvria_CCompCoaches_GetCoachRenewalPriceCredits(const uvria_Treinador_11 *treinador);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern uvria_CCompCoaches *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN7CSeason18RenewCoachContractEP10TCoachInfo) extern void uvria_CSeason_RenewCoachContract(void *treinador);
UVRIA_JOGO(_ZN7CSeason9FireCoachEP10TCoachInfo) extern void uvria_CSeason_FireCoach(void *treinador);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo23IncTeamTrainingSessionsEv) extern void uvria_CSeasonMonthlyInfo_IncTeamTrainingSessions(void *este);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo29IncIndividualTrainingSessionsEv) extern void uvria_CSeasonMonthlyInfo_IncIndividualTrainingSessions(void *este);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);

UVRIA_JOGO(_ZN18CPlayerDevelopment16ms_eTrainingTypeE) extern int32_t uvria_CPlayerDevelopment_ms_eTrainingType;
UVRIA_JOGO(_ZN18CPlayerDevelopment22ms_iIndividualPlayerIDE) extern int32_t uvria_CPlayerDevelopment_ms_iIndividualPlayerID;       /* -1 = equipe */
UVRIA_JOGO(_ZN18CPlayerDevelopment20ms_pPlayerStatDeltasE) extern uvria_Treino_11 *uvria_CPlayerDevelopment_ms_pPlayerStatDeltas;
UVRIA_JOGO(_ZN18CPlayerDevelopment15ms_iPlayerCountE) extern int32_t uvria_CPlayerDevelopment_ms_iPlayerCount;
UVRIA_JOGO(_ZN18CPlayerDevelopment8ms_eSlotE) extern int32_t uvria_CPlayerDevelopment_ms_eSlot;
UVRIA_JOGO(_ZN18CPlayerDevelopment11ms_iVersionE) extern int32_t uvria_CPlayerDevelopment_ms_iVersion;
UVRIA_JOGO(_ZN18CPlayerDevelopment8ms_eModeE) extern int32_t uvria_CPlayerDevelopment_ms_eMode;
UVRIA_JOGO(_ZN18CPlayerDevelopment20ms_tStatsResultsInfoE) extern uvria_ResultadoTreino_11 uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
UVRIA_JOGO(dado_00716218) extern char uvria_CPlayerDevelopment_nome[0x100];

bool uvria_CPlayerDevelopment_StatMaxed(const uvria_Treino_11 *jogador, int32_t qual, int32_t *total);
bool uvria_CPlayerDevelopment_RenewContractCallback(int32_t escolha, void *treinador);
bool uvria_CPlayerDevelopment_NoImprovementsCallback(int32_t escolha, void *dados);
bool uvria_CPlayerDevelopment_ApplyTraining(int32_t treino);
void uvria_CPlayerDevelopment_Save(const char *nome);
bool uvria_CPlayerDevelopment_ApplyTeamTraining(const uvria_Treinador_11 *treinador, uint32_t treino);
bool uvria_CPlayerDevelopment_ApplyIndividualTraining(const uvria_Treinador_11 *treinador, uint32_t treino);

/* O que cada tipo de treino melhora: velocidade, passe, ataque, defesa e goleiro. */
static const uint8_t treinados[TIPOS_DE_TREINO][3] = { { 2, 3, 1 }, { 6, 5, 10 }, { 7, 4, 8 }, { 0, 9, 8 }, { 11, 12, 13 } };

static inline int32_t menor(int32_t a, int32_t b) { return a < b ? a : b; }

/* _ZN18CPlayerDevelopment15SetTrainingTypeE22EPlayerDevTrainingTypei @001b9200 */
void uvria_CPlayerDevelopment_SetTrainingType(int32_t treino, int32_t jogador)
{
    uvria_CPlayerDevelopment_ms_eTrainingType = treino;
    uvria_CPlayerDevelopment_ms_iIndividualPlayerID = jogador;
}

static const char *nome_do_arquivo(int32_t vaga)
{
    sprintf(uvria_CPlayerDevelopment_nome, "DOCS:playerdevelopment%i.dat", vaga);
    return uvria_CPlayerDevelopment_nome;
}

/* _ZN18CPlayerDevelopment11GetFileNameE9ESaveSlot @001b90e0 */
const char *uvria_CPlayerDevelopment_GetFileName(int32_t vaga) { return nome_do_arquivo(vaga); }

/* _ZN18CPlayerDevelopment8ShutdownEv @001b9098 */
void uvria_CPlayerDevelopment_Shutdown(void)
{
    if (!uvria_CPlayerDevelopment_ms_pPlayerStatDeltas) return;
    uvria_apaga_vetor(uvria_CPlayerDevelopment_ms_pPlayerStatDeltas);
    uvria_CPlayerDevelopment_ms_pPlayerStatDeltas = NULL;
}

static void solta_resultado(void)
{
    uvria_ResultadoTreino_11 *r = &uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
    if (r->linhas) { uvria_apaga_vetor(r->linhas); r->linhas = NULL; }
    if (r->notas) { uvria_apaga_vetor(r->notas); r->notas = NULL; }
}

/* _ZN18CPlayerDevelopment15FreeResultsInfoEv @001b98a0 */
void uvria_CPlayerDevelopment_FreeResultsInfo(void) { solta_resultado(); }

static uvria_Treino_11 *procura(int32_t id)
{
    uvria_Treino_11 *lista = uvria_CPlayerDevelopment_ms_pPlayerStatDeltas;
    if (lista)
        for (int32_t i = 0; i < uvria_CPlayerDevelopment_ms_iPlayerCount; i++)
            if (lista[i].id == id) return &lista[i];
    return NULL;
}

/* _ZN18CPlayerDevelopment15GetPlayerDeltasEi @001ba13c
*/
uvria_Treino_11 *uvria_CPlayerDevelopment_GetPlayerDeltas(int32_t jogador) { return procura(jogador); }

/* _ZN18CPlayerDevelopment6DeleteE9ESaveSlot @001b911c */
void uvria_CPlayerDevelopment_Delete(int32_t vaga)
{
    char nome[0x100];
    strcpy(nome, nome_do_arquivo(vaga));
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if (docs) docs->vt->Delete(docs, nome);
}

/* _ZN18CPlayerDevelopment11GetNumStatsEP17TPlayerStatDeltas @001bd718 */
int32_t uvria_CPlayerDevelopment_GetNumStats(const uvria_Treino_11 *jogador)
{
    int32_t soma = 0;
    for (int32_t i = 0; i < ATRIBUTOS; i++) soma += jogador->ganhos[i];
    return soma;
}

static int32_t valor_gravado(const uvria_FichaGravada_16 *f, int32_t qual)
{
    switch (qual) {
    case 0: return f->forca;
    case 1: return f->folego;
    case 2: return f->velocidade;
    case 3: return f->aceleracao;
    case 4: return f->dominio;
    case 5: return f->passe;
    case 6: return f->cruzamento;
    case 7: return f->chute;
    case 8: return f->cabeceio;
    case 9: return f->desarme;
    case 10: return f->bola_parada;
    case 11: return f->defesa;
    case 12: return f->maos;
    default: return f->presenca;
    }
}

/* _ZN18CPlayerDevelopment9StatMaxedEP17TPlayerStatDeltasiRi @001ba2c4 : guarda: atributo que não existe não está no máximo (a original lê fora da lista)
*/
bool uvria_CPlayerDevelopment_StatMaxed(const uvria_Treino_11 *jogador, int32_t qual, int32_t *total)
{
    uvria_Ficha_16 ficha;
    uvria_FichaGravada_16 gravada;
    if (qual < 0 || qual >= ATRIBUTOS) return false;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador->id, -2, false, &gravada, -1)) return false;
    int32_t ganho = jogador->ganhos[qual];
    *total = menor(100, ganho + valor_gravado(&gravada, qual));
    return ganho >= GANHO_MAXIMO || *total >= 100;
}

/* _ZN18CPlayerDevelopment18TrainingStatsMaxedEP17TPlayerStatDeltas @001ba558 : guarda: sem um dos cinco treinos, não
*/
bool uvria_CPlayerDevelopment_TrainingStatsMaxed(const uvria_Treino_11 *jogador)
{
    int32_t treino = uvria_CPlayerDevelopment_ms_eTrainingType, total;
    if (treino < 1 || treino > TIPOS_DE_TREINO) return false;
    for (int32_t i = 0; i < 3; i++)
        if (!uvria_CPlayerDevelopment_StatMaxed(jogador, treinados[treino - 1][i], &total)) return false;
    return true;
}

/* _ZN18CPlayerDevelopment23GetRandomIndividualStatEP17TPlayerStatDeltas @001ba6ec : quanto mais falta para 100, maior a chance. guarda: com tudo no máximo, -1 (a original não sai do laço)
*/
int32_t uvria_CPlayerDevelopment_GetRandomIndividualStat(const uvria_Treino_11 *jogador)
{
    int32_t treino = uvria_CPlayerDevelopment_ms_eTrainingType, soma = 0, ate[3];
    bool cheio[3];
    if (treino < 1 || treino > TIPOS_DE_TREINO) return -1;
    const uint8_t *quais = treinados[treino - 1];
    for (int32_t i = 0; i < 3; i++) {
        int32_t total = 0;
        cheio[i] = uvria_CPlayerDevelopment_StatMaxed(jogador, quais[i], &total);
        soma += (100 - total) * (100 - total);
        ate[i] = soma;
    }
    if (cheio[0] && cheio[1] && cheio[2]) return -1;
    for (;;) {
        int32_t sorte = uvria_XSYS_Random(soma), i = sorte <= ate[0] ? 0 : sorte <= ate[1] ? 1 : 2;
        if (!cheio[i]) return quais[i];
    }
}

/* _ZN18CPlayerDevelopment22TrainingSelectCallbackEiPv @001b9230
*/
bool uvria_CPlayerDevelopment_TrainingSelectCallback(int32_t escolha, void *dados)
{
    (void)dados;
    if (escolha != 0) return false;
    bool melhorou = uvria_CPlayerDevelopment_ApplyTraining(uvria_CPlayerDevelopment_ms_eTrainingType);
    uvria_CSeason_Save(false, NULL);
    if (melhorou) {
        uvria_FE_eMode = MODO_TREINO;
        uvria_FE_iFlowStep = 0;
        uvria_FE_FlowForward();
        return false;
    }
    uvria_letra texto[0x100];
    (void)uvria_CCompCoaches_GetSelectedCoach(uvria_CSeason_GetCoaches());
    const uvria_letra *primeira = uvria_FTSstring(0xa4e), *segunda = uvria_FTSstring(0xa54);
    uvria_xsprintf_c(texto, "%s\n\n%s", primeira, segunda);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x93b), texto, 0, NULL, 0, 0x80, false);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CPlayerDevelopment_NoImprovementsCallback, NULL, 0, uvria_FTSstring(0x8bd), texto, 1, NULL, 0, 0x80, false);
    return false;
}

/* _ZN18CPlayerDevelopment16PlayerUpgradableEii @001ba80c : setor 0 = goleiro
*/
bool uvria_CPlayerDevelopment_PlayerUpgradable(int32_t jogador, int32_t setor)
{
    const uvria_Treino_11 *t = procura(jogador);
    if (!t) return true;
    int32_t i = setor == 0 ? PRIMEIRO_DE_GOLEIRO : 0, fim = setor == 0 ? ATRIBUTOS : ATRIBUTOS_DE_LINHA;
    for (; i < fim; i++)
        if (t->ganhos[i] < GANHO_MAXIMO) return true;
    return false;
}

/* _ZN18CPlayerDevelopment22NoImprovementsCallbackEiPv @001b94f0
*/
bool uvria_CPlayerDevelopment_NoImprovementsCallback(int32_t escolha, void *dados)
{
    (void)escolha; (void)dados;
    uvria_Treinador_11 *treinador = uvria_CCompCoaches_GetSelectedCoach(uvria_CSeason_GetCoaches());
    if (treinador->contrato) {
        solta_resultado();
        uvria_FE_eMode = MODO_TREINO;
        uvria_FE_iFlowStep = 1;
        uvria_FE_FlowForward();
        return true;
    }
    uvria_letra texto[0x100];
    const uvria_letra *formato = uvria_FTSstring(0x899);
    int32_t preco = uvria_CCompCoaches_GetCoachRenewalPriceCredits(treinador), treinos = uvria_CConfig_GetVar(0x9b);
    uvria_xsprintf(texto, formato, treinador->nome, preco, treinos);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CPlayerDevelopment_RenewContractCallback, treinador, 1, uvria_FTSstring(0x7dd), texto, 0, NULL, 0, 0x80, false);
    return true;
}

/* _ZN18CPlayerDevelopment13ApplyTrainingE22EPlayerDevTrainingType @001b9378 : o sorteio sai igual para a mesma semana
*/
bool uvria_CPlayerDevelopment_ApplyTraining(int32_t treino)
{
    int32_t semente = uvria_XSYS_RandomGetSeed(), temporada = uvria_CSeason_GetSeasonCount();
    uvria_XSYS_RandomSetSeed((int32_t)((uint32_t)uvria_CSeason_GetCurrentTurn() + (uint32_t)temporada));
    uvria_Treinador_11 *treinador = uvria_CCompCoaches_GetSelectedCoach(uvria_CSeason_GetCoaches());
    bool melhorou;
    if (uvria_CPlayerDevelopment_ms_iIndividualPlayerID == -1) {
        melhorou = uvria_CPlayerDevelopment_ApplyTeamTraining(treinador, (uint32_t)treino);
        uvria_CSeasonMonthlyInfo_IncTeamTrainingSessions(uvria_CSeason_GetMonthlyInfo());
    } else {
        melhorou = uvria_CPlayerDevelopment_ApplyIndividualTraining(treinador, (uint32_t)treino);
        uvria_CSeasonMonthlyInfo_IncIndividualTrainingSessions(uvria_CSeason_GetMonthlyInfo());
    }
    uvria_CMyProfile_IncNumTrainingSessions(&uvria_MP_cMyProfile);
    if (!uvria_MP_cMyProfile.treino_avisado) {
        uvria_letra texto[0x100];
        temporada = uvria_CSeason_GetSeasonCount();
        int32_t rodada = uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(0));
        uvria_xsprintf_c(texto, "Season %i, Domestic Week %i", temporada + 1, rodada);
        uvria_FootballAnalytics_LogEvent_valor(EVENTO_PRIMEIRO_TREINO, false, texto, uvria_aEvents[EVENTO_PRIMEIRO_TREINO]);
        uvria_MP_cMyProfile.treino_avisado = true;
    }
    treinador->contrato--;
    treinador->ja_treinou = true;
    uvria_CPlayerDevelopment_ms_eMode = -1;
    uvria_CPlayerDevelopment_Save(NULL);
    uvria_XSYS_RandomSetSeed(semente);
    return melhorou;
}

/* _ZN18CPlayerDevelopment9NewPlayerEi @001b9f98
*/
void uvria_CPlayerDevelopment_NewPlayer(int32_t jogador)
{
    uvria_Ficha_16 ficha;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador, -2, false, NULL, -1)) return;
    uvria_Treino_11 *antiga = uvria_CPlayerDevelopment_ms_pPlayerStatDeltas;
    int32_t quantos = antiga ? uvria_CPlayerDevelopment_ms_iPlayerCount : 0;
    uvria_Treino_11 *lista = uvria_novo_vetor((uint32_t)(quantos + 1) * (uint32_t)sizeof *lista, 0, 0);
    if (antiga) memcpy(lista, antiga, (size_t)quantos * sizeof *lista);
    lista[quantos] = (uvria_Treino_11){ .id = jogador };
    uvria_CPlayerDevelopment_ms_iPlayerCount = quantos + 1;
    if (antiga) uvria_apaga_vetor(antiga);
    uvria_CPlayerDevelopment_ms_pPlayerStatDeltas = lista;
}

/* _ZN18CPlayerDevelopment4SaveEPKc @001b9920 : guarda: sem conseguir abrir o arquivo, não grava (a original quebra)
*/
void uvria_CPlayerDevelopment_Save(const char *nome)
{
    char arquivo[0x100];
    strcpy(arquivo, nome_do_arquivo(uvria_CPlayerDevelopment_ms_eSlot));
    if (nome) strcpy(arquivo, nome);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(arquivo, "wb", 0);
    if (!f) return;
    if (!f->vt->aberto(f)) { f->vt->destroi_e_apaga(f); return; }
    uvria_CPlayerDevelopment_ms_iVersion = VERSAO;
    f->vt->Write(f, &uvria_CPlayerDevelopment_ms_iVersion, 4);
    f->vt->Write(f, &uvria_CPlayerDevelopment_ms_iPlayerCount, 4);
    if (uvria_CPlayerDevelopment_ms_pPlayerStatDeltas)
        for (int32_t i = 0; i < uvria_CPlayerDevelopment_ms_iPlayerCount; i++)
            f->vt->Write(f, &uvria_CPlayerDevelopment_ms_pPlayerStatDeltas[i], sizeof(uvria_Treino_11));
    f->vt->destroi_e_apaga(f);
}

/* _ZN18CPlayerDevelopment21RenewContractCallbackEiPv @001b9660
*/
bool uvria_CPlayerDevelopment_RenewContractCallback(int32_t escolha, void *treinador)
{
    if (escolha == 0) {
        int32_t preco = uvria_CCompCoaches_GetCoachRenewalPriceCredits(treinador);
        if (uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) < preco) {
            uvria_CFESCoachingSelectType_ms_bAskToRenewContract = true;
            uvria_CREDITS_ePurchaseTrigger = 3;
            const uvria_letra *titulo = uvria_FTSstring(0x5d), *texto = uvria_FTSstring(0x63d);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, texto, 0, NULL, 0, 0x80, false);
            return false;
        }
        uvria_CREDITS_eSpendTrigger = 3;
        uvria_CCredits_SubtractCredits(preco);
        uvria_CSeason_RenewCoachContract(treinador);
    } else uvria_CSeason_FireCoach(treinador);
    uvria_FE_eMode = MODO_CARREIRA;
    uvria_FE_iFlowStep = 3;
    solta_resultado();
    uvria_FE_FlowForward();
    return escolha == 0;
}

static uvria_Treino_11 *procura_ou_cria(int32_t id);

/* _ZN18CPlayerDevelopment25PointsLeftForTrainingTypeEi22EPlayerDevTrainingTypei @001b9b0c : guarda: no treino livre, jogador que não existe tem 0 (a original quebra)
*/
int32_t uvria_CPlayerDevelopment_PointsLeftForTrainingType(int32_t jogador, int32_t tipo, int32_t setor)
{
    const uvria_Treino_11 *t = procura_ou_cria(jogador);
    int32_t total;
    if (tipo == TREINO_LIVRE) {
        int32_t quantos = setor == 0 ? ATRIBUTOS : ATRIBUTOS_DE_LINHA, soma = 0;
        if (!t) return 0;
        for (int32_t i = 0; i < quantos; i++) soma += t->ganhos[i];
        for (int32_t i = 0; i < quantos; i++)
            if (!uvria_CPlayerDevelopment_StatMaxed(t, i, &total)) return quantos * GANHO_MAXIMO - soma;
        return 0;
    }
    if (!t) return 3 * GANHO_MAXIMO;
    if (setor != 0 && uvria_CPlayerDevelopment_ms_eMode == EQUIPE) return 0;
    if (tipo < 0 || tipo > TIPOS_DE_TREINO) return 0;
    int32_t falta = 0;
    for (int32_t i = 0; i < 3; i++) {
        int32_t qual = treinados[tipo - 1][i];
        total = 0;
        uvria_CPlayerDevelopment_StatMaxed(t, qual, &total);
        falta += menor(GANHO_MAXIMO - t->ganhos[qual], 100 - total);
    }
    return falta;
}

/* _ZN18CPlayerDevelopment10InitializeE9ESaveSlotb @001b8bc0 : guarda: sem arquivo não lê, e quantidade negativa vira lista vazia
*/
void uvria_CPlayerDevelopment_Initialize(int32_t vaga, bool de_novo)
{
    char nome[0x100];
    if (uvria_CPlayerDevelopment_ms_eSlot == vaga && !de_novo) return;
    uvria_CPlayerDevelopment_ms_eSlot = vaga;
    uvria_CPlayerDevelopment_Shutdown();
    strcpy(nome, nome_do_arquivo(vaga));
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!f) return;
    if (!f->vt->aberto(f)) {
        int32_t nenhum = 0;
        f->vt->destroi_e_apaga(f);
        f = uvria_CXGSFileSystem_fopen(nome, "wb", 0);
        if (!f || !f->vt->aberto(f)) return;
        uvria_CPlayerDevelopment_ms_iVersion = VERSAO;
        f->vt->Write(f, &uvria_CPlayerDevelopment_ms_iVersion, 4);
        f->vt->Write(f, &nenhum, 4);
        f->vt->destroi_e_apaga(f);
        return;
    }
    f->vt->Read(f, &uvria_CPlayerDevelopment_ms_iVersion, 4);
    f->vt->Read(f, &uvria_CPlayerDevelopment_ms_iPlayerCount, 4);
    int32_t quantos = uvria_CPlayerDevelopment_ms_iPlayerCount;
    if (quantos <= 0 || (uint32_t)quantos > INT32_MAX / sizeof(uvria_Treino_11)) {
        uvria_CPlayerDevelopment_ms_iPlayerCount = 0;
        uvria_CPlayerDevelopment_ms_pPlayerStatDeltas = NULL;
    } else {
        uvria_Treino_11 *lista = uvria_novo_vetor((uint32_t)quantos * (uint32_t)sizeof *lista, 0, 0);
        uvria_CPlayerDevelopment_ms_pPlayerStatDeltas = lista;
        for (int32_t i = 0; i < quantos; i++) f->vt->Read(f, &lista[i], sizeof *lista);
        for (int32_t i = 0; i < quantos; i++)
            for (int32_t j = 0; j < ATRIBUTOS; j++)
                if (lista[i].ganhos[j] > GANHO_MAXIMO) lista[i].ganhos[j] = GANHO_MAXIMO;
    }
    f->vt->destroi_e_apaga(f);
}

static uvria_Treino_11 *procura_ou_cria(int32_t id)
{
    uvria_Treino_11 *t = procura(id);
    if (t) return t;
    uvria_CPlayerDevelopment_NewPlayer(id);
    return procura(id);
}

/* Quem já é bom evolui menos: até a nota 70 sempre, na 99 nunca. */
static bool deu_certo(int32_t id)
{
    uvria_Ficha_16 ficha;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1)) return false;
    float chance = uvria_XMATH_InterpolateClampFloat((float)uvria_PU_GetPlayerRating_id(id), 70.0f, 99.0f, 1.0f, 0.0f);
    chance *= chance;
    return uvria_XSYS_RandomF(1.0f) < chance;
}

/* Sorteia um atributo de linha que ainda pode subir; -1 se não houver. */
static int32_t sorteia_atributo(const uvria_Treino_11 *t)
{
    uvria_OrdemTreino_11 ordem;
    int32_t total;
    uvria_XMATH_CreateRandomIndexArray(&ordem, ATRIBUTOS);
    for (int32_t i = 0; i < ATRIBUTOS; i++) {
        int32_t qual = ordem.indices[i];
        bool cheio = uvria_CPlayerDevelopment_StatMaxed(t, qual, &total);
        if (qual >= 0 && qual < ATRIBUTOS_DE_LINHA && t->ganhos[qual] != GANHO_MAXIMO && !cheio) return qual;
    }
    return -1;
}

static bool tudo_no_maximo(const uvria_Treino_11 *t, int32_t quantos)
{
    int32_t total;
    for (int32_t i = 0; i < quantos; i++)
        if (!uvria_CPlayerDevelopment_StatMaxed(t, i, &total)) return false;
    return true;
}

static void tira_notas(uvria_NotasTreino_11 *n, const uvria_Ficha_16 *ficha)
{
    for (int32_t i = 0; i < NOTAS; i++) n->notas[i] = (uint8_t)uvria_g_pPlayerSimpleRatingFuncs[i](ficha);
}

/* As notas de antes viram o quanto cada uma mudou. */
static void compara_notas(uvria_NotasTreino_11 *n, int32_t id)
{
    uvria_Ficha_16 ficha;
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1)) return;
    for (int32_t i = 0; i < NOTAS; i++) n->notas[i] = (uint8_t)(uvria_g_pPlayerSimpleRatingFuncs[i](&ficha) - n->notas[i]);
}

static void avisa_treino(const char *formato)
{
    uvria_letra texto[0x40];
    uvria_xsprintf_c(texto, formato, uvria_PD_sFlurryStrings[uvria_CPlayerDevelopment_ms_eTrainingType]);
    uvria_FootballAnalytics_LogEvent_valor(EVENTO_TREINO, false, texto, uvria_aEvents[EVENTO_TREINO]);
}

/* Treino livre de um jogador só: qualquer atributo, um ponto de cada vez. */
static bool treino_livre(uvria_Treino_11 *t, uvria_Treino_11 *linha, int32_t id, bool goleiro, int32_t pontos)
{
    int32_t dados = 0;
    bool melhorou = false;
    if (goleiro)
        for (int32_t i = PRIMEIRO_DE_GOLEIRO; i < ATRIBUTOS; i++) {
            int32_t total = 0;
            if (!deu_certo(id)) continue;
            uvria_CPlayerDevelopment_StatMaxed(t, i, &total);
            int32_t ganho = menor(GANHO_MAXIMO - t->ganhos[i], 100 - total);
            if (ganho < 1) continue;
            ganho = menor(menor(ganho, 2), pontos - dados);
            t->ganhos[i] = (uint8_t)(t->ganhos[i] + ganho);
            linha->ganhos[i] = (uint8_t)(linha->ganhos[i] + ganho);
            dados += ganho;
        }
    for (int32_t i = dados; i < pontos; i++) {
        if (!deu_certo(id)) continue;
        if (!goleiro && tudo_no_maximo(t, ATRIBUTOS_DE_LINHA)) break;
        int32_t qual = sorteia_atributo(t);
        if (qual < 0) continue;
        t->ganhos[qual]++;
        linha->ganhos[qual]++;
        melhorou = true;
    }
    return melhorou;
}

/* _ZN18CPlayerDevelopment23ApplyIndividualTrainingEP10TCoachInfo22EPlayerDevTrainingType @001bc7d0 : Defeito original: no treino livre do goleiro, o que ele ganha em defesa, mãos e presença não conta como melhora. guarda: jogador ou treino que não existe não muda nada (a original quebra)
*/
bool uvria_CPlayerDevelopment_ApplyIndividualTraining(const uvria_Treinador_11 *treinador, uint32_t treino)
{
    uvria_ResultadoTreino_11 *r = &uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
    uvria_Ficha_16 ficha;
    uvria_FichaGravada_16 gravada = { 0 };
    int32_t pontos = treino <= TIPOS_DE_TREINO ? treinador->atributos[treino] : 0;
    r->total = 1;
    r->linhas = uvria_novo_vetor(sizeof *r->linhas, 0, 0);
    r->notas = uvria_novo_vetor(sizeof *r->notas, 0, 0);
    int32_t id = uvria_CPlayerDevelopment_ms_iIndividualPlayerID;
    if (uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, &gravada, -1)) {
        r->notas->id = id;
        tira_notas(r->notas, &ficha);
    }
    uvria_Treino_11 *linha = r->linhas, *t;
    *linha = (uvria_Treino_11){ .id = id };
    t = procura_ou_cria(id);
    if (!t || treino > TIPOS_DE_TREINO) return false;

    id = gravada.id;
    bool melhorou;
    if (treino == TREINO_LIVRE) melhorou = treino_livre(t, linha, id, gravada.posicao == 0, pontos);
    else {
        const uint8_t *quais = treinados[treino - 1];
        int32_t falta[3], chance[3], partes[3] = { 0, 0, 0 }, ganhos[3] = { 0, 0, 0 }, soma = 0;
        for (int32_t i = 0; i < 3; i++) {
            int32_t total = 0;
            uvria_CPlayerDevelopment_StatMaxed(t, quais[i], &total);
            chance[i] = 100 - total;
            falta[i] = menor(GANHO_MAXIMO - t->ganhos[quais[i]], chance[i]);
            soma += falta[i];
        }
        if (soma < pontos) {
            for (int32_t i = 0; i < 3; i++) partes[i] = menor(falta[i], soma);
        } else {
            uvria_XSYS_RandomSetSeed(uvria_CXGSRandomNumberGenerator_GetInt(uvria_CXGSRandom_s_pDefaultRNG));
            int32_t ate[3], limite = 0;
            for (int32_t i = 0; i < 3; i++) {
                if (falta[i] != 0) limite += chance[i] * chance[i];
                ate[i] = limite;
            }
            do {
                int32_t resta = pontos - partes[0] - partes[1] - partes[2], sorte = uvria_XSYS_Random(limite);
                int32_t i = sorte <= ate[0] ? 0 : sorte <= ate[1] ? 1 : 2;
                partes[i] += uvria_XSYS_Random(menor(falta[i], resta)) + 1;
            } while (partes[0] + partes[1] + partes[2] < pontos);
        }
        for (int32_t i = 0; i < 3; i++)
            for (int32_t j = 0; j < partes[i]; j++)
                if (deu_certo(id)) { t->ganhos[quais[i]]++; ganhos[i]++; }
        for (int32_t i = 0; i < 3; i++)
            if (t->ganhos[quais[i]] > GANHO_MAXIMO) t->ganhos[quais[i]] = GANHO_MAXIMO;
        for (int32_t i = 0; i < 3; i++) linha->ganhos[quais[i]] = (uint8_t)uvria_XMATH_Clamp(ganhos[i], 0, GANHO_MAXIMO);
        melhorou = ganhos[0] + ganhos[1] + ganhos[2] > 0;
    }
    compara_notas(r->notas, id);
    avisa_treino("Individual: %s");
    return melhorou;
}

/* Um ponto a mais em `qual`, sem passar do máximo. */
static void soma_ponto(uvria_Treino_11 *t, int32_t qual)
{
    int32_t ganho = t->ganhos[qual] + 1;
    t->ganhos[qual] = (uint8_t)menor(ganho & 0xff, GANHO_MAXIMO);
}

/* _ZN18CPlayerDevelopment17ApplyTeamTrainingEP10TCoachInfo22EPlayerDevTrainingType @001bbe80 : cada ponto do treinador vai para um jogador sorteado do time. Defeito original: se um jogador do time não existe no banco, sai sem soltar as três listas. guarda: sem atributo para subir, ninguém ganha o ponto (a original estraga o id do jogador), e o resultado para em 20 jogadores
*/
bool uvria_CPlayerDevelopment_ApplyTeamTraining(const uvria_Treinador_11 *treinador, uint32_t treino)
{
    int32_t pontos = treino <= TIPOS_DE_TREINO ? treinador->atributos[treino] : 0, quantos = 0, tentativas = 0;
    uvria_Treino_11 *linhas = uvria_novo_vetor(LINHAS_DO_TIME * sizeof *linhas, 0, 0);
    uvria_NotasTreino_11 *notas = uvria_novo_vetor(LINHAS_DO_TIME * sizeof *notas, 0, 0);
    memset(linhas, 0, LINHAS_DO_TIME * sizeof *linhas);
    memset(notas, 0, LINHAS_DO_TIME * sizeof *notas);
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(uvria_CSeason_GetUserTeamID(), NULL, 0);
    uvria_OrdemTreino_11 *ordem = uvria_novo_vetor((uint32_t)elenco->total * (uint32_t)sizeof ordem->indices[0], 0, 0);
    uvria_XMATH_CreateRandomIndexArray(ordem, elenco->total);
    bool usados[UVRIA_VAGAS_16] = { false };

    for (int32_t i = 0; i < pontos; i++) {
        uvria_Ficha_16 ficha = { 0 };
        int32_t id = 0;
        for (int32_t j = 0; j < elenco->total; j++) {
            uvria_FichaGravada_16 gravada;
            int32_t vaga = ordem->indices[j];
            id = elenco->ids[vaga];
            if (!uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, &gravada, -1)) return false;
            uint8_t posicao = (uint8_t)gravada.posicao;
            if (!uvria_CPlayerDevelopment_PlayerUpgradable(id, posicao) || usados[vaga]) continue;
            if (treino == TREINO_DE_GOLEIRO && posicao != 0) continue;
            usados[vaga] = true;
            break;
        }
        if (!deu_certo(id)) continue;
        uvria_Treino_11 *t = procura_ou_cria(id);
        if (!t) continue;
        bool cheio = uvria_CPlayerDevelopment_ms_eTrainingType != TREINO_LIVRE ? uvria_CPlayerDevelopment_TrainingStatsMaxed(t)
                                                                               : tudo_no_maximo(t, ficha.setor == 0 ? ATRIBUTOS : ATRIBUTOS_DE_LINHA);
        if (cheio) {                    /* este não tem mais o que ganhar: tenta outro */
            if (tentativas >= TENTATIVAS) break;
            tentativas++;
            i--;
            continue;
        }
        int32_t lugar = 0;
        while (lugar < quantos && linhas[lugar].id != id) lugar++;
        if (lugar == quantos) {
            if (quantos == LINHAS_DO_TIME) continue;
            notas[lugar].id = linhas[lugar].id = id;
            tira_notas(&notas[lugar], &ficha);
            quantos++;
        }
        int32_t qual = uvria_CPlayerDevelopment_ms_eTrainingType != TREINO_LIVRE ? uvria_CPlayerDevelopment_GetRandomIndividualStat(t) : sorteia_atributo(t);
        if (qual < 0) continue;
        soma_ponto(&linhas[lugar], qual);
        soma_ponto(t, qual);
    }
    if (ordem) uvria_apaga_vetor(ordem);
    for (int32_t i = 0; i < quantos; i++) compara_notas(&notas[i], notas[i].id);

    uvria_ResultadoTreino_11 *r = &uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
    r->total = quantos;
    r->linhas = uvria_novo_vetor(LINHAS_DO_TIME * sizeof *linhas, 0, 0);
    r->notas = uvria_novo_vetor(LINHAS_DO_TIME * sizeof *notas, 0, 0);
    memcpy(r->linhas, linhas, (size_t)quantos * sizeof *linhas);
    memcpy(r->notas, notas, (size_t)quantos * sizeof *notas);
    if (linhas) uvria_apaga_vetor(linhas);
    if (notas) uvria_apaga_vetor(notas);
    avisa_treino("Team: %s");
    return quantos > 0;
}
