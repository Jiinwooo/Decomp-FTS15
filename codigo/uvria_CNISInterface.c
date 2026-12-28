/* Controlador das cenas: começa, anda, pula e termina. */
#include "uvria_CNISInterface.h"
#include "uvria_CMatchSetup.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(tGame) extern uvria_TGame_cenas uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(NIS_eLastType) extern int32_t uvria_NIS_eLastType;
UVRIA_JOGO(_ZN13CNISInterface12ms_pInstanceE) extern uvria_CNISInterface *uvria_CNISInterface_ms_pInstance;
UVRIA_JOGO(_ZN13CNISInterface14ms_sXmlFoldersE) extern const char *const uvria_CNISInterface_ms_sXmlFolders[UVRIA_ATOS_NIS];
UVRIA_JOGO(_ZN13CNISInterface15ms_sXMLFilenameE) extern const char *uvria_CNISInterface_ms_sXMLFilename;
UVRIA_JOGO(_ZN13CNISInterface17ms_eLastActiveActE) extern int32_t uvria_CNISInterface_ms_eLastActiveAct;
UVRIA_JOGO(_ZN13CNISInterface18ms_eLastActiveTypeE) extern int32_t uvria_CNISInterface_ms_eLastActiveType;
UVRIA_JOGO(_ZTV13CNISInterface) extern const void *const uvria_vt_CNISInterface[];
typedef struct { const void *base, *tipo; uvria_CNISInterface_vt vt; } uvria_TabelaInterfaceFly;
UVRIA_JOGO(_ZTV16CNISInterfaceFly) extern const uvria_TabelaInterfaceFly uvria_vt_CNISInterfaceFly;
UVRIA_JOGO(_Z14NISTEST_Activev) extern bool uvria_NISTEST_Active(void);
UVRIA_JOGO(_ZN18CNISInterfaceDebugC2Ev) extern uvria_CNISInterface *uvria_CNISInterfaceDebug_cria(void *este);
extern uvria_CNISInterfaceFly *uvria_CNISInterfaceFly_cria(uvria_CNISInterfaceFly *este);
extern uvria_CNISInterface *uvria_CNISInterface_cria(uvria_CNISInterface *este, int modo);
extern uvria_CNISInterface *uvria_CNISInterface_destroi(uvria_CNISInterface *este);
extern uvria_CNISInterfaceFly *uvria_CNISInterfaceFly_destroi(uvria_CNISInterfaceFly *este);
extern void uvria_CNISInterface_LoadFileSystem(uvria_CNISInterface *este);
extern void uvria_CNISInterface_LoadFileNames(uvria_CNISInterface *este);
UVRIA_JOGO(_ZN13CNISInterface14GetActFromTypeE8ENISType) extern int uvria_CNISInterface_GetActFromType(uvria_CNISInterface *este, uint32_t tipo);
extern int uvria_CNISInterface_Process(uvria_CNISInterface *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z11NISMem_Initj) extern void uvria_NISMem_Init(uint32_t tamanho);
UVRIA_JOGO(_Z15NISMem_Shutdownv) extern void uvria_NISMem_Shutdown(void);
UVRIA_JOGO(_Z12NISMem_Clearv) extern void uvria_NISMem_Clear(void);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_Z11UtilOpenPakiPKc) extern void uvria_UtilOpenPak(int id, const char *prefixo);
UVRIA_JOGO(_Z12UtilClosePaki) extern void uvria_UtilClosePak(int i);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
extern void uvria_CTRL_ResetEndSceneRequest(void);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern bool uvria_GFXFADE_FadeOut(int32_t tipo);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito, bool prolonga);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CNISActC1EPKcb) extern uvria_CNISAct_carga *uvria_CNISAct_cria(uvria_CNISAct_carga *este, const char *nome, bool nao_altera_campo);
UVRIA_JOGO(_ZN7CNISAct13LoadFileNamesEPKciPS1_PPPcPh) extern void uvria_CNISAct_LoadFileNames(const char *raiz, int total, const char *const *pastas, char ***listas, uint8_t *quantos);
UVRIA_JOGO(_ZN7CNISAct7ProcessEi) extern int uvria_CNISAct_Process(uvria_CNISAct_carga *este, int quadros);
UVRIA_JOGO(_ZN7CNISAct16IsNearlyFinishedEv) extern bool uvria_CNISAct_IsNearlyFinished(const uvria_CNISAct_carga *este);
UVRIA_JOGO(_ZN7CNISAct4SkipEv) extern bool uvria_CNISAct_Skip(uvria_CNISAct_carga *este);
UVRIA_JOGO(_ZN7CNISAct3EndEv) extern void uvria_CNISAct_End(uvria_CNISAct_carga *este);
UVRIA_JOGO(_ZN7CNISAct15GetCurrentSceneEv) extern uvria_CNISScene_carga *uvria_CNISAct_GetCurrentScene(uvria_CNISAct_carga *ato);
enum { UVRIA_MEMORIA_NIS = 0x28000, UVRIA_PACOTE_NIS = 2 };
typedef struct { uvria_CNISAct_carga *ato; } uvria_LugarDeAto;
typedef struct { uint8_t bytes[0x39c + UVRIA_PONTEIROS(128)]; } uvria_CNISInterfaceDebug;

