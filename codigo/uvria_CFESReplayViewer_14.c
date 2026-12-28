/* Visualizador de replays: achar os arquivos, montar a lista, assistir e apagar. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable_14.h"
#include "uvria_CFEButton.h"
#include "uvria_CTeam.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMessageBox.h"

enum { UVRIA_EM_CAMPO = 11, UVRIA_NO_ELENCO = 32, UVRIA_SEM_TORNEIO = 0xff, UVRIA_DESAFIO = 0xfe, UVRIA_ALTURA_LINHA = 32 };
typedef struct {
    int32_t desconhecido_0, data;       /* 4: segundos desde 1970 */
    int32_t equipes[2];
    uvria_CTeam times[2];               /* 0x10 */
    uvria_TPlayerInfo jogadores[2][UVRIA_EM_CAMPO];         /* 0x2200 */
    uint8_t desconhecido_2bf8[0x2c50 - 0x2bf8];
    int32_t uniformes[2], gols[2];      /* 0x2c50 */
    uint8_t desconhecido_2c60[7];
    uint8_t clima, desconhecido_2c68, lado;                 /* 0x2c67 */
    uint8_t desconhecido_2c6a[7];
    bool enviado;                       /* 0x2c71; nome provável */
    uint8_t bola, desconhecido_2c73;
    uint8_t torneio, rodada, jogos, jogo;                   /* 0x2c74 */
    uint8_t desconhecido_2c78[12];
    uint32_t ambiente[0xfdc / 4];       /* 0x2c84: TEnvConfig */
    uvria_TMatchDateTime quando;        /* 0x3c60 */
    int32_t estadio;                    /* 0x3c78 */
} uvria_TReplayInfo_14;
UVRIA_LAYOUT32(uvria_TReplayInfo_14, jogadores, 0x2200);
UVRIA_LAYOUT32(uvria_TReplayInfo_14, uniformes, 0x2c50);
UVRIA_LAYOUT32(uvria_TReplayInfo_14, clima, 0x2c67);
UVRIA_LAYOUT32(uvria_TReplayInfo_14, enviado, 0x2c71);
UVRIA_LAYOUT32(uvria_TReplayInfo_14, ambiente, 0x2c84);
UVRIA_LAYOUT32(uvria_TReplayInfo_14, quando, 0x3c60);
UVRIA_TAMANHO32(uvria_TReplayInfo_14, 0x3c7c);
typedef struct { uvria_TReplayInfo_14 info; char nome[256]; } uvria_EntradaReplay_14;
UVRIA_TAMANHO32(uvria_EntradaReplay_14, 0x3d7c);
typedef struct {                        /* vetor de new[], com a contagem antes do primeiro */
    uint32_t tamanho, total;
    uvria_EntradaReplay_14 itens[2];
} uvria_ListaReplays_14;
UVRIA_LAYOUT32(uvria_ListaReplays_14, itens, 8);
typedef struct { uint32_t tamanho, total; uvria_EntradaReplay_14 itens[]; } uvria_NovosReplays_14;
typedef struct {
    uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(35)];
    uvria_TPlayerInfo elencos[2][UVRIA_NO_ELENCO];          /* 0x94 */
    uvria_TPlayerInfo avulsos[2];                           /* 0x1d94 */
    uint8_t desconhecido_1e7c[0x2840 - 0x1e7c];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
} uvria_TGame_visualizador_14;
UVRIA_LAYOUT32(uvria_TGame_visualizador_14, avulsos, 0x1d94);
UVRIA_LAYOUT32(uvria_TGame_visualizador_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_visualizador_14, lado, 0x8aab);
typedef struct {                        /* struct tm */
    int32_t segundo, minuto, hora, dia, mes, ano;
} uvria_Calendario_14;
typedef struct uvria_JNI_replays_14 uvria_JNI_replays_14;
typedef struct {
    void *funcoes_0[23];
    void (*DeleteLocalRef)(uvria_JNI_replays_14 *, void *);                             /* 0x5c */
    void *funcoes_60[89];
    void *(*GetStaticMethodID)(uvria_JNI_replays_14 *, void *, const char *, const char *);  /* 0x1c4 */
    void *funcoes_1c8[53];
    void *(*NewStringUTF)(uvria_JNI_replays_14 *, const char *);                        /* 0x29c */
    void *funcoes_2a0;
    const char *(*GetStringUTFChars)(uvria_JNI_replays_14 *, void *, uint8_t *);        /* 0x2a4 */
} uvria_JNI_replays_vt_14;
struct uvria_JNI_replays_14 { const uvria_JNI_replays_vt_14 *vt; };
UVRIA_LAYOUT32(uvria_JNI_replays_vt_14, GetStaticMethodID, 0x1c4);
UVRIA_LAYOUT32(uvria_JNI_replays_vt_14, GetStringUTFChars, 0x2a4);

