/* Dados do Modo Editar: mudar, apagar, gravar, baixar as imagens e trocar tudo por uma imagem PNG. */
#include "uvria_CCustomData_16.h"

UVRIA_JOGO(_ZN11CCustomData16ms_pHttpDownloadE) extern uvria_CXGSHttpDownload *uvria_CCustomData_ms_pHttpDownload;
UVRIA_JOGO(_ZN11CCustomData15ms_pFilesExistsE) extern uvria_ArquivosDoTime_16 *uvria_CCustomData_ms_pFilesExists;
UVRIA_JOGO(_ZN11CCustomData19ms_tCurrentDownloadE) extern uvria_BaixandoAgora_16 uvria_CCustomData_ms_tCurrentDownload;
UVRIA_JOGO(_ZN11CCustomData20ms_tRefreshPasteInfoE) extern uvria_FilaParaBaixar_16 uvria_CCustomData_ms_tRefreshPasteInfo;
UVRIA_JOGO(_ZN11CCustomData24ms_eRetrievedDataVersionE) extern int32_t uvria_CCustomData_ms_eRetrievedDataVersion;
UVRIA_JOGO(sCustomTeamDataSignature) extern const int32_t *uvria_sCustomTeamDataSignature;
UVRIA_JOGO(CUSTOMDATA_FILENAME) extern const char *uvria_CUSTOMDATA_FILENAME;
UVRIA_JOGO(CUSTOMDATA_FILENAME_TEMP) extern const char *uvria_CUSTOMDATA_FILENAME_TEMP;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_16 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorDeTexturas_16 *uvria_XGS_pTex;
UVRIA_JOGO(_ZN9CDataBase12ms_pInstanceE) extern uvria_Banco_16 *uvria_CDataBase_ms_pInstance;
typedef struct { uint32_t largura, altura, canais; const uint8_t *pontos; } uvria_ImagemDaCapa;
UVRIA_JOGO(dado_006c3b4c) extern const uvria_ImagemDaCapa uvria_imagem_da_capa;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_Z14UnicodeToAsciiPcPKwjc) extern void uvria_UnicodeToAscii(char *destino, const uvria_letra *origem, uint32_t cabe, char troca);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int diretorio);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_Pasta_16 *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *nome);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Trava_16 *este);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Trava_16 *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload13StartDownloadEPKwjib) extern bool uvria_CXGSHttpDownload_StartDownload(uvria_CXGSHttpDownload *este, const uvria_letra *endereco, uint32_t maximo, int32_t c, bool d);
UVRIA_JOGO(_ZN16CXGSHttpDownload19GetDownloadProgressEv) extern int uvria_CXGSHttpDownload_GetDownloadProgress(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload19GetExpectedDataSizeEv) extern int uvria_CXGSHttpDownload_GetExpectedDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload11GetDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7GetDataEv) extern void *uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload8FreeDataEv) extern void uvria_CXGSHttpDownload_FreeData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload4InitEv) extern void uvria_CXGSHttpDownload_Init(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN11CXGSTexture10LoadBufferEPKviRK18CXGSTexLoadOptionsP23TXGSTexture_FileHandlerb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadBuffer(const void *dados, int bytes, const uvria_OpcoesTextura *opcoes, const uvria_FormatoTextura *formato, bool local);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_CXGSTexture *uvria_CXGSTexture_cria_dimensoes(uvria_CXGSTexture *este, int largura, int altura, int mips, int formato, int heap, bool local);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern const uint32_t *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *este, int x, int y);
UVRIA_JOGO(_ZN11CXGSTexture8SaveNameEPKc22EXGSTextureSaveQuality) extern bool uvria_CXGSTexture_SaveName(uvria_CXGSTexture *este, const char *nome, int qualidade);
UVRIA_JOGO(_Z18FETU_ResizeTextureP11CXGSTextureS0_) extern void uvria_FETU_ResizeTexture_filtrada(uvria_CXGSTexture *origem, uvria_CXGSTexture *destino);
UVRIA_JOGO(_ZN17CXGSClipboardDataC2Ev) extern uvria_CXGSClipboardData *uvria_CXGSClipboardData_cria(uvria_CXGSClipboardData *este);
UVRIA_JOGO(_ZN17CXGSClipboardDataC1EPvj) extern uvria_CXGSClipboardData *uvria_CXGSClipboardData_cria_emprestado(uvria_CXGSClipboardData *este, void *dados, unsigned tamanho);
UVRIA_JOGO(_ZN17CXGSClipboardDataD2Ev) extern uvria_CXGSClipboardData *uvria_CXGSClipboardData_destroi(uvria_CXGSClipboardData *este);
UVRIA_JOGO(_ZN17CXGSClipboardData10GetDataLenEv) extern unsigned uvria_CXGSClipboardData_GetDataLen(uvria_CXGSClipboardData *este);
UVRIA_JOGO(_ZN17CXGSClipboardData10GetDataPtrEv) extern void *uvria_CXGSClipboardData_GetDataPtr(uvria_CXGSClipboardData *este);
UVRIA_JOGO(_Z32XGSClipboard_GetPngFromClipboardR17CXGSClipboardData) extern int uvria_XGSClipboard_GetPngFromClipboard(uvria_CXGSClipboardData *area);
UVRIA_JOGO(_Z30XGSClipboard_DecodeDataFromPngR17CXGSClipboardDataS0_) extern int uvria_XGSClipboard_DecodeDataFromPng(uvria_CXGSClipboardData *imagem, uvria_CXGSClipboardData *dados);
UVRIA_JOGO(_Z28XGSClipboard_EncodeDataToPngR17CXGSClipboardDataS0_P16TStaticGIMPImagejj) extern int uvria_XGSClipboard_EncodeDataToPng(uvria_CXGSClipboardData *dados, uvria_CXGSClipboardData *imagem, const void *capa, uint32_t a, uint32_t b);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Java_16 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_Java_16 *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(uint32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, bool a);
UVRIA_JOGO(_ZN16CFELoadingDialog11SetBodyTextEPw) extern void uvria_CFELoadingDialog_SetBodyText(const uvria_letra *texto);
UVRIA_JOGO(_ZN16CFELoadingDialog17SetCancelCallbackEPFvvE) extern void uvria_CFELoadingDialog_SetCancelCallback(void (*cancela)(void));
UVRIA_JOGO(_Z27FESU_GetImageDownloadStringPwiii19ECustomDownloadType) extern void uvria_FESU_GetImageDownloadString(uvria_letra *sai, int32_t id, int32_t feitos, int32_t total, int32_t tipo);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool a, bool b);
UVRIA_JOGO(_ZN8CGfxKits9GetColourEii11ETeamColourbbi) extern uint32_t uvria_CGfxKits_GetColour(int time, int uniforme, unsigned cor, bool goleiro, bool editado, int lado);
UVRIA_JOGO(_ZN10CDownloads19GetDownloadFileInfoE13EDownloadFile) extern void *uvria_CDownloads_GetDownloadFileInfo(int32_t qual);
UVRIA_JOGO(_ZN20CCustomDownloadFiles11GetFileInfoEi) extern const uvria_EscudoBaixado_16 *uvria_CCustomDownloadFiles_GetFileInfo(void *este, int32_t time);
UVRIA_JOGO(_ZN9CDataBase10ReloadTeamEi) extern void uvria_CDataBase_ReloadTeam(int32_t time);
UVRIA_JOGO(_ZN9CDataBase10TeamExistsEi) extern bool uvria_CDataBase_TeamExists(int32_t time);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_Time_16 *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_ZN9CDataBase18GetLeagueTeamCountE7ELeague) extern int uvria_CDataBase_GetLeagueTeamCount(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase16GetLeagueTeamIDsE7ELeague) extern const int32_t *uvria_CDataBase_GetLeagueTeamIDs(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase14GetMaxPlayerIDEv) extern int uvria_CDataBase_GetMaxPlayerID(void);
UVRIA_JOGO(_ZN9CDataBase20GetCustomDataVersionEv) extern int uvria_CDataBase_GetCustomDataVersion(void);
UVRIA_JOGO(_ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib) extern bool uvria_CDataBase_GetPlayerInfoSimple(uvria_Ficha_16 *sai, int32_t id, bool editado);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TimeEditado_16 *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN9CDataBase24GetCustomTeamDataByIndexEi) extern uvria_TimeEditado_16 *uvria_CDataBase_GetCustomTeamDataByIndex(int32_t indice);
UVRIA_JOGO(_ZN9CDataBase19GetCustomLeagueDataEi) extern uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueData(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase26GetCustomLeagueDataByIndexEi) extern uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueDataByIndex(int32_t indice);
UVRIA_JOGO(_ZN9CDataBase20GetCustomLeagueCountEv) extern int uvria_CDataBase_GetCustomLeagueCount(void);
UVRIA_JOGO(_ZN9CDataBase14GetAdboardsURLEv) extern uvria_letra *uvria_CDataBase_GetAdboardsURL(void);
UVRIA_JOGO(_ZN9CDataBase17UpdateAdboardsURLEPKw) extern void uvria_CDataBase_UpdateAdboardsURL(const uvria_letra *endereco);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TimeEditado_16 *time, bool recalcula, bool grava);
UVRIA_JOGO(_ZN9CDataBase12UpdateLeagueEP17TCustomLeagueData) extern void uvria_CDataBase_UpdateLeague(uvria_TCustomLeagueData *liga);
UVRIA_JOGO(_ZN9CDataBase21GetCustomDownloadDataEiRiP27TCustomDownloadOverrideTypei) extern uvria_ItemParaBaixar_16 *uvria_CDataBase_GetCustomDownloadData(int32_t liga, int32_t *total, const uvria_EscolhaParaBaixar_16 *escolhas, int32_t total_escolhas);
UVRIA_JOGO(_ZN9CDataBase15SaveCustomImageEP16CXGSHttpDownload19ECustomDownloadTypeiRiS3_) extern int32_t uvria_CDataBase_SaveCustomImage(uvria_CXGSHttpDownload *baixado, int32_t tipo, int32_t id, int32_t *largura, int32_t *altura);
UVRIA_JOGO(_ZN11CCustomData35CancelRefreshPasteDownloadsCallbackEv) extern void uvria_CCustomData_CancelRefreshPasteDownloadsCallback(void);
UVRIA_JOGO(_ZN11CCustomData25RefreshPasteAssetsProcessEiii) extern void uvria_CCustomData_RefreshPasteAssetsProcess(int32_t id, int32_t bytes, int32_t bytes_total);
UVRIA_JOGO(_ZN11CCustomData26RefreshPasteAssetsCompleteE16ESaveImageResultP16CXGSHttpDownloadPv) extern void uvria_CCustomData_RefreshPasteAssetsComplete(int32_t resultado, uvria_CXGSHttpDownload *baixado, const uvria_BaixandoAgora_16 *qual);

