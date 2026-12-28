/* Dados do Modo Editar: consulta, imagens baixadas e limpeza. */
#include "uvria_CCustomData.h"
#include "uvria_CXGSFileSystem.h"

UVRIA_JOGO(_ZN11CCustomData16ms_pHttpDownloadE) extern uvria_CXGSHttpDownload *uvria_CCustomData_ms_pHttpDownload;
UVRIA_JOGO(_ZN11CCustomData15ms_pFilesExistsE) extern uint8_t *uvria_CCustomData_ms_pFilesExists;
UVRIA_JOGO(_ZN11CCustomData19ms_tCurrentDownloadE) extern uvria_TCustomDownload uvria_CCustomData_ms_tCurrentDownload;
UVRIA_JOGO(_ZN11CCustomData20ms_tRefreshPasteInfoE) extern uvria_TRefreshPasteInfo uvria_CCustomData_ms_tRefreshPasteInfo;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN16CXGSHttpDownloadC1Ev) extern uvria_CXGSHttpDownload *uvria_CXGSHttpDownload_cria(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload6CancelEv) extern void uvria_CXGSHttpDownload_Cancel(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload13StartDownloadEPKwjib) extern bool uvria_CXGSHttpDownload_StartDownload(uvria_CXGSHttpDownload *este, const uvria_letra *endereco, uint32_t maximo, int32_t c, bool d);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_ZN17CFESCustomDataHub12Set3DPlayersEb) extern void uvria_CFESCustomDataHub_Set3DPlayers(bool liga);
UVRIA_JOGO(_ZN9CDataBase15ResetCustomDataEv) extern void uvria_CDataBase_ResetCustomData(void);
UVRIA_JOGO(_ZN9CDataBase11ReloadLinksEv) extern void uvria_CDataBase_ReloadLinks(void);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TCustomTeamData *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN11CCustomData4SaveEv) extern void uvria_CCustomData_Save(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData20FillFilesExistsArrayEv) extern void uvria_CCustomData_FillFilesExistsArray(uvria_CCustomData *este);

/* _ZN11CCustomDataC1Ev @001a809c
*/
uvria_CCustomData *uvria_CCustomData_cria(uvria_CCustomData *este)
{
    este->versao = este->desconhecido_4 = -1;
    este->total_times = este->total_jogadores = este->total_ligas = 0;
    este->times = NULL;
    este->jogadores = NULL;
    este->ligas = NULL;
    este->desconhecido_420 = false;
    uvria_CCustomData_ms_pHttpDownload = uvria_CXGSHttpDownload_cria(uvria_novo(sizeof(uvria_CXGSHttpDownload), 0, 0));
    memset(este->endereco_placas, 0, sizeof este->endereco_placas);
    uvria_CCustomData_ms_tRefreshPasteInfo = (uvria_TRefreshPasteInfo){.bytes_total = 1, .desconhecido_1c = -1};
    return este;
}

/* _ZN11CCustomData4FreeEv @001a8190 : defeito da original: não zera total_jogadores */
void uvria_CCustomData_Free(uvria_CCustomData *este)
{
    if (uvria_CCustomData_ms_pFilesExists) {
        uvria_apaga_vetor(uvria_CCustomData_ms_pFilesExists);
        uvria_CCustomData_ms_pFilesExists = NULL;
    }
    if (este->times) uvria_apaga_vetor(este->times);
    este->times = NULL;
    este->total_times = 0;
    if (este->jogadores) uvria_apaga_vetor(este->jogadores);
    este->jogadores = NULL;
    if (este->ligas) uvria_apaga_vetor(este->ligas);
    este->ligas = NULL;
    este->total_ligas = 0;
    este->desconhecido_420 = false;
}

/* _ZN11CCustomDataD2Ev @001a814c */
uvria_CCustomData *uvria_CCustomData_destroi(uvria_CCustomData *este)
{
    uvria_CCustomData_Free(este);
    if (uvria_CCustomData_ms_pHttpDownload) uvria_CCustomData_ms_pHttpDownload->vt->destroi_e_apaga(uvria_CCustomData_ms_pHttpDownload);
    return este;
}

/* ---- consulta ---- */

/* _ZN11CCustomData11GetTeamDataEi @001a9520
*/
uvria_TCustomTeamData *uvria_CCustomData_GetTeamData(const uvria_CCustomData *este, int32_t indice)
{
    return indice >= 0 && este->times && indice < este->total_times ? &este->times[indice] : NULL;
}