UVRIA_JOGO(tGame) extern uvria_TGame_visualizador_14 uvria_tGame;
UVRIA_JOGO(MR_pCurReplayInfo) extern uvria_TReplayInfo_14 uvria_MR_pCurReplayInfo;
UVRIA_JOGO(_ZN16CFESReplayViewer13s_pReplayInfoE) extern uvria_EntradaReplay_14 *uvria_CFESReplayViewer_s_pReplayInfo;
UVRIA_JOGO(_ZN16CFESReplayViewer18ms_bReInitScrollerE) extern bool uvria_CFESReplayViewer_ms_bReInitScroller;
UVRIA_JOGO(_ZN16CFESReplayViewer15ms_pReplayTableE) extern uvria_CFETable_14 *uvria_CFESReplayViewer_ms_pReplayTable;
UVRIA_JOGO(_ZN16CFESReplayViewer16ms_pDeleteButtonE) extern uvria_CFEButton *uvria_CFESReplayViewer_ms_pDeleteButton;
UVRIA_JOGO(_ZN16CFESReplayViewer14ms_pViewButtonE) extern uvria_CFEButton *uvria_CFESReplayViewer_ms_pViewButton;
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNI_replays_14 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN7_JNIEnv19CallStaticIntMethodEP7_jclassP10_jmethodIDz) extern int32_t uvria__JNIEnv_CallStaticIntMethod(uvria_JNI_replays_14 *, void *, void *, ...);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_JNI_replays_14 *, void *, void *, ...);
UVRIA_JOGO(_Z16MR_GetReplayInfoP11TReplayInfoPc) extern void uvria_MR_GetReplayInfo(uvria_TReplayInfo_14 *info, char *nome);
UVRIA_JOGO(_ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri) extern void uvria_CMatchSetup_SetMatchEnvironment(const uvria_TMatchDateTime *data, const uint32_t *ambiente, int32_t clima, int32_t estadio);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_14 *uvria_CFETable_cria(uvria_CFETable_14 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_14 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_14 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, int32_t ancora, int32_t quebra, float escala, uint32_t cor, uint32_t cor_b, float margem);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable_14 *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, int32_t tipo, const char *imagem, int32_t time, float largura, float altura, int32_t cor);
UVRIA_JOGO(_ZN12CFETableCell8SetLabelEPKwbi) extern void uvria_CFETableCell_SetLabel(uvria_CFEComponent *este, const uvria_letra *texto, bool maiusculas, int32_t opcoes);
typedef struct { int32_t desconhecido_0, data; } uvria_Replay_ordem_14;
UVRIA_JOGO(_Z15QSortReplayInfoPKvS0_) extern int uvria_QSortReplayInfo(const uvria_Replay_ordem_14 *a, const uvria_Replay_ordem_14 *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(void *lista, uint32_t total, uint32_t tamanho, int (*compara)(const uvria_Replay_ordem_14 *, const uvria_Replay_ordem_14 *));
UVRIA_JOGO(localtime) extern uvria_Calendario_14 *uvria_localtime(const intptr_t *instante);
UVRIA_JOGO(_ZN16CFESReplayViewer30ReplayViewerCellDeleteCallbackEii) extern bool uvria_CFESReplayViewer_ReplayViewerCellDeleteCallback(int32_t coluna, int32_t linha);

UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* _ZN16CFESReplayViewer9FreeFilesEv @0023eb14
*/
void uvria_CFESReplayViewer_FreeFiles(void)
{
    if (!uvria_CFESReplayViewer_s_pReplayInfo) return;
    uvria_ListaReplays_14 *lista = UVRIA_DONO_DE(uvria_CFESReplayViewer_s_pReplayInfo, uvria_ListaReplays_14, itens);
    for (uint32_t i = lista->total; i > 0; --i) {
        uvria_CTeam_destroi(&lista->itens[i - 1].info.times[1]);
        uvria_CTeam_destroi(&lista->itens[i - 1].info.times[0]);
    }
    uvria_apaga_vetor(lista);
    uvria_CFESReplayViewer_s_pReplayInfo = NULL;
}

UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_CTeam *uvria_CTeam_cria(uvria_CTeam *este);
static void cria_times(uvria_TReplayInfo_14 *info)
{
    uvria_CTeam_cria(&info->times[0]);
    uvria_CTeam_cria(&info->times[1]);
}

static void destroi_times(uvria_TReplayInfo_14 *info)
{
    uvria_CTeam_destroi(&info->times[1]);
    uvria_CTeam_destroi(&info->times[0]);
}

/* Os times do replay entram na partida, cada um com os jogadores do seu lado. */
static void copia_times(const uvria_TReplayInfo_14 *info)
{
    int32_t lado = info->lado & 1;
    uvria_tGame.lado = (uint8_t)lado;
    uvria_tGame.times[0] = info->times[0];
    uvria_tGame.times[1] = info->times[1];
    for (int32_t t = 0; t < 2; ++t) memcpy(uvria_tGame.elencos[t], info->jogadores[t], sizeof info->jogadores[t]);
    uvria_tGame.times[lado].jogadores = uvria_tGame.elencos[0];
    uvria_tGame.times[lado ^ 1].jogadores = uvria_tGame.elencos[1];
    uvria_tGame.times[0].desconhecido_10f0 = &uvria_tGame.avulsos[0];
    uvria_tGame.times[1].desconhecido_10f0 = &uvria_tGame.avulsos[1];
}

UVRIA_JOGO(MR_sReplayName) extern char uvria_MR_sReplayName[256];
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_ZN11CMatchSetup13SetHalfLengthEi) extern void uvria_CMatchSetup_SetHalfLength(int32_t duracao);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchInitMatchCallBack(void (*fn)(void));
UVRIA_JOGO(_Z17MR_MatchStateInitv) extern void uvria_MR_MatchStateInit(void);
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*fim)(void));
UVRIA_JOGO(_ZN16CFESReplayViewer16EndMatchCallbackEv) extern void uvria_CFESReplayViewer_EndMatchCallback(void);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int a,int b,uvria_CTeamManagement *ta,uvria_CTeamManagement *tb,bool c,bool d,int e);
UVRIA_JOGO(_ZN11CMatchSetup12SetMatchKitsEii) extern void uvria_CMatchSetup_SetMatchKits(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int lado,uvria_TControlSettings *controle);
UVRIA_JOGO(_ZN11CMatchSetup7SetBallE5EBall) extern void uvria_CMatchSetup_SetBall(int32_t bola);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_iHalfLengths) extern int32_t uvria_MP_iHalfLengths[5];
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool b);
UVRIA_JOGO(_ZN18CFEHelpTextManager8ShutDownEv) extern void uvria_CFEHelpTextManager_ShutDown(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN16CFESReplayViewer19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CFESReplayViewer_ms_pHelpTextManager;
/* _ZN16CFESReplayViewer18PlaySelectedReplayEv @0023e660
 * versão segura: o nome do arquivo entra com o limite do destino.
 * guarda: só é chamada com a lista na tela e um replay escolhido.
*/
void uvria_CFESReplayViewer_PlaySelectedReplay(void)
{
    uvria_TReplayInfo_14 info;
    cria_times(&info);
    const uvria_EntradaReplay_14 *escolhido = &uvria_CFESReplayViewer_s_pReplayInfo[uvria_CFESReplayViewer_ms_pReplayTable->linha_selecionada];
    strlcpy(uvria_MR_sReplayName, escolhido->nome, sizeof uvria_MR_sReplayName);
    uvria_MR_pCurReplayInfo = escolhido->info;
    info = escolhido->info;
    uvria_CMatchSetup_MatchReset();
    uvria_CMatchSetup_SetHalfLength(uvria_MP_cMyProfile.opcoes.duracao);
    uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_MR_MatchStateInit);
    uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_CFESReplayViewer_EndMatchCallback);
    uvria_CMatchSetup_SetMatchTeams(info.equipes[0], info.equipes[1], NULL, NULL, true, false, 0);
    uvria_CMatchSetup_SetMatchKits(info.uniformes[0], info.uniformes[1]);
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(0, NULL);
    uvria_CMatchSetup_SetBall(info.bola);
    uvria_CMatchSetup_ms_tInfo.desconhecido_1090 = info.desconhecido_2c73;
    copia_times(&info);
    uvria_CMatchSetup_SetMatchEnvironment(&info.quando, info.ambiente, info.clima, info.estadio);
    uvria_CMatchSetup_SetHalfLength(uvria_MP_iHalfLengths[0]);
    uvria_MR_bReplayViewer = true;
    uvria_Context_SwitchTo(1, true);
    uvria_CFEHelpTextManager_ShutDown(uvria_CFESReplayViewer_ms_pHelpTextManager);
    destroi_times(&info);
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_EntradaReplay_14 *cria_lista(int32_t total)
{
    uvria_NovosReplays_14 *lista = uvria_novo_vetor((uint32_t)(offsetof(uvria_NovosReplays_14, itens) + (size_t)total * sizeof(uvria_EntradaReplay_14)), 0, 0);
    lista->tamanho = sizeof(uvria_EntradaReplay_14);
    lista->total = (uint32_t)total;
    for (int32_t i = 0; i < total; ++i) cria_times(&lista->itens[i].info);
    return lista->itens;
}

