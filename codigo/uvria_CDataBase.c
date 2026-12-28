/* O banco do jogo: times, jogadores, elencos e a ponte com os dados do Modo Editar. */
#include "uvria_CDataBase.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSFileSystem.h"

UVRIA_JOGO(_ZN9CDataBase12ms_pInstanceE) extern uvria_CDataBase *uvria_CDataBase_ms_pInstance;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(malloc) extern void *uvria_malloc(uint32_t bytes);
UVRIA_JOGO(free) extern void uvria_free(void *memoria);
UVRIA_JOGO(compress) extern int32_t uvria_compress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes);
UVRIA_JOGO(uncompress) extern int32_t uvria_uncompress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes, int32_t extra);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern void uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool a, bool b);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN10CTransfers14InitFreeMarketEv) extern void uvria_CTransfers_InitFreeMarket(void);
UVRIA_JOGO(_ZN9CDataBaseD2Ev) extern uvria_CDataBase *uvria_CDataBase_destroi(uvria_CDataBase *este);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase9SaveLinksEPKc) extern void uvria_CDataBase_SaveLinks(uvria_CDataBase *este, const char *nome);
UVRIA_JOGO(_ZN9CDataBase9LoadLinksEv) extern void uvria_CDataBase_LoadLinks(uvria_CDataBase *este);
UVRIA_JOGO(_ZN9CDataBase19RestoreDefaultLinksEv) extern void uvria_CDataBase_RestoreDefaultLinks(uvria_CDataBase *este);
UVRIA_JOGO(_ZN9CDataBase19CalculateTeamRatingEiP15CTeamManagement) extern void uvria_CDataBase_CalculateTeamRating(uvria_CDataBase *este, int32_t time, uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_ZN11CCustomDataD2Ev) extern uvria_CCustomData *uvria_CCustomData_destroi(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData15DefaultTeamDataEP15TCustomTeamData) extern void uvria_CCustomData_DefaultTeamData(uvria_CCustomData *este, uvria_TCustomTeamData *time);
UVRIA_JOGO(_ZN11CCustomData10UpdateTeamEPv18ECustomDataVersionb) extern void uvria_CCustomData_UpdateTeam(uvria_CCustomData *este, void *time, int32_t versao, bool c);
UVRIA_JOGO(_ZN11CCustomData12UpdatePlayerEPv18ECustomDataVersion) extern void uvria_CCustomData_UpdatePlayer(uvria_CCustomData *este, void *jogador, int32_t versao);
UVRIA_JOGO(_ZN11CCustomData12UpdateLeagueEPv18ECustomDataVersion) extern void uvria_CCustomData_UpdateLeague(uvria_CCustomData *este, void *liga, int32_t versao);
UVRIA_JOGO(_ZN11CCustomData12DeleteLeagueEP17TCustomLeagueDatab) extern void uvria_CCustomData_DeleteLeague(uvria_CCustomData *este, uvria_TCustomLeagueData *liga, bool grava);
UVRIA_JOGO(_ZN11CCustomData4SaveEv) extern void uvria_CCustomData_Save(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData5ResetEv) extern void uvria_CCustomData_Reset(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData15GetTeamDataByIDEi) extern uvria_TCustomTeamData *uvria_CCustomData_GetTeamDataByID(uvria_CCustomData *este, int32_t id);
UVRIA_JOGO(_ZN11CCustomData19GetCustomPlayerDataEi) extern uvria_TCustomPlayerData *uvria_CCustomData_GetCustomPlayerData(uvria_CCustomData *este, int32_t id);
UVRIA_JOGO(_ZN11CCustomData11GetTeamDataEi) extern uvria_TCustomTeamData *uvria_CCustomData_GetTeamData(uvria_CCustomData *este, int32_t indice);
UVRIA_JOGO(_ZN11CCustomData17GetLeagueDataByIDE13ECustomLeague) extern uvria_TCustomLeagueData *uvria_CCustomData_GetLeagueDataByID(uvria_CCustomData *este, int32_t liga);
UVRIA_JOGO(_ZN11CCustomData13GetLeagueDataEi) extern uvria_TCustomLeagueData *uvria_CCustomData_GetLeagueData(uvria_CCustomData *este, int32_t indice);
UVRIA_JOGO(_ZN11CCustomData16CustomFileExistsE15ECustomFileTypei) extern bool uvria_CCustomData_CustomFileExists(uvria_CCustomData *este, int32_t tipo, int32_t id);
UVRIA_JOGO(_ZN11CCustomData17GetCustomFilePathE15ECustomFileType) extern const char *uvria_CCustomData_GetCustomFilePath(uvria_CCustomData *este, int32_t tipo);
UVRIA_JOGO(_ZN11CCustomData15SaveAdboardsURLEPKw) extern void uvria_CCustomData_SaveAdboardsURL(uvria_CCustomData *este, const uvria_letra *endereco);
UVRIA_JOGO(_ZN11CCustomData20FillFilesExistsArrayEv) extern void uvria_CCustomData_FillFilesExistsArray(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData14DeleteTeamLogoEi) extern void uvria_CCustomData_DeleteTeamLogo(uvria_CCustomData *este, int32_t time);
UVRIA_JOGO(_ZN11CCustomData16DeleteLeagueLogoE13ECustomLeague) extern void uvria_CCustomData_DeleteLeagueLogo(uvria_CCustomData *este, int32_t liga);
UVRIA_JOGO(_ZN11CCustomData14DeleteAdBoardsEv) extern void uvria_CCustomData_DeleteAdBoards(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData13DeleteHomeKitEi) extern void uvria_CCustomData_DeleteHomeKit(uvria_CCustomData *este, int32_t time);
UVRIA_JOGO(_ZN11CCustomData13DeleteAwayKitEi) extern void uvria_CCustomData_DeleteAwayKit(uvria_CCustomData *este, int32_t time);
UVRIA_JOGO(_ZN11CCustomData15DeleteHomeGKKitEi) extern void uvria_CCustomData_DeleteHomeGKKit(uvria_CCustomData *este, int32_t time);
UVRIA_JOGO(_ZN11CCustomData15DeleteAwayGKKitEi) extern void uvria_CCustomData_DeleteAwayGKKit(uvria_CCustomData *este, int32_t time);
UVRIA_JOGO(_ZN11CCustomData9SaveImageEP16CXGSHttpDownload19ECustomDownloadTypeiRiS3_) extern int32_t uvria_CCustomData_SaveImage(uvria_CCustomData *este, uvria_CXGSHttpDownload *baixado, int32_t tipo, int32_t id, int32_t *largura, int32_t *altura);
UVRIA_JOGO(_ZN11CCustomData21GetCustomDownloadDataEiRiP27TCustomDownloadOverrideTypei) extern uvria_TCustomDownloadData *uvria_CCustomData_GetCustomDownloadData(uvria_CCustomData *este, int32_t id, int32_t *total, uvria_TCustomDownloadOverrideType *trocas, int32_t total_trocas);
UVRIA_JOGO(_ZN11CCustomData18ApplyClipboardDataEPcRi) extern void *uvria_CCustomData_ApplyClipboardData(uvria_CCustomData *este, char *texto, int32_t *lidos);

