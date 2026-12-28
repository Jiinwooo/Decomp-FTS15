/* Os downloads do jogo: config, partida do dia, banco, textos e escudos personalizados. */
#include "uvria_CConfig.h"
#include "uvria_CDataBase.h"
#include "uvria_CDownloadFileInfo.h"
#include "uvria_CMessageBox.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSFileSystem.h"
#include "uvria_CXGSJobQueue.h"

enum { UVRIA_PROGRESSO_BAIXANDO = 1, UVRIA_PROGRESSO_PRONTO = 2, UVRIA_PROGRESSO_FALHOU = 3 };
enum { UVRIA_BANCO_INTEIRO = 0x3c, UVRIA_FALTOU_ESPACO = -5 };
typedef struct { int32_t desconhecido_0, etapa, vaga; bool recarrega; } uvria_TCargaTemporada;    /* dentro da CSeason */

UVRIA_JOGO(_ZN10CDownloads20ms_pDownloadFileInfoE) extern uvria_CDownloadFileInfo *uvria_CDownloads_ms_pDownloadFileInfo[UVRIA_BAIXA_TOTAL];
UVRIA_JOGO(_ZN10CDownloads21ms_tDownloadFilesInfoE) extern uvria_TDownloadFilesInfo uvria_CDownloads_ms_tDownloadFilesInfo;
UVRIA_JOGO(_ZN10CDownloads16ms_tHttpDownloadE) extern uvria_CXGSHttpDownload uvria_CDownloads_ms_tHttpDownload;
UVRIA_JOGO(_ZN10CDownloads20ms_bConfigFileFailedE) extern bool uvria_CDownloads_ms_bConfigFileFailed;
UVRIA_JOGO(_ZN10CDownloads21ms_bFailedToParseFileE) extern bool uvria_CDownloads_ms_bFailedToParseFile;
UVRIA_JOGO(_ZN10CDownloads28ms_sFailedToParseFileMessageE) extern uvria_letra uvria_CDownloads_ms_sFailedToParseFileMessage[0x100];
UVRIA_JOGO(_ZN10CDownloads21ms_bHaveNewConfigFileE) extern bool uvria_CDownloads_ms_bHaveNewConfigFile;
UVRIA_JOGO(_ZN10CDownloads25ms_bHaveNewDailyMatchFileE) extern bool uvria_CDownloads_ms_bHaveNewDailyMatchFile;
UVRIA_JOGO(_ZN10CDownloads26ms_bManagerModeInitialisedE) extern bool uvria_CDownloads_ms_bManagerModeInitialised;
UVRIA_JOGO(_ZN10CDownloads26ms_eConfigDownloadProgressE) extern int32_t uvria_CDownloads_ms_eConfigDownloadProgress;
UVRIA_JOGO(_ZN10CDownloads30ms_eDailyMatchDownloadProgressE) extern int32_t uvria_CDownloads_ms_eDailyMatchDownloadProgress;
UVRIA_JOGO(_ZN10CDownloads27ms_pManagerModeLoadJobQueueE) extern uvria_FilaJobs *uvria_CDownloads_ms_pManagerModeLoadJobQueue;
UVRIA_JOGO(_ZN10CDownloads32ms_iDownloadDataBaseFilesBitMaskE) extern uint32_t uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask;
UVRIA_JOGO(sFileName) extern char uvria_CDownloads_nome_arquivo[0x100];
UVRIA_JOGO(MP_bDefaultsSet) extern bool uvria_MP_bDefaultsSet;
UVRIA_JOGO(_ZN7CConfig15ms_bInitialisedE) extern bool uvria_CConfig_ms_bInitialised;
UVRIA_JOGO(_ZN8CContext29ms_iConfigDownloadSuccessTickE) extern int32_t uvria_CContext_ms_iConfigDownloadSuccessTick;
UVRIA_JOGO(_ZN8CContext33ms_iDailyMatchDownloadSuccessTickE) extern int32_t uvria_CContext_ms_iDailyMatchDownloadSuccessTick;
UVRIA_JOGO(_ZTV15CConfigFileInfo) extern const void *const uvria_vt_CConfigFileInfo[];
UVRIA_JOGO(_ZTV19CDailyMatchFileInfo) extern const void *const uvria_vt_CDailyMatchFileInfo[];
UVRIA_JOGO(_ZTV18CTeamsDataBaseFile) extern const void *const uvria_vt_CTeamsDataBaseFile[];
UVRIA_JOGO(_ZTV20CPlayersDataBaseFile) extern const void *const uvria_vt_CPlayersDataBaseFile[];
UVRIA_JOGO(_ZTV18CLinksDataBaseFile) extern const void *const uvria_vt_CLinksDataBaseFile[];
UVRIA_JOGO(_ZTV21CManagersDataBaseFile) extern const void *const uvria_vt_CManagersDataBaseFile[];
UVRIA_JOGO(_ZTV15CMainTextDBFile) extern const void *const uvria_vt_CMainTextDBFile[];
UVRIA_JOGO(_ZTV18CCreditsTextDBFile) extern const void *const uvria_vt_CCreditsTextDBFile[];
UVRIA_JOGO(_ZTV20CTeamNamesTextDBFile) extern const void *const uvria_vt_CTeamNamesTextDBFile[];
UVRIA_JOGO(_ZTV20CCustomDownloadFiles) extern const void *const uvria_vt_CCustomDownloadFiles[];
UVRIA_JOGO(_ZTV24CDeviceReimburseFileInfo) extern const void *const uvria_vt_CDeviceReimburseFileInfo[];

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(uncompress) extern int32_t uvria_uncompress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes, int32_t extra);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern int32_t uvria_UTF8ToUnicode(uvria_letra *destino, const char *origem, uint32_t limite);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *nome);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN16CXGSHttpDownload4InitEv) extern void uvria_CXGSHttpDownload_Init(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7CleanupEv) extern void uvria_CXGSHttpDownload_Cleanup(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7GetDataEv) extern void *uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload11GetDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload19GetExpectedDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetExpectedDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload19GetDownloadProgressEv) extern int32_t uvria_CXGSHttpDownload_GetDownloadProgress(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload13StartDownloadEPKwjib) extern bool uvria_CXGSHttpDownload_StartDownload(uvria_CXGSHttpDownload *este, const uvria_letra *url, uint32_t marcas, int32_t limite, bool a);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN14CXGSServerTime17SetServerDateTimeEPKc) extern void uvria_CXGSServerTime_SetServerDateTime(const char *data);
UVRIA_JOGO(_ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc) extern uvria_FilaJobs *uvria_CXGSJobQueue_cria(uvria_FilaJobs *este, int32_t capacidade, int32_t prioridade, int32_t a, const char *nome);
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern uvria_FilaJobs *uvria_CXGSJobQueue_destroi(uvria_FilaJobs *este);
UVRIA_JOGO(_ZN12CXGSJobQueue9InsertJobEP7CXGSJob) extern void uvria_CXGSJobQueue_InsertJob(uvria_FilaJobs *este, uvria_JobHTTP *job);
UVRIA_JOGO(_ZN7CXGSJobC2EPFvPS_PvES1_P14CXGSAsyncEventIS0_E) extern uvria_JobHTTP *uvria_CXGSJob_cria(uvria_JobHTTP *este, void (*acao)(uvria_JobHTTP *, void *), void *dados, void *evento);
UVRIA_JOGO(_ZN13CTextDatabase11GetFileNameE13ETextDatabasebib) extern const char *uvria_CTextDatabase_GetFileName(int32_t qual, bool baixado, int32_t versao, bool a);
UVRIA_JOGO(_ZN13CTextDatabase17SetReloadRequiredEv) extern void uvria_CTextDatabase_SetReloadRequired(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN7CConfig17GetCustomLogoInfoEv) extern uvria_CCustomLogoInfo *uvria_CConfig_GetCustomLogoInfo(void);
UVRIA_JOGO(_ZN15CCustomLogoInfo12GetLogoCountEv) extern int32_t uvria_CCustomLogoInfo_GetLogoCount(uvria_CCustomLogoInfo *este);
UVRIA_JOGO(_ZN15CCustomLogoInfo18GetLogoInfoByIndexEi) extern uvria_TLogoInfo *uvria_CCustomLogoInfo_GetLogoInfoByIndex(uvria_CCustomLogoInfo *este, int32_t indice);
UVRIA_JOGO(_ZN15CConfigFileInfo14LoadConfigFileEv) extern bool uvria_CConfigFileInfo_LoadConfigFile(uvria_CDownloadFileInfo *este);
UVRIA_JOGO(_ZN15CConfigFileInfo23LoadAndroidGraphicsSpecEv) extern void uvria_CConfigFileInfo_LoadAndroidGraphicsSpec(uvria_CDownloadFileInfo *este);
UVRIA_JOGO(_ZN19CDailyMatchFileInfo18LoadDailyMatchFileEb) extern bool uvria_CDailyMatchFileInfo_LoadDailyMatchFile(uvria_CDownloadFileInfo *este, bool a);
UVRIA_JOGO(_ZN19CDailyMatchFileInfo22ValidateDailyMatchFileEv) extern void uvria_CDailyMatchFileInfo_ValidateDailyMatchFile(void);
UVRIA_JOGO(_ZN20CCustomDownloadFiles11AddLogoFileEii) extern void uvria_CCustomDownloadFiles_AddLogoFile(uvria_CCustomDownloadFiles *este, int32_t time, int32_t versao);
UVRIA_JOGO(_ZN20CCustomDownloadFiles13CopyThumbnailEv) extern void uvria_CCustomDownloadFiles_CopyThumbnail(uvria_CCustomDownloadFiles *este);
UVRIA_JOGO(_ZN11CCustomData21GetCustomLogoFileNameEPciibb) extern void uvria_CCustomData_GetCustomLogoFileName(char *sai, int32_t time, int32_t versao, bool pequeno, bool com_pasta);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t vaga, bool a);
UVRIA_JOGO(_ZN9CDataBase11GetInstanceEv) extern uvria_CDataBase *uvria_CDataBase_GetInstance(void);
UVRIA_JOGO(_ZN9CDataBase14UncompressFileEP8CXGSFileRiRbbi) extern uint8_t *uvria_CDataBase_UncompressFile(uvria_CXGSFile *arquivo, int32_t *bytes, bool *falhou, bool fecha, int32_t espera);
UVRIA_JOGO(_ZN9CDataBase25FillCustomFileExistsArrayEv) extern void uvria_CDataBase_FillCustomFileExistsArray(void);
UVRIA_JOGO(_ZN7CSeason4InitEv) extern void uvria_CSeason_Init(void);
UVRIA_JOGO(_ZN7CSeason13AnySavesExistEb) extern bool uvria_CSeason_AnySavesExist(bool a);
UVRIA_JOGO(_ZN7CSeason16GetAsyncLoadInfoEv) extern uvria_TCargaTemporada *uvria_CSeason_GetAsyncLoadInfo(void);
UVRIA_JOGO(_ZN7CSeason14StartAsyncLoadEP7CXGSJobPv) extern void uvria_CSeason_StartAsyncLoad(uvria_JobHTTP *job, void *carga);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN16CFELoadingDialog9GetActiveEv) extern bool uvria_CFELoadingDialog_GetActive(void);
UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(uint32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, bool a);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);