UVRIA_JOGO(_ZN16CFESReplayViewer9ms_iCountE) extern int32_t uvria_CFESReplayViewer_ms_iCount;
static void le_replay(uvria_JNI_replays_14 *jni, void *classe, void *extensao, int32_t indice, uvria_TReplayInfo_14 *info)
{
    char arquivo[512];
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "GetFileNameWithExtension", "(Ljava/lang/String;I)Ljava/lang/String;");
    void *objeto = uvria__JNIEnv_CallStaticObjectMethod(jni, classe, metodo, extensao, indice);
    const char *nome = jni->vt->GetStringUTFChars(jni, objeto, NULL);
    jni->vt->DeleteLocalRef(jni, objeto);
    strlcpy(arquivo, nome, sizeof arquivo);
    uvria_MR_GetReplayInfo(info, arquivo);
    uvria_EntradaReplay_14 *entrada = &uvria_CFESReplayViewer_s_pReplayInfo[uvria_CFESReplayViewer_ms_iCount];
    entrada->info = *info;
    strlcpy(entrada->nome, nome, sizeof entrada->nome);
    ++uvria_CFESReplayViewer_ms_iCount;
}

UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
/* _ZN16CFESReplayViewer9FindFilesEv @0023d28c
 * defeito da original: solta a referência do nome antes de terminar de usar o texto.
 * versão segura: nomes de arquivo com o limite do destino.

 *        ret(uvria__JNIEnv_CallStaticIntMethod)=-1,0,2,2,2 novo=uvria_NovosReplays_14 saida(uvria_MR_GetReplayInfo.info)=uvria_TReplayInfo_14 tam=uvria_EntradaReplay_14 */