static void nasce(void)
{
    if (uvria_CNISInterface_ms_pInstance) return;
    if (uvria_NISTEST_Active()) uvria_CNISInterface_ms_pInstance = uvria_CNISInterfaceDebug_cria(uvria_novo(sizeof(uvria_CNISInterfaceDebug), 0, 0));
    else uvria_CNISInterface_ms_pInstance = &uvria_CNISInterfaceFly_cria(uvria_novo(sizeof(uvria_CNISInterfaceFly), 0, 0))->base;
}
/* _ZN13CNISInterface11GetInstanceEv @002ed8e4
*/
uvria_CNISInterface *uvria_CNISInterface_GetInstance(void)
{
    nasce();
    return uvria_CNISInterface_ms_pInstance;
}
/* _ZN13CNISInterface4InitEv @002ed968
*/
void uvria_CNISInterface_Init(void) { nasce(); }
/* _ZN13CNISInterface8ShutdownEv @002ed9ec */
void uvria_CNISInterface_Shutdown(void)
{
    uvria_CNISInterface *i = uvria_CNISInterface_ms_pInstance;
    if (i) {
        i->vt->destroi_e_apaga(i);
        uvria_CNISInterface_ms_pInstance = NULL;
    }
    uvria_CNISInterface_ms_eLastActiveType = -1;
    uvria_CNISInterface_ms_eLastActiveAct = -1;
}
/* _Z15NIS_SetLastType8ENISType @002dd8f4 */
void uvria_NIS_SetLastType(int32_t tipo) { uvria_NIS_eLastType = tipo; }
static void carrega_todos(uvria_CNISInterface *este)
{
    uvria_NISMem_Init(UVRIA_MEMORIA_NIS);
    este->vt->LoadFileSystem(este);
    uvria_CNISAct_LoadFileNames("NIS:", UVRIA_ATOS_NIS, uvria_CNISInterface_ms_sXmlFolders, este->nomes, este->quantos);
    for (int i = 0; i < UVRIA_ATOS_NIS; i++) {
        int total = este->quantos[i];
        uvria_CNISAct_carga **atos = uvria_NISMem_Malloc((uint32_t)(total * sizeof(uvria_LugarDeAto)));
        memset(atos, 0, total * sizeof(uvria_LugarDeAto));
        este->atos[i] = atos;
        for (int j = 0; j < total; j++) {
            uvria_CNISAct_carga *ato = uvria_NISMem_Malloc(sizeof *ato);
            if (ato) ato = uvria_CNISAct_cria(ato, este->nomes[i][j], false);
            atos[j] = ato;
            if (!ato->carregado) este->atos[i] = NULL;
            if (este->nomes[i][j]) uvria_apaga_vetor(este->nomes[i][j]);
            este->nomes[i][j] = NULL;
        }
        if (este->nomes[i]) uvria_apaga_vetor(este->nomes[i]);
        este->nomes[i] = NULL;
    }
}
/* _ZN13CNISInterfaceC2ENS_5EModeE @002eda6c : guarda: a original grava no endereço zero quando um roteiro ruim não é o último da pasta
*/
uvria_CNISInterface *uvria_CNISInterface_cria(uvria_CNISInterface *este, int modo)
{
    este->vt = (const uvria_CNISInterface_vt *)&uvria_vt_CNISInterface[2];
    este->modo = modo;
    este->ato = NULL;
    este->qual_ato = -1;
    este->tipo = UVRIA_NIS_NENHUM;
    este->inicio = este->ultimo = 0;
    este->pular = false;
    este->aviso_cena = NULL;
    este->aviso_fim = NULL;
    for (int i = 0; i < UVRIA_ATOS_NIS; i++) { este->quantos[i] = 0; este->nomes[i] = NULL; este->atos[i] = NULL; }
    if (!modo) carrega_todos(este);
    return este;
}
/* _ZN13CNISInterface13LoadFileNamesEv @002edc08 */
void uvria_CNISInterface_LoadFileNames(uvria_CNISInterface *este)
{
    uvria_CNISAct_LoadFileNames("NIS:", UVRIA_ATOS_NIS, uvria_CNISInterface_ms_sXmlFolders, este->nomes, este->quantos);
}
/* _ZN13CNISInterface14LoadFileSystemEv @002edc54 */
void uvria_CNISInterface_LoadFileSystem(uvria_CNISInterface *este)
{
    (void)este;
    uvria_UtilOpenPak(UVRIA_PACOTE_NIS, "NIS");
}
/* _ZN13CNISInterface12GetDirectoryEv @002edc74 */
const char *uvria_CNISInterface_GetDirectory(void) { return "NIS:"; }
static void limpa_atos(uvria_CNISInterface *este)
{
    este->vt = (const uvria_CNISInterface_vt *)&uvria_vt_CNISInterface[2];
    for (int i = 0; i < UVRIA_ATOS_NIS; i++) {
        if (este->atos[i]) for (int j = 0; j < este->quantos[i]; j++) este->atos[i][j] = NULL;
        este->atos[i] = NULL;
    }
    este->ato = NULL;
    uvria_NISMem_Shutdown();
    uvria_UtilClosePak(UVRIA_PACOTE_NIS);
}
/* _ZN13CNISInterfaceD2Ev @002edc90
*/
uvria_CNISInterface *uvria_CNISInterface_destroi(uvria_CNISInterface *este)
{
    limpa_atos(este);
    return este;
}
/* _ZN13CNISInterfaceD0Ev @002edd38
*/
void uvria_CNISInterface_destroi_e_apaga(uvria_CNISInterface *este)
{
    limpa_atos(este);
    uvria_apaga(este);
}
/* _ZN13CNISInterface5StartE8ENISTypePFvP9CNISSceneiEPFviE @002ee54c : defeito da original: não guarda o aviso de fim
*/
void uvria_CNISInterface_Start(uvria_CNISInterface *este, int tipo, uvria_AvisoCena *cena, uvria_AvisoFim *fim)
{
    (void)fim;
    int qual = uvria_CNISInterface_GetActFromType(este, (uint32_t)tipo);
    if (!este->quantos[qual]) return;
    int sorteado = uvria_XSYS_Random(este->quantos[qual]);
    este->ato = este->atos[qual][sorteado];
    if (!este->ato) return;
    este->tipo = tipo;
    este->aviso_cena = cena;
    este->pular = false;
    este->vt->InitActiveAct(este, qual);
    uvria_CTRL_ResetEndSceneRequest();
}
/* Alguém tocou para pular? */
static bool pediu_para_pular(uvria_CNISInterface *este)
{
    for (int i = 0; i < uvria_CMatchSetup_ms_tInfo.total_jogadores; i++) {
        if (!uvria_tGame.controles[i].pulou) continue;
        uvria_tGame.controles[i].pulou = false;
        este->pular = true;
        if (!este->ato->repete) uvria_GFXFADE_FadeOut(0);
        return true;
    }
    return false;
}
/* _ZN13CNISInterface14RequestSkipNISEv @002ee5c0
*/
int uvria_CNISInterface_RequestSkipNIS(uvria_CNISInterface *este)
{
    if (este->ato->nao_pula) return 0;
    if (este->pular) return 1;
    pediu_para_pular(este);
    return 0;
}
/* _ZN13CNISInterface12GetDeltaTimeEv @002ee68c
*/
int uvria_CNISInterface_GetDeltaTime(uvria_CNISInterface *este)
{
    if (uvria_CGameLoop_IsPaused()) return 1;
    int antes = este->ultimo;
    este->ultimo = uvria_tGame.lance;
    return uvria_tGame.lance - antes;
}
/* _ZNK13CNISInterface7GetTimeEv @002ee6d4 */
int uvria_CNISInterface_GetTime(const uvria_CNISInterface *este)
{
    return este->ato ? uvria_tGame.lance - este->inicio : 0;
}
/* Os CallbackID da cena: tela, som ou letreiro que ela pede. */
static void avisa(uvria_CNISInterface *este)
{
    if (!este->aviso_cena) return;
    uvria_CNISScene_carga *cena = uvria_CNISAct_GetCurrentScene(este->ato);
    if (cena->avisos[0] != -1) este->aviso_cena(cena, cena->avisos[0]);
    if (cena->avisos[1] != -1) este->aviso_cena(cena, cena->avisos[1]);
}
/* Falso quando a cena acabou ou foi pulada. */
static bool continua(uvria_CNISInterface *este)
{
    int quadros = uvria_CNISInterface_GetDeltaTime(este);
    int acabou = uvria_CNISAct_Process(este->ato, quadros);
    if (uvria_CNISAct_IsNearlyFinished(este->ato) && !este->pular) uvria_GFXFADE_FadeOut(0);
    if (acabou) return false;
    avisa(este);
    if (este->modo == 1 || este->ato->nao_pula) return true;
    if (!este->pular) { pediu_para_pular(este); return true; }
    este->pular = false;
    return uvria_CNISAct_Skip(este->ato);
}
/* _ZN13CNISInterface7ProcessEv @002ee710
*/
int uvria_CNISInterface_Process(uvria_CNISInterface *este)
{
    if (!uvria_XNET_bAreLinked && este->tipo == UVRIA_NIS_GOL && este->ato && uvria_tGame.lance - este->inicio == 20 && uvria_CMatchSetup_ms_tInfo.modo != UVRIA_MODO_TREINO)
        uvria_SNDGAME_PlaySFX(0x16, false);
    if (este->ato && continua(este)) return 0;
    este->vt->End(este);
    return 1;
}
/* _ZN13CNISInterface15ProcessCallbackEv @002ee95c
*/
void uvria_CNISInterface_ProcessCallback(uvria_CNISInterface *este) { avisa(este); }
/* _ZN13CNISInterface14RemoveAdOnSkipEv @002ee9b4
*/
bool uvria_CNISInterface_RemoveAdOnSkip(const uvria_CNISInterface *este)
{
    int a = este->qual_ato;
    return !((a >= 4 && a <= 7) || (a >= 20 && a <= 24));
}
/* _ZN13CNISInterface3EndEv @002ee9dc */
void uvria_CNISInterface_End(uvria_CNISInterface *este)
{
    if (!este->ato) return;
    uvria_CNISAct_End(este->ato);
    if (este->aviso_fim) este->aviso_fim(este->tipo);
    uvria_CNISInterface_ms_eLastActiveType = este->tipo;
    uvria_CNISInterface_ms_eLastActiveAct = este->qual_ato;
    este->ato = NULL;
    este->qual_ato = -1;
    este->tipo = -1;
}
/* _ZN13CNISInterface11ResetTimersEv @002ef0b4 */
void uvria_CNISInterface_ResetTimers(uvria_CNISInterface *este)
{
    este->inicio = uvria_tGame.lance;
    este->ultimo = uvria_tGame.lance - 1;
}
/* _ZN13CNISInterface6RenderEv @002ef0e0 */
int uvria_CNISInterface_Render(uvria_CNISInterface *este) { (void)este; return 0; }
/* _ZN13CNISInterface8IsActiveEv @002ef0e8 */
bool uvria_CNISInterface_IsActive(const uvria_CNISInterface *este) { return este->ato != NULL; }
/* _ZN13CNISInterface8IsLoadedEv @002ef0f8 */
bool uvria_CNISInterface_IsLoaded(const uvria_CNISInterface *este) { return este->ato != NULL; }