#define B uvria_CDataBase_ms_pInstance

static uvria_CDataBase *uvria_banco(void)
{
    if (!uvria_CDataBase_ms_pInstance) {
        uvria_CDataBase *b = uvria_novo(sizeof *b, 0, 0);
        b->desconhecido_0 = false;
        memset(b->versoes, 0, sizeof b->versoes);
        b->desconhecido_18 = -1;
        b->times = NULL;
        b->elencos = NULL;
        b->sem_clube.dados = NULL;
        b->sem_clube.ids = NULL;
        b->personalizados = NULL;
        b->jogadores = NULL;
        b->menor_nota_time = 100;
        b->maior_nota_time = 0;
        b->tem_atualizacao = false;
        uvria_CDataBase_ms_pInstance = b;
    }
    return uvria_CDataBase_ms_pInstance;
}

/* _ZN9CDataBase11GetInstanceEv @001adb94
*/
uvria_CDataBase *uvria_CDataBase_GetInstance(void)
{
    return uvria_banco();
}

/* _ZN9CDataBase11GetFileNameEPci9EDataFile9ESaveSlot @001ade68
*/
char *uvria_CDataBase_GetFileName(char *sai, int32_t cabe, int32_t arquivo, int32_t vaga)
{
    static const char *const nomes[5] = {"teams.dat", "managers.dat", "teamplayerlinks_%i.dat", "players.dat", "teamplayerlinks_%i_backup.dat"};
    char nome[256];
    if (arquivo == 2 || arquivo == 4) sprintf(nome, nomes[arquivo], vaga);
    else strcpy(nome, nomes[arquivo]);
    snprintf(sai, cabe, "DOCS:/%s", nome);
    return sai;
}