#define UVRIA_ARQUIVOS uvria_CCustomData_ms_pFilesExists
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
static const char *const uvria_caminhos[UVRIA_ARQUIVOS_16] = {
    "DOCS:t%i.png", "DOCS:t%i_thumb.png", "DOCS:%i_home.png", "DOCS:%i_away.png",
    "DOCS:%i_home_gk.png", "DOCS:%i_away_gk.png", "DOCS:l%i.png", "DOCS:custom_adboards.png"
};

bool uvria_CCustomData_Save(uvria_Editados_16 *este);
void uvria_CCustomData_FillFilesExistsArray(uvria_Editados_16 *este);
void uvria_CCustomData_DefaultTeamData(uvria_Editados_16 *este, uvria_TimeEditado_16 *time);
void uvria_CCustomData_NewCustomFile(uvria_Editados_16 *este, int32_t tipo, int32_t id);
void uvria_CCustomData_DeleteTeamAssets(uvria_Editados_16 *este, int32_t time);
bool uvria_CCustomData_UpdateTeam(uvria_Editados_16 *este, const uvria_TimeEditado_16 *time, int32_t versao, bool so_mudancas);
bool uvria_CCustomData_UpdatePlayer(uvria_Editados_16 *este, const uvria_TCustomPlayerData *jogador, int32_t versao);
bool uvria_CCustomData_UpdateLeague(uvria_Editados_16 *este, const uvria_TCustomLeagueData *liga, int32_t versao);
uvria_ItemParaBaixar_16 *uvria_CCustomData_GetCustomDownloadData(uvria_Editados_16 *este, int32_t liga, int32_t *total, const uvria_EscolhaParaBaixar_16 *escolhas, int32_t total_escolhas);

/* o link da imagem de um time, pelo ECustomDownloadType */
static uvria_letra *uvria_link_do_time(uvria_TimeEditado_16 *time, int32_t tipo)
{
    switch (tipo) {
    case UVRIA_ESCUDO_16: return time->escudo;
    case UVRIA_CASA_16: return time->casa;
    case UVRIA_FORA_16: return time->fora;
    case UVRIA_GOLEIRO_CASA_16: return time->goleiro_casa;
    default: return time->goleiro_fora;
    }
}
static bool uvria_apagou(int32_t erro) { return erro == 0 || erro == 0x12; }
static void uvria_apaga_arquivo(uvria_Pasta_16 *docs, int32_t tipo, int32_t id)
{
    char nome[256];
    snprintf(nome, sizeof nome, uvria_caminhos[tipo], id);
    docs->vt->Delete(docs, nome);
}
static void uvria_apaga_escudo_da_liga(uvria_Editados_16 *este, int32_t liga)
{
    char nome[256];
    uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    snprintf(nome, sizeof nome, uvria_caminhos[UVRIA_ARQ_LIGA_16], liga);
    if (uvria_apagou(docs->vt->Delete(docs, nome))) uvria_CCustomData_FillFilesExistsArray(este);
}

/* ---- tirar e pôr itens ---- */

/* _ZN11CCustomData12DeletePlayerEP17TCustomPlayerData @001ab3a4
*/
void uvria_CCustomData_DeletePlayer(uvria_Editados_16 *este, const uvria_TCustomPlayerData *jogador)
{
    int32_t lugar = (int32_t)(jogador - este->jogadores);
    if (lugar < 0 || lugar >= este->total_jogadores) return;
    uvria_TCustomPlayerData *nova = NULL;
    if (--este->total_jogadores) {
        nova = uvria_novo_vetor(este->total_jogadores * sizeof *nova, 0, 0);
        memcpy(nova, este->jogadores, lugar * sizeof *nova);
        memcpy(&nova[lugar], &este->jogadores[lugar + 1], (este->total_jogadores - lugar) * sizeof *nova);
    }
    if (este->jogadores) uvria_apaga_vetor(este->jogadores);
    este->jogadores = nova;
}

/* _ZN11CCustomData10DeleteTeamEP15TCustomTeamData @001ab070
*/
bool uvria_CCustomData_DeleteTeam(uvria_Editados_16 *este, const uvria_TimeEditado_16 *time)
{
    int32_t lugar = (int32_t)(time - este->times);
    if (lugar < 0 || lugar >= este->total_times) return false;
    uvria_TimeEditado_16 *nova = NULL;
    if (--este->total_times) {
        nova = uvria_novo_vetor(este->total_times * sizeof *nova, 0, 0);
        memcpy(nova, este->times, lugar * sizeof *nova);
        memcpy(&nova[lugar], &este->times[lugar + 1], (este->total_times - lugar) * sizeof *nova);
    }
    if (este->times) uvria_apaga_vetor(este->times);
    este->times = nova;
    return true;
}

/* _ZN11CCustomData12DeleteLeagueEP17TCustomLeagueDatab @001ab5a8
*/
void uvria_CCustomData_DeleteLeague(uvria_Editados_16 *este, const uvria_TCustomLeagueData *liga, bool confere)
{
    int32_t id, lugar = 0;
    if (este->total_ligas <= 0) return;
    id = liga->id;
    while (este->ligas[lugar].id != id)
        if (++lugar >= este->total_ligas) return;
    uvria_apaga_escudo_da_liga(este, id);
    uvria_TCustomLeagueData *nova = NULL;
    if (--este->total_ligas) {
        nova = uvria_novo_vetor(este->total_ligas * sizeof *nova, 0, 0);
        memcpy(nova, este->ligas, lugar * sizeof *nova);
        memcpy(&nova[lugar], &este->ligas[lugar + 1], (este->total_ligas - lugar) * sizeof *nova);
    }
    if (este->ligas) uvria_apaga_vetor(este->ligas);
    este->ligas = nova;
    if (nova && confere) uvria_CCustomData_FillFilesExistsArray(este);
}

/* _ZN11CCustomData9AddLeagueE13ECustomLeague @001ab464 : defeito da original: o nome é o da liga que está na tela, não o da pedida
*/
uvria_TCustomLeagueData *uvria_CCustomData_AddLeague(uvria_Editados_16 *este, int32_t liga)
{
    uvria_TCustomLeagueData *nova = uvria_novo_vetor((este->total_ligas + 1) * sizeof *nova, 0, 0);
    int32_t lugar = 0;
    if (este->ligas) {
        lugar = este->total_ligas;
        memcpy(nova, este->ligas, lugar * sizeof *nova);
        uvria_apaga_vetor(este->ligas);
    }
    este->ligas = nova;
    este->total_ligas++;
    memset(&nova[lugar], 0, sizeof *nova);
    nova[lugar].id = liga;
    uvria_xstrcpy(nova[lugar].nome, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, false));
    nova[lugar].endereco_escudo[0] = 0;
    return &nova[lugar];
}

/* o primeiro lugar com id igual ou maior, na lista em ordem */
static int32_t uvria_lugar_do_jogador(const uvria_Editados_16 *este, int32_t id)
{
    int32_t de = 0, ate = este->total_jogadores;
    while (de < ate) {
        int32_t meio = (de + ate) / 2;
        if (este->jogadores[meio].id < id) de = meio + 1;
        else ate = meio;
    }
    return de;
}
static void uvria_dados_do_banco(uvria_TCustomPlayerData *j, int32_t id, const uvria_Ficha_16 *ficha)
{
    memset(j, 0, sizeof *j);
    j->id = id;
    uvria_xstrcpy(j->nomes[0], ficha->nomes[0]);
    uvria_xstrcpy(j->nomes[1], ficha->nomes[1]);
    j->desconhecido_4 = ficha->desconhecido_71;
}

