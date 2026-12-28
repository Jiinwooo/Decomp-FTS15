/* Os arquivos que o jogo baixa: como cada um se confere e guarda a versão. */
#include "uvria_CConfig.h"
#include "uvria_CDownloadFileInfo.h"
#include "uvria_CXmlUtil.h"

enum { UVRIA_CABECALHO = 0x100, UVRIA_FALTOU_ESPACO = -5, UVRIA_ETIQUETA = 0x80, UVRIA_ETIQUETAS = 10 };

UVRIA_JOGO(_ZN7CConfig15ms_bInitialisedE) extern bool uvria_CConfig_ms_bInitialised;
UVRIA_JOGO(g_bInSafeMode) extern bool uvria_g_bInSafeMode;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(uncompress) extern int32_t uvria_uncompress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes, int32_t extra);
UVRIA_JOGO(_ZN16CXGSHttpDownload11GetDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7GetDataEv) extern void *uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN13CTextDatabase11GetFileNameE13ETextDatabasebib) extern const char *uvria_CTextDatabase_GetFileName(int32_t qual, bool baixado, int32_t versao, bool a);
UVRIA_JOGO(_ZN10CDownloads11GetFileNameEP17CDownloadFileInfo) extern char *uvria_CDownloads_GetFileName(uvria_CDownloadFileInfo *arquivo);
UVRIA_JOGO(_ZN13CXGSXmlReaderC2EPKcbj) extern uvria_CXGSXmlReader *uvria_CXGSXmlReader_cria(uvria_CXGSXmlReader *este, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZN13CXGSXmlReader16UncompressFailedEv) extern bool uvria_CXGSXmlReader_UncompressFailed(uvria_CXGSXmlReader *este);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_Z32GFXSPEC_UpdateGraphicsFromConfigP17CXGSXmlReaderNode) extern void uvria_GFXSPEC_UpdateGraphicsFromConfig(uvria_CXGSXmlReaderNode *aparelhos);
UVRIA_JOGO(_ZN7CConfig8ShutDownEv) extern void uvria_CConfig_ShutDown(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN7CConfig8LoadVarsEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadVars(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig16LoadDownloadListEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadDownloadList(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig13LoadMusicListEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadMusicList(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig12LoadMessagesEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadMessages(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig16LoadUserTypeInfoEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadUserTypeInfo(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig10LoadAdInfoEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadAdInfo(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig22LoadProfileRestoreInfoEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadProfileRestoreInfo(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig17LoadNotificationsEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadNotifications(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig23LoadYouTubeEmailAddressEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadYouTubeEmailAddress(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig19LoadMultiplayerInfoEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadMultiplayerInfo(uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN7CConfig18LoadCustomLogoInfoEP17CXGSXmlReaderNode) extern void uvria_CConfig_LoadCustomLogoInfo(uvria_CXGSXmlReaderNode *no);

/* _ZN17CDownloadFileInfoD0Ev @0019292c */
void uvria_CDownloadFileInfo_destroi_e_apaga(uvria_CDownloadFileInfo *este)
{
    uvria_apaga(este);
}

/* _ZN17CDownloadFileInfo12ValidateLangEPci @00192930 : defeito da original: sem compressão, a conferência está ao contrário e só recusa o texto certo
*/
bool uvria_CDownloadFileInfo_ValidateLang(uvria_CDownloadFileInfo *este, const char *texto, int32_t bytes)
{
    (void)este;
    if ((uint8_t)texto[0] != 'x' || (uint8_t)texto[1] != 0x9c) return strncmp(texto, "XGSL", 4) != 0;
    uint32_t cabe = UVRIA_CABECALHO;
    char *aberto = uvria_novo_vetor(UVRIA_CABECALHO, 0, 0);
    memset(aberto, 0, UVRIA_CABECALHO);
    int32_t erro = uvria_uncompress((uint8_t *)aberto, &cabe, (const uint8_t *)texto, (uint32_t)bytes, 0);
    bool vale = (erro == 0 || erro == UVRIA_FALTOU_ESPACO) && strncmp(aberto, "XGSL", 4) == 0;
    if (aberto) uvria_apaga_vetor(aberto);
    return vale;
}

/* ---- textos ---- */
static void versao_texto(uvria_CDownloadFileInfo *este, int32_t qual, int32_t versao)
{
    este->versao = versao;
    strcpy(este->nome, uvria_CTextDatabase_GetFileName(qual, true, versao, false));
}
static bool confere_texto(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download)
{
    int32_t bytes = uvria_CXGSHttpDownload_GetDataSize(download);
    return uvria_CDownloadFileInfo_ValidateLang(este, uvria_CXGSHttpDownload_GetData(download), bytes);
}

/* _ZN15CMainTextDBFileD0Ev @00197900 */
void uvria_CMainTextDBFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN15CMainTextDBFile8ShutDownEv @00197904 */
void uvria_CMainTextDBFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN15CMainTextDBFile10SetVersionEi @00197908
*/
void uvria_CMainTextDBFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { versao_texto(este, 0, versao); }

/* _ZN15CMainTextDBFile18VerifyFileContentsEP16CXGSHttpDownload @00197938
*/
bool uvria_CMainTextDBFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_texto(este, download); }

/* _ZN18CCreditsTextDBFileD1Ev @00192928 */
uvria_CDownloadFileInfo *uvria_CCreditsTextDBFile_destroi(uvria_CDownloadFileInfo *este) { return este; }

/* _ZN18CCreditsTextDBFileD0Ev @00197a18 */
void uvria_CCreditsTextDBFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN18CCreditsTextDBFile8ShutDownEv @00197a1c */
void uvria_CCreditsTextDBFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN18CCreditsTextDBFile10SetVersionEi @00197a20
*/
void uvria_CCreditsTextDBFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { versao_texto(este, 1, versao); }

/* _ZN18CCreditsTextDBFile18VerifyFileContentsEP16CXGSHttpDownload @00197a50
*/
bool uvria_CCreditsTextDBFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_texto(este, download); }

/* _ZN20CTeamNamesTextDBFileD0Ev @00197b30 */
void uvria_CTeamNamesTextDBFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN20CTeamNamesTextDBFile8ShutDownEv @00197b34 */
void uvria_CTeamNamesTextDBFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN20CTeamNamesTextDBFile10SetVersionEi @00197b38
*/
void uvria_CTeamNamesTextDBFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { versao_texto(este, 2, versao); }

/* _ZN20CTeamNamesTextDBFile18VerifyFileContentsEP16CXGSHttpDownload @00197b68
*/
bool uvria_CTeamNamesTextDBFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_texto(este, download); }

/* ---- banco: a versão é o primeiro número do arquivo aberto ---- */
static bool confere_banco(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download)
{
    uint32_t bytes = (uint32_t)uvria_CXGSHttpDownload_GetDataSize(download);
    const uint8_t *dados = uvria_CXGSHttpDownload_GetData(download);
    uint32_t cabe = UVRIA_CABECALHO;
    int32_t *aberto = uvria_novo_vetor(UVRIA_CABECALHO, 0, 0);
    memset(aberto, 0, UVRIA_CABECALHO);
    int32_t erro = uvria_uncompress((uint8_t *)aberto, &cabe, dados, bytes, 0);
    bool abriu = erro == 0 || erro == UVRIA_FALTOU_ESPACO;
    if (abriu) este->versao = *aberto;
    if (aberto) uvria_apaga_vetor(aberto);
    if (abriu) uvria_CConfig_GetVar(este->variavel);        /* a original lê a versão esperada e não compara */
    return abriu;
}

/* _ZN18CTeamsDataBaseFileD0Ev @0019734c */
void uvria_CTeamsDataBaseFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN18CTeamsDataBaseFile8ShutDownEv @00197350 */
void uvria_CTeamsDataBaseFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN18CTeamsDataBaseFile10SetVersionEi @00197354 */
void uvria_CTeamsDataBaseFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN18CTeamsDataBaseFile18VerifyFileContentsEP16CXGSHttpDownload @0019735c
*/
bool uvria_CTeamsDataBaseFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_banco(este, download); }

/* _ZN20CPlayersDataBaseFileD0Ev @001974ac */
void uvria_CPlayersDataBaseFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN20CPlayersDataBaseFile8ShutDownEv @001974b0 */
void uvria_CPlayersDataBaseFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN20CPlayersDataBaseFile10SetVersionEi @001974b4 */
void uvria_CPlayersDataBaseFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN20CPlayersDataBaseFile18VerifyFileContentsEP16CXGSHttpDownload @001974bc
*/
bool uvria_CPlayersDataBaseFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_banco(este, download); }

/* _ZN18CLinksDataBaseFileD0Ev @00197614 */
void uvria_CLinksDataBaseFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN18CLinksDataBaseFile8ShutDownEv @00197618 */
void uvria_CLinksDataBaseFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN18CLinksDataBaseFile10SetVersionEi @0019761c */
void uvria_CLinksDataBaseFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN18CLinksDataBaseFile18VerifyFileContentsEP16CXGSHttpDownload @00197624
*/
bool uvria_CLinksDataBaseFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_banco(este, download); }

/* _ZN21CManagersDataBaseFileD0Ev @0019777c */
void uvria_CManagersDataBaseFile_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN21CManagersDataBaseFile8ShutDownEv @00197780 */
void uvria_CManagersDataBaseFile_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN21CManagersDataBaseFile10SetVersionEi @00197784 */
void uvria_CManagersDataBaseFile_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN21CManagersDataBaseFile18VerifyFileContentsEP16CXGSHttpDownload @0019778c
*/
bool uvria_CManagersDataBaseFile_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download) { return confere_banco(este, download); }

/* ---- XML ---- */

/* Abre o texto numa memória que cresce até caber; nulo = está estragado. */
static char *descomprime(const char *texto, uint32_t bytes, uint32_t *cabe)
{
    *cabe = bytes * 10;
    char *aberto = uvria_novo_vetor(*cabe, 0, 0);
    memset(aberto, 0, bytes * 10);
    int32_t erro;
    while ((erro = uvria_uncompress((uint8_t *)aberto, cabe, (const uint8_t *)texto, bytes, 0)) != 0) {
        if (aberto) uvria_apaga_vetor(aberto);
        if (erro != UVRIA_FALTOU_ESPACO) return NULL;
        *cabe = *cabe * 3 >> 1;
        aberto = uvria_novo_vetor(*cabe, 0, 0);
    }
    return aberto;
}
/* Com uma etiqueta só aberta no fim, ela tem de ser a "<?xml version". */
static bool e_so_o_cabecalho(const char *etiqueta)
{
    if (!etiqueta[0]) return false;
    for (uint32_t i = 0;; i++) {
        char trecho[0x10] = {0};
        memcpy(trecho, etiqueta + i, 11);
        bool igual = strcmp(trecho, "xml version") == 0;
        uint32_t letras = strlen(etiqueta);
        if (igual) return true;
        if (i + 1 >= letras) return false;
    }
}

/* _ZN17CDownloadFileInfo11ValidateXMLEPKciS1_b @00192a24 : confere se as etiquetas abrem e fecham em ordem e se a raiz é a esperada
 * defeitos da original: a pilha tem 10 etiquetas de 128 letras e nada confere o limite; pula uma letra depois de fechar cada etiqueta.
*/
bool uvria_CDownloadFileInfo_ValidateXML(uvria_CDownloadFileInfo *este, const char *texto, int32_t bytes, const char *raiz, bool comprimido)
{
    (void)este;
    if (!texto || !bytes) return true;
    char pilha[UVRIA_ETIQUETAS][UVRIA_ETIQUETA];
    memset(pilha, 0, sizeof pilha);
    bool achou = raiz == NULL;
    char *aberto = NULL;
    int32_t total = bytes, fundo = 0;
    if (comprimido || ((uint8_t)texto[0] == 'x' && (uint8_t)texto[1] == 0x9c)) {
        uint32_t cabe;
        aberto = descomprime(texto, (uint32_t)bytes, &cabe);
        if (!aberto) return false;
        texto = aberto;
        total = (int32_t)cabe;
    }
    for (int32_t i = 0; i < total; i++) {
        if (texto[i] != '<' || texto[i + 1] == '!') continue;
        int32_t fim;
        if (texto[i + 1] == '/') {
            for (fim = i + 2; fim < total && texto[fim] != '>'; fim++) {}
            if (fim >= total) continue;
            char fecha[UVRIA_ETIQUETA] = {0};
            memcpy(fecha, texto + i + 2, (uint32_t)(fim - i - 2));
            fundo--;
            if (strcmp(pilha[fundo], fecha) != 0) {
                if (aberto) uvria_apaga_vetor(aberto);
                return false;
            }
            memset(pilha[fundo], 0, UVRIA_ETIQUETA);
            i = fim + 1;
            if (!fundo) break;
            continue;
        }
        for (fim = i + 1; fim < total && texto[fim] != '>' && texto[fim] != '/'; fim++) {}
        if (fim >= total) continue;
        if (texto[fim] == '/') { i = fim + 2; continue; }
        memcpy(pilha[fundo], texto + i + 1, (uint32_t)(fim - i - 1));
        if (raiz && (fundo == 0 || (fundo == 1 && pilha[0][0] == '?'))) achou |= strcmp(pilha[fundo], raiz) == 0;
        fundo++;
        i = fim;
    }
    if (aberto) uvria_apaga_vetor(aberto);
    if (!achou) return false;
    if (fundo < 1) return true;
    return fundo == 1 && e_so_o_cabecalho(pilha[0]);
}

/* ---- config ---- */

/* _ZN15CConfigFileInfoD0Ev @0019716c */
void uvria_CConfigFileInfo_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN15CConfigFileInfo8ShutDownEv @00197170 */
void uvria_CConfigFileInfo_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; uvria_CConfig_ShutDown(); }

/* _ZN15CConfigFileInfo10SetVersionEi @00197174 */
void uvria_CConfigFileInfo_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN15CConfigFileInfo18VerifyFileContentsEP16CXGSHttpDownload @0019717c
*/
bool uvria_CConfigFileInfo_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download)
{
    int32_t bytes = uvria_CXGSHttpDownload_GetDataSize(download);
    return uvria_CDownloadFileInfo_ValidateXML(este, uvria_CXGSHttpDownload_GetData(download), bytes, "Config", true);
}

/* _ZN15CConfigFileInfo14LoadConfigFileEv @00193758 : defeito da original: se o arquivo não abre, o leitor não é apagado
*/
bool uvria_CConfigFileInfo_LoadConfigFile(uvria_CDownloadFileInfo *este)
{
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, uvria_CDownloads_GetFileName(este), false, 0);
    if (uvria_CXGSXmlReader_UncompressFailed(leitor)) return false;
    uvria_CXGSXmlReaderNode config = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "Config");
    if (!uvria_CXGSXmlReaderNode_IsValid(&config)) return false;
    uvria_CXGSXmlReaderNode variaveis = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "GameVariables");
    uvria_CConfig_LoadVars(&variaveis);
    uvria_CConfig_LoadDownloadList(&config);
    uvria_CConfig_LoadMusicList(&config);
    uvria_CXGSXmlReaderNode avisos = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "MessageInfo");
    uvria_CConfig_LoadMessages(&avisos);
    uvria_CXGSXmlReaderNode usuarios = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "UserTypeInfo");
    uvria_CConfig_LoadUserTypeInfo(&usuarios);
    uvria_CConfig_LoadAdInfo(&config);
    uvria_CConfig_LoadProfileRestoreInfo(&config);
    uvria_CConfig_LoadNotifications(&config);
    uvria_CConfig_LoadYouTubeEmailAddress(&config);
    uvria_CXGSXmlReaderNode partidas = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "MultiplayerInfo");
    uvria_CConfig_LoadMultiplayerInfo(&partidas);
    uvria_CXGSXmlReaderNode escudos = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "CustomLogoInfo");
    uvria_CConfig_LoadCustomLogoInfo(&escudos);
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
    uvria_CConfig_ms_bInitialised = true;
    este->carregado = true;
    return true;
}

/* _ZN15CConfigFileInfo23LoadAndroidGraphicsSpecEv @00193ae4 : defeito da original: se o arquivo não abre, o leitor não é apagado
*/
void uvria_CConfigFileInfo_LoadAndroidGraphicsSpec(uvria_CDownloadFileInfo *este)
{
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, uvria_CDownloads_GetFileName(este), false, 0);
    if (uvria_CXGSXmlReader_UncompressFailed(leitor)) return;
    uvria_CXGSXmlReaderNode config = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "Config");
    if (uvria_CXGSXmlReaderNode_IsValid(&config) && !uvria_g_bInSafeMode) {
        uvria_CXGSXmlReaderNode aparelhos = uvria_CXGSXmlReaderNode_GetFirstChild(&config, "Devices");
        if (uvria_CXGSXmlReaderNode_IsValid(&aparelhos)) uvria_GFXSPEC_UpdateGraphicsFromConfig(&aparelhos);
    }
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
}