bool uvria_CDownloads_CopyFileContents(uvria_CXGSHttpDownload *download, uvria_CDownloadFileInfo *arquivo);
bool uvria_CDownloads_CheckStartDownload(void);

#define arquivos uvria_CDownloads_ms_pDownloadFileInfo
#define transferencia (&uvria_CDownloads_ms_tHttpDownload)
#define andamento uvria_CDownloads_ms_tDownloadFilesInfo

/* ---- criar ---- */

/* Memória nova já zerada como o construtor da base faz. */
static uvria_CDownloadFileInfo *prepara(uvria_CDownloadFileInfo *novo, const void *const *vt, int32_t qual, bool do_banco, bool fica_comprimido)
{
    novo->versao = 0;
    memset(novo->url, 0, sizeof novo->url);
    novo->terminado = novo->pedido = novo->baixando = false;
    novo->vt = (const uvria_CDownloadFileInfo_vt *)(vt + 2);
    novo->do_banco = do_banco;
    novo->fica_comprimido = fica_comprimido;
    novo->qual = qual;
    return novo;
}
static uvria_CDownloadFileInfo *cria_simples(const void *const *vt, int32_t qual, bool do_banco, int32_t variavel, const char *nome)
{
    uvria_CDownloadFileInfo *novo = prepara(uvria_novo(sizeof *novo, 0, 0), vt, qual, do_banco, true);
    novo->variavel = variavel;
    strcpy(novo->nome, nome);
    novo->nome_local[0] = 0;
    return novo;
}
static uvria_CDownloadFileInfo *cria_carregavel(const void *const *vt, const char *nome)
{
    uvria_CDownloadFileInfo *novo = cria_simples(vt, UVRIA_BAIXA_CONFIG, false, -1, nome);
    novo->carregado = false;
    return novo;
}
static uvria_CDownloadFileInfo *cria_texto(const void *const *vt, int32_t qual, int32_t variavel, int32_t texto)
{
    uvria_CDownloadFileInfo *novo = prepara(uvria_novo(sizeof *novo, 0, 0), vt, qual, true, false);
    novo->variavel = variavel;
    novo->versao = uvria_CConfig_GetVar(variavel);
    strcpy(novo->nome, uvria_CTextDatabase_GetFileName(texto, true, novo->versao, false));
    strcpy(novo->nome_local, uvria_CTextDatabase_GetFileName(texto, false, -1, true));
    return novo;
}
static uvria_CDownloadFileInfo *cria_escudos(void)
{
    uvria_CCustomDownloadFiles *novo = uvria_novo(sizeof *novo, 0, 0);
    prepara(&novo->base, uvria_vt_CCustomDownloadFiles, UVRIA_BAIXA_ESCUDOS, false, false);
    novo->atual = novo->total = 0;
    novo->escudos = NULL;
    novo->iniciado = false;
    return &novo->base;
}
static uvria_CCustomDownloadFiles *escudos(void)
{
    if (!arquivos[UVRIA_BAIXA_ESCUDOS]) arquivos[UVRIA_BAIXA_ESCUDOS] = cria_escudos();
    return (uvria_CCustomDownloadFiles *)arquivos[UVRIA_BAIXA_ESCUDOS];
}