/* _ZN11CCustomData9AddPlayerEi @001ab13c : a lista fica em ordem de id
*/
uvria_TCustomPlayerData *uvria_CCustomData_AddPlayer(uvria_Editados_16 *este, int32_t id)
{
    uvria_TCustomPlayerData *nova = uvria_novo_vetor((este->total_jogadores + 1) * sizeof *nova, 0, 0);
    int32_t lugar = 0;
    if (este->jogadores) {
        lugar = uvria_lugar_do_jogador(este, id);
        memcpy(nova, este->jogadores, lugar * sizeof *nova);
        memcpy(&nova[lugar + 1], &este->jogadores[lugar], (este->total_jogadores - lugar) * sizeof *nova);
        uvria_apaga_vetor(este->jogadores);
    }
    este->jogadores = nova;
    este->total_jogadores++;
    nova[lugar].id = id;
    uvria_Ficha_16 ficha;
    if (uvria_CDataBase_GetPlayerInfoSimple(&ficha, id, false)) uvria_dados_do_banco(&nova[lugar], id, &ficha);
    return &nova[lugar];
}

/* ---- receber uma mudança; o que volta a ser igual ao original sai da lista ---- */

/* _ZN11CCustomData12UpdateLeagueEPv18ECustomDataVersion @001aa86c
*/
bool uvria_CCustomData_UpdateLeague(uvria_Editados_16 *este, const uvria_TCustomLeagueData *liga, int32_t versao)
{
    if (!liga) return true;
    if (versao != 0) return false;
    uvria_TCustomLeagueData *l = uvria_CDataBase_GetCustomLeagueData(liga->id);
    if (!l) l = uvria_CCustomData_AddLeague(este, liga->id);
    uvria_TCustomLeagueData copia = *liga;
    memset(l->nome, 0, sizeof l->nome);
    uvria_xstrlcpy(l->nome, copia.nome, UVRIA_CABEM(l->nome));
    memset(l->endereco_escudo, 0, sizeof l->endereco_escudo);
    uvria_xstrlcpy(l->endereco_escudo, copia.endereco_escudo, UVRIA_CABEM(l->endereco_escudo));
    int32_t id = l->id;
    memset(&copia, 0, sizeof copia);
    copia.id = id;
    uvria_xstrcpy(copia.nome, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, false));
    copia.endereco_escudo[0] = 0;
    if (memcmp(&copia, l, sizeof copia) == 0) uvria_CCustomData_DeleteLeague(este, l, true);
    return true;
}

/* _ZN11CCustomData12UpdatePlayerEPv18ECustomDataVersion @001aa6b0
*/
bool uvria_CCustomData_UpdatePlayer(uvria_Editados_16 *este, const uvria_TCustomPlayerData *jogador, int32_t versao)
{
    if (!jogador) return true;
    if (versao != 0) return false;
    int32_t id = jogador->id, lugar = uvria_lugar_do_jogador(este, id);
    uvria_TCustomPlayerData *j = lugar < este->total_jogadores && este->jogadores[lugar].id == id ? &este->jogadores[lugar] : uvria_CCustomData_AddPlayer(este, id);
    uvria_TCustomPlayerData copia = *jogador;
    memset(j->nomes[1], 0, sizeof j->nomes[1]);
    uvria_xstrlcpy(j->nomes[1], copia.nomes[1], UVRIA_CABEM(j->nomes[1]));
    j->nomes[1][16] = 0;
    memset(j->nomes[0], 0, sizeof j->nomes[0]);
    uvria_xstrlcpy(j->nomes[0], copia.nomes[0], UVRIA_CABEM(j->nomes[0]));
    j->nomes[0][16] = 0;
    j->desconhecido_4 = copia.desconhecido_4;
    uvria_Ficha_16 ficha;
    if (uvria_CDataBase_GetPlayerInfoSimple(&ficha, j->id, false)) uvria_dados_do_banco(&copia, j->id, &ficha);
    if (memcmp(&copia, j, sizeof copia) == 0) uvria_CCustomData_DeletePlayer(este, j);
    return true;
}

/* _ZN11CCustomData15DefaultTeamDataEP15TCustomTeamData @001aaea4 : defeito da original: o limite das cópias é em bytes, o dobro do que cabe */
void uvria_CCustomData_DefaultTeamData(uvria_Editados_16 *este, uvria_TimeEditado_16 *time)
{
    (void)este;
    int32_t id = time->id;
    memset(time, 0, sizeof *time);
    time->id = id;
    uvria_xstrcpy(time->sigla, uvria_CDataBase_GetTeamName(id, 0, false, -1));
    uvria_xstrcpy(time->nome, uvria_CDataBase_GetTeamName(time->id, 2, false, -1));
    for (int tipo = 0; tipo <= UVRIA_GOLEIRO_FORA_16; tipo++) uvria_xstrlcpy(uvria_link_do_time(time, tipo), u"", UVRIA_BYTES_LINK_16);
    for (int goleiro = 0; goleiro < 2; goleiro++)
        for (int cor = 0; cor < 2; cor++)
            for (int uniforme = 0; uniforme < 2; uniforme++)
                time->cores[goleiro * 2 + uniforme][cor] = uvria_CGfxKits_GetColour(time->id, uniforme, cor ? 6 : 2, goleiro, false, -1);
}

/* põe um texto numa vaga curta, sempre com o fim */
static void uvria_troca_texto(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe)
{
    memset(destino, 0, cabe * sizeof *destino);
    uvria_xstrlcpy(destino, origem, cabe);
    destino[cabe - 1] = 0;
}

/* _ZN11CCustomData10UpdateTeamEPv18ECustomDataVersionb @001aa284 : com so_mudancas, link vazio e nome já editado ficam como estavam
*/
bool uvria_CCustomData_UpdateTeam(uvria_Editados_16 *este, const uvria_TimeEditado_16 *time, int32_t versao, bool so_mudancas)
{
    if (!time) return true;
    if (versao != 0) return false;
    int32_t id = time->id;
    uvria_TimeEditado_16 *t = NULL;
    for (int i = 0; i < este->total_times && !t; i++)
        if (este->times[i].id == id) t = &este->times[i];
    if (!t) {
        if (!uvria_CDataBase_TeamExists(id)) return false;
        uvria_TimeEditado_16 *nova = uvria_novo_vetor((este->total_times + 1) * sizeof *nova, 0, 0);
        if (este->times) {
            memcpy(nova, este->times, este->total_times * sizeof *nova);
            uvria_apaga_vetor(este->times);
        }
        este->times = nova;
        t = &nova[este->total_times];
        memset(t, 0, sizeof *t);
        t->id = id;
        uvria_CCustomData_DefaultTeamData(este, t);
        este->total_times++;
    }
    uvria_TimeEditado_16 copia = *time;
    if (!so_mudancas || uvria_xstrcmp(uvria_CDataBase_GetTeamName(copia.id, 2, false, -1), t->nome) == 0) uvria_troca_texto(t->nome, copia.nome, UVRIA_CABEM(t->nome));
    if (!so_mudancas || uvria_xstrcmp(uvria_CDataBase_GetTeamName(copia.id, 0, false, -1), t->sigla) == 0) uvria_troca_texto(t->sigla, copia.sigla, UVRIA_CABEM(t->sigla));
    for (int tipo = 0; tipo <= UVRIA_GOLEIRO_FORA_16; tipo++) {
        const uvria_letra *link = uvria_link_do_time(&copia, tipo);
        if (!uvria_xstrlen(link) && so_mudancas) continue;
        uvria_letra *destino = uvria_link_do_time(t, tipo);
        memset(destino, 0, UVRIA_BYTES_LINK_16);
        uvria_xstrlcpy(destino, link, UVRIA_BYTES_LINK_16);
    }
    memcpy(t->cores, copia.cores, sizeof t->cores);
    copia.id = t->id;
    uvria_CCustomData_DefaultTeamData(este, &copia);
    if (memcmp(&copia, t, sizeof copia) == 0) uvria_CCustomData_DeleteTeam(este, t);
    return true;
}

/* ---- apagar imagens ---- */

/* _ZN11CCustomData14DeleteTeamLogoEi @001ab798
*/
void uvria_CCustomData_DeleteTeamLogo(uvria_Editados_16 *este, int32_t time)
{
    uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    uvria_apaga_arquivo(docs, UVRIA_ARQ_ESCUDO_16, time);
    uvria_apaga_arquivo(docs, UVRIA_ARQ_MINIATURA_16, time);
    uvria_CDataBase_ReloadTeam(time);
    uvria_CCustomData_Save(este);
    uvria_CCustomData_FillFilesExistsArray(este);
}

/* apaga o uniforme baixado; o time que não está na lista não tem link para limpar */
static void uvria_apaga_uniforme(uvria_Editados_16 *este, int32_t time, int32_t arquivo, int32_t tipo)
{
    uvria_apaga_arquivo(uvria_CXGSFileSystem_FindFileSystem("DOCS:"), arquivo, time);
    uvria_TimeEditado_16 *t = NULL;
    for (int i = 0; i < este->total_times && !t; i++)
        if (este->times[i].id == time) t = &este->times[i];
    if (!t) return;
    memset(uvria_link_do_time(t, tipo), 0, UVRIA_BYTES_LINK_16);
    uvria_CDataBase_ReloadTeam(time);
    uvria_CDataBase_UpdateTeam(t, true, true);
    uvria_CCustomData_FillFilesExistsArray(este);
}

