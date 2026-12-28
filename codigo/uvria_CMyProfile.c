/* O perfil do jogador: créditos, XP, itens abertos e o arquivo onde tudo fica guardado. */
#include "uvria_disco.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSFileSystem.h"

typedef struct {
    uint8_t desconhecido_0[0x89fc + UVRIA_PONTEIROS(93)];
    struct { uint8_t desconhecido_89fc[0xc2]; bool em_rede; uint8_t desconhecido_8abf[0x3d + UVRIA_PONTEIROS(2)]; } sessao;
    uint8_t desconhecido_8afc[0x952c - 0x8afc + UVRIA_PONTEIROS(13)];
} uvria_TGame_perfil;
UVRIA_TAMANHO32(uvria_TGame_perfil, 0x952c);
enum { UVRIA_NIVEL_MAXIMO = 19, UVRIA_VAR_XP_NIVEL = 0x6f, UVRIA_VAR_XP_LIGA = 0x57, UVRIA_VAR_VIP = 0xa5 };
enum { UVRIA_EVENTO_NIVEL = 0x16, UVRIA_EVENTO_GASTOU = 0x37, UVRIA_EVENTO_GANHOU, UVRIA_EVENTO_VIP = 0x3e, UVRIA_EVENTO_VIP_ONDE };

UVRIA_JOGO(tGame) extern uvria_TGame_perfil uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MP_bIsInitialised) extern bool uvria_MP_bIsInitialised;
UVRIA_JOGO(MP_bLoadCalled) extern bool uvria_MP_bLoadCalled;
UVRIA_JOGO(MP_iFlurryEventsCounts) extern const int32_t uvria_MP_iFlurryEventsCounts[20];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(sUnlockTriggerFlurryStrings) extern const uvria_letra *uvria_sUnlockTriggerFlurryStrings[10];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN20CProfileGameSettingsD1Ev) extern uvria_CProfileGameSettings *uvria_CProfileGameSettings_destroi(uvria_CProfileGameSettings *este);
UVRIA_JOGO(_ZN13CProfileInputD1Ev) extern uvria_CProfileInput *uvria_CProfileInput_destroi(uvria_CProfileInput *este);
UVRIA_JOGO(_ZN13CProfileFeatsD1Ev) extern uvria_CProfileFeats *uvria_CProfileFeats_destroi(uvria_CProfileFeats *este);
UVRIA_JOGO(_ZN13CProfileFeats4SaveEP8CXGSFile) extern bool uvria_CProfileFeats_Save(uvria_CProfileFeats *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN13CProfileFeats12FreePointersEv) extern void uvria_CProfileFeats_FreePointers(uvria_CProfileFeats *este);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uvria_CProfileFeats *este, int32_t feito, bool completo, bool grava);
UVRIA_JOGO(_ZN13CProfileStatsD1Ev) extern uvria_CProfileStats *uvria_CProfileStats_destroi(uvria_CProfileStats *este);
UVRIA_JOGO(_ZN13CProfileStats4SaveEP8CXGSFile) extern bool uvria_CProfileStats_Save(uvria_CProfileStats *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN13CProfileStats12FreePointersEv) extern void uvria_CProfileStats_FreePointers(uvria_CProfileStats *este);
UVRIA_JOGO(_ZN13CProfileStats13UpdateFromAWSEv) extern void uvria_CProfileStats_UpdateFromAWS(uvria_CProfileStats *este);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CFEEffects24InitVIPPurchaseAnimationEv) extern void uvria_CFEEffects_InitVIPPurchaseAnimation(void);
enum { UVRIA_VERSAO_PERFIL = 2, UVRIA_VERSAO_JOGO = 0x82a, UVRIA_VERSAO_DIFICULDADE_NOVA = 0x802, UVRIA_TIME_PADRAO = 0xd4 };
bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(MP_bLoadingProfile) extern bool uvria_MP_bLoadingProfile;
UVRIA_JOGO(_ZN20CProfileGameSettings14SetAllDefaultsEv) extern void uvria_CProfileGameSettings_SetAllDefaults(uvria_CProfileGameSettings *este);
UVRIA_JOGO(_ZN20CProfileGameSettings8ValidateEv) extern void uvria_CProfileGameSettings_Validate(uvria_CProfileGameSettings *este);
UVRIA_JOGO(_ZN13CProfileFeats14SetAllDefaultsEv) extern void uvria_CProfileFeats_SetAllDefaults(uvria_CProfileFeats *este);
UVRIA_JOGO(_ZN13CProfileFeats4LoadEP8CXGSFile) extern bool uvria_CProfileFeats_Load(uvria_CProfileFeats *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN13CProfileInput14SetAllDefaultsEv) extern void uvria_CProfileInput_SetAllDefaults(uvria_CProfileInput *este);
UVRIA_JOGO(_ZN13CProfileStats14SetAllDefaultsEv) extern void uvria_CProfileStats_SetAllDefaults(uvria_CProfileStats *este);
UVRIA_JOGO(_ZN13CProfileStats4LoadEP8CXGSFile) extern bool uvria_CProfileStats_Load(uvria_CProfileStats *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN13CProfileStats16GetCombinedStatsEv) extern uvria_CUserStats uvria_CProfileStats_GetCombinedStats(uvria_CProfileStats *este);
UVRIA_JOGO(_ZN8CCredits14SetAnimCreditsEv) extern void uvria_CCredits_SetAnimCredits(void);

