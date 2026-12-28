/* Os três bancos de texto do jogo (menus, créditos e nomes de times) e a FTSstring, que todas as telas chamam. */
#include "uvria_CXGSLangDatabase.h"

enum { UVRIA_BANCOS_DE_TEXTO = 3, UVRIA_VERSAO_DO_APK = 0x82a, UVRIA_VAR_VERSAO_TEXTOS = 8 };
/* A original usa o new[] do C++, que guarda o tamanho e a quantidade antes da lista. */
typedef struct { uint32_t bytes, quantos; uvria_BaseIdiomas bancos[UVRIA_BANCOS_DE_TEXTO]; } uvria_BancosDeTexto;
UVRIA_LAYOUT32(uvria_BancosDeTexto, bancos, 8);
UVRIA_TAMANHO32(uvria_BancosDeTexto, 0xd4);

UVRIA_JOGO(_ZN13CTextDatabase10ms_bInitedE) extern bool uvria_CTextDatabase_ms_bInited;
UVRIA_JOGO(_ZN13CTextDatabase18ms_bReloadRequiredE) extern bool uvria_CTextDatabase_ms_bReloadRequired;
UVRIA_JOGO(_ZN13CTextDatabase11ms_pTextDbsE) extern uvria_BaseIdiomas *uvria_CTextDatabase_ms_pTextDbs;
UVRIA_JOGO(_ZN13CTextDatabase12ms_iVersionsE) extern int32_t uvria_CTextDatabase_ms_iVersions[UVRIA_BANCOS_DE_TEXTO];
UVRIA_JOGO(dado_00843920) extern char uvria_CTextDatabase_nome_arquivo[0x100];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN16CXGSLangDatabaseC1Ev) extern uvria_BaseIdiomas *uvria_CXGSLangDatabase_cria(uvria_BaseIdiomas *este);
UVRIA_JOGO(_ZN16CXGSLangDatabaseD1Ev) extern uvria_BaseIdiomas *uvria_CXGSLangDatabase_destroi(uvria_BaseIdiomas *este);
UVRIA_JOGO(_ZN16CXGSLangDatabase4InitEPKcbS1_) extern bool uvria_CXGSLangDatabase_Init(uvria_BaseIdiomas *este, const char *nome, bool opcao, const char *preferido);
UVRIA_JOGO(_ZN16CXGSLangDatabase12LoadLanguageE9ELangType) extern bool uvria_CXGSLangDatabase_LoadLanguage(uvria_BaseIdiomas *este, int32_t idioma);
UVRIA_JOGO(_ZN16CXGSLangDatabase14GetUnicodeTextEi) extern const uvria_letra *uvria_CXGSLangDatabase_GetUnicodeText(uvria_BaseIdiomas *este, int32_t indice);
UVRIA_JOGO(_ZN16CXGSLangDatabase20GetUnicodeTextByNameEPKc) extern const uvria_letra *uvria_CXGSLangDatabase_GetUnicodeTextByName(uvria_BaseIdiomas *este, const char *nome);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *nome);

#define abertos uvria_CTextDatabase_ms_pTextDbs
#define nome_arquivo uvria_CTextDatabase_nome_arquivo
static const char *const nomes[UVRIA_BANCOS_DE_TEXTO] = {"ftslang", "ftscredits", "ftsteamnames"};
/* ELanguage do jogo para o ELangType do arquivo de textos */
static const int32_t idiomas[] = {0, 1, 2, 3, 4, 5, 7, 9, 10};

/* _ZN13CTextDatabase15GetLangDatabaseE13ETextDatabase @00370948
*/
uvria_BaseIdiomas *uvria_CTextDatabase_GetLangDatabase(int32_t qual)
{
    return &abertos[qual];
}

/* _ZN13CTextDatabase11GetFileNameE13ETextDatabasebib @00370970 : "baixado" fica em DOCS: com a versão no nome; o outro vem no APK
*/
const char *uvria_CTextDatabase_GetFileName(int32_t qual, bool baixado, int32_t versao, bool com_pasta)
{
    if (baixado) sprintf(nome_arquivo, com_pasta ? "DOCS:%s_%i.dat" : "%s_%i.dat", nomes[qual], versao);
    else sprintf(nome_arquivo, com_pasta ? "PKG:Data/Text/%s.xlc" : "%s.xlc", nomes[qual]);
    return nome_arquivo;
}