/* _ZN11CCustomData13DeleteHomeKitEi @001abb94 : guarda: time fora da lista. Morto: esse mesmo caso, em que a original cai
*/
void uvria_CCustomData_DeleteHomeKit(uvria_Editados_16 *este, int32_t time)
{
    uvria_apaga_uniforme(este, time, UVRIA_ARQ_CASA_16, UVRIA_CASA_16);
}

/* _ZN11CCustomData13DeleteAwayKitEi @001abca8 : guarda: time fora da lista. Morto: esse mesmo caso, em que a original cai
*/
void uvria_CCustomData_DeleteAwayKit(uvria_Editados_16 *este, int32_t time)
{
    uvria_apaga_uniforme(este, time, UVRIA_ARQ_FORA_16, UVRIA_FORA_16);
}

/* _ZN11CCustomData15DeleteHomeGKKitEi @001abdbc : guarda: time fora da lista. Morto: esse mesmo caso, em que a original cai
*/
void uvria_CCustomData_DeleteHomeGKKit(uvria_Editados_16 *este, int32_t time)
{
    uvria_apaga_uniforme(este, time, UVRIA_ARQ_GOLEIRO_CASA_16, UVRIA_GOLEIRO_CASA_16);
}

/* _ZN11CCustomData15DeleteAwayGKKitEi @001abed0 : guarda: time fora da lista. Morto: esse mesmo caso, em que a original cai
*/
void uvria_CCustomData_DeleteAwayGKKit(uvria_Editados_16 *este, int32_t time)
{
    uvria_apaga_uniforme(este, time, UVRIA_ARQ_GOLEIRO_FORA_16, UVRIA_GOLEIRO_FORA_16);
}

/* _ZN11CCustomData16DeleteTeamAssetsEi @001ab878 : tudo que foi baixado para o time; as placas, que são de todos, vão junto
*/
void uvria_CCustomData_DeleteTeamAssets(uvria_Editados_16 *este, int32_t time)
{
    static const uint8_t uvria_ordem[7] = {UVRIA_ARQ_ESCUDO_16, UVRIA_ARQ_MINIATURA_16, UVRIA_ARQ_PLACAS_16, UVRIA_ARQ_CASA_16, UVRIA_ARQ_GOLEIRO_CASA_16, UVRIA_ARQ_FORA_16, UVRIA_ARQ_GOLEIRO_FORA_16};
    (void)este;
    uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    uvria_XGSMutex_Lock(&uvria_XGS_pTex->trava);
    for (int i = 0; i < 7; i++) uvria_apaga_arquivo(docs, uvria_ordem[i], time);
    uvria_XGSMutex_Unlock(&uvria_XGS_pTex->trava);
}

/* _ZN11CCustomData5ResetEv @001abfe4
*/
void uvria_CCustomData_Reset(uvria_Editados_16 *este)
{
    char nome[256];
    uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    docs->vt->Delete(docs, uvria_caminhos[UVRIA_ARQ_PLACAS_16]);
    memset(este->placas, 0, sizeof este->placas);
    uvria_CCustomData_FillFilesExistsArray(este);
    uvria_CCustomData_Save(este);
    if (!este->total_times && !este->total_ligas && !este->total_jogadores) return;
    if (este->total_times) {
        for (int i = 0; i < este->total_times; i++) {
            uvria_CCustomData_DeleteTeamAssets(este, este->times[i].id);
            uvria_CDataBase_ReloadTeam(este->times[i].id);
        }
        if (este->times) uvria_apaga_vetor(este->times);
        este->times = NULL;
        este->total_times = 0;
    }
    if (este->total_jogadores) {
        if (este->jogadores) uvria_apaga_vetor(este->jogadores);
        este->jogadores = NULL;
        este->total_jogadores = 0;
    }
    if (este->total_ligas) {
        for (int i = 0; i < este->total_ligas; i++) uvria_apaga_escudo_da_liga(este, este->ligas[i].id);
        if (este->ligas) uvria_apaga_vetor(este->ligas);
        este->ligas = NULL;
        este->total_ligas = 0;
    }
    docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if (docs) {
        snprintf(nome, sizeof nome, uvria_CUSTOMDATA_FILENAME, este->vaga);
        docs->vt->Delete(docs, nome);
        snprintf(nome, sizeof nome, uvria_CUSTOMDATA_FILENAME_TEMP, este->vaga);
        docs->vt->Delete(docs, nome);
    }
    uvria_CCustomData_FillFilesExistsArray(este);
}

/* ---- quais imagens estão no aparelho ---- */

/* _ZN11CCustomData16CustomFileExistsE15ECustomFileTypei @001a9964
*/
bool uvria_CCustomData_CustomFileExists(const uvria_Editados_16 *este, int32_t tipo, int32_t id)
{
    (void)este;
    if (!UVRIA_ARQUIVOS) return false;
    if (tipo == UVRIA_ARQ_PLACAS_16) {
        int32_t total = uvria_CDataBase_GetTeamCount();
        return UVRIA_ARQUIVOS[total + UVRIA_LIGAS_EDITAVEIS_16].existe[UVRIA_ARQ_PLACAS_16];
    }
    if (tipo == UVRIA_ARQ_LIGA_16) {
        for (int i = 0; i < uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16 + 1; i++)
            if (UVRIA_ARQUIVOS[i].liga == id) return UVRIA_ARQUIVOS[i].existe[UVRIA_ARQ_LIGA_16];
        return false;
    }
    for (int i = 0; i < uvria_CDataBase_GetTeamCount(); i++)
        if (UVRIA_ARQUIVOS[i].time == id) return UVRIA_ARQUIVOS[i].existe[tipo];
    return false;
}

/* marca as imagens do time que estão no aparelho */
static void uvria_marca_arquivo_do_time(int32_t tipo, int32_t id)
{
    char nome[128];
    for (int i = 0; i < uvria_CDataBase_GetTeamCount(); i++) {
        uvria_ArquivosDoTime_16 *a = &UVRIA_ARQUIVOS[i];
        if (a->time != id) continue;
        snprintf(nome, sizeof nome, uvria_caminhos[tipo], id);
        if (!uvria_CXGSFileSystem_FileExists(nome)) return;
        a->existe[tipo] = true;
    }
}

/* _ZN11CCustomData13NewCustomFileE15ECustomFileTypei @001a9684
*/
void uvria_CCustomData_NewCustomFile(uvria_Editados_16 *este, int32_t tipo, int32_t id)
{
    char nome[128];
    (void)este;
    if (tipo == UVRIA_ARQ_LIGA_16) {
        for (int i = uvria_CDataBase_GetTeamCount(); i < uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16 + 1; i++) {
            uvria_ArquivosDoTime_16 *a = &UVRIA_ARQUIVOS[i];
            if (a->liga != id) continue;
            snprintf(nome, sizeof nome, uvria_caminhos[tipo], id);
            if (!uvria_CXGSFileSystem_FileExists(nome)) return;
            a->existe[tipo] = true;
        }
    } else if (tipo == UVRIA_ARQ_PLACAS_16) {
        uvria_ArquivosDoTime_16 *a = &UVRIA_ARQUIVOS[uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16];
        if (uvria_CXGSFileSystem_FileExists(uvria_caminhos[tipo])) a->existe[tipo] = true;
    } else uvria_marca_arquivo_do_time(tipo, id);
}

/* o escudo que o jogo baixa sozinho; sem versão conhecida, procura a 2090 */
static bool uvria_escudo_do_jogo(int32_t time, const char *formato)
{
    char nome[256];
    const uvria_EscudoBaixado_16 *info = uvria_CCustomDownloadFiles_GetFileInfo(uvria_CDownloads_GetDownloadFileInfo(10), time);
    snprintf(nome, sizeof nome, formato, time, info ? info->versao : 2090);
    return uvria_CXGSFileSystem_FileExists(nome);
}