/* _ZN10CDownloads23InstantiateDownloadFileE13EDownloadFile @00192f04 : defeito da original: a partida do dia fica com o número do config (0)
*/
void uvria_CDownloads_InstantiateDownloadFile(uint32_t qual)
{
    if (arquivos[qual]) return;
    uvria_CDownloadFileInfo *novo;
    switch (qual) {
    case UVRIA_BAIXA_CONFIG: novo = cria_carregavel(uvria_vt_CConfigFileInfo, "fts_config.dat"); break;
    case UVRIA_BAIXA_PARTIDA_DO_DIA: novo = cria_carregavel(uvria_vt_CDailyMatchFileInfo, "fmad.dat"); break;
    case UVRIA_BAIXA_TIMES: novo = cria_simples(uvria_vt_CTeamsDataBaseFile, UVRIA_BAIXA_TIMES, true, 4, "teams.dat"); break;
    case UVRIA_BAIXA_JOGADORES: novo = cria_simples(uvria_vt_CPlayersDataBaseFile, UVRIA_BAIXA_JOGADORES, true, 6, "players.dat"); break;
    case UVRIA_BAIXA_ELENCOS: novo = cria_simples(uvria_vt_CLinksDataBaseFile, UVRIA_BAIXA_ELENCOS, true, 5, "teamplayerlinks_0.dat"); break;
    case UVRIA_BAIXA_TECNICOS: novo = cria_simples(uvria_vt_CManagersDataBaseFile, UVRIA_BAIXA_TECNICOS, true, 7, "managers.dat"); break;
    case UVRIA_BAIXA_TEXTOS: novo = cria_texto(uvria_vt_CMainTextDBFile, UVRIA_BAIXA_TEXTOS, 8, 0); break;
    case UVRIA_BAIXA_CREDITOS: novo = cria_texto(uvria_vt_CCreditsTextDBFile, UVRIA_BAIXA_CREDITOS, 9, 1); break;
    case UVRIA_BAIXA_NOMES_TIMES: novo = cria_texto(uvria_vt_CTeamNamesTextDBFile, UVRIA_BAIXA_NOMES_TIMES, 10, 2); break;
    case UVRIA_BAIXA_ESCUDOS: novo = cria_escudos(); break;
    case UVRIA_BAIXA_REEMBOLSO: novo = cria_simples(uvria_vt_CDeviceReimburseFileInfo, UVRIA_BAIXA_REEMBOLSO, true, -1, "FTS.dr.dat"); break;
    default: return;
    }
    arquivos[qual] = novo;
}

/* _ZN10CDownloads19GetDownloadFileInfoE13EDownloadFile @00192eb8
*/
uvria_CDownloadFileInfo *uvria_CDownloads_GetDownloadFileInfo(int32_t qual)
{
    if (!arquivos[qual]) uvria_CDownloads_InstantiateDownloadFile((uint32_t)qual);
    return arquivos[qual];
}
/* A original embute a GetDownloadFileInfo nas outras. */
static uvria_CDownloadFileInfo *arquivo(int32_t qual)
{
    if (!arquivos[qual]) uvria_CDownloads_InstantiateDownloadFile((uint32_t)qual);
    return arquivos[qual];
}

/* ---- nomes e existência ---- */