/* _ZN9CDataBase18SetUpdateAvailableEb @001adfb4
*/
void uvria_CDataBase_SetUpdateAvailable(bool tem)
{
    uvria_banco()->tem_atualizacao = tem;
}

/* _ZN9CDataBase18GetUpdateAvailableEv @001ae05c
*/
bool uvria_CDataBase_GetUpdateAvailable(void)
{
    return uvria_banco()->tem_atualizacao;
}

/* _ZN9CDataBase10GetVersionE9EDataFile @001ae100
*/
int uvria_CDataBase_GetVersion(int32_t arquivo)
{
    return uvria_CDataBase_ms_pInstance ? uvria_CDataBase_ms_pInstance->versoes[arquivo] : 0;
}

/* _ZN9CDataBase14UncompressFileEP8CXGSFileRiRbbi @001ae2dc : sem `espera`, tenta 7 vezes o tamanho e cresce de metade em metade; com ele, corta no que cabe
*/
uint8_t *uvria_CDataBase_UncompressFile(uvria_CXGSFile *arquivo, int32_t *bytes, bool *falhou, bool fecha, int32_t espera)
{
    *falhou = false;
    const uvria_AtributosArquivo *a = arquivo->vt->atributos(arquivo);
    *bytes = 0;
    uint32_t cabe = espera ? (uint32_t)espera : (uint32_t)a->tamanho * 7;
    uint8_t *dados = uvria_novo_vetor(cabe, 0, 0);
    uint64_t pede = (uint64_t)a->tamanho + 1;
    uint8_t *bruto = uvria_novo_vetor(pede >> 32 ? UINT32_MAX : (uint32_t)pede, 0, 0);
    arquivo->vt->Read(arquivo, bruto, a->tamanho);

    int32_t r = uvria_uncompress(dados, &cabe, bruto, (uint32_t)a->tamanho, 0);
    if (espera && r == -5) r = 0;
    while (r == -5) {
        if (dados) uvria_apaga_vetor(dados);
        cabe = cabe * 3 / 2;
        dados = uvria_novo_vetor(cabe, 0, 0);
        r = uvria_uncompress(dados, &cabe, bruto, (uint32_t)a->tamanho, 0);
    }
    *bytes = cabe;
    if (r) *falhou = true;
    if (bruto) uvria_apaga_vetor(bruto);
    if (arquivo && fecha) arquivo->vt->destroi_e_apaga(arquivo);
    return dados;
}

/* _ZN9CDataBase12CompressFileEPhiPc @001aebc8 : defeito da original: se o arquivo não abre, a memória não é solta
*/
bool uvria_CDataBase_CompressFile(uint8_t *dados, int32_t bytes, char *nome)
{
    uint8_t *saida = uvria_malloc(bytes + 1024);
    uint32_t cabe = bytes + 512;
    uvria_compress(saida, &cabe, dados, bytes);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(nome, "wB", 0);
    if (!f) return false;
    if (!f->vt->aberto(f)) {
        f->vt->destroi_e_apaga(f);
        return false;
    }
    f->vt->Write(f, saida, (int32_t)cabe);
    f->vt->fechar(f);
    f->vt->destroi_e_apaga(f);
    uvria_free(saida);
    return true;
}

/* _ZN9CDataBase7GetTeamEi @001ae558
*/
uvria_CTeam *uvria_CDataBase_GetTeam(int32_t indice)
{
    return &B->times[indice];
}

/* _ZN9CDataBase20LoadPlayerROMByIndexEP10TPlayerROMi @001af110
*/
void uvria_CDataBase_LoadPlayerROMByIndex(uvria_TPlayerROM *sai, int32_t indice)
{
    *sai = B->jogadores->jogadores[indice];
}

/* _ZN9CDataBase17GetFreeMarketLinkEv @001af744
*/
uvria_TDynamicTeamPlayerLink *uvria_CDataBase_GetFreeMarketLink(void)
{
    return &B->sem_clube;
}