/* _ZN11CCustomData20FillFilesExistsArrayEv @001a878c
*/
void uvria_CCustomData_FillFilesExistsArray(uvria_Editados_16 *este)
{
    char nome[256];
    if (UVRIA_ARQUIVOS) {
        uvria_apaga_vetor(UVRIA_ARQUIVOS);
        UVRIA_ARQUIVOS = NULL;
    }
    UVRIA_ARQUIVOS = uvria_novo_vetor((uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16 + 1) * sizeof *UVRIA_ARQUIVOS, 0, 0);
    int32_t ultimo = uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16;
    for (int i = 0; i <= ultimo; i++) {
        uvria_ArquivosDoTime_16 *a = &UVRIA_ARQUIVOS[i];
        int32_t liga = -1;
        if (i < uvria_CDataBase_GetTeamCount()) a->time = uvria_CDataBase_GetTeam(i)->id;
        else if (i < uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16) {
            liga = i - uvria_CDataBase_GetTeamCount();
            a->time = -2;
        } else a->time = -1;
        a->liga = liga;
        memset(a->existe, 0, sizeof a->existe);
        a->baixado = a->miniatura_baixada = false;
        if (i < uvria_CDataBase_GetTeamCount()) {
            static const uint8_t uvria_tipos[6] = {UVRIA_ESCUDO_16, UVRIA_ESCUDO_16, UVRIA_CASA_16, UVRIA_FORA_16, UVRIA_GOLEIRO_CASA_16, UVRIA_GOLEIRO_FORA_16};
            for (int arquivo = 0; arquivo < 6; arquivo++)
                for (int j = 0; j < este->total_times; j++) {
                    if (este->times[j].id != a->time) continue;
                    bool existe = false;
                    if (uvria_xstrlen(uvria_link_do_time(&este->times[j], uvria_tipos[arquivo]))) {
                        snprintf(nome, sizeof nome, uvria_caminhos[arquivo], a->time);
                        existe = uvria_CXGSFileSystem_FileExists(nome);
                    }
                    a->existe[arquivo] = existe;
                    break;
                }
            a->baixado = uvria_escudo_do_jogo(a->time, "DOCS:/t%i_%i_custom.png");
            a->miniatura_baixada = uvria_escudo_do_jogo(a->time, "DOCS:/t%i_%i_custom_thumb.png");
        } else if (i < uvria_CDataBase_GetTeamCount() + UVRIA_LIGAS_EDITAVEIS_16) {
            liga = a->liga;
            if (liga >= 0 && este->ligas && liga < este->total_ligas && uvria_xstrlen(este->ligas[liga].endereco_escudo)) {
                snprintf(nome, sizeof nome, uvria_caminhos[UVRIA_ARQ_LIGA_16], liga);
                if (uvria_CXGSFileSystem_FileExists(nome)) a->existe[UVRIA_ARQ_LIGA_16] = true;
            }
        } else a->existe[UVRIA_ARQ_PLACAS_16] = uvria_CXGSFileSystem_FileExists(uvria_caminhos[UVRIA_ARQ_PLACAS_16]);
    }
}

/* ---- gravar e ler ---- */

/* _ZN11CCustomData4SaveEv @001aa9ec : grava no temporário e só depois troca o arquivo
*/
bool uvria_CCustomData_Save(uvria_Editados_16 *este)
{
    char nome[256], temporario[256];
    uvria_SYSCORE_SetGameDirectory(2);
    snprintf(temporario, sizeof temporario, uvria_CUSTOMDATA_FILENAME_TEMP, este->vaga);
    snprintf(nome, sizeof nome, uvria_CUSTOMDATA_FILENAME, este->vaga);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(temporario, "wb", 0);
    if (!f || !f->vt->aberto(f)) return false;
    if (f->vt->aberto(f)) {
        f->vt->Write(f, &este->total_ligas, 4);
        f->vt->Write(f, este->ligas, (uint32_t)(este->total_ligas * sizeof *este->ligas));
        f->vt->Write(f, &este->total_times, 4);
        f->vt->Write(f, este->times, (uint32_t)(este->total_times * sizeof *este->times));
        f->vt->Write(f, &este->total_jogadores, 4);
        f->vt->Write(f, este->jogadores, (uint32_t)(este->total_jogadores * sizeof *este->jogadores));
        f->vt->Write(f, este->placas, sizeof este->placas);
    }
    f->vt->destroi_e_apaga(f);
    uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS");
    if (uvria_apagou(docs->vt->Delete(docs, nome)) && docs->vt->Copy(docs, temporario, nome, 0) == 0) docs->vt->Delete(docs, temporario);
    return true;
}

/* abre o arquivo da vaga; NULL se não existe ou não abriu */
static uvria_CXGSFile *uvria_abre_editados(const uvria_Editados_16 *este, const char *formato)
{
    char nome[256];
    uvria_SYSCORE_SetGameDirectory(2);
    snprintf(nome, sizeof nome, formato, este->vaga);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!f || f->vt->aberto(f)) return f;
    f->vt->destroi_e_apaga(f);
    return NULL;
}

/* _ZN11CCustomData4LoadE9ESaveSlot @001a8450 : a vaga pedida é ignorada, é sempre a 0
*/
bool uvria_CCustomData_Load(uvria_Editados_16 *este, int32_t vaga)
{
    (void)vaga;
    if (este->carregado) return true;
    este->versao = este->vaga = 0;
    uvria_CXGSFile *f = uvria_abre_editados(este, uvria_CUSTOMDATA_FILENAME);
    if (!f) f = uvria_abre_editados(este, uvria_CUSTOMDATA_FILENAME_TEMP);
    if (!f) {
        uvria_CCustomData_FillFilesExistsArray(este);
        return false;
    }
    memset(este->placas, 0, sizeof este->placas);
    if (f->vt->aberto(f)) {
        f->vt->Read(f, &este->total_ligas, 4);
        este->ligas = uvria_novo_vetor(este->total_ligas * sizeof *este->ligas, 0, 0);
        f->vt->Read(f, este->ligas, (uint32_t)(este->total_ligas * sizeof *este->ligas));
        f->vt->Read(f, &este->total_times, 4);
        if (este->total_times > 0) este->times = uvria_novo_vetor(este->total_times * sizeof *este->times, 0, 0);
        f->vt->Read(f, este->times, (uint32_t)(este->total_times * sizeof *este->times));
        f->vt->Read(f, &este->total_jogadores, 4);
        if (este->total_jogadores > 0) {
            este->jogadores = uvria_novo_vetor(este->total_jogadores * sizeof *este->jogadores, 0, 0);
            f->vt->Read(f, este->jogadores, (uint32_t)(este->total_jogadores * sizeof *este->jogadores));
        }
        f->vt->Read(f, este->placas, sizeof este->placas);
        f->vt->destroi_e_apaga(f);
    }
    uvria_CCustomData_FillFilesExistsArray(este);
    return este->carregado = true;
}

/* ---- trocar tudo por uma imagem PNG ---- */

static void uvria_avisa(int32_t mensagem)
{
    const uvria_letra *titulo = uvria_FTSstring(0x93b);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(mensagem), 0, NULL, 0, 0x80, false);
}

/* _ZN11CCustomData21RetrieveClipboardDataERbbS0_ @001aac50 : os dados escondidos na imagem copiada; NULL se não servem
*/
void *uvria_CCustomData_RetrieveClipboardData(bool *valido, bool avisa, bool *tem_imagem)
{
    uvria_CXGSClipboardData imagem, dados;
    void *copia = NULL;
    uvria_CXGSClipboardData_cria(&imagem);
    *valido = true;
    *tem_imagem = false;
    if (uvria_XGSClipboard_GetPngFromClipboard(&imagem) == 0) {
        *tem_imagem = true;
        if (avisa) {
            uvria_CXGSClipboardData_cria(&dados);
            if (uvria_XGSClipboard_DecodeDataFromPng(&imagem, &dados) == 0) {
                const uvria_CabecaDaImagem_16 *c = &((const uvria_ImagemColada_16 *)uvria_CXGSClipboardData_GetDataPtr(&dados))->cabeca;
                if (c->assinatura != *uvria_sCustomTeamDataSignature) *valido = false;
                else {
                    uvria_CDataBase_GetMaxPlayerID();
                    uvria_CCustomData_ms_eRetrievedDataVersion = c->versao;
                    if (c->versao == 0) {
                        uint32_t bytes = c->ligas * sizeof(uvria_TCustomLeagueData) + c->times * sizeof(uvria_TimeEditado_16) + c->jogadores * sizeof(uvria_TCustomPlayerData) + sizeof *c + UVRIA_BYTES_LINK_16;
                        if (bytes != uvria_CXGSClipboardData_GetDataLen(&dados)) *valido = false;
                        else {
                            const uvria_TimeEditado_16 *times = (const uvria_TimeEditado_16 *)(c + 1);
                            const uvria_TCustomPlayerData *jogadores = (const uvria_TCustomPlayerData *)(times + c->times);
                            const uvria_TCustomLeagueData *ligas = (const uvria_TCustomLeagueData *)(jogadores + c->jogadores);
                            for (int i = 0; i < c->ligas; i++)
                                if (ligas[i].id < 0 || ligas[i].id > 26) *valido = false;
                        }
                    }
                }
                if (*valido && uvria_CCustomData_ms_eRetrievedDataVersion == 0) {
                    copia = uvria_novo_vetor(uvria_CXGSClipboardData_GetDataLen(&dados), 0, 0);
                    const void *origem = uvria_CXGSClipboardData_GetDataPtr(&dados);
                    memcpy(copia, origem, uvria_CXGSClipboardData_GetDataLen(&dados));
                } else uvria_avisa(*valido ? 0x5e9 : 0x79f);
            }
            uvria_CXGSClipboardData_destroi(&dados);
        }
    }
    uvria_CXGSClipboardData_destroi(&imagem);
    return copia;
}

static void uvria_escolhe(uvria_EscolhaParaBaixar_16 *escolhas, int32_t *total, int32_t id, int32_t tipo, const uvria_letra *link)
{
    if (!uvria_xstrlen(link)) return;
    escolhas[*total].id = id;
    escolhas[(*total)++].tipo = tipo;
}