static uvria_EscudoBaixado *escudo_da_vez(uvria_CDownloadFileInfo *arquivo)
{
    uvria_CCustomDownloadFiles *fila = (uvria_CCustomDownloadFiles *)arquivo;
    return fila->total && fila->escudos ? &fila->escudos[fila->atual] : NULL;
}

/* _ZN10CDownloads11GetFileNameEP17CDownloadFileInfo @001939f0
*/
char *uvria_CDownloads_GetFileName(uvria_CDownloadFileInfo *arquivo)
{
    if (arquivo->qual == UVRIA_BAIXA_ESCUDOS) {
        uvria_EscudoBaixado *escudo = escudo_da_vez(arquivo);
        if (!escudo) return NULL;
        uvria_CCustomData_GetCustomLogoFileName(uvria_CDownloads_nome_arquivo, escudo->time, escudo->versao, false, true);
    } else if (!arquivo->nome_local[0] || arquivo->versao) {
        sprintf(uvria_CDownloads_nome_arquivo, "DOCS:%s", arquivo->nome);
    } else {
        strcpy(uvria_CDownloads_nome_arquivo, arquivo->nome_local);
    }
    return uvria_CDownloads_nome_arquivo;
}

static bool existe(int32_t qual) { return uvria_CXGSFileSystem_FileExists(uvria_CDownloads_GetFileName(arquivo(qual))); }
static bool existe_o_banco(void)
{
    for (int32_t i = UVRIA_BAIXA_TIMES; i <= UVRIA_BAIXA_TECNICOS; i++) if (!existe(i)) return false;
    return true;
}

/* _ZN10CDownloads15CheckLocalFilesEii @00194a7c
*/
bool uvria_CDownloads_CheckLocalFiles(int32_t primeiro, int32_t ultimo)
{
    if (ultimo == -1) ultimo = primeiro;
    for (int32_t i = primeiro; i <= ultimo; i++) if (!existe(i)) return false;
    return true;
}

static void avisa(const uvria_letra *titulo, const uvria_letra *mensagem)
{
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, mensagem, 0, NULL, 0, 0x80, false);
}

/* ---- pedir e acompanhar ---- */

/* _ZN10CDownloads13StartDownloadE13EDownloadFilePFviiEPFvP16CXGSHttpDownloadEPFvvE @00194764
*/
void uvria_CDownloads_StartDownload(int32_t qual, uvria_AoAndar processo, uvria_AoBaixar sucesso, uvria_AoFalhar falha)
{
    uvria_CDownloadFileInfo *pedido = arquivo(qual);
    if (pedido->baixando) return;
    pedido->terminado = false;
    pedido->sucesso = sucesso;
    pedido->falha = falha;
    pedido->processo = processo;
    if (qual == UVRIA_BAIXA_CONFIG) uvria_CDownloads_ms_eConfigDownloadProgress = UVRIA_PROGRESSO_BAIXANDO;
    if (qual == UVRIA_BAIXA_PARTIDA_DO_DIA) uvria_CDownloads_ms_eDailyMatchDownloadProgress = UVRIA_PROGRESSO_BAIXANDO;
    if (qual != UVRIA_BAIXA_ESCUDOS) {
        char url[0x200];
        if (qual == UVRIA_BAIXA_REEMBOLSO) sprintf(url, "%s/%s", "http://s3.ftpub.net/deviceReimburse", pedido->nome);
        else sprintf(url, "%s/%iA/%s", "http://ftsdata.ftpub.net", UVRIA_VERSAO_DADOS, pedido->nome);
        uvria_UTF8ToUnicode(pedido->url, url, 0x200);
    }
    pedido->pedido = true;
}

static bool comeca(uvria_CDownloadFileInfo *arquivo)
{
    bool comecou = uvria_CXGSHttpDownload_StartDownload(transferencia, arquivo->url, 0x200000, 0x200, false);
    arquivo->baixando = comecou;
    arquivo->pedido = !comecou;
    return comecou;
}
static void comeca_escudo(uvria_CDownloadFileInfo *arquivo)
{
    char nome[0x100], url[0x200];
    uvria_EscudoBaixado *escudo = escudo_da_vez(arquivo);
    if (!escudo || escudo->existe) return;
    uvria_CCustomData_GetCustomLogoFileName(nome, escudo->time, escudo->versao, false, false);
    sprintf(url, "%s/%iA/%s", "http://ftsdata.ftpub.net", UVRIA_VERSAO_DADOS, nome);
    uvria_UTF8ToUnicode(arquivo->url, url, 0x200);
    escudo->existe = comeca(arquivo);
}
/* Recebeu tudo: confere, grava e avisa quem pediu. */
static bool conclui(uvria_CDownloadFileInfo *arquivo)
{
    if (uvria_CXGSHttpDownload_GetDataSize(transferencia) < 1) return false;
    if (transferencia->data_servidor[0]) uvria_CXGSServerTime_SetServerDateTime(transferencia->data_servidor);
    arquivo->terminado = true;
    arquivo->baixando = false;
    if (!arquivo->vt->VerifyFileContents(arquivo, transferencia)) return false;
    andamento.faltam &= ~(1u << (andamento.atual & 31));
    return uvria_CDownloads_CopyFileContents(transferencia, arquivo);
}
static void acompanha(uvria_CDownloadFileInfo *arquivo)
{
    int32_t progresso = uvria_CXGSHttpDownload_GetDownloadProgress(transferencia);
    if (progresso == 1) {
        int32_t bytes = uvria_CXGSHttpDownload_GetDataSize(transferencia);
        arquivo->processo(bytes, uvria_CXGSHttpDownload_GetExpectedDataSize(transferencia));
    } else if (progresso == 2 && conclui(arquivo)) {
        uvria_CXGSHttpDownload_Init(transferencia);
        arquivo->sucesso(transferencia);
    } else if (progresso >= 2 && progresso <= 6) {
        arquivo->baixando = false;
        uvria_CXGSHttpDownload_Init(transferencia);
        arquivo->falha();
    }
}