/* _ZN9CDataBase15DeleteLinksFileE9ESaveSlot @001af768 */
void uvria_CDataBase_DeleteLinksFile(int32_t vaga)
{
    char nome[256], caminho[256];
    sprintf(nome, "teamplayerlinks_%i.dat", vaga);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if (docs) docs->vt->Delete(docs, caminho);
}

/* _ZN9CDataBase19IsTeamInternationalEi @001b1798
*/
bool uvria_CDataBase_IsTeamInternational(int32_t time)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    return t && t->liga >= 9 && t->liga <= 13;
}

/* _ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki @001b24dc : busca binária; sem lista, usa os elencos do banco
*/
uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total)
{
    if (!lista) {
        lista = B->elencos;
        total = B->total_elencos;
    }
    int32_t de = 0, ate = total;
    while (de < ate) {
        int32_t meio = (de + ate) / 2;
        if (lista[meio].time < time) de = meio + 1;
        else ate = meio;
    }
    return de < total && lista[de].time == time ? &lista[de] : NULL;
}

/* _ZN9CDataBase12GetTeamCountEv @001b4c6c
*/
int uvria_CDataBase_GetTeamCount(void)
{
    return B->total_times;
}

/* _ZN9CDataBase14GetMaxPlayerIDEv @001b4c90
*/
int uvria_CDataBase_GetMaxPlayerID(void)
{
    return B->maior_id;
}

/* _ZN9CDataBase14InitFreeMarketEv @001b615c */
void uvria_CDataBase_InitFreeMarket(void)
{
    uvria_CTransfers_InitFreeMarket();
}

/* _ZN9CDataBase4SaveEPKc @001b6160 */
void uvria_CDataBase_Save(const char *nome)
{
    uvria_CDataBase_SaveLinks(B, nome);
}

/* _ZN9CDataBase8ShutdownEv @001b6184 */
void uvria_CDataBase_Shutdown(void)
{
    if (!B) return;
    if (B->personalizados) {
        uvria_CCustomData *d = B->personalizados;
        uvria_CCustomData_destroi(d);
        uvria_apaga(d);
        B->personalizados = NULL;
    }
    uvria_apaga(uvria_CDataBase_destroi(B));
    B = NULL;
}

/* _ZN9CDataBase11ReloadLinksEv @001b6214 */
void uvria_CDataBase_ReloadLinks(void)
{
    uvria_CDataBase_LoadLinks(B);
}

/* _ZN9CDataBase10TeamExistsEi @001b63e4
*/
bool uvria_CDataBase_TeamExists(int32_t time)
{
    for (int i = 0; i < B->total_times; i++)
        if (B->times[i].id == time) return true;
    return false;
}

/* _ZN9CDataBase18GetLeagueTeamCountE7ELeague @001b644c
*/
int uvria_CDataBase_GetLeagueTeamCount(int32_t liga)
{
    return B->times_na_liga[liga];
}

/* _ZN9CDataBase16GetLeagueTeamIDsE7ELeague @001b6474
*/
int32_t *uvria_CDataBase_GetLeagueTeamIDs(int32_t liga)
{
    return B->ids_da_liga[liga];
}

/* _ZN9CDataBase20GetCustomDataVersionEv @001b649c
*/
int uvria_CDataBase_GetCustomDataVersion(void)
{
    return B->personalizados->versao;
}

/* _ZN9CDataBase14GetTeamRivalIDEi @001b64c4
*/
int uvria_CDataBase_GetTeamRivalID(int32_t time)
{
    return uvria_CDataBase_GetTeamByID(time)->rival;
}

/* _ZN9CDataBase13GetTeamRatingEi @001b6838 */
int uvria_CDataBase_GetTeamRating(int32_t time)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    return t ? t->nota : -1;
}

/* _ZN9CDataBase14GetPlayerCountEv @001b68f8
*/
int uvria_CDataBase_GetPlayerCount(void)
{
    return B->total_jogadores;
}

/* _ZN9CDataBase13IsTeamClassicEi @001b691c */
bool uvria_CDataBase_IsTeamClassic(int32_t time)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    return t && t->classico;
}

/* _ZN9CDataBase10IsTeamInDBEi @001b6bb4 */
bool uvria_CDataBase_IsTeamInDB(int32_t time)
{
    return uvria_CDataBase_GetTeamByID(time) != NULL;
}