/* _ZN11CCustomData18ApplyClipboardDataEPcRi @001a9e88 : aplica o que veio na imagem e devolve o que falta baixar
*/
uvria_ItemParaBaixar_16 *uvria_CCustomData_ApplyClipboardData(uvria_Editados_16 *este, const uvria_CabecaDaImagem_16 *colado, int32_t *total)
{
    static const uint8_t uvria_ordem[5] = {UVRIA_ESCUDO_16, UVRIA_CASA_16, UVRIA_GOLEIRO_CASA_16, UVRIA_FORA_16, UVRIA_GOLEIRO_FORA_16};
    uvria_EscolhaParaBaixar_16 *escolhas = NULL;
    if (colado) {
        if (uvria_CCustomData_ms_eRetrievedDataVersion == 0) {
            int32_t cabem = colado->times * 5 + colado->ligas + 1;
            escolhas = uvria_novo_vetor(cabem * sizeof *escolhas, 0, 0);
            for (int i = 0; i < cabem; i++) escolhas[i].id = escolhas[i].tipo = -1;
            const uvria_TimeEditado_16 *times = (const uvria_TimeEditado_16 *)(colado + 1);
            const uvria_TCustomPlayerData *jogadores = (const uvria_TCustomPlayerData *)(times + colado->times);
            const uvria_TCustomLeagueData *ligas = (const uvria_TCustomLeagueData *)(jogadores + colado->jogadores);
            const uvria_letra *placas = (const uvria_letra *)(ligas + colado->ligas);
            for (int i = 0; i < colado->times; i++) {
                uvria_CCustomData_UpdateTeam(este, &times[i], uvria_CCustomData_ms_eRetrievedDataVersion, true);
                for (int j = 0; j < 5; j++) uvria_escolhe(escolhas, total, times[i].id, uvria_ordem[j], uvria_link_do_time((uvria_TimeEditado_16 *)&times[i], uvria_ordem[j]));
            }
            for (int i = 0; i < colado->jogadores; i++) uvria_CCustomData_UpdatePlayer(este, &jogadores[i], uvria_CCustomData_ms_eRetrievedDataVersion);
            for (int i = 0; i < colado->ligas; i++) {
                uvria_CCustomData_UpdateLeague(este, &ligas[i], uvria_CCustomData_ms_eRetrievedDataVersion);
                uvria_escolhe(escolhas, total, ligas[i].id, UVRIA_ESCUDO_DA_LIGA_16, ligas[i].endereco_escudo);
            }
            uvria_xstrcpy(este->placas, placas);
            uvria_CCustomData_Save(este);
            if (uvria_xstrlen(placas)) escolhas[(*total)++].tipo = UVRIA_PLACAS_16;
        }
        uvria_CCustomData_Save(este);
    }
    if (*total == 0) return NULL;
    uvria_EscolhaParaBaixar_16 *certas = uvria_novo_vetor(*total * sizeof *certas, 0, 0);
    memcpy(certas, escolhas, *total * sizeof *certas);
    if (escolhas) uvria_apaga_vetor(escolhas);
    int32_t baixar;
    return uvria_CCustomData_GetCustomDownloadData(este, -1, &baixar, certas, *total);
}

/* _ZN11CCustomData17EmailDataCallbackEiPv @001a9aac : manda por e-mail a imagem com os dados; 0 é sim
*/
bool uvria_CCustomData_EmailDataCallback(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta != 0) return false;
    const uvria_CCustomData *e = uvria_CDataBase_ms_pInstance->personalizados;
    uvria_CabecaDaImagem_16 cabeca = {.assinatura = *uvria_sCustomTeamDataSignature};
    cabeca.versao = uvria_CDataBase_GetCustomDataVersion();
    cabeca.times = e->total_times;
    cabeca.jogadores = e->total_jogadores;
    cabeca.ligas = e->total_ligas;
    uint32_t bytes_times = cabeca.times * sizeof *e->times, bytes_jogadores = cabeca.jogadores * sizeof *e->jogadores, bytes_ligas = cabeca.ligas * sizeof *e->ligas;
    uint32_t bytes = sizeof cabeca + bytes_times + bytes_jogadores + bytes_ligas + sizeof e->endereco_placas;
    uint8_t *tudo = uvria_novo_vetor(bytes, 0, 0), *p = tudo;
    memcpy(p, &cabeca, sizeof cabeca);
    p += sizeof cabeca;
    memcpy(p, e->times, bytes_times);
    p += bytes_times;
    memcpy(p, e->jogadores, bytes_jogadores);
    p += bytes_jogadores;
    memcpy(p, e->ligas, bytes_ligas);
    p += bytes_ligas;
    memcpy(p, e->endereco_placas, sizeof e->endereco_placas);
    uvria_CXGSClipboardData dados, imagem;
    uvria_CXGSClipboardData_cria_emprestado(&dados, tudo, bytes);
    uvria_CXGSClipboardData_cria(&imagem);
    if (uvria_XGSClipboard_EncodeDataToPng(&dados, &imagem, &uvria_imagem_da_capa, 0, 0) == 0) {
        char anexo[256], caminho[256], texto[512];
        snprintf(anexo, sizeof anexo, "FirstTouch_TeamData.png");
        snprintf(caminho, sizeof caminho, "DOCS:%s", anexo);
        uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(caminho, "wb", 0);
        if (f) {
            const void *png = uvria_CXGSClipboardData_GetDataPtr(&imagem);
            f->vt->Write(f, png, uvria_CXGSClipboardData_GetDataLen(&imagem));
            f->vt->destroi_e_apaga(f);
            uvria_Java_16 *java = uvria_AndroidApp_GetJNI();
            void *classe = uvria_AndroidApp_FindJavaClass("EmailManager");
            uvria_UnicodeToAscii(texto, uvria_FTSstring(0x3cb), sizeof texto, '_');
            void *titulo = java->vt->NewStringUTF(java, texto);
            uvria_UnicodeToAscii(texto, uvria_FTSstring(0x3cc), sizeof texto, '_');
            void *corpo = java->vt->NewStringUTF(java, texto);
            void *arquivo = java->vt->NewStringUTF(java, anexo);
            void *metodo = java->vt->GetStaticMethodID(java, classe, "EmailAttachment", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
            uvria__JNIEnv_CallStaticVoidMethod(java, classe, metodo, titulo, corpo, arquivo);
        }
    }
    if (tudo) uvria_apaga_vetor(tudo);
    uvria_CXGSClipboardData_destroi(&imagem);
    uvria_CXGSClipboardData_destroi(&dados);
    return false;
}

/* ---- baixar as imagens dos links ---- */

static bool uvria_foi_escolhido(const uvria_EscolhaParaBaixar_16 *escolhas, int32_t total, int32_t id, int32_t tipo)
{
    if (!escolhas) return true;
    for (int i = 0; i < total; i++)
        if (escolhas[i].tipo == tipo && (tipo == UVRIA_PLACAS_16 || escolhas[i].id == id)) return true;
    return false;
}
static bool uvria_time_na_liga(int32_t time, int32_t liga)
{
    if (liga == -1) return true;
    int32_t total = uvria_CDataBase_GetLeagueTeamCount(liga);
    const int32_t *ids = uvria_CDataBase_GetLeagueTeamIDs(liga);
    bool achou = false;
    for (int i = 0; i < total; i++) achou |= ids[i] == time;
    return achou;
}