int32_t uvria_CFESReplayViewer_FindFiles(void)
{
    uvria_JNI_replays_14 *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("FileManager");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "GetFilesWithExtension", "(Ljava/lang/String;)I");
    void *extensao = jni->vt->NewStringUTF(jni, ".rep");
    int32_t total = uvria__JNIEnv_CallStaticIntMethod(jni, classe, metodo, extensao);
    uvria_CFESReplayViewer_ms_iCount = 0;
    if (total >= 1) {
        uvria_TReplayInfo_14 info;
        uvria_CFESReplayViewer_s_pReplayInfo = cria_lista(total);
        cria_times(&info);
        for (int32_t i = 0; i < total; ++i) le_replay(jni, classe, extensao, i, &info);
        destroi_times(&info);
    }
    jni->vt->DeleteLocalRef(jni, classe);
    uvria_SYSCORE_SetGameDirectory(0);
    return uvria_CFESReplayViewer_ms_iCount;
}

UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
static void remove_tabela(uvria_CFEPanel *painel)
{
    if (!uvria_CFESReplayViewer_ms_pReplayTable) return;
    uvria_CFEPanel_NullComponent(painel, (uvria_CFEComponent *)uvria_CFESReplayViewer_ms_pReplayTable);
    uvria_CFETable_14 *antiga = uvria_CFESReplayViewer_ms_pReplayTable;
    if (antiga) antiga->vt->destroi_e_apaga(antiga);
    uvria_CFESReplayViewer_ms_pReplayTable = NULL;
    uvria_CFESReplayViewer_ms_bReInitScroller = true;
}