/* _ZN10CMyProfileD1Ev @001c825c */
uvria_CMyProfile *uvria_CMyProfile_destroi(uvria_CMyProfile *este)
{
    uvria_CProfileGameSettings_destroi(&este->opcoes);
    uvria_CProfileInput_destroi(&este->teclado);
    uvria_CProfileFeats_destroi(&este->conquistas);
    uvria_CProfileStats_destroi(&este->estatisticas);
    return este;
}
/* perfil novo. Defeito da original: dos itens abertos, só zera do 2 ao 9 */
static void comeca_do_zero(void)
{
    uvria_CMyProfile *p = &uvria_MP_cMyProfile;
    p->versao = UVRIA_VERSAO_PERFIL;
    p->versao_jogo = UVRIA_VERSAO_JOGO;
    p->desconhecido_c = p->tipo_usuario = p->desconhecido_14 = 0;
    p->time_favorito = UVRIA_TIME_PADRAO;
    uvria_CProfileGameSettings_SetAllDefaults(&p->opcoes);
    uvria_CProfileFeats_SetAllDefaults(&p->conquistas);
    uvria_CProfileStats_SetAllDefaults(&p->estatisticas);
    uvria_CProfileInput_SetAllDefaults(&p->teclado);
    p->desconhecido_8a88 = -1;
    p->ajudas_vistas = 0;
    memset(p->desconhecido_8a98, 0, sizeof p->desconhecido_8a98);
    p->desconhecido_8b9c = p->desconhecido_8b9d = 0;
    for (int32_t i = 2; i < 10; i++) p->itens[i] = false;
    p->desconhecido_8a80 = 0; p->treino_avisado = false; p->desconhecido_8a82 = 0;
    p->contratou = p->emprestou = p->fez_obra = false; p->desconhecido_8a86 = 0;
    p->desconhecido_8ba0 = p->desconhecido_8ba4 = 0;
    p->desconhecido_8ba8 = p->credito_gratis_na_tela = false;
    uvria_MP_bIsInitialised = true;
    uvria_CMyProfile_Save(p);
}
static uvria_CXGSFile *abre(const char *nome)
{
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!arquivo || arquivo->vt->aberto(arquivo)) return arquivo;
    arquivo->vt->destroi_e_apaga(arquivo);
    return NULL;
}
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_CONFERE_DISCO(uvria_CMyProfile, 0x9294, 6);
static const uvria_PonteirosNoBloco uvria_ponteiros_perfil[] = {
    UVRIA_PONTEIRO(uvria_CMyProfile, estatisticas.adversarios.lista), UVRIA_PONTEIRO(uvria_CMyProfile, estatisticas.times_usados.lista),
    UVRIA_PONTEIRO(uvria_CMyProfile, estatisticas.treinador.valores), UVRIA_PONTEIRO(uvria_CMyProfile, conquistas.conquistas.vt),
    UVRIA_PONTEIRO(uvria_CMyProfile, conquistas.marcas), UVRIA_PONTEIRO(uvria_CMyProfile, teclado.conquistas.vt),
};
static void le_perfil(uvria_CXGSFile *arquivo, uvria_CMyProfile *p)
{
    /* guarda: a original fica com as tabelas virtuais e as listas do arquivo, endereços de outra execução */
    __typeof__(p->conquistas.conquistas.vt) vt = p->conquistas.conquistas.vt, vt_teclado = p->teclado.conquistas.vt;
    uvria_le_bloco(arquivo, p, uvria_ponteiros_perfil);
    p->conquistas.conquistas.vt = vt;
    p->teclado.conquistas.vt = vt_teclado;
    if (p->versao != UVRIA_VERSAO_PERFIL) return;
    p->estatisticas.adversarios.lista = p->estatisticas.adversarios.quantos ? uvria_novo(p->estatisticas.adversarios.quantos * 0x204, 0, 0) : NULL;
    p->estatisticas.times_usados.lista = p->estatisticas.times_usados.quantos ? uvria_novo(p->estatisticas.times_usados.quantos * 8, 0, 0) : NULL;
}
/* _ZN10CMyProfile4LoadEv @001c831c : se o perfil não abre, tenta o temporário; se nenhum serve, começa do zero e devolve falso.
 * Defeito da original: lê sempre no perfil global e só valida as opções do "este"
*/
bool uvria_CMyProfile_Load(uvria_CMyProfile *este)
{
    uvria_CMyProfile *p = &uvria_MP_cMyProfile;
    uvria_MP_bLoadingProfile = true;
    uvria_MP_bLoadCalled = true;
    uvria_CXGSFile *arquivo = abre("DOCS:profiledata.dat");
    if (!arquivo) arquivo = abre("DOCS:profiledatatemp.dat");
    bool serve = false;
    if (arquivo) {
        le_perfil(arquivo, p);
        serve = p->versao == UVRIA_VERSAO_PERFIL;
        if (!serve) arquivo->vt->destroi_e_apaga(arquivo);
    }
    if (!serve) {
        comeca_do_zero();
        if (arquivo) p->opcoes.idioma = 0;
        uvria_SYSCORE_SetGameDirectory(0);
        uvria_MP_bLoadingProfile = false;
        return false;
    }
    uvria_CProfileStats_Load(&p->estatisticas, arquivo);
    uvria_CProfileFeats_Load(&p->conquistas, arquivo);
    int32_t antes = p->versao_jogo;
    if (antes != UVRIA_VERSAO_JOGO) {
        este->vitorias_antes = uvria_CProfileStats_GetCombinedStats(&p->estatisticas).vitorias;
        if (antes < UVRIA_VERSAO_DIFICULDADE_NOVA) p->opcoes.dificuldade = (uint16_t)((int16_t)p->opcoes.dificuldade * 2 / 3);
    }
    p->versao_jogo = UVRIA_VERSAO_JOGO;
    uvria_SYSCORE_SetGameDirectory(0);
    uvria_MP_bLoadingProfile = false;
    arquivo->vt->destroi_e_apaga(arquivo);
    uvria_CCredits_SetAnimCredits();
    uvria_MP_bIsInitialised = true;
    uvria_CProfileGameSettings_Validate(&este->opcoes);
    return true;
}
/* _ZN10CMyProfile13IsInitialisedEv @001c8298 */
bool uvria_CMyProfile_IsInitialised(void) { return uvria_MP_bIsInitialised; }