/* _ZN11CCustomData21GetCustomDownloadDataEiRiP27TCustomDownloadOverrideTypei @001a8be0 : liga -1 é tudo; com escolhas, só o que está nelas
*/
uvria_ItemParaBaixar_16 *uvria_CCustomData_GetCustomDownloadData(uvria_Editados_16 *este, int32_t liga, int32_t *total, const uvria_EscolhaParaBaixar_16 *escolhas, int32_t total_escolhas)
{
    static const uint8_t uvria_conta[5] = {UVRIA_ESCUDO_16, UVRIA_CASA_16, UVRIA_GOLEIRO_CASA_16, UVRIA_FORA_16, UVRIA_GOLEIRO_FORA_16};
    *total = 0;
    if (liga == -1 && uvria_xstrlen(este->placas) && uvria_foi_escolhido(escolhas, total_escolhas, 0, UVRIA_PLACAS_16)) ++*total;
    for (int i = 0; i < este->total_times; i++) {
        uvria_TimeEditado_16 *t = &este->times[i];
        if (!uvria_time_na_liga(t->id, liga)) continue;
        for (int j = 0; j < 5; j++)
            if (uvria_xstrlen(uvria_link_do_time(t, uvria_conta[j])) && uvria_foi_escolhido(escolhas, total_escolhas, t->id, uvria_conta[j])) ++*total;
    }
    for (int i = 0; i < uvria_CDataBase_GetCustomLeagueCount(); i++) {
        const uvria_TCustomLeagueData *l = uvria_CDataBase_GetCustomLeagueDataByIndex(i);
        if ((liga == -1 || l->id == liga) && uvria_xstrlen(l->endereco_escudo) && uvria_foi_escolhido(escolhas, total_escolhas, l->id, UVRIA_ESCUDO_DA_LIGA_16)) ++*total;
    }
    if (!*total) return NULL;

    uvria_ItemParaBaixar_16 *itens = uvria_novo_vetor(*total * sizeof *itens, 0, 0);
    int32_t n = 0;
    const uvria_letra *placas = uvria_CDataBase_GetAdboardsURL();
    if (liga == -1 && uvria_xstrlen(placas) && uvria_foi_escolhido(escolhas, total_escolhas, 0, UVRIA_PLACAS_16)) {
        itens[n].tipo = UVRIA_PLACAS_16;
        itens[n].desconhecido_1cb8 = false;
        uvria_xstrcpy(itens[n++].link, placas);
    }
    for (int i = 0; i < este->total_times; i++) {
        uvria_TimeEditado_16 *t = uvria_CDataBase_GetCustomTeamDataByIndex(i);
        if (!uvria_time_na_liga(t->id, liga)) continue;
        for (int tipo = 0; tipo <= UVRIA_GOLEIRO_FORA_16; tipo++) {
            const uvria_letra *link = uvria_link_do_time(t, tipo);
            if (!uvria_xstrlen(link) || !uvria_foi_escolhido(escolhas, total_escolhas, t->id, tipo)) continue;
            itens[n].time = *t;
            uvria_xstrcpy(itens[n].link, link);
            itens[n].desconhecido_1cb8 = false;
            itens[n++].tipo = tipo;
        }
    }
    for (int i = 0; i < uvria_CDataBase_GetCustomLeagueCount(); i++) {
        const uvria_TCustomLeagueData *l = uvria_CDataBase_GetCustomLeagueDataByIndex(i);
        if ((liga != -1 && l->id != liga) || !uvria_xstrlen(l->endereco_escudo) || !uvria_foi_escolhido(escolhas, total_escolhas, l->id, UVRIA_ESCUDO_DA_LIGA_16)) continue;
        itens[n].liga = *l;
        uvria_xstrcpy(itens[n].link, l->endereco_escudo);
        itens[n++].tipo = UVRIA_ESCUDO_DA_LIGA_16;
    }
    return itens;
}

/* _ZN11CCustomData30SetupRefreshPasteDownloadArrayEP19TCustomDownloadDataii @001ad954 : começa a fila; sem itens prontos, monta com os links da liga
*/
void uvria_CCustomData_SetupRefreshPasteDownloadArray(uvria_ItemParaBaixar_16 *itens, int32_t total, int32_t liga)
{
    uvria_FilaParaBaixar_16 *f = &uvria_CCustomData_ms_tRefreshPasteInfo;
    *f = (uvria_FilaParaBaixar_16){.bytes_total = 1, .tipo = -1};
    if (!itens) {
        f->itens = uvria_CDataBase_GetCustomDownloadData(liga, &f->faltam, NULL, 0);
        f->total = f->faltam;
    } else {
        f->total = f->faltam = total;
        if (!total) return;
        f->itens = uvria_novo_vetor(total * sizeof *itens, 0, 0);
        memcpy(f->itens, itens, f->total * sizeof *itens);
        uvria_apaga_vetor(itens);
    }
    if (!f->total) return;
    uvria_letra texto[256];
    uvria_FESU_GetImageDownloadString(texto, liga == -1 ? f->id : liga, 0, f->total, f->itens[0].tipo);
    uvria_CFELoadingDialog_Init(5, uvria_FTSstring(0x561), NULL, false);
    uvria_CFELoadingDialog_SetBodyText(texto);
    uvria_CFELoadingDialog_SetCancelCallback(uvria_CCustomData_CancelRefreshPasteDownloadsCallback);
}

/* _ZN11CCustomData22RefreshPasteAssetsFailEPv @001ad7a0 : link que não deu certo é apagado
*/
void uvria_CCustomData_RefreshPasteAssetsFail(uvria_BaixandoAgora_16 *qual)
{
    uvria_FilaParaBaixar_16 *f = &uvria_CCustomData_ms_tRefreshPasteInfo;
    qual->falhou = true;
    if (qual->tipo >= 0 && qual->tipo <= UVRIA_GOLEIRO_FORA_16) {
        uvria_TimeEditado_16 *t = uvria_CDataBase_GetCustomTeamData(qual->id);
        uvria_xstrlcpy(uvria_link_do_time(t, qual->tipo), u"", 512);
        uvria_CDataBase_UpdateTeam(t, true, true);
    } else if (qual->tipo == UVRIA_ESCUDO_DA_LIGA_16) {
        uvria_TCustomLeagueData *l = uvria_CDataBase_GetCustomLeagueData(qual->id);
        uvria_xstrlcpy(l->endereco_escudo, u"", 512);
        uvria_CDataBase_UpdateLeague(l);
    } else if (qual->tipo == UVRIA_PLACAS_16) uvria_CDataBase_UpdateAdboardsURL(NULL);
    f->baixando = 0;
    f->faltam--;
    f->id = qual->id;
    f->feitos = f->total - f->faltam;
}

/* _ZN11CCustomData25ProcessRefreshPasteAssetsEv @001ad3e4 : põe o próximo da fila para baixar
*/
void uvria_CCustomData_ProcessRefreshPasteAssets(void)
{
    uvria_FilaParaBaixar_16 *f = &uvria_CCustomData_ms_tRefreshPasteInfo;
    uvria_BaixandoAgora_16 *d = &uvria_CCustomData_ms_tCurrentDownload;
    if (f->baixando != 0 || f->faltam <= 0) return;
    uvria_ItemParaBaixar_16 *item = &f->itens[f->faltam - 1];
    if (d->falhou) f->falhas++;
    const uvria_letra *link = NULL;
    int32_t id = 0, tipo = item->tipo;
    if (tipo >= 0 && tipo <= UVRIA_GOLEIRO_FORA_16) {
        id = item->time.id;
        link = uvria_link_do_time(&item->time, tipo);
    } else if (tipo == UVRIA_ESCUDO_DA_LIGA_16) {
        id = item->liga.id;
        link = item->liga.endereco_escudo;
    } else if (tipo == UVRIA_PLACAS_16) {
        link = uvria_CDataBase_GetAdboardsURL();
        id = -1;
    }
    uvria_letra texto[256];
    uvria_FESU_GetImageDownloadString(texto, id, f->feitos, f->total, item->tipo);
    uvria_CFELoadingDialog_SetBodyText(texto);
    if (uvria_CXGSHttpDownload_GetDownloadProgress(uvria_CCustomData_ms_pHttpDownload) == 1) return;
    d->id = id;
    d->tipo = item->tipo;
    d->ao_terminar = uvria_CCustomData_RefreshPasteAssetsComplete;
    d->ao_falhar = uvria_CCustomData_RefreshPasteAssetsFail;
    d->ao_andar = uvria_CCustomData_RefreshPasteAssetsProcess;
    uvria_xstrlen(link);
    uvria_xstrlcpy(d->link, link, UVRIA_BYTES_LINK_16);
    d->ativo = uvria_CXGSHttpDownload_StartDownload(uvria_CCustomData_ms_pHttpDownload, link, 0x100000, 0x200, false);
    if (d->ativo) f->baixando = 1;
    else {
        f->falhas++;
        f->faltam--;
    }
    f->tipo = item->tipo;
}

static void uvria_limites_da_imagem(int32_t tipo, int32_t *menor, int32_t *maior_largura, int32_t *maior_altura)
{
    bool placas = tipo == UVRIA_PLACAS_16;
    *menor = placas ? 128 : 256;
    *maior_largura = placas ? 1024 : 512;
    *maior_altura = placas ? 128 : 512;
}
static uint32_t uvria_troca_vermelho_e_azul(uint32_t cor)
{
    return (cor & 0xff00ff00) | (cor & 0xff) << 16 | (cor >> 16 & 0xff);
}
static void uvria_solta_textura(uvria_CXGSTexture *t)
{
    uvria_CXGSTexture_destroi(t);
    uvria_apaga(t);
}
/* a imagem no tamanho pedido, gravada em PNG no lugar da antiga */
static bool uvria_grava_imagem(uvria_CXGSTexture *t, const char *nome)
{
    if (uvria_CXGSFileSystem_FileExists(nome)) {
        uvria_Pasta_16 *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
        docs->vt->Delete(docs, nome);
    }
    if (!uvria_CXGSTexture_SaveName(t, nome, 2)) return false;
    if (t) uvria_solta_textura(t);
    return true;
}
static uvria_CXGSTexture *uvria_muda_tamanho(uvria_CXGSTexture *origem, int32_t largura, int32_t altura)
{
    uvria_CXGSTexture *t = uvria_CXGSTexture_cria_dimensoes(uvria_novo(sizeof *t, 0, 0), largura, altura, 1, 3, 0, false);
    uvria_FETU_ResizeTexture_filtrada(origem, t);
    return t;
}