static bool algum_enviado(void)
{
    for (int32_t i = 0; i < uvria_CFESReplayViewer_ms_iCount; ++i)
        if (uvria_CFESReplayViewer_s_pReplayInfo[i].info.enviado) return true;
    return false;
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
static void monta_tabela(bool com_envio)
{
    uvria_CFESReplayViewer_ms_pReplayTable = uvria_CFETable_cria(uvria_novo(sizeof(uvria_CFETable_14), 0, 0), uvria_CFESReplayViewer_ms_iCount, com_envio ? 4 : 3, 2, 2, NULL);
    uvria_CFETable_SetColWidth(uvria_CFESReplayViewer_ms_pReplayTable, 0, 32.0f);
    uvria_CFETable_SetColWidth(uvria_CFESReplayViewer_ms_pReplayTable, 1, 32.0f);
    uvria_CFETable_SetColWidth(uvria_CFESReplayViewer_ms_pReplayTable, 2, 170.0f);
    if (com_envio) uvria_CFETable_SetColWidth(uvria_CFESReplayViewer_ms_pReplayTable, 3, 32.0f);
    uvria_CFETable_SetCellTextAttr(uvria_CFESReplayViewer_ms_pReplayTable, -2, -2, 2, 1, 1.0f, 0xffffffffu, 0, -1.0f);
    uvria_CFETable_SetRowHeight(uvria_CFESReplayViewer_ms_pReplayTable, -2, UVRIA_ALTURA_LINHA);
    uvria_CFESReplayViewer_ms_pReplayTable->vt->SetPosition(uvria_CFESReplayViewer_ms_pReplayTable, (uvria_CContext_s_fViewportWidth + (com_envio ? -276.0f : -244.0f)) * 0.5f, 56.0f, 0);
}

UVRIA_JOGO(_ZN11CTournament14GetRoundStringE13ETournamentIDibii) extern const uvria_letra *uvria_CTournament_GetRoundString(int32_t torneio, int32_t rodada, bool curto, int32_t jogos, int32_t jogo);
static const uvria_letra *nome_da_rodada(const uvria_TReplayInfo_14 *info)
{
    return uvria_CTournament_GetRoundString(info->torneio, info->rodada, false, info->jogos, info->jogo);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
UVRIA_JOGO(_ZN11CTournament14HasRoundStringE13ETournamentID) extern bool uvria_CTournament_HasRoundString(int32_t torneio);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
static void escreve_torneio(uvria_letra texto[256], const uvria_TReplayInfo_14 *info)
{
    int32_t torneio = info->torneio;
    if (torneio == UVRIA_SEM_TORNEIO) {
        uvria_xsnprintf(texto, 256, u"%s", uvria_FTSstring(0x70e));
        return;
    }
    if (torneio != UVRIA_DESAFIO) uvria_xsnprintf(texto, 256, u"%s", uvria_FESU_GetTournamentName_id(torneio, false));
    if (!uvria_CTournament_HasRoundString(torneio)) return;
    /* O próprio destino é o primeiro %s: a função do jogo copia em ordem, e o começo fica onde está. */
    const uvria_letra *comeco = torneio == UVRIA_DESAFIO ? uvria_FTSstring(0xa5b) : texto;
    uvria_xsnprintf(texto, 256, u"%s - %s", comeco, nome_da_rodada(info));
}

static void mostra_escudo(int32_t coluna, int32_t linha, int32_t time)
{
    uvria_CFETable_14 *tabela = uvria_CFESReplayViewer_ms_pReplayTable;
    if (tabela->celulas) uvria_CFETable_GetCellIndex(tabela, coluna, linha);
    uvria_CFETable_SetCellImageOverride(uvria_CFESReplayViewer_ms_pReplayTable, coluna, linha, 0, NULL, time, -1.0f, -1.0f, -1);
}

UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z30XSYS_GetDateRegionFormatStringPwbiii) extern void uvria_XSYS_GetDateRegionFormatString(uvria_letra *destino,bool ano_longo,int32_t dia,int32_t mes,int32_t ano);
static void preenche_linha(int32_t linha, uvria_letra torneio[256])
{
    uvria_letra casa[64], fora[64], data[64], texto[256];
    uvria_CFETable_14 *tabela = uvria_CFESReplayViewer_ms_pReplayTable;
    uvria_CFEComponent *celula = tabela->celulas ? tabela->celulas[uvria_CFETable_GetCellIndex(tabela, 2, linha)] : NULL;
    const uvria_TReplayInfo_14 *info = &uvria_CFESReplayViewer_s_pReplayInfo[linha].info;
    int32_t lado = info->lado & 1;
    intptr_t instante = info->data;     /* no arquivo são 4 bytes; time_t tem 8 no ARM64, por isso a cópia */
    const uvria_Calendario_14 *hora = uvria_localtime(&instante);
    uvria_xsnprintf(casa, 64, u"%s", uvria_CDataBase_GetTeamName(info->equipes[lado], 0, true, -1));
    uvria_xsnprintf(fora, 64, u"%s", uvria_CDataBase_GetTeamName(info->equipes[lado ^ 1], 0, true, -1));
    escreve_torneio(torneio, info);
    uvria_XSYS_GetDateRegionFormatString(data, false, hora->dia, hora->mes + 1, (hora->ano + 1900) % 100);
    uvria_xsnprintf(texto, 256, u"%s %02i:%02i   %s %i-%i %s\n%s", data, hora->hora, hora->minuto, casa, info->gols[lado], info->gols[lado ^ 1], fora, torneio);
    uvria_CFETableCell_SetLabel(celula, texto, true, 0);
    mostra_escudo(0, linha, info->equipes[lado]);
    mostra_escudo(1, linha, info->equipes[lado ^ 1]);
}

UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton7SetTextEPKw) extern void uvria_CFEButton_SetText(uvria_CFEButton *este,const uvria_letra *texto);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
static uvria_CFEButton *cria_botao(uvria_CFEButton **guarda, uvria_CFEPanel *painel, int32_t texto)
{
    uvria_CFEButton *botao = uvria_novo(sizeof(uvria_CFEButton), 0, 0);
    uvria_CFEButton_cria(botao);
    *guarda = botao;
    uvria_CFEButton_SetText(botao, uvria_FTSstring(texto));
    botao = *guarda;
    botao->peca.vt->SetW(&botao->peca, uvria_CFEComponent_GetDrawW(&painel->peca) / 3.0f);
    botao = *guarda;
    botao->peca.vt->SetH(&botao->peca, uvria_CFEComponent_GetDrawH(&painel->peca) - 6.0f);
    (*guarda)->desconhecido_a4[0x11] = 0;
    return *guarda;
}

UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
static void poe_botao(uvria_CFEPanel *painel, uvria_CFEButton *botao, float oitavos)
{
    float x = uvria_CFEComponent_GetDrawW(&painel->peca) * oitavos * 0.125f;
    float meio = uvria_CFEComponent_GetDrawH(&painel->peca) * 0.5f;
    float y = meio - uvria_CFEComponent_GetDrawH(&botao->peca) * 0.5f;
    uvria_CFEPanel_AddComponent(painel, &botao->peca, x, y, 0, false, false);
}

UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
/* _ZN16CFESReplayViewer9InitTableEv @0023d5b0
 * versão segura: nomes com limite e fora do formato.
 * A original passa o endereço da data gravada, que no ARM64 seria lida com 8 bytes: aqui vai uma cópia. Passando o endereço direto, a função também deu igual.
 * defeito da original: um replay de desafio sem nome de rodada repete o torneio da linha de cima.

 *        enviado=0,0,0,1 torneio=0,3,254,255 ret(uvria_CTournament_HasRoundString)=0,1,1 ret(uvria_CTournament_HasRoundString)@254=1 celulas=0,1,1 ret(uvria_CFETable_GetCellIndex)=0..3 ret(uvria_localtime)=! gols=0..9
 *        ret(uvria_FTSstring)=texto:Amistoso ret(uvria_CDataBase_GetTeamName)=texto:Bahia|Vila~Nova ret(uvria_FESU_GetTournamentName_id)=texto:Copa|Liga~1 ret(uvria_CTournament_GetRoundString)=texto:Final|Oitavas
 *        hora=0..23 minuto=0..59 dia=1..31 mes=0..11 ano=70..200 tam=uvria_EntradaReplay_14 ignora=uvria_localtime.instante */