/* _ZN10CMyProfile4SaveEv @001c8970 : grava num temporário e troca de nome. Defeito da original: grava sempre o perfil global, não o "este"
 * No arquivo, os ponteiros ficam sempre na forma de 32 bits (uvria_disco.h).
*/
bool uvria_CMyProfile_Save(uvria_CMyProfile *este)
{
    if (!uvria_MP_bLoadCalled || uvria_XNET_bAreLinked) return false;
    este->versao = 2;
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("DOCS:profiledatatemp.dat", "wb", 0);
    if (!arquivo) return false;
    if (!arquivo->vt->aberto(arquivo)) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return false;
    }
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_grava_bloco(arquivo, &uvria_MP_cMyProfile, uvria_ponteiros_perfil);
    uvria_CProfileStats_Save(&uvria_MP_cMyProfile.estatisticas, arquivo);
    uvria_CProfileFeats_Save(&uvria_MP_cMyProfile.conquistas, arquivo);
    arquivo->vt->destroi_e_apaga(arquivo);
    uvria_CXGSFileSystem *pasta = uvria_CXGSFileSystem_FindFileSystem("DOCS");
    pasta->vt->Rename(pasta, "DOCS:profiledatatemp.dat", "DOCS:profiledata.dat", 0);
    return true;
}
/* _ZN10CMyProfile11SetUserTypeE9EUserTypeb @001c8acc */
void uvria_CMyProfile_SetUserType(uvria_CMyProfile *este, int32_t tipo, bool grava)
{
    este->tipo_usuario = tipo;
    if (grava) uvria_CMyProfile_Save(este);
}
/* _ZN10CMyProfile12SetFavTeamIDEi @001c8adc */
void uvria_CMyProfile_SetFavTeamID(uvria_CMyProfile *este, int32_t time)
{
    if (time >= 0) este->time_favorito = (int16_t)time;
}
/* _ZN10CMyProfile24GetPlayedPenaltyTutorialEi @001c8ae8 */
bool uvria_CMyProfile_GetPlayedPenaltyTutorial(uvria_CMyProfile *este, int32_t qual)
{
    return este->treino_penalti[qual] || (uvria_tGame.sessao.em_rede && uvria_XNET_bAreLinked);
}
/* _ZN10CMyProfile14GetLeaguePosXPEi @001c8b54 */
int32_t uvria_CMyProfile_GetLeaguePosXP(uvria_CMyProfile *este, int32_t posicao)
{
    (void)este;
    return posicao < 24 ? uvria_CConfig_GetVar(UVRIA_VAR_XP_LIGA + posicao) : 0;
}
/* _ZN10CMyProfile10GetXPLevelEi @001c8b68 */
int32_t uvria_CMyProfile_GetXPLevel(uvria_CMyProfile *este, int32_t xp)
{
    (void)este;
    for (int32_t nivel = 0; nivel < UVRIA_NIVEL_MAXIMO; nivel++)
        if (uvria_CConfig_GetVar(UVRIA_VAR_XP_NIVEL + 1 + nivel) > xp) return nivel;
    return UVRIA_NIVEL_MAXIMO;
}
/* _ZN10CMyProfile13GetCurXPLevelEv @001c8d3c */
int32_t uvria_CMyProfile_GetCurXPLevel(uvria_CMyProfile *este) { return uvria_CMyProfile_GetXPLevel(este, este->xp); }