/* _ZN13CTextDatabase17SetReloadRequiredEv @00370a50 */
void uvria_CTextDatabase_SetReloadRequired(void)
{
    uvria_CTextDatabase_ms_bReloadRequired = true;
}

/* _ZN13CTextDatabase17GetCurrentVersionE13ETextDatabase @00370ed8
*/
int32_t uvria_CTextDatabase_GetCurrentVersion(int32_t qual)
{
    return uvria_CTextDatabase_ms_iVersions[qual];
}

static void solta_bancos(void)
{
    if (!abertos) return;
    uvria_BancosDeTexto *lista = UVRIA_DONO_DE(abertos, uvria_BancosDeTexto, bancos);
    for (uint32_t i = lista->quantos; i > 0; i--) uvria_CXGSLangDatabase_destroi(&lista->bancos[i - 1]);
    uvria_apaga_vetor(lista);
}
static void abre_banco(int32_t qual)
{
    int32_t versao = uvria_CConfig_GetVar(UVRIA_VAR_VERSAO_TEXTOS + qual);
    bool baixado = versao > UVRIA_VERSAO_DO_APK;
    if (baixado) sprintf(nome_arquivo, "DOCS:%s_%i.dat", nomes[qual], versao);
    else sprintf(nome_arquivo, "PKG:Data/Text/%s.xlc", nomes[qual]);
    if (!uvria_CXGSFileSystem_FileExists(nome_arquivo)) {
        sprintf(nome_arquivo, "PKG:Data/Text/%s.xlc", nomes[qual]);
        baixado = false;
    }
    uvria_CTextDatabase_ms_iVersions[qual] = baixado ? versao : UVRIA_VERSAO_DO_APK;
    uvria_CXGSLangDatabase_Init(&abertos[qual], nome_arquivo, true, NULL);
}

/* _ZN13CTextDatabase16LoadLanguageTextEib @00370ac0 : abre os três bancos (os baixados, se houver) e carrega o idioma
*/
void uvria_CTextDatabase_LoadLanguageText(int32_t idioma, bool de_novo)
{
    if (!uvria_CTextDatabase_ms_bInited || de_novo) {
        solta_bancos();
        uvria_BancosDeTexto *lista = uvria_novo_vetor(sizeof *lista, 0, 0);
        lista->bytes = 0x44;
        lista->quantos = UVRIA_BANCOS_DE_TEXTO;
        for (int32_t i = 0; i < UVRIA_BANCOS_DE_TEXTO; i++) uvria_CXGSLangDatabase_cria(&lista->bancos[i]);
        abertos = lista->bancos;
        for (int32_t i = 0; i < UVRIA_BANCOS_DE_TEXTO; i++) abre_banco(i);
        uvria_CTextDatabase_ms_bInited = true;
    }
    int32_t tipo = (uint32_t)idioma < sizeof idiomas / sizeof *idiomas ? idiomas[idioma] : 0;
    uvria_CXGSLangDatabase_LoadLanguage(&abertos[0], tipo);
    uvria_CXGSLangDatabase_LoadLanguage(&abertos[2], tipo);
    uvria_CXGSLangDatabase_LoadLanguage(&abertos[1], tipo);
}

/* _ZN13CTextDatabase16ReloadIfRequiredEi @00370a74 */
void uvria_CTextDatabase_ReloadIfRequired(int32_t idioma)
{
    if (!uvria_CTextDatabase_ms_bReloadRequired) return;
    uvria_CTextDatabase_LoadLanguageText(idioma, true);
    uvria_CTextDatabase_ms_bReloadRequired = false;
}

/* _ZN13CTextDatabase18UnloadLanguageTextEv @00370ef8
*/
void uvria_CTextDatabase_UnloadLanguageText(void)
{
    solta_bancos();
    abertos = NULL;
    uvria_CTextDatabase_ms_bInited = false;
}

/* _Z9FTSstringi @00370f90
*/
const uvria_letra *uvria_FTSstring(int32_t texto)
{
    if (texto < 0 || !abertos || texto >= (int32_t)abertos->tamanho) return u"**";
    return uvria_CXGSLangDatabase_GetUnicodeText(abertos, texto);
}

/* _Z9FTSstringPKc @00370fec */
const uvria_letra *uvria_FTSstring_nome(const char *nome)
{
    const uvria_letra *texto = uvria_CXGSLangDatabase_GetUnicodeTextByName(abertos, nome);
    return texto ? texto : u"***";
}