/* _ZN11CCustomData15GetTeamDataByIDEi @001a9550
*/
uvria_TCustomTeamData *uvria_CCustomData_GetTeamDataByID(const uvria_CCustomData *este, int32_t id)
{
    for (int i = 0; i < este->total_times; i++)
        if (este->times[i].id == id) return &este->times[i];
    return NULL;
}

/* _ZN11CCustomData13GetLeagueDataEi @001a9654
*/
uvria_TCustomLeagueData *uvria_CCustomData_GetLeagueData(const uvria_CCustomData *este, int32_t indice)
{
    return indice >= 0 && este->ligas && indice < este->total_ligas ? &este->ligas[indice] : NULL;
}

/* _ZN11CCustomData17GetLeagueDataByIDE13ECustomLeague @001ab748
*/
uvria_TCustomLeagueData *uvria_CCustomData_GetLeagueDataByID(const uvria_CCustomData *este, int32_t liga)
{
    for (int i = 0; i < este->total_ligas; i++)
        if (este->ligas[i].id == liga) return &este->ligas[i];
    return NULL;
}

/* _ZN11CCustomData19GetCustomPlayerDataEi @001ab32c : busca binária
*/
uvria_TCustomPlayerData *uvria_CCustomData_GetCustomPlayerData(const uvria_CCustomData *este, int32_t id)
{
    int32_t de = 0, ate = este->total_jogadores;
    while (de < ate) {
        int32_t meio = (de + ate) / 2;
        if (este->jogadores[meio].id < id) de = meio + 1;
        else ate = meio;
    }
    return de < este->total_jogadores && este->jogadores[de].id == id ? &este->jogadores[de] : NULL;
}

/* ---- arquivos ---- */

/* _ZN11CCustomData17GetCustomFilePathE15ECustomFileType @001a95a0
*/
const char *uvria_CCustomData_GetCustomFilePath(uvria_CCustomData *este, int32_t tipo)
{
    static const char *const caminhos[8] = {
        "DOCS:t%i.png", "DOCS:t%i_thumb.png", "DOCS:%i_home.png", "DOCS:%i_away.png",
        "DOCS:%i_home_gk.png", "DOCS:%i_away_gk.png", "DOCS:l%i.png", "DOCS:custom_adboards.png"
    };
    (void)este;
    return caminhos[tipo];
}

/* _ZN11CCustomData21GetCustomLogoFileNameEPciibb @001a95c0
*/
void uvria_CCustomData_GetCustomLogoFileName(char *sai, int32_t time, int32_t b, bool pequeno, bool com_pasta)
{
    const char *formato = pequeno ? "DOCS:/t%i_%i_custom_thumb.png" : "DOCS:/t%i_%i_custom.png";
    sprintf(sai, com_pasta ? formato : formato + 6, time, b);
}

/* _ZN11CCustomData15SaveAdboardsURLEPKw @001aa9b8 */
void uvria_CCustomData_SaveAdboardsURL(uvria_CCustomData *este, const uvria_letra *endereco)
{
    if (endereco) uvria_xstrcpy(este->endereco_placas, endereco);
    else memset(este->endereco_placas, 0, sizeof este->endereco_placas);
    uvria_CCustomData_Save(este);
}

/* _ZN11CCustomData16DeleteLeagueLogoE13ECustomLeague @001aba2c
*/
void uvria_CCustomData_DeleteLeagueLogo(uvria_CCustomData *este, int32_t liga)
{
    char nome[256];
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    sprintf(nome, "DOCS:l%i.png", liga);
    int32_t erro = docs->vt->Delete(docs, nome);
    if (erro == 0 || erro == 0x12) uvria_CCustomData_FillFilesExistsArray(este);
}

/* _ZN11CCustomData14DeleteAdBoardsEv @001abadc
*/
void uvria_CCustomData_DeleteAdBoards(uvria_CCustomData *este)
{
    char nome[256];
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    strcpy(nome, "DOCS:custom_adboards.png");
    docs->vt->Delete(docs, nome);
    memset(este->endereco_placas, 0, sizeof este->endereco_placas);
    uvria_CCustomData_FillFilesExistsArray(este);
    uvria_CCustomData_Save(este);
}

/* _ZN11CCustomData17DeleteAllCallbackEiPv @001a9e58 : resposta do "apagar tudo?"; 0 é sim
*/
bool uvria_CCustomData_DeleteAllCallback(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta != 0) return false;
    uvria_CDataBase_ResetCustomData();
    uvria_CDataBase_ReloadLinks();
    uvria_CFESCustomDataHub_Set3DPlayers(true);
    uvria_CXGSTextureCache_EmptyCache();
    return true;
}