/* _ZN10CDownloads16ProcessDownloadsEv @00194b30
*/
void uvria_CDownloads_ProcessDownloads(void)
{
    uvria_CDownloadFileInfo *atual = andamento.atual < UVRIA_BAIXA_TOTAL ? arquivo(andamento.atual) : NULL;
    if (atual && atual->baixando) { acompanha(atual); return; }
    if (uvria_CXGSHttpDownload_GetDownloadProgress(transferencia) == 1) return;
    if (atual && atual->pedido) {
        if (atual->qual == UVRIA_BAIXA_ESCUDOS) comeca_escudo(atual);
        else comeca(atual);
        return;
    }
    for (int32_t i = 0; i < UVRIA_BAIXA_TOTAL; i++) if (arquivos[i] && arquivos[i]->pedido) {
        comeca(arquivos[i]);
        andamento.atual = i;
        return;
    }
    uvria_CDownloads_CheckStartDownload();
}

/* ---- gravar ---- */

static void fecha(uvria_CXGSFile *arquivo) { if (arquivo) arquivo->vt->destroi_e_apaga(arquivo); }
static bool grava(const char *nome, const void *dados, int32_t bytes)
{
    uvria_CXGSFile *saida = uvria_CXGSFileSystem_fopen(nome, "wb", 0);
    if (!saida->vt->aberto(saida)) return false;
    saida->vt->Write(saida, dados, bytes);
    fecha(saida);
    return true;
}
static uint8_t *abre_comprimido(const char *nome, int32_t *bytes)
{
    bool falhou;
    return uvria_CDataBase_UncompressFile(uvria_CXGSFileSystem_fopen(nome, "rb", 0), bytes, &falhou, true, 0);
}
/* Ainda não havia arquivo: grava como veio e, no banco, de novo (aberto ou comprimido). */
static bool grava_o_primeiro(uvria_CXGSHttpDownload *download, uvria_CDownloadFileInfo *arquivo, const void *dados, int32_t bytes)
{
    uvria_CXGSFile *saida = uvria_CXGSFileSystem_fopen(uvria_CDownloads_GetFileName(arquivo), "wb", 0);
    const void *recebido = uvria_CXGSHttpDownload_GetData(download);
    saida->vt->Write(saida, recebido, uvria_CXGSHttpDownload_GetDataSize(download));
    fecha(saida);
    if (arquivo->qual == UVRIA_BAIXA_ESCUDOS) uvria_CCustomDownloadFiles_CopyThumbnail((uvria_CCustomDownloadFiles *)arquivo);
    if (arquivo->qual == UVRIA_BAIXA_CONFIG) uvria_MP_bDefaultsSet = true;
    if (!arquivo->do_banco) return true;
    if (arquivo->fica_comprimido) return grava(uvria_CDownloads_GetFileName(arquivo), dados, bytes);
    int32_t abertos;
    uint8_t *aberto = abre_comprimido(uvria_CDownloads_GetFileName(arquivo), &abertos);
    saida = uvria_CXGSFileSystem_fopen(uvria_CDownloads_GetFileName(arquivo), "wb", 0);
    saida->vt->Write(saida, aberto, abertos);
    fecha(saida);
    return true;
}
/* A versão de dentro do arquivo é a que o config espera? -1 = não deu para abrir. */
static int32_t versao_esperada(uvria_CDownloadFileInfo *arquivo, const void *dados, int32_t bytes)
{
    if (!grava("DOCS:/temp.dat", dados, bytes)) return -1;
    int32_t abertos;
    int32_t *aberto = (int32_t *)(void *)abre_comprimido("DOCS:/temp.dat", &abertos);
    int32_t versao = *aberto;
    bool certa = uvria_CConfig_GetVar(arquivo->variavel) == versao;
    uvria_CXGSFileSystem *documentos = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    documentos->vt->Delete(documentos, "DOCS:/temp.dat");
    if (aberto) uvria_apaga_vetor(aberto);
    return certa;
}
static bool substitui(uvria_CDownloadFileInfo *arquivo, uvria_CXGSFile *velho, const void *dados, int32_t bytes)
{
    bool sem_versao = arquivo->qual == UVRIA_BAIXA_CONFIG || arquivo->qual == UVRIA_BAIXA_ESCUDOS || arquivo->qual == UVRIA_BAIXA_REEMBOLSO;
    if (sem_versao) {
        fecha(velho);
    } else if (arquivo->do_banco) {
        fecha(velho);
        int32_t certa = versao_esperada(arquivo, dados, bytes);
        if (certa < 0) return false;
        if (!certa) return true;
    } else {
        int32_t versao = *(const int32_t *)dados;
        if (uvria_CConfig_GetVar(arquivo->variavel) != versao) return true;
    }
    if (!grava(uvria_CDownloads_GetFileName(arquivo), dados, bytes)) return false;
    if (arquivo->qual == UVRIA_BAIXA_ESCUDOS) uvria_CCustomDownloadFiles_CopyThumbnail((uvria_CCustomDownloadFiles *)arquivo);
    return true;
}

/* _ZN10CDownloads16CopyFileContentsEP16CXGSHttpDownloadP17CDownloadFileInfo @00195500 : defeitos da original: fora do banco, o arquivo velho fica aberto; o texto aberto não é apagado
*/
bool uvria_CDownloads_CopyFileContents(uvria_CXGSHttpDownload *download, uvria_CDownloadFileInfo *arquivo)
{
    int32_t bytes = uvria_CXGSHttpDownload_GetDataSize(download);
    const void *dados = uvria_CXGSHttpDownload_GetData(download);
    const char *nome = uvria_CDownloads_GetFileName(arquivo);
    if (!nome) return false;
    uvria_CXGSFile *velho = uvria_CXGSFileSystem_fopen(nome, "r", 0);
    if (arquivo->qual == UVRIA_BAIXA_CONFIG && !velho->vt->aberto(velho)) {
        velho->vt->destroi_e_apaga(velho);
        velho = uvria_CXGSFileSystem_fopen("DOCS:/config.dat", "r", 0);
    }
    bool gravou;
    if (velho->vt->aberto(velho)) {
        gravou = substitui(arquivo, velho, dados, bytes);
    } else {
        fecha(velho);
        gravou = grava_o_primeiro(download, arquivo, dados, bytes);
    }
    if (!gravou) return false;
    if (arquivo->qual >= UVRIA_BAIXA_TEXTOS && arquivo->qual <= UVRIA_BAIXA_NOMES_TIMES) uvria_CTextDatabase_SetReloadRequired();
    return true;
}