/* _ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi @001b6bc8
*/
bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t time)
{
    int32_t liga = uvria_CDataBase_GetTeamByID(time)->liga;
    if (liga >= 18 && liga <= 26 && liga != 24) return true;
    return (time >= 380 && time <= 389) || (time >= 391 && time <= 422) || time == 425;
}

/* _ZN9CDataBase20IsTeamMiscellaneaousEi @001b6c30
*/
bool uvria_CDataBase_IsTeamMiscellaneaous(int32_t time)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    return t && t->liga == 17;
}

/* _ZN9CDataBase21IsLeagueInternationalE13ECustomLeague @001b6c5c
*/
bool uvria_CDataBase_IsLeagueInternational(int32_t liga)
{
    return liga >= 9 && liga <= 13;
}

/* _ZN9CDataBase12GetTeamStatsEiRiS0_S0_ @001b768c */
void uvria_CDataBase_GetTeamStats(int32_t time, int32_t *defesa, int32_t *meio, int32_t *ataque)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    if (t) {
        *defesa = t->defesa;
        *meio = t->meio;
        *ataque = t->ataque;
    } else {
        *ataque = 0;
        *meio = 0;
        *defesa = 0;
    }
}

/* _ZN9CDataBase20GetTeamStrongestAreaEiR10EPlayerPosRi @001b76d8 : setor 1 defesa, 2 meio, 3 ataque; no empate, o mais à frente
*/
void uvria_CDataBase_GetTeamStrongestArea(int32_t time, int32_t *setor, int32_t *nota)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    int32_t defesa = t ? t->defesa : 0, meio = t ? t->meio : 0, ataque = t ? t->ataque : 0;
    if (ataque >= meio && ataque >= defesa) *setor = 3, *nota = ataque;
    else if (meio >= defesa) *setor = 2, *nota = meio;
    else *setor = 1, *nota = defesa;
}

/* _ZN9CDataBase18GetTeamWeakestAreaEiR10EPlayerPosRi @001b7748
*/
void uvria_CDataBase_GetTeamWeakestArea(int32_t time, int32_t *setor, int32_t *nota)
{
    const uvria_CTeam *t = uvria_CDataBase_GetTeamByID(time);
    int32_t defesa = t ? t->defesa : 0, meio = t ? t->meio : 0, ataque = t ? t->ataque : 0;
    if (ataque <= meio && ataque <= defesa) *setor = 3, *nota = ataque;
    else if (meio <= defesa) *setor = 2, *nota = meio;
    else *setor = 1, *nota = defesa;
}

/* _ZN9CDataBase19ResetPlayerGameVarsEP5CTeambi @001b77b8 : meia e atacante podem começar mais cansados; o zagueiro, dois terços disso; o goleiro nunca
*/
void uvria_CDataBase_ResetPlayerGameVars(uvria_CTeam *time, bool cansados, int32_t cansaco)
{
    for (int i = 0; i < time->total_jogadores; i++) {
        uvria_TPlayerInfo *j = &time->jogadores[i];
        if (!cansados || j->setor == 0) j->condicao = 37500;
        else if (j->setor == 1) j->condicao = 37500 - uvria_XSYS_Random(cansaco * 2 / 3 * 375);
        else if (j->setor == 2 || j->setor == 3) j->condicao = 37500 - uvria_XSYS_Random(cansaco * 375);
        memset(j->desconhecido_6c, 0, sizeof j->desconhecido_6c);
        j->substituicao = 0;
    }
}

/* _ZN9CDataBase19DefaultCustomLeagueEP17TCustomLeagueData13ECustomLeague @001b7968 : defeito da original: o nome vai para a liga em edição, e não para a que foi pedida
*/
void uvria_CDataBase_DefaultCustomLeague(uvria_TCustomLeagueData *liga, int32_t id)
{
    liga->id = id;
    uvria_xsprintf(uvria_g_tEditingLeague.nome, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, true));
    uvria_xstrlcpy(liga->endereco_escudo, u"", 1024);
}

/* _ZN9CDataBase17DefaultCustomTeamEP15TCustomTeamDatai @001b79c4
*/
void uvria_CDataBase_DefaultCustomTeam(uvria_TCustomTeamData *time, int32_t id)
{
    time->id = id;
    uvria_CCustomData_DefaultTeamData(B->personalizados, time);
}