void uvria_CFESReplayViewer_InitTable(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(este, 0, 0);
    remove_tabela(painel);
    bool com_envio = algum_enviado();
    if (uvria_CFESReplayViewer_ms_iCount == 0) return;
    monta_tabela(com_envio);
    uvria_qsort(uvria_CFESReplayViewer_s_pReplayInfo, (uint32_t)uvria_CFESReplayViewer_ms_iCount, sizeof(uvria_EntradaReplay_14), uvria_QSortReplayInfo);
    uvria_letra torneio[256] = { 0 };
    for (int32_t i = 0; i < uvria_CFESReplayViewer_ms_iCount; ++i) preenche_linha(i, torneio);
    uvria_CFEComponent *tabela = (uvria_CFEComponent *)uvria_CFESReplayViewer_ms_pReplayTable;
    float largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    float x = largura * 0.5f - uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)uvria_CFESReplayViewer_ms_pReplayTable) * 0.5f;
    uvria_CFEPanel_AddComponent(painel, tabela, x, uvria_CFEComponent_GetDrawY(&painel->peca), 0, false, false);
    uvria_CFEPanel *botoes = uvria_CFEPanelScreen_GetPanel(este, 0, 1);
    uvria_CFEButton *apagar = cria_botao(&uvria_CFESReplayViewer_ms_pDeleteButton, botoes, 0x15c);
    uvria_CFEButton *assistir = cria_botao(&uvria_CFESReplayViewer_ms_pViewButton, botoes, 0xad8);
    poe_botao(botoes, apagar, 1.0f);
    poe_botao(botoes, assistir, 5.0f);
}

static bool acionado(uvria_CFEButton *botao)
{
    return botao && botao->peca.vt->Process(&botao->peca);
}