/* ---- imagens baixadas ---- */

/* _ZN11CCustomData24GetImageMinMaxDimensionsE19ECustomDownloadTypeRiS1_S1_S1_ @001acac4 : 6 são as placas
*/
void uvria_CCustomData_GetImageMinMaxDimensions(int32_t tipo, int32_t *minimo_x, int32_t *minimo_y, int32_t *maximo_x, int32_t *maximo_y)
{
    if (tipo < 0 || tipo > 6) return;
    *maximo_x = tipo == 6 ? 1024 : 512;
    *maximo_y = tipo == 6 ? 128 : 512;
    *minimo_x = *minimo_y = tipo == 6 ? 128 : 256;
}

/* _ZN11CCustomData13StartDownloadEi19ECustomDownloadTypePwPFviiiEPFv16ESaveImageResultP16CXGSHttpDownloadPvEPFvS7_E @001ac310 */
void uvria_CCustomData_StartDownload(int32_t id, int32_t tipo, uvria_letra *endereco, void (*ao_andar)(int32_t, int32_t, int32_t), void (*ao_terminar)(int32_t, uvria_CXGSHttpDownload *, void *), void (*ao_falhar)(void *))
{
    uvria_TCustomDownload *d = &uvria_CCustomData_ms_tCurrentDownload;
    d->id = id;
    d->tipo = tipo;
    d->ao_terminar = ao_terminar;
    d->ao_falhar = ao_falhar;
    d->ao_andar = ao_andar;
    uvria_xstrlen(endereco);
    uvria_xstrlcpy(d->endereco, endereco, 1024);
    d->ativo = uvria_CXGSHttpDownload_StartDownload(uvria_CCustomData_ms_pHttpDownload, endereco, 0x100000, 512, false);
}

/* _ZN11CCustomData14CancelDownloadEv @001ac2bc */
void uvria_CCustomData_CancelDownload(void)
{
    uvria_CCustomData_ms_tCurrentDownload.ativo = false;
    uvria_CXGSHttpDownload_Cancel(uvria_CCustomData_ms_pHttpDownload);
}

/* _ZN11CCustomData25RefreshPasteAssetsProcessEiii @001ad6d0 */
void uvria_CCustomData_RefreshPasteAssetsProcess(int32_t id, int32_t bytes, int32_t bytes_total)
{
    uvria_TRefreshPasteInfo *r = &uvria_CCustomData_ms_tRefreshPasteInfo;
    r->baixando = 1;
    r->id = id;
    r->feitos = r->total - r->faltam;
    r->bytes_total = bytes_total;
    r->bytes = bytes;
}

/* _ZN11CCustomData26RefreshPasteAssetsCompleteE16ESaveImageResultP16CXGSHttpDownloadPv @001ad710
*/
void uvria_CCustomData_RefreshPasteAssetsComplete(int32_t resultado, uvria_CXGSHttpDownload *baixado, const uvria_TCustomDownload *download)
{
    uvria_TRefreshPasteInfo *r = &uvria_CCustomData_ms_tRefreshPasteInfo;
    (void)resultado, (void)baixado;
    r->baixando = 0;
    if (--r->faltam == 0) {
        uvria_CFELoadingDialog_TriggerShutdown();
        uvria_CXGSTextureCache_EmptyCache();
    }
    if (download->tipo == 0) r->id = uvria_CDataBase_GetCustomTeamData(download->id)->id;
    r->feitos = r->total - r->faltam;
}

/* _ZN11CCustomData35CancelRefreshPasteDownloadsCallbackEv @001adb08 */
void uvria_CCustomData_CancelRefreshPasteDownloadsCallback(void)
{
    uvria_CCustomData_ms_tRefreshPasteInfo.baixando = 0;
    uvria_CCustomData_ms_tRefreshPasteInfo.faltam = 0;
    uvria_CCustomData_CancelDownload();
}

/* _ZN11CCustomData32GetRefreshPasteDownloadFailCountEv @001adb50 */
int uvria_CCustomData_GetRefreshPasteDownloadFailCount(void)
{
    return uvria_CCustomData_ms_tRefreshPasteInfo.falhas;
}

/* _ZN11CCustomData34ResetRefreshPasteDownloadFailCountEv @001adb70 */
void uvria_CCustomData_ResetRefreshPasteDownloadFailCount(void)
{
    uvria_CCustomData_ms_tRefreshPasteInfo.falhas = 0;
}