/* _ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb @001b79f4
*/
void uvria_CDataBase_UpdateTeam(uvria_TCustomTeamData *time, bool recalcula, bool grava)
{
    if (!time) return;
    uvria_CCustomData_UpdateTeam(B->personalizados, time, 0, false);
    if (recalcula) uvria_CDataBase_CalculateTeamRating(B, time->id, NULL);
    if (grava) uvria_CCustomData_Save(B->personalizados);
}

/* _ZN9CDataBase12UpdatePlayerEP17TCustomPlayerData @001b7a90
*/
void uvria_CDataBase_UpdatePlayer(uvria_TCustomPlayerData *jogador)
{
    if (!jogador) return;
    uvria_CCustomData_UpdatePlayer(B->personalizados, jogador, 0);
    uvria_CCustomData_Save(B->personalizados);
}

/* _ZN9CDataBase12UpdateLeagueEP17TCustomLeagueData @001b7ad8
*/
void uvria_CDataBase_UpdateLeague(uvria_TCustomLeagueData *liga)
{
    if (!liga) return;
    uvria_CCustomData_UpdateLeague(B->personalizados, liga, 0);
    uvria_CCustomData_Save(B->personalizados);
}

/* _ZN9CDataBase15ResetCustomDataEv @001b7d5c
*/
void uvria_CDataBase_ResetCustomData(void)
{
    uvria_CCustomData_Reset(B->personalizados);
    uvria_CDataBase_RestoreDefaultLinks(B);
}

/* _ZN9CDataBase20GetCustomLeagueCountEv @001b8118
*/
int uvria_CDataBase_GetCustomLeagueCount(void)
{
    return B->personalizados->total_ligas;
}

/* _ZN9CDataBase14GetAdboardsURLEv @001b8140
*/
uvria_letra *uvria_CDataBase_GetAdboardsURL(void)
{
    return B->personalizados->endereco_placas;
}

/* _ZN9CDataBase18GetPlayerMinRatingEib @001b81c4
*/
int uvria_CDataBase_GetPlayerMinRating(int32_t setor, bool todos)
{
    return todos ? B->menor_nota_geral[setor] : B->menor_nota[setor];
}

/* _ZN9CDataBase18GetPlayerMaxRatingEib @001b81fc
*/
int uvria_CDataBase_GetPlayerMaxRating(int32_t setor, bool todos)
{
    return todos ? B->maior_nota_geral[setor] : B->maior_nota[setor];
}

/* _ZN9CDataBase16GetTeamMaxRatingEv @001b8234
*/
int uvria_CDataBase_GetTeamMaxRating(void)
{
    return B->maior_nota_time;
}

/* _ZN9CDataBase16GetTeamMinRatingEv @001b825c
*/
int uvria_CDataBase_GetTeamMinRating(void)
{
    return B->menor_nota_time;
}

/* _ZN9CDataBase18GetPlayerDataStatsE15EPlayerStatType @001b8414
*/
uvria_TPlayerDataStats *uvria_CDataBase_GetPlayerDataStats(int32_t atributo)
{
    return &B->atributos[atributo];
}

/* ---- pontes para os dados do Modo Editar ---- */

/* _ZN9CDataBase18DeleteCustomLeagueEP17TCustomLeagueData @001b7f44
*/
void uvria_CDataBase_DeleteCustomLeague(uvria_TCustomLeagueData *liga)
{
    uvria_CCustomData_DeleteLeague(B->personalizados, liga, true);
}

/* _ZN9CDataBase17GetCustomTeamDataEi @001b7658
*/
uvria_TCustomTeamData *uvria_CDataBase_GetCustomTeamData(int32_t id)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetTeamDataByID(B->personalizados, id);
}

/* _ZN9CDataBase19GetCustomPlayerDataEi @001b7d90
*/
uvria_TCustomPlayerData *uvria_CDataBase_GetCustomPlayerData(int32_t id)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetCustomPlayerData(B->personalizados, id);
}

/* _ZN9CDataBase24GetCustomTeamDataByIndexEi @001b7dc4
*/
uvria_TCustomTeamData *uvria_CDataBase_GetCustomTeamDataByIndex(int32_t indice)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetTeamData(B->personalizados, indice);
}

/* _ZN9CDataBase19GetCustomLeagueDataEi @001b7df8
*/
uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueData(int32_t liga)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetLeagueDataByID(B->personalizados, liga);
}

/* _ZN9CDataBase26GetCustomLeagueDataByIndexEi @001b7e2c
*/
uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueDataByIndex(int32_t indice)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetLeagueData(B->personalizados, indice);
}