static void limites_do_nivel(const uvria_CMyProfile *este, int32_t nivel, int32_t *minimo, int32_t *maximo)
{
    *minimo = uvria_CConfig_GetVar(UVRIA_VAR_XP_NIVEL + nivel);
    *maximo = nivel == UVRIA_NIVEL_MAXIMO ? este->xp : uvria_CConfig_GetVar(UVRIA_VAR_XP_NIVEL + 1 + nivel);
}
/* _ZN10CMyProfile20GetXPLevelBoundariesEiRiS0_ @001c8d48 */
void uvria_CMyProfile_GetXPLevelBoundaries(uvria_CMyProfile *este, int32_t nivel, int32_t *minimo, int32_t *maximo)
{
    limites_do_nivel(este, nivel, minimo, maximo);
}
/* _ZN10CMyProfile23GetCurXPLevelBoundariesERiS0_ @001c8d90 */
void uvria_CMyProfile_GetCurXPLevelBoundaries(uvria_CMyProfile *este, int32_t *minimo, int32_t *maximo)
{
    limites_do_nivel(este, uvria_CMyProfile_GetXPLevel(este, este->xp), minimo, maximo);
}
/* _ZN10CMyProfile19GetHaveSeenHelpTextEj @001c8de0 */
bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *este, uint32_t qual) { return (este->ajudas_vistas & qual) != 0; }
/* _ZN10CMyProfile19SetHaveSeenHelpTextEj @001c8df4 */
void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *este, uint32_t qual) { este->ajudas_vistas |= qual; }

/* _ZN10CMyProfile5IncXPEi @001c8e08 : perder XP não faz cair de nível. Pular um nível marcado não dá a conquista dele
*/
void uvria_CMyProfile_IncXP(uvria_CMyProfile *este, int32_t quanto)
{
    uvria_letra texto[256];
    int32_t minimo, maximo;
    if (quanto == 0) return;
    int32_t antes = uvria_CMyProfile_GetXPLevel(este, este->xp);
    limites_do_nivel(este, uvria_CMyProfile_GetXPLevel(este, este->xp), &minimo, &maximo);
    int32_t xp = este->xp + quanto;
    este->xp = xp < minimo ? minimo : xp;
    int32_t nivel = uvria_CMyProfile_GetXPLevel(este, este->xp), feito = 0;
    if (nivel <= antes) return;
    switch (nivel) {
    case 4: feito = UVRIA_FEITO_NIVEL5; break;
    case 9: feito = UVRIA_FEITO_NIVEL10; break;
    case 14: feito = UVRIA_FEITO_NIVEL15; break;
    case 19: feito = UVRIA_FEITO_NIVEL20; break;
    }
    if (feito) uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, feito, true, true);
    uvria_xsprintf_c(texto, "%i", nivel + 1);
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_NIVEL, false, texto, uvria_aEvents[UVRIA_EVENTO_NIVEL]);
}
/* _ZN10CMyProfile13UpdateFromAWSEv @001c9000 */
void uvria_CMyProfile_UpdateFromAWS(uvria_CMyProfile *este) { uvria_CProfileStats_UpdateFromAWS(&este->estatisticas); }