/* _ZN11CCustomData9SaveImageEP16CXGSHttpDownload19ECustomDownloadTypeiRiS3_ @001ac398 : 0 não é imagem, 1 grande demais, 2 pequena demais, 3 não gravou, 4 certo. Defeito da original: se não grava, a textura nova fica perdida. Guarda e morto: tipo que não existe, em que a original pede uma textura de tamanho -1
*/
int32_t uvria_CCustomData_SaveImage(uvria_Editados_16 *este, uvria_CXGSHttpDownload *baixado, int32_t tipo, int32_t id, int32_t *largura, int32_t *altura)
{
    static const uint8_t uvria_arquivos[UVRIA_DOWNLOADS_16] = {UVRIA_ARQ_ESCUDO_16, UVRIA_ARQ_CASA_16, UVRIA_ARQ_FORA_16, UVRIA_ARQ_GOLEIRO_CASA_16, UVRIA_ARQ_GOLEIRO_FORA_16, UVRIA_ARQ_LIGA_16, UVRIA_ARQ_PLACAS_16};
    if (tipo < 0 || tipo >= UVRIA_DOWNLOADS_16) return 0;
    uvria_OpcoesTextura opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    opcoes.opcao8 = opcoes.opcao4 = 1;
    opcoes.desconhecido_00 = opcoes.desconhecido_04 = 3;
    const void *dados = uvria_CXGSHttpDownload_GetData(baixado);
    uvria_CXGSTexture *t = uvria_CXGSTexture_LoadBuffer(dados, uvria_CXGSHttpDownload_GetDataSize(baixado), &opcoes, NULL, false);
    if (!t) return 0;
    *largura = t->largura;
    *altura = t->altura;
    uvria_apaga(uvria_CXGSTexture_destroi(t));
    int32_t menor, maior_largura, maior_altura;
    uvria_limites_da_imagem(tipo, &menor, &maior_largura, &maior_altura);
    if (*largura > maior_largura || *altura > maior_altura) return 1;
    if (*largura < menor || *altura < menor) return 2;
    dados = uvria_CXGSHttpDownload_GetData(baixado);
    t = uvria_CXGSTexture_LoadBuffer(dados, uvria_CXGSHttpDownload_GetDataSize(baixado), &opcoes, NULL, false);
    if (!t) return 0;
    if (t->formato != 3) {
        uvria_solta_textura(t);
        return 0;
    }
    char nome[256];
    int32_t arquivo = uvria_arquivos[tipo], w = 512, h = 512;
    snprintf(nome, sizeof nome, uvria_caminhos[arquivo], id);
    if (tipo == UVRIA_ESCUDO_16 || tipo == UVRIA_ESCUDO_DA_LIGA_16) w = h = 256;
    if (tipo == UVRIA_PLACAS_16) {
        w = 1024;
        h = 128;
    }
    if (t->largura < w || t->largura < h) {     /* a menor potência de 2 em que o lado menor cabe */
        int32_t lado = (t->largura < t->altura ? t->largura : t->altura) - 1;
        for (int i = 1; i <= 16; i *= 2) lado |= lado >> i;
        w = h = lado + 1;
    }
    uvria_CXGSTexture *pronta = uvria_muda_tamanho(t, w, h);
    if (tipo >= UVRIA_CASA_16 && tipo <= UVRIA_GOLEIRO_FORA_16) {      /* a cor do número está pintada na imagem */
        uvria_TimeEditado_16 *time = uvria_CDataBase_GetCustomTeamData(id);
        int32_t y = h * 260 / 512;
        const uint32_t *numero = uvria_CXGSTexture_GetPixel(pronta, w * 478 / 512, y), *contorno = uvria_CXGSTexture_GetPixel(pronta, w * 492 / 512, y);
        time->cores[tipo - UVRIA_CASA_16][0] = uvria_troca_vermelho_e_azul(*numero);
        time->cores[tipo - UVRIA_CASA_16][1] = uvria_troca_vermelho_e_azul(*contorno);
        uvria_CDataBase_UpdateTeam(time, true, true);
    }
    int32_t resultado = 3;
    if (uvria_grava_imagem(pronta, nome)) {
        uvria_CCustomData_NewCustomFile(este, arquivo, id);
        resultado = 4;
        if (tipo == UVRIA_ESCUDO_16) {
            pronta = uvria_muda_tamanho(t, 64, 64);
            snprintf(nome, sizeof nome, uvria_caminhos[UVRIA_ARQ_MINIATURA_16], id);
            if (!uvria_grava_imagem(pronta, nome)) resultado = 3;
        }
    }
    uvria_solta_textura(t);
    if (resultado == 4 && tipo == UVRIA_ESCUDO_16) uvria_marca_arquivo_do_time(UVRIA_ARQ_MINIATURA_16, id);
    return resultado;
}

/* _ZN11CCustomData15ProcessDownloadEv @001acb30 : quando o download termina, grava a imagem, guarda o link e avisa o que deu errado
*/
void uvria_CCustomData_ProcessDownload(void)
{
    uvria_BaixandoAgora_16 *d = &uvria_CCustomData_ms_tCurrentDownload;
    if (!d->ativo) return;
    int andamento = uvria_CXGSHttpDownload_GetDownloadProgress(uvria_CCustomData_ms_pHttpDownload);
    if (andamento >= 3 && andamento <= 6) {
        d->ativo = false;
        d->ao_falhar(d);
        uvria_CXGSHttpDownload_FreeData(uvria_CCustomData_ms_pHttpDownload);
        return;
    }
    if (andamento == 1) {
        void (*ao_andar)(int32_t, int32_t, int32_t) = d->ao_andar;
        int32_t id = d->id, bytes = uvria_CXGSHttpDownload_GetDataSize(uvria_CCustomData_ms_pHttpDownload);
        ao_andar(id, bytes, uvria_CXGSHttpDownload_GetExpectedDataSize(uvria_CCustomData_ms_pHttpDownload));
        return;
    }
    if (andamento != 2) return;
    d->ativo = false;
    d->falhou = true;
    int32_t menor = -1, maior_largura = -1, maior_altura = -1, id = -1, largura, altura;
    uvria_TimeEditado_16 *time = NULL;
    uvria_TCustomLeagueData *liga = NULL;
    uvria_letra *link = NULL;
    if (d->tipo >= 0 && d->tipo < UVRIA_DOWNLOADS_16) uvria_limites_da_imagem(d->tipo, &menor, &maior_largura, &maior_altura);
    if (d->tipo >= 0 && d->tipo <= UVRIA_GOLEIRO_FORA_16) {
        time = uvria_CDataBase_GetCustomTeamData(d->id);
        id = time->id;
        link = uvria_link_do_time(time, d->tipo);
    } else if (d->tipo == UVRIA_ESCUDO_DA_LIGA_16) {
        liga = uvria_CDataBase_GetCustomLeagueData(d->id);
        if (liga) uvria_g_tEditingLeague = *liga;
        else uvria_xstrcpy(uvria_g_tEditingLeague.nome, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, true));
        id = uvria_g_tEditingLeague.id;
        link = uvria_g_tEditingLeague.endereco_escudo;
    } else if (d->tipo == UVRIA_PLACAS_16) link = uvria_CDataBase_GetAdboardsURL();

    int32_t resultado = uvria_CDataBase_SaveCustomImage(uvria_CCustomData_ms_pHttpDownload, d->tipo, id, &largura, &altura);
    uvria_letra mensagem[1024];
    if (resultado == 0) {
        if (time) {
            uvria_xstrlcpy(link, u"", 512);
            uvria_CDataBase_UpdateTeam(time, true, true);
        } else if (d->tipo == UVRIA_ESCUDO_DA_LIGA_16) {
            uvria_xstrlcpy(liga->endereco_escudo, u"", 512);
            uvria_CDataBase_UpdateLeague(liga);
        } else if (d->tipo == UVRIA_PLACAS_16) uvria_CDataBase_UpdateAdboardsURL(u"");
        d->falhou = false;
        uvria_avisa(0x55f);
    } else if (resultado == 1 || resultado == 2) {
        if (resultado == 1) {
            uvria_xstrlcpy(link, u"", 512);
            if (d->tipo == UVRIA_PLACAS_16) uvria_CDataBase_UpdateAdboardsURL(link);
            else if (d->tipo == UVRIA_ESCUDO_DA_LIGA_16) uvria_CDataBase_UpdateLeague(liga);
            else if (time) uvria_CDataBase_UpdateTeam(time, true, true);
            uvria_xsnprintf(mensagem, UVRIA_CABEM(mensagem), uvria_FTSstring(0x5db), largura, altura, maior_largura, maior_altura);
        } else uvria_xsnprintf(mensagem, UVRIA_CABEM(mensagem), uvria_FTSstring(0x755), largura, altura, menor, menor);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x93b), mensagem, 0, NULL, 0, 0x80, false);
    } else if (resultado == 3) uvria_avisa(0x507);
    else {
        d->falhou = false;
        uvria_xstrcpy(link, d->link);
        if (time) uvria_CDataBase_UpdateTeam(time, true, true);
        else if (liga) uvria_CDataBase_UpdateLeague(liga);
        else uvria_CDataBase_UpdateAdboardsURL(link);
    }
    d->ao_terminar(resultado, uvria_CCustomData_ms_pHttpDownload, d);
    uvria_CXGSHttpDownload_FreeData(uvria_CCustomData_ms_pHttpDownload);
    uvria_CXGSHttpDownload_Init(uvria_CCustomData_ms_pHttpDownload);
}