/* _ZN16CNISInterfaceFlyC1Ev @002f0f5c */
uvria_CNISInterfaceFly *uvria_CNISInterfaceFly_cria(uvria_CNISInterfaceFly *este)
{
    uvria_CNISInterface_cria(&este->base, 2);
    este->base.vt = &uvria_vt_CNISInterfaceFly.vt;
    este->pronta = false;
    uvria_NISMem_Init(UVRIA_MEMORIA_NIS);
    este->base.vt->LoadFileSystem(&este->base);  /* blx pelo slot 0x24 em 0x2f0fa0 */
    uvria_CNISInterface_LoadFileNames(&este->base);
    return este;
}
/* _ZN16CNISInterfaceFlyD1Ev @002f0fbc
*/
uvria_CNISInterfaceFly *uvria_CNISInterfaceFly_destroi(uvria_CNISInterfaceFly *este)
{
    este->base.vt = &uvria_vt_CNISInterfaceFly.vt;
    uvria_NISMem_Shutdown();
    for (int i = 0; i < UVRIA_ATOS_NIS; i++) {
        char **nomes = este->base.nomes[i];
        if (nomes) {
            for (int j = 0; j < este->base.quantos[i]; j++) {
                if (nomes[j]) uvria_apaga_vetor(nomes[j]);
                nomes[j] = NULL;
            }
            uvria_apaga_vetor(nomes);
        }
        este->base.nomes[i] = NULL;
    }
    uvria_CNISInterface_destroi(&este->base);
    return este;
}
/* _ZN16CNISInterfaceFlyD0Ev @002f1064 */
void uvria_CNISInterfaceFly_destroi_e_apaga(uvria_CNISInterfaceFly *este)
{
    uvria_apaga(uvria_CNISInterfaceFly_destroi(este));
}
/* _ZN16CNISInterfaceFly5StartE8ENISTypePFvP9CNISSceneiEPFviE @002f1074
*/
void uvria_CNISInterfaceFly_Start(uvria_CNISInterfaceFly *este, int tipo, uvria_AvisoCena *cena, uvria_AvisoFim *fim)
{
    uvria_CNISInterface *b = &este->base;
    uvria_NISMem_Clear();
    int qual = uvria_CNISInterface_GetActFromType(b, (uint32_t)tipo);
    if (!b->quantos[qual]) return;
    uvria_UtilOpenPak(UVRIA_PACOTE_NIS, "NIS");
    int sorteado = uvria_XSYS_Random(b->quantos[qual]);
    uvria_CNISAct_carga *ato = uvria_NISMem_Malloc(sizeof *ato);
    if (ato) ato = uvria_CNISAct_cria(ato, b->nomes[qual][sorteado], false);
    b->ato = ato;
    uvria_CNISInterface_ms_sXMLFilename = b->nomes[qual][sorteado];
    if (ato) {
        b->tipo = tipo;
        b->aviso_cena = cena;
        b->aviso_fim = fim;
        b->pular = false;
        b->vt->InitActiveAct(b, qual);
    }
    uvria_CTRL_ResetEndSceneRequest();
    este->pronta = true;
    uvria_UtilClosePak(UVRIA_PACOTE_NIS);
}
/* _ZN16CNISInterfaceFly8IsActiveEv @002f1184
*/
bool uvria_CNISInterfaceFly_IsActive(const uvria_CNISInterfaceFly *este) { return este->base.ato && este->pronta; }
/* _ZN16CNISInterfaceFly7ProcessEv @002f11a8
*/
int uvria_CNISInterfaceFly_Process(uvria_CNISInterfaceFly *este) { return este->pronta ? uvria_CNISInterface_Process(&este->base) : 0; }
/* _Z25CTRL_ResetEndSceneRequestv @002be48c : guarda: 6 controles
*/
void uvria_CTRL_ResetEndSceneRequest(void)
{
    for (int i = 0; i < uvria_CMatchSetup_ms_tInfo.total_jogadores; i++) uvria_tGame.controles[i].pulou = false;
}