/* conta de um em um para avisar cada marca (2, 4, 8, 16...) atingida */
static void soma_e_avisa(uvria_CMyProfile *este, int32_t *total, int32_t quantos, int32_t evento)
{
    uvria_letra texto[32];
    if (quantos < 0) return;
    for (; quantos; quantos--) {
        ++*total;
        for (int32_t i = 0; i < 20; i++)
            if (*total == uvria_MP_iFlurryEventsCounts[i]) {
                uvria_xsprintf_c(texto, "%i", *total);
                uvria_FootballAnalytics_LogEvent_valor(evento, false, texto, uvria_aEvents[evento]);
            }
    }
    uvria_CMyProfile_Save(este);
}
/* _ZN10CMyProfile16IncCreditsEarnedEi @001c9008 */
void uvria_CMyProfile_IncCreditsEarned(uvria_CMyProfile *este, int32_t quantos) { soma_e_avisa(este, &este->creditos_ganhos, quantos, UVRIA_EVENTO_GANHOU); }
/* _ZN10CMyProfile15IncCreditsSpentEi @001c90d4 */
void uvria_CMyProfile_IncCreditsSpent(uvria_CMyProfile *este, int32_t quantos) { soma_e_avisa(este, &este->creditos_gastos, quantos, UVRIA_EVENTO_GASTOU); }

/* _ZN10CMyProfile8ShutDownEv @001c91a0 */
void uvria_CMyProfile_ShutDown(void)
{
    uvria_CProfileStats_FreePointers(&uvria_MP_cMyProfile.estatisticas);
    uvria_CProfileFeats_FreePointers(&uvria_MP_cMyProfile.conquistas);
}
/* _ZN10CMyProfile10GetCreditsEv @001c91d4 */
int32_t uvria_CMyProfile_GetCredits(uvria_CMyProfile *este) { return este->creditos; }
/* _ZN10CMyProfile10SetCreditsEi @001c91e0 */
void uvria_CMyProfile_SetCredits(uvria_CMyProfile *este, int32_t creditos)
{
    este->creditos = creditos;
    uvria_CMyProfile_Save(este);
}
/* _ZN10CMyProfile10AddCreditsEi @001c91ec */
void uvria_CMyProfile_AddCredits(uvria_CMyProfile *este, int32_t quantos)
{
    este->creditos += quantos;
    uvria_CMyProfile_Save(este);
}
/* _ZN10CMyProfile16GetCreditsEarnedEv @001c924c */
int32_t uvria_CMyProfile_GetCreditsEarned(uvria_CMyProfile *este) { return este->creditos_ganhos; }
/* _ZN10CMyProfile15GetCreditsSpentEv @001c9264 */
int32_t uvria_CMyProfile_GetCreditsSpent(uvria_CMyProfile *este) { return este->creditos_gastos; }
/* _ZN10CMyProfile14IsItemUnlockedE11EUnlockable @001c927c */
bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *este, int32_t item) { return este->itens[item]; }
/* _ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger @001c928c : não olha o passe VIP, só a configuração
*/
bool uvria_CMyProfile_IsVIPAreaUnlocked(uvria_CMyProfile *este, uint32_t area)
{
    (void)este;
    return area > 6 || uvria_CConfig_GetVar(UVRIA_VAR_VIP + (int32_t)area) != 0;
}
/* _ZN10CMyProfile12GetFavTeamIDEv @001c92b0 */
int32_t uvria_CMyProfile_GetFavTeamID(uvria_CMyProfile *este) { return este->time_favorito; }

/* _ZN10CMyProfile10UnlockItemE11EUnlockable @001c92b8 */
void uvria_CMyProfile_UnlockItem(uvria_CMyProfile *este, int32_t item)
{
    if (item == 0) {
        uvria_FootballAnalytics_LogEvent(UVRIA_EVENTO_VIP, false);
        int32_t onde = uvria_UNLOCKABLES_eVIPUnlockTrigger;
        if (onde != -1 && onde < 10)
            uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_VIP_ONDE, false, uvria_sUnlockTriggerFlurryStrings[onde], uvria_aEvents[UVRIA_EVENTO_VIP_ONDE]);
        uvria_CFEEffects_InitVIPPurchaseAnimation();
        uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, UVRIA_FEITO_VIP, true, true);
    }
    este->itens[item] = true;
    uvria_CMyProfile_Save(este);
}
/* _ZN10CMyProfile22IncNumTrainingSessionsEv @001c9628 */
void uvria_CMyProfile_IncNumTrainingSessions(uvria_CMyProfile *este)
{
    if (++este->treinos == 10) uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, UVRIA_FEITO_10_TREINOS, true, true);
}