/* ---- config ---- */

/* _ZN10CDownloads16ConfigFileLoadedEv @00193638 */
bool uvria_CDownloads_ConfigFileLoaded(void)
{
    return arquivos[UVRIA_BAIXA_CONFIG] && arquivos[UVRIA_BAIXA_CONFIG]->carregado;
}

/* _ZN10CDownloads17HaveNewConfigFileEv @001936b8 */
bool uvria_CDownloads_HaveNewConfigFile(void) { return uvria_CDownloads_ms_bHaveNewConfigFile; }

/* _ZN10CDownloads20SetHaveNewConfigFileEb @001936f8 */
void uvria_CDownloads_SetHaveNewConfigFile(bool novo) { uvria_CDownloads_ms_bHaveNewConfigFile = novo; }

/* _ZN10CDownloads14LoadConfigFileEv @00193738 */
bool uvria_CDownloads_LoadConfigFile(void) { return uvria_CConfigFileInfo_LoadConfigFile(arquivos[UVRIA_BAIXA_CONFIG]); }

/* _ZN10CDownloads20OverrideGraphicsSpecEv @00193904
*/
void uvria_CDownloads_OverrideGraphicsSpec(void)
{
    if (!arquivos[UVRIA_BAIXA_CONFIG]) arquivos[UVRIA_BAIXA_CONFIG] = cria_carregavel(uvria_vt_CConfigFileInfo, "fts_config.dat");
    uvria_CDownloadFileInfo *config = arquivos[UVRIA_BAIXA_CONFIG];
    if (uvria_CXGSFileSystem_FileExists(uvria_CDownloads_GetFileName(config))) uvria_CConfigFileInfo_LoadAndroidGraphicsSpec(config);
}

/* _ZN10CDownloads25ConfigFileDownloadProcessEii @00195d24 */
void uvria_CDownloads_ConfigFileDownloadProcess(int32_t bytes, int32_t esperados) { (void)bytes; (void)esperados; }

/* _ZN10CDownloads25ConfigFileDownloadSuccessEP16CXGSHttpDownload @00195d28 */
void uvria_CDownloads_ConfigFileDownloadSuccess(uvria_CXGSHttpDownload *download)
{
    (void)download;
    uvria_CDownloads_ms_eConfigDownloadProgress = UVRIA_PROGRESSO_PRONTO;
    uvria_CContext_ms_iConfigDownloadSuccessTick = uvria_CXGSServerTime_GetDateTime(true, false);
    uvria_CDownloads_ms_bHaveNewConfigFile = true;
}

/* _ZN10CDownloads22ConfigFileDownloadFailEv @00195d80
*/
void uvria_CDownloads_ConfigFileDownloadFail(void)
{
    if (existe(UVRIA_BAIXA_CONFIG)) {
        uvria_CConfigFileInfo_LoadConfigFile(arquivos[UVRIA_BAIXA_CONFIG]);
    } else {
        if (!uvria_CMessageBoxHandler_GetActive()) {
            const uvria_letra *titulo = uvria_FTSstring(0x93b);
            avisa(titulo, uvria_FTSstring(0x9fb));
        }
        uvria_CDownloads_ms_bConfigFileFailed = true;
    }
    uvria_CDownloads_ms_eConfigDownloadProgress = UVRIA_PROGRESSO_FALHOU;
}

/* ---- partida do dia ---- */

/* _ZN10CDownloads20DailyMatchFileLoadedEv @00193678 */
bool uvria_CDownloads_DailyMatchFileLoaded(void)
{
    return arquivos[UVRIA_BAIXA_PARTIDA_DO_DIA] && arquivos[UVRIA_BAIXA_PARTIDA_DO_DIA]->carregado;
}

/* _ZN10CDownloads21HaveNewDailyMatchFileEv @001936d8 */
bool uvria_CDownloads_HaveNewDailyMatchFile(void) { return uvria_CDownloads_ms_bHaveNewDailyMatchFile; }

/* _ZN10CDownloads24SetHaveNewDailyMatchFileEb @00193718 */
void uvria_CDownloads_SetHaveNewDailyMatchFile(bool novo) { uvria_CDownloads_ms_bHaveNewDailyMatchFile = novo; }

/* _ZN10CDownloads18LoadDailyMatchFileEb @00193bd4 */
bool uvria_CDownloads_LoadDailyMatchFile(bool a) { return uvria_CDailyMatchFileInfo_LoadDailyMatchFile(arquivos[UVRIA_BAIXA_PARTIDA_DO_DIA], a); }

/* _ZN10CDownloads21ValidateDailyMatchXMLEv @001940c4 */
void uvria_CDownloads_ValidateDailyMatchXML(void) { uvria_CDailyMatchFileInfo_ValidateDailyMatchFile(); }

/* _ZN10CDownloads29DailyMatchFileDownloadProcessEii @00195e8c */
void uvria_CDownloads_DailyMatchFileDownloadProcess(int32_t bytes, int32_t esperados) { (void)bytes; (void)esperados; }

/* _ZN10CDownloads29DailyMatchFileDownloadSuccessEP16CXGSHttpDownload @00195e90 */
void uvria_CDownloads_DailyMatchFileDownloadSuccess(uvria_CXGSHttpDownload *download)
{
    (void)download;
    uvria_CDownloads_ms_eDailyMatchDownloadProgress = UVRIA_PROGRESSO_PRONTO;
    uvria_CContext_ms_iDailyMatchDownloadSuccessTick = uvria_CXGSServerTime_GetDateTime(true, false);
    uvria_CDownloads_ms_bHaveNewDailyMatchFile = true;
}