static void cuida_da_lista(void)
{
    if (!uvria_CFESReplayViewer_ms_pReplayTable) return;
    uvria_CFESReplayViewer_ms_pReplayTable->vt->Process(uvria_CFESReplayViewer_ms_pReplayTable);
    if (uvria_CFESReplayViewer_ms_pReplayTable->linha_selecionada < 0) return;
    uvria_CFESReplayViewer_ms_pViewButton->desconhecido_a4[0x11] = 1;
    uvria_CFESReplayViewer_ms_pDeleteButton->desconhecido_a4[0x11] = 1;
}

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN16CFESReplayViewer24DeleteAllReplaysCallbackEiPv) extern bool uvria_CFESReplayViewer_DeleteAllReplaysCallback(int32_t resposta, void *dados);
static void pergunta_se_apaga_tudo(void)
{
    uvria_letra texto[512];
    const uvria_letra *formato = uvria_FTSstring(0x462);
    uvria_xsnprintf(texto, 512, formato, uvria_FTSstring(0x45d));
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESReplayViewer_DeleteAllReplaysCallback, NULL, 1, uvria_FTSstring(0x45d), texto, 0, NULL, 0, 128, false);
}

UVRIA_JOGO(_ZN16CFESReplayViewer13ms_bInitTableE) extern bool uvria_CFESReplayViewer_ms_bInitTable;
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN16CFESReplayViewer18ms_bReplaysDeletedE) extern bool uvria_CFESReplayViewer_ms_bReplaysDeleted;
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN16CFESReplayViewer12InitScrollerEv) extern void uvria_CFESReplayViewer_InitScroller(uvria_CFEPanelScreen *este);
UVRIA_JOGO(s_bKeyStatesPressed) extern uint8_t uvria_s_bKeyStatesPressed[343];
UVRIA_JOGO(_Z15SYSIGM_ShutDownv) extern void uvria_SYSIGM_ShutDown(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN16CFESReplayViewer7ProcessEv @0023e1b4
 * versão segura: a pergunta tem limite de 512 letras.
 * defeito da original: passa a própria tabela no lugar da coluna, que a chamada não usa.
 * guarda: com a lista na tela, os dois botões existem.

 *        linha_selecionada=-1,0,2 uvria_CFESReplayViewer_ms_pDeleteButton=! uvria_CFESReplayViewer_ms_pViewButton=! uvria_s_bKeyStatesPressed=0,1
 *        ret(uvria_CFEHelpTextManager_Process)=0,1,5,6,7 ret(uvria_FTSstring)=texto:Apaga~%s ignora=uvria_CFESReplayViewer_ReplayViewerCellDeleteCallback.coluna */
void uvria_CFESReplayViewer_Process(uvria_CFEPanelScreen *este)
{
    if (uvria_CFESReplayViewer_ms_bInitTable) {
        uvria_CFESReplayViewer_InitTable(este);
        uvria_CFESReplayViewer_ms_bInitTable = false;
    }
    uvria_CFEPanelScreen_Process(este);
    if (uvria_CFESReplayViewer_ms_bReplaysDeleted) uvria_FE_BackToScreen(true, false, true);
    if (uvria_CFESReplayViewer_ms_bReInitScroller) {
        uvria_CFESReplayViewer_InitScroller(este);
        uvria_CFESReplayViewer_ms_bReInitScroller = false;
    }
    cuida_da_lista();
    if (acionado(uvria_CFESReplayViewer_ms_pDeleteButton) && uvria_CFESReplayViewer_ms_pReplayTable && uvria_CFESReplayViewer_ms_pReplayTable->linha_selecionada >= 0)
        uvria_CFESReplayViewer_ReplayViewerCellDeleteCallback(0, uvria_CFESReplayViewer_ms_pReplayTable->linha_selecionada);
    if (acionado(uvria_CFESReplayViewer_ms_pViewButton)) uvria_CFESReplayViewer_PlaySelectedReplay();
    if (uvria_s_bKeyStatesPressed[0x109]) uvria_SYSIGM_ShutDown();
    int32_t botao = uvria_CFEHelpTextManager_Process(uvria_CFESReplayViewer_ms_pHelpTextManager);
    if (botao == 6) {
        const uvria_letra *titulo = uvria_FTSstring(0x45d);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(0x341), 0, NULL, 0, 128, false);
    } else if (botao == 5) {
        pergunta_se_apaga_tudo();
    } else if (botao == 1) {
        uvria_FE_BackToScreen(true, false, true);
    }
}