/* _ZN9CDataBase16CustomFileExistsE15ECustomFileTypei @001b7e60
*/
bool uvria_CDataBase_CustomFileExists(int32_t tipo, int32_t id)
{
    if (!B->personalizados) return false;
    return uvria_CCustomData_CustomFileExists(B->personalizados, tipo, id);
}

/* _ZN9CDataBase17GetCustomFilePathE15ECustomFileType @001b7ee8
*/
const char *uvria_CDataBase_GetCustomFilePath(int32_t tipo)
{
    if (!B->personalizados) return NULL;
    return uvria_CCustomData_GetCustomFilePath(B->personalizados, tipo);
}

/* _ZN9CDataBase17UpdateAdboardsURLEPKw @001b7b20
*/
void uvria_CDataBase_UpdateAdboardsURL(const uvria_letra *endereco)
{
    uvria_CCustomData_SaveAdboardsURL(B->personalizados, endereco);
}

/* _ZN9CDataBase25FillCustomFileExistsArrayEv @001b7d38
*/
void uvria_CDataBase_FillCustomFileExistsArray(void)
{
    uvria_CCustomData_FillFilesExistsArray(B->personalizados);
}

/* _ZN9CDataBase20DeleteCustomTeamLogoEi @001b7f1c
*/
void uvria_CDataBase_DeleteCustomTeamLogo(int32_t time)
{
    uvria_CCustomData_DeleteTeamLogo(B->personalizados, time);
}

/* _ZN9CDataBase22DeleteCustomLeagueLogoE13ECustomLeague @001b7f70
*/
void uvria_CDataBase_DeleteCustomLeagueLogo(int32_t liga)
{
    uvria_CCustomData_DeleteLeagueLogo(B->personalizados, liga);
}

/* _ZN9CDataBase20DeleteCustomAdBoardsEv @001b7f98
*/
void uvria_CDataBase_DeleteCustomAdBoards(void)
{
    uvria_CCustomData_DeleteAdBoards(B->personalizados);
}

/* _ZN9CDataBase19DeleteCustomHomeKitEi @001b7fbc
*/
void uvria_CDataBase_DeleteCustomHomeKit(int32_t time)
{
    uvria_CCustomData_DeleteHomeKit(B->personalizados, time);
}

/* _ZN9CDataBase19DeleteCustomAwayKitEi @001b7fe4
*/
void uvria_CDataBase_DeleteCustomAwayKit(int32_t time)
{
    uvria_CCustomData_DeleteAwayKit(B->personalizados, time);
}

/* _ZN9CDataBase21DeleteCustomHomeGKKitEi @001b800c
*/
void uvria_CDataBase_DeleteCustomHomeGKKit(int32_t time)
{
    uvria_CCustomData_DeleteHomeGKKit(B->personalizados, time);
}

/* _ZN9CDataBase21DeleteCustomAwayGKKitEi @001b8034
*/
void uvria_CDataBase_DeleteCustomAwayGKKit(int32_t time)
{
    uvria_CCustomData_DeleteAwayGKKit(B->personalizados, time);
}

/* _ZN9CDataBase15SaveCustomImageEP16CXGSHttpDownload19ECustomDownloadTypeiRiS3_ @001b805c
*/
int32_t uvria_CDataBase_SaveCustomImage(uvria_CXGSHttpDownload *baixado, int32_t tipo, int32_t id, int32_t *largura, int32_t *altura)
{
    return uvria_CCustomData_SaveImage(B->personalizados, baixado, tipo, id, largura, altura);
}

/* _ZN9CDataBase21GetCustomDownloadDataEiRiP27TCustomDownloadOverrideTypei @001b80a8
*/
uvria_TCustomDownloadData *uvria_CDataBase_GetCustomDownloadData(int32_t id, int32_t *total, uvria_TCustomDownloadOverrideType *trocas, int32_t total_trocas)
{
    return uvria_CCustomData_GetCustomDownloadData(B->personalizados, id, total, trocas, total_trocas);
}

/* _ZN9CDataBase24ApplyClipboardCustomDataEPcRi @001b8198
*/
void *uvria_CDataBase_ApplyClipboardCustomData(char *texto, int32_t *lidos)
{
    return uvria_CCustomData_ApplyClipboardData(B->personalizados, texto, lidos);
}