/* _ZN10CDownloads26DailyMatchFileDownloadFailEv @00195ee8
*/
void uvria_CDownloads_DailyMatchFileDownloadFail(void)
{
    if (existe(UVRIA_BAIXA_PARTIDA_DO_DIA)) uvria_CDailyMatchFileInfo_LoadDailyMatchFile(arquivos[UVRIA_BAIXA_PARTIDA_DO_DIA], true);
    else uvria_CMessageBoxHandler_GetActive();      /* a original pergunta e não faz nada com a resposta */
    uvria_CDownloads_ms_eDailyMatchDownloadProgress = UVRIA_PROGRESSO_FALHOU;
}

/* ---- banco ---- */

/* _ZN10CDownloads24GetDownloadDatabaseFilesEv @0019692c */
uint32_t uvria_CDownloads_GetDownloadDatabaseFiles(void) { return uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask; }

/* _ZN10CDownloads24SetDownloadDatabaseFilesEi @00196150 */
void uvria_CDownloads_SetDownloadDatabaseFiles(uint32_t mais)
{
    uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask = mais ? uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask | mais : 0;
}

/* _ZN10CDownloads20GetDownloadFilesInfoEv @00196910 */
uvria_TDownloadFilesInfo *uvria_CDownloads_GetDownloadFilesInfo(void) { return &andamento; }

/* _ZN10CDownloads32DataBaseFilesFinishedDownloadingEv @0019619c */
bool uvria_CDownloads_DataBaseFilesFinishedDownloading(void) { return andamento.faltam == 0; }

/* _ZN10CDownloads27DataBaseFileDownloadProcessEii @00196198 */
void uvria_CDownloads_DataBaseFileDownloadProcess(int32_t bytes, int32_t esperados) { (void)bytes; (void)esperados; }

/* _ZN10CDownloads27DataBaseFileDownloadSuccessEP16CXGSHttpDownload @00195f84 */
void uvria_CDownloads_DataBaseFileDownloadSuccess(uvria_CXGSHttpDownload *download)
{
    (void)download;
    uvria_CDataBase_GetInstance();
    uvria_CDownloads_CheckStartDownload();
}

/* _ZN10CDownloads24DataBaseFileDownloadFailEv @00195f94
*/
void uvria_CDownloads_DataBaseFileDownloadFail(void)
{
    const uvria_letra *titulo = uvria_FTSstring(0x93b);
    avisa(titulo, uvria_FTSstring(0xa0c));
    if (existe_o_banco()) uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask = 0;
    andamento.faltam = 0;
}

/* Abre o começo do arquivo do banco e compara a versão. */
static bool banco_velho(uvria_CXGSFile *leitura, int32_t esperada)
{
    const uvria_AtributosArquivo *atributos = leitura->vt->atributos(leitura);
    uint32_t cabe = 0x100;
    int32_t *aberto = uvria_novo_vetor(0x100, 0, 0);
    uint64_t pede = (uint64_t)atributos->tamanho + 1;
    uint8_t *comprimido = uvria_novo_vetor(pede >> 32 ? UINT32_MAX : (uint32_t)pede, 0, 0);
    leitura->vt->Read(leitura, comprimido, atributos->tamanho);
    int32_t erro = uvria_uncompress((uint8_t *)aberto, &cabe, comprimido, (uint32_t)atributos->tamanho, 0);
    if (comprimido) uvria_apaga_vetor(comprimido);
    bool velho = true;
    if (erro == 0 || erro == UVRIA_FALTOU_ESPACO) velho = *aberto != esperada;
    if (aberto) uvria_apaga_vetor(aberto);
    return velho;
}
/* O número da versão vem no nome, depois do sublinhado. */
static bool texto_velho(uvria_CDownloadFileInfo *arquivo, int32_t esperada)
{
    const char *numero = arquivo->nome;
    while (*numero++ != '_') {}
    if (atoi(numero) == esperada) return false;
    arquivo->vt->SetVersion(arquivo, esperada);
    return true;
}

/* _ZN10CDownloads25CheckDataBaseFileDownloadE13EDownloadFileb @00196448
*/
bool uvria_CDownloads_CheckDataBaseFileDownload(int32_t qual, bool ja_baixa)
{
    uvria_CDownloadFileInfo *procurado = arquivo(qual);
    int32_t esperada = uvria_CConfig_GetVar(procurado->variavel);
    char nome[0x100];
    sprintf(nome, "DOCS:%s", procurado->nome);
    uvria_CXGSFile *leitura = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    bool e_texto = qual >= UVRIA_BAIXA_TEXTOS && qual <= UVRIA_BAIXA_NOMES_TIMES, falta;
    if (leitura->vt->aberto(leitura)) {
        if (qual <= UVRIA_BAIXA_TECNICOS) falta = banco_velho(leitura, esperada);
        else falta = e_texto && texto_velho(procurado, esperada);
    } else {
        falta = qual <= UVRIA_BAIXA_TECNICOS;
        if (e_texto) { procurado->vt->SetVersion(procurado, esperada); falta = esperada > 0; }
    }
    fecha(leitura);
    if (falta && ja_baixa) uvria_CDownloads_StartDownload(qual, uvria_CDownloads_DataBaseFileDownloadProcess, uvria_CDownloads_DataBaseFileDownloadSuccess, uvria_CDownloads_DataBaseFileDownloadFail);
    return falta;
}

/* _ZN10CDownloads18CheckStartDownloadEv @001952c0
*/
bool uvria_CDownloads_CheckStartDownload(void)
{
    if (!andamento.faltam) return false;
    for (int32_t i = UVRIA_BAIXA_TIMES; i < UVRIA_BAIXA_TOTAL; i++) if (andamento.faltam >> i & 1 && uvria_CDownloads_CheckDataBaseFileDownload(i, true)) {
        andamento.atual = i;
        return true;
    }
    return false;
}

/* _ZN10CDownloads21InitialiseDBDownloadsEv @001961c8 */
bool uvria_CDownloads_InitialiseDBDownloads(void)
{
    andamento.faltam = 0;
    for (int32_t i = UVRIA_BAIXA_TIMES; i <= UVRIA_BAIXA_NOMES_TIMES; i++)
        if (uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask >> i & 1 && uvria_CDownloads_CheckDataBaseFileDownload(i, false)) andamento.faltam |= 1u << i;
    uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask = 0;
    if (andamento.faltam & UVRIA_BANCO_INTEIRO) uvria_CFELoadingDialog_Init(6, uvria_FTSstring(0x561), NULL, false);
    return true;
}

/* _ZN10CDownloads23ProcessInitialDownloadsEv @00196d5c
*/
bool uvria_CDownloads_ProcessInitialDownloads(void)
{
    if (uvria_CDownloads_ms_bFailedToParseFile) {
        avisa(uvria_FTSstring(0x93b), uvria_CDownloads_ms_sFailedToParseFileMessage);
        return false;
    }
    if (existe_o_banco()) return true;
    if (!andamento.faltam) uvria_CDownloads_ms_iDownloadDataBaseFilesBitMask |= UVRIA_BANCO_INTEIRO;
    return false;
}

/* ---- escudos personalizados ---- */

/* _ZN10CDownloads25CustomFileDownloadProcessEii @00195d20 */
void uvria_CDownloads_CustomFileDownloadProcess(int32_t bytes, int32_t esperados) { (void)bytes; (void)esperados; }

/* _ZN10CDownloads22CustomFileDownloadFailEv @00195d1c */
void uvria_CDownloads_CustomFileDownloadFail(void) {}

/* _ZN10CDownloads25CustomFileDownloadSuccessEP16CXGSHttpDownload @00195c20
*/
void uvria_CDownloads_CustomFileDownloadSuccess(uvria_CXGSHttpDownload *download)
{
    (void)download;
    uvria_CCustomDownloadFiles *fila = escudos();
    if (fila->atual < fila->total - 1) { fila->atual++; fila->base.pedido = true; }
    else uvria_CDataBase_FillCustomFileExistsArray();
}

/* _ZN10CDownloads25InitialiseCustomDownloadsEv @0019694c
*/
void uvria_CDownloads_InitialiseCustomDownloads(void)
{
    if (!uvria_CConfig_ms_bInitialised || uvria_CDownloads_ms_bHaveNewConfigFile) return;
    uvria_CCustomLogoInfo *lista = uvria_CConfig_GetCustomLogoInfo();
    int32_t quantos = uvria_CCustomLogoInfo_GetLogoCount(lista);
    uvria_CCustomDownloadFiles *fila = escudos();
    if (fila->iniciado) return;
    for (int32_t i = 0; i < quantos; i++) {
        const uvria_TLogoInfo *escudo = uvria_CCustomLogoInfo_GetLogoInfoByIndex(lista, i);
        uvria_CCustomDownloadFiles_AddLogoFile(fila, escudo->time, escudo->versao);
    }
    if (quantos) {
        andamento.atual = UVRIA_BAIXA_ESCUDOS;
        uvria_CDownloadFileInfo *pedido = &escudos()->base;
        if (!pedido->baixando) {
            pedido->terminado = false;
            pedido->sucesso = uvria_CDownloads_CustomFileDownloadSuccess;
            pedido->falha = uvria_CDownloads_CustomFileDownloadFail;
            pedido->processo = uvria_CDownloads_CustomFileDownloadProcess;
            pedido->pedido = true;
        }
    }
    fila->iniciado = true;
}

/* ---- abrir o modo técnico e desligar ---- */

/* _ZN10CDownloads15InitManagerModeEv @00196f64
*/
bool uvria_CDownloads_InitManagerMode(void)
{
    if (uvria_CMessageBoxHandler_GetActive() || uvria_CFELoadingDialog_GetActive()) return false;
    if (!uvria_CSeason_AnySavesExist(true)) { uvria_CDataBase_Init(0, false); return true; }
    if (uvria_CDownloads_ms_bManagerModeInitialised) return true;
    uvria_CDataBase_Init(1, true);
    uvria_CSeason_Init();
    if (!uvria_CDownloads_ms_pManagerModeLoadJobQueue) {
        uvria_FilaJobs *fila = uvria_novo(sizeof *fila, 0, 0);
        uvria_CDownloads_ms_pManagerModeLoadJobQueue = uvria_CXGSJobQueue_cria(fila, 0, 8, 0, NULL);
    }
    uvria_TCargaTemporada *carga = uvria_CSeason_GetAsyncLoadInfo();
    carga->vaga = 1;
    carga->recarrega = true;
    uvria_JobHTTP *job = uvria_novo(sizeof *job, 0, 0);
    uvria_CXGSJob_cria(job, uvria_CSeason_StartAsyncLoad, carga, NULL);
    uvria_CFELoadingDialog_Init(7, uvria_FTSstring(0xa12), NULL, false);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CXGSJobQueue_InsertJob(uvria_CDownloads_ms_pManagerModeLoadJobQueue, job);
    uvria_CDownloads_ms_bManagerModeInitialised = true;
    return true;
}

/* _ZN10CDownloads11ShutDownAllEv @0019421c
*/
void uvria_CDownloads_ShutDownAll(void)
{
    if (uvria_CDownloads_ms_pManagerModeLoadJobQueue) {
        uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CDownloads_ms_pManagerModeLoadJobQueue));
        uvria_CDownloads_ms_pManagerModeLoadJobQueue = NULL;
    }
    uvria_CXGSHttpDownload_Cleanup(transferencia);
    for (int32_t i = 0; i < UVRIA_BAIXA_TOTAL; i++) {
        if (!arquivos[i]) continue;
        arquivos[i]->vt->ShutDown(arquivos[i]);
        if (arquivos[i]) arquivos[i]->vt->destroi_e_apaga(arquivos[i]);
        arquivos[i] = NULL;
    }
}
