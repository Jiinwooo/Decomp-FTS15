/* Recompensas depois da partida: monta as linhas de créditos e experiência, anima e desenha a caixa. */
#include "uvria_CFEPostMatchRewardDialog.h"
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSAudio_SoundPlayer.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

enum { UVRIA_LINHA_RESULTADO, UVRIA_LINHA_GOLS, UVRIA_LINHA_SEM_SOFRER, UVRIA_LINHA_TORNEIO, UVRIA_LINHA_OBJETIVOS, UVRIA_LINHA_MODO, UVRIA_LINHA_NIVEL, UVRIA_LINHA_VIP };
enum { UVRIA_ANIMA_LINHAS = 1, UVRIA_ANIMA_TOTAL = 2, UVRIA_ANIMA_FIM = 3 };
enum { UVRIA_REDE_GOOGLE = 8, UVRIA_QUADROS_TOTAL = 45, UVRIA_BRANCO = -1, UVRIA_CINZA_ESCURO = -14408668 };

typedef struct {
    uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[0x8a91 - 0x863d + UVRIA_PONTEIROS(19)];
    bool acabou;                        /* 0x8a91; nome provável */
    uint8_t desconhecido_8a92[0x8aab - 0x8a92];
    uint8_t lado, penaltis;             /* 0x8aab */
    uint8_t desconhecido_8aad[0x8ab4 - 0x8aad];
    uint8_t gols[2];                    /* 0x8ab4 */
    uint8_t desconhecido_8ab6[0x9350 - 0x8ab6 + UVRIA_PONTEIROS(12)];
    uint8_t gols_penaltis[2];           /* 0x9350 */
} uvria_TGame_recompensas_14;
UVRIA_LAYOUT32(uvria_TGame_recompensas_14, acabou, 0x8a91);
UVRIA_LAYOUT32(uvria_TGame_recompensas_14, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_recompensas_14, gols_penaltis, 0x9350);
typedef struct uvria_EfeitoSom_14 uvria_EfeitoSom_14;
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { uvria_CFEComponent peca; uint8_t desconhecido_a4[0xb5 - 0xa4]; bool ligado; } uvria_BotaoRecompensa_14;
UVRIA_LAYOUT32(uvria_BotaoRecompensa_14, ligado, 0xb5);
UVRIA_JOGO(tGame) extern uvria_TGame_recompensas_14 uvria_tGame;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog19ms_tCreditAwardInfoE) extern uvria_RecompensaPartida uvria_CFEPostMatchRewardDialog_linhas[UVRIA_RECOMPENSAS_FIM];
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEPostMatchRewardDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_pContinueButtonE) extern uvria_BotaoRecompensa_14 *uvria_CFEPostMatchRewardDialog_continuar;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog30ms_pShareTwitterOrGoogleButtonE) extern uvria_BotaoRecompensa_14 *uvria_CFEPostMatchRewardDialog_rede;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog23ms_pShareFacebookButtonE) extern uvria_BotaoRecompensa_14 *uvria_CFEPostMatchRewardDialog_facebook;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog8ms_tRectE) extern uvria_TRect uvria_CFEPostMatchRewardDialog_ms_tRect;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog14ms_iEntryCountE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iEntryCount;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog13ms_eAnimStateE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_eAnimState;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_iUnlockedTeamIDE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iUnlockedTeamID;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_iLevelUpCounterE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iLevelUpCounter;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog26ms_iRenderMatchCreditTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iRenderMatchCreditTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog21ms_iRenderCreditTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iRenderCreditTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog17ms_iRenderXPTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog20ms_iStartCreditTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iStartCreditTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog22ms_iStartRenderXPTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iStartRenderXPTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog30ms_bStartedTotalCreditFountainE) extern bool uvria_CFEPostMatchRewardDialog_ms_bStartedTotalCreditFountain;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog34ms_bRewardsStructTimersInitialisedE) extern bool uvria_CFEPostMatchRewardDialog_ms_bRewardsStructTimersInitialised;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog20ms_bLevelUpSfxPlayedE) extern bool uvria_CFEPostMatchRewardDialog_ms_bLevelUpSfxPlayed;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_bXPLoopPlayedE) extern bool uvria_CFEPostMatchRewardDialog_ms_bXPLoopPlayed;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bFinalSfxPlayedE) extern bool uvria_CFEPostMatchRewardDialog_ms_bFinalSfxPlayed;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog21ms_sSocialMediaStringE) extern uvria_letra uvria_CFEPostMatchRewardDialog_ms_sSocialMediaString[256];
UVRIA_JOGO(SNDFE_pXPFillSound) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDFE_pXPFillSound;
UVRIA_JOGO(_ZN14CXGSAudio_Bank8GetPatchEj) extern uvria_EfeitoSom_14 *uvria_CXGSAudio_Bank_GetPatch(void *banco, uint32_t id);
UVRIA_JOGO(_ZN20CXGSSocialNetworking4PostEiPwiPKcS2_) extern void uvria_CXGSSocialNetworking_Post(int32_t rede, uvria_letra *texto, int32_t a, const char *imagem, const char *endereco);
UVRIA_JOGO(_ZN20CXGSSocialNetworking17LogIntoGooglePlusEv) extern void uvria_CXGSSocialNetworking_LogIntoGooglePlus(void);
UVRIA_JOGO(_ZN10CMyProfile23GetCurXPLevelBoundariesERiS0_) extern void uvria_CMyProfile_GetCurXPLevelBoundaries(uvria_CMyProfile *este, int32_t *minimo, int32_t *maximo);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este, const uvria_letra *texto, float x, float y, float largura, float altura, uint32_t cor, bool a, bool b);
UVRIA_JOGO(_ZN9CFEButton16SetImageInButtonEPKc) extern void uvria_CFEButton_SetImageInButton(uvria_CFEButton *este, const char *nome);
UVRIA_JOGO(_ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch) extern void uvria_CXGSAudio_GetPlayer(uvria_CXGSAudio_SoundPlayer **destino, uvria_EfeitoSom_14 *efeito);
UVRIA_JOGO(_ZN10CFEEffects17InitStaticTwinkleEffffiii) extern void *uvria_CFEEffects_InitStaticTwinkle(float x, float y, float tamanho, float velocidade, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);
UVRIA_JOGO(_ZN7CSeason23GetTournamentWinCreditsERbS0_) extern int32_t uvria_CSeason_GetTournamentWinCredits(bool *liga, bool *campeao);
UVRIA_JOGO(_ZN7CSeason18GetTournamentWinXPERbS0_) extern int32_t uvria_CSeason_GetTournamentWinXP(bool *liga, bool *campeao);

UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *torneio,int32_t time);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog20ms_iMatchCreditTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal;
/* _ZN24CFEPostMatchRewardDialog20GetSocialMediaStringEv @00205124
 * versão segura: o texto tem limite de 256 letras.

 *        ret(uvria_FTSstring)=texto:Ganhei~%d ret(uvria_FTSstring)@0x76f=texto:Venci~%s~e~%d ret(uvria_FESU_GetTournamentName_id)=texto:Copa|Liga */
void uvria_CFEPostMatchRewardDialog_GetSocialMediaString(void)
{
    for (int32_t i = 0; i < 256; ++i) uvria_CFEPostMatchRewardDialog_ms_sSocialMediaString[i] = 0;
    if (uvria_CMatchSetup_IsAnyTournMode()) {
        int32_t indice = uvria_CSeason_GetActiveTournamentIndex();
        if (indice != -1) {
            int32_t id = uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament());
            uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(indice);
            if (uvria_CTournament_DidTeamWin(torneio, uvria_CSeason_GetUserTeamID())) {
                const uvria_letra *formato = uvria_FTSstring(0x76f), *nome = uvria_FESU_GetTournamentName_id(id, false);
                uvria_xsnprintf(uvria_CFEPostMatchRewardDialog_ms_sSocialMediaString, 256, formato, nome, uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
                return;
            }
        }
    }
    int32_t lado = uvria_tGame.lado_local & 1;
    const uvria_letra *formato = uvria_FTSstring(uvria_tGame.gols[lado] > uvria_tGame.gols[1 - lado] ? 0x76e : 0x76d);
    uvria_xsnprintf(uvria_CFEPostMatchRewardDialog_ms_sSocialMediaString, 256, formato, uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
}

typedef struct { int32_t gols, gols_contra, penaltis, penaltis_contra; } uvria_Resultado_14;

UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
static void pega_variaveis(uvria_RecompensaPartida *r, int32_t creditos, int32_t xp)
{
    r->creditos = uvria_CConfig_GetVar(creditos);
    r->xp = uvria_CConfig_GetVar(xp);
}

static void escreve_linha(uvria_RecompensaPartida *r, int32_t texto)
{
    uvria_xsnprintf(r->linha, 256, uvria_FTSstring(texto));
}

/* Vitória, empate ou derrota, contando a disputa de pênaltis. */
static void linha_do_resultado(uvria_RecompensaPartida *r, const uvria_Resultado_14 *p)
{
    int32_t diferenca = p->gols != p->gols_contra ? p->gols - p->gols_contra : p->penaltis - p->penaltis_contra;
    int32_t texto = diferenca > 0 ? 0x715 : diferenca < 0 ? 0x987 : 0x716;
    uvria_xsnprintf(r->linha, 256, u"%s", uvria_FTSstring(texto));
    if (diferenca > 0) pega_variaveis(r, 0xf, 0x4a);
    else if (diferenca < 0) pega_variaveis(r, 0x11, 0x4c);
    else pega_variaveis(r, 0x10, 0x4b);
}

static void linha_dos_gols(uvria_RecompensaPartida *r, int32_t gols)
{
    if (gols == 0) return;
    pega_variaveis(r, 0x12, 0x4d);
    uvria_xsnprintf(r->linha, 256, u"%s (%i)", uvria_FTSstring(0x6ff), gols);
    r->creditos *= gols;
    r->xp *= gols;
}

static void linha_do_torneio(uvria_RecompensaPartida *r)
{
    bool liga, campeao;
    if (!uvria_CMatchSetup_IsAnyTournMode()) return;
    r->creditos = uvria_CSeason_GetTournamentWinCredits(&liga, &campeao);
    r->xp = uvria_CSeason_GetTournamentWinXP(&liga, &campeao);
    if (r->creditos || r->xp) escreve_linha(r, liga ? 0x6fe : 0x6fd);
}

UVRIA_JOGO(FE_bRewardDialogFromFrontend) extern bool uvria_FE_bRewardDialogFromFrontend;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo23GetNumCreditsObjectivesEv) extern int uvria_CSeasonPerTurnInfo_GetNumCreditsObjectives(const uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo15GetXPObjectivesEv) extern int uvria_CSeasonPerTurnInfo_GetXPObjectives(const uvria_CSeasonPerTurnInfo *este);
static void linha_dos_objetivos(uvria_RecompensaPartida *r)
{
    bool torneio = uvria_CMatchSetup_IsAnyTournMode();
    if (!uvria_FE_bRewardDialogFromFrontend && !torneio) return;
    r->creditos = uvria_CSeasonPerTurnInfo_GetNumCreditsObjectives(&uvria_MC_tPerTurnInfo);
    r->xp = uvria_CSeasonPerTurnInfo_GetXPObjectives(&uvria_MC_tPerTurnInfo);
    if (r->creditos || r->xp) escreve_linha(r, 0x8ca);
}

UVRIA_JOGO(_ZN10CMyProfile13GetCurXPLevelEv) extern int32_t uvria_CMyProfile_GetCurXPLevel(uvria_CMyProfile *);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *perfil,int32_t item);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_iMatchXPTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal;
UVRIA_JOGO(_ZN10CMyProfile10GetXPLevelEi) extern int32_t uvria_CMyProfile_GetXPLevel(uvria_CMyProfile *,int32_t);
/* Cada nível alcançado com a experiência desta partida paga o seu prêmio. */
static void linha_do_nivel(uvria_RecompensaPartida *r)
{
    int32_t nivel = uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile), bonus = uvria_CConfig_GetVar(0x9d), extra = 0;
    if (uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0) && bonus >= 1) extra = uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal * bonus / 100;
    int32_t novo = uvria_CMyProfile_GetXPLevel(&uvria_MP_cMyProfile, uvria_MP_cMyProfile.xp + extra + uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal);
    for (; nivel < novo; ++nivel) {
        r->creditos += uvria_CConfig_GetVar(nivel + 0x37);
        escreve_linha(r, 0x9da);
    }
}

static void linha_do_vip(uvria_RecompensaPartida *r)
{
    int32_t bonus = uvria_CConfig_GetVar(0x9d);
    uvria_xsnprintf(r->linha, 256, uvria_FTSstring(0x9ee), bonus);
    r->mostrar = true;
    if (!uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0) || bonus < 1) return;
    r->xp = uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal * bonus / 100;
    r->creditos = uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal * bonus / 100;
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
static void preenche_linha(uvria_RecompensaPartida *r, int32_t qual, const uvria_Resultado_14 *p)
{
    bool ganhou = p->gols > p->gols_contra || p->penaltis > p->penaltis_contra;
    switch (qual) {
    case UVRIA_LINHA_RESULTADO: linha_do_resultado(r, p); break;
    case UVRIA_LINHA_GOLS: linha_dos_gols(r, p->gols); break;
    case UVRIA_LINHA_SEM_SOFRER:
        if (p->gols_contra) break;
        escreve_linha(r, 0x700);
        pega_variaveis(r, 0x13, 0x4e);
        break;
    case UVRIA_LINHA_TORNEIO: linha_do_torneio(r); break;
    case UVRIA_LINHA_OBJETIVOS: linha_dos_objetivos(r); break;
    case UVRIA_LINHA_MODO:
        if (p->gols < p->gols_contra || uvria_CMatchSetup_ms_tInfo.modo != 1 || !ganhou) break;
        pega_variaveis(r, 0x14, 0x4f);
        escreve_linha(r, 0xa86);
        break;
    case UVRIA_LINHA_NIVEL: linha_do_nivel(r); break;
    default: linha_do_vip(r); break;
    }
}

static void limpa_linha(uvria_RecompensaPartida *r)
{
    for (int32_t i = 0; i < 256; ++i) r->linha[i] = 0;
    r->creditos = 0;
    r->xp = 0;
    r->desconhecido_210 = UVRIA_CINZA_ESCURO;
    r->mostrar = false;
}

UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
/* _ZN24CFEPostMatchRewardDialog17InitRewardsStructEv @002043d8
 * versão segura: cada texto tem limite de 256 letras.
 * trecho morto: o laço vai de 0 a 7, então a saída do switch para um índice maior nunca acontece.

 *        ret(uvria_CMatchSetup_IsAnyTournMode)=0,1 ret(uvria_CSeasonPerTurnInfo_GetNumCreditsObjectives)=0,0,10 ret(uvria_CSeasonPerTurnInfo_GetXPObjectives)=0,0,5 ret(uvria_CConfig_GetVar)=0,1,5,10,50 ret(uvria_CMyProfile_IsItemUnlocked)=0,1
 *        ret(uvria_CMyProfile_GetCurXPLevel)=0..3 ret(uvria_CMyProfile_GetXPLevel)=0..6 ret(uvria_CSeason_GetTournamentWinCredits)=0,0,100 ret(uvria_CSeason_GetTournamentWinXP)=0,0,20 uvria_CMatchSetup_ms_tInfo.modo=0,1,1
 *        uvria_MP_cMyProfile.xp=0..5000 ret(uvria_FTSstring)=texto:Linha|Ganho ret(uvria_FTSstring)@0x9ee=texto:Bonus~%d trecho_morto=0x2046e8..0x2046ec */
void uvria_CFEPostMatchRewardDialog_InitRewardsStruct(void)
{
    int32_t usuario = uvria_CMatchSetup_GetUserSide(0) & 1, meu = (uvria_tGame.lado ^ usuario) & 1;
    uvria_Resultado_14 placar = { uvria_tGame.gols[meu], uvria_tGame.gols[meu ^ 1], 0, 0 };
    uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile);
    placar.penaltis = uvria_tGame.gols_penaltis[meu];
    placar.penaltis_contra = uvria_tGame.gols_penaltis[meu ^ 1];
    uvria_CFEPostMatchRewardDialog_ms_iEntryCount = 0;
    uvria_CFEPostMatchRewardDialog_ms_iRenderMatchCreditTotal = 0;
    uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal = 0;
    uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal = 0;
    uvria_CFEPostMatchRewardDialog_ms_iRenderCreditTotal = uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
    uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal = 0;
    uvria_CFEPostMatchRewardDialog_ms_bStartedTotalCreditFountain = false;
    for (int32_t i = 0; i < UVRIA_RECOMPENSAS_FIM; ++i) {
        uvria_RecompensaPartida *r = &uvria_CFEPostMatchRewardDialog_linhas[i];
        limpa_linha(r);
        if (uvria_FE_bRewardDialogFromFrontend && i != UVRIA_LINHA_OBJETIVOS && i != UVRIA_LINHA_NIVEL && i != UVRIA_LINHA_VIP) continue;
        preenche_linha(r, i, &placar);
        if (uvria_XNET_bAreLinked) r->creditos = 0;
        uvria_FESU_SetFont(2);
        if (r->xp || r->creditos || r->mostrar) ++uvria_CFEPostMatchRewardDialog_ms_iEntryCount;
        uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal += r->creditos;
        uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal += r->xp;
    }
    ++uvria_CFEPostMatchRewardDialog_ms_iEntryCount;
    uvria_CFEPostMatchRewardDialog_ms_iUnlockedTeamID = -1;
    uvria_CMyProfile_GetXPLevel(&uvria_MP_cMyProfile, uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal + uvria_MP_cMyProfile.xp);
}

UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bAwardCreditsXPE) extern bool uvria_CFEPostMatchRewardDialog_dar;
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int,bool,bool,bool);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN10CMyProfile5IncXPEi) extern void uvria_CMyProfile_IncXP(uvria_CMyProfile *este, int32_t quanto);
/* Entrega os créditos e a experiência, se for a vez, e guarda de onde os contadores partem. */
static void entrega_premios(void)
{
    uvria_letra texto[256];
    uvria_CFEPostMatchRewardDialog_ms_iStartCreditTotal = uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
    if (uvria_CFEPostMatchRewardDialog_dar) uvria_CCredits_AddCredits(uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal, false, false, false);
    uvria_MP_cMyProfile.desconhecido_8ba0 = 0;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    uvria_xsnprintf(texto, 256, u"%i", uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
    uvria_FootballAnalytics_LogEvent_valor(0x39, false, texto, uvria_aEvents[0x39]);
    uvria_CFEPostMatchRewardDialog_ms_iStartRenderXPTotal = uvria_MP_cMyProfile.xp;
    if (uvria_CFEPostMatchRewardDialog_dar) uvria_CMyProfile_IncXP(&uvria_MP_cMyProfile, uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal);
    uvria_MP_cMyProfile.desconhecido_8ba4 = 0;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static int32_t largura_da_caixa(void)
{
    float w = uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp((int32_t)(w + -160.0f), (int32_t)(w * 0.5f), (int32_t)uvria_CContext_s_fViewportHeight);
}

UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
static void posiciona_caixa(uvria_CFEComponent *caixa)
{
    float meio = uvria_CContext_s_fViewportWidth * 0.5f, x = meio - (float)(largura_da_caixa() / 2);
    uvria_CFEComponent_SetDrawX(caixa, x);
    uvria_CFEComponent_SetTouchX(caixa, x);
    caixa->vt->SetH(caixa, (float)uvria_CFEPostMatchRewardDialog_ms_iEntryCount * 20.0f + 98.0f);
    caixa->vt->SetW(caixa, (float)largura_da_caixa());
    float altura = uvria_CContext_s_fViewportHeight, y = (altura - uvria_CFEComponent_GetDrawH(caixa)) * 0.5f;
    uvria_CFEComponent_SetDrawY(caixa, y);
    uvria_CFEComponent_SetTouchY(caixa, y);
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_BotaoRecompensa_14 *cria_botao(void)
{
    uvria_CFEButton *botao = uvria_novo(sizeof(uvria_CFEButton), 0, 0);
    uvria_CFEButton_cria(botao);
    return (uvria_BotaoRecompensa_14 *)botao;
}

static void arruma_botao(uvria_BotaoRecompensa_14 *botao, const uvria_letra *texto, float x, float largura)
{
    const uvria_TRect *r = &uvria_CFEPostMatchRewardDialog_ms_tRect;
    uvria_CFEButton_Setup((uvria_CFEButton *)botao, texto, x, r->y + r->altura + -30.0f + -6.0f, largura, 30.0f, 0xff1c619f, false, false);
}

static void cria_botoes(void)
{
    const uvria_TRect *r = &uvria_CFEPostMatchRewardDialog_ms_tRect;
    uvria_CFEPostMatchRewardDialog_continuar = cria_botao();
    uvria_CFEPostMatchRewardDialog_facebook = NULL;
    uvria_CFEPostMatchRewardDialog_rede = cria_botao();
    float largura = (r->largura + -6.0f) * 0.5f;
    arruma_botao(uvria_CFEPostMatchRewardDialog_rede, NULL, r->x + 2.0f, largura);
    uvria_CFEButton_SetImageInButton((uvria_CFEButton *)uvria_CFEPostMatchRewardDialog_rede, "FE_UI_GooglePlay.png");
    uvria_CFEPostMatchRewardDialog_rede->ligado = false;
    arruma_botao(uvria_CFEPostMatchRewardDialog_continuar, uvria_FTSstring(0x36), r->x + r->largura - largura + -2.0f, largura);
    uvria_CFEPostMatchRewardDialog_continuar->ligado = false;
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog10ms_bActiveE) extern bool uvria_CFEPostMatchRewardDialog_ativo;
/* _ZN24CFEPostMatchRewardDialog4InitEP11CMessageBox @00203dec
 * trecho morto: a original zera o ponteiro do botão do Facebook e logo depois pergunta se ele existe; o caminho que o arruma nunca roda.

 *        uvria_CContext_s_fViewportWidth=300.0..900.0 uvria_CContext_s_fViewportHeight=200.0..600.0 novo=uvria_CFEButton uvria_XMATH_SetupRect.r=0.0..400.0 trecho_morto=0x204170..0x204180,0x20421c..0x204284 */
void uvria_CFEPostMatchRewardDialog_Init(uvria_CMessageBox *caixa)
{
    uvria_CFEPostMatchRewardDialog_ms_pMessageBox = caixa;
    uvria_CFEPostMatchRewardDialog_ms_bLevelUpSfxPlayed = false;
    uvria_CFEPostMatchRewardDialog_ms_bXPLoopPlayed = false;
    uvria_CFEPostMatchRewardDialog_ms_bFinalSfxPlayed = false;
    if (!uvria_tGame.acabou || uvria_FE_bRewardDialogFromFrontend) uvria_CFEPostMatchRewardDialog_InitRewardsStruct();
    entrega_premios();
    posiciona_caixa(&uvria_CFEPostMatchRewardDialog_ms_pMessageBox->peca);
    uvria_CFEPostMatchRewardDialog_ms_iLevelUpCounter = 0;
    uvria_CFEComponent *peca = &uvria_CFEPostMatchRewardDialog_ms_pMessageBox->peca;
    float x = uvria_CFEComponent_GetDrawX(peca), y = uvria_CFEComponent_GetDrawY(peca);
    float largura = uvria_CFEComponent_GetDrawW(peca), altura = uvria_CFEComponent_GetDrawH(peca);
    uvria_XMATH_SetupRect(&uvria_CFEPostMatchRewardDialog_ms_tRect, x, y, largura, altura);
    cria_botoes();
    uvria_CFEPostMatchRewardDialog_ativo = true;
    uvria_CFEPostMatchRewardDialog_ms_eAnimState = uvria_CFEPostMatchRewardDialog_dar ? UVRIA_ANIMA_LINHAS : UVRIA_ANIMA_FIM;
}

static void liga_botao(uvria_BotaoRecompensa_14 *botao, bool ligado)
{
    if (botao) botao->ligado = ligado;
}

UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason6IsOverEv) extern bool uvria_CSeason_IsOver(void);
/* Com a temporada encerrada não dá para compartilhar. */
static bool pode_compartilhar(void)
{
    return uvria_CSeason_GetActive() != 1 || !uvria_CSeason_IsOver();
}

static bool acionado(uvria_BotaoRecompensa_14 *botao)
{
    return botao && botao->peca.vt->Process(&botao->peca);
}

UVRIA_JOGO(_ZN10CFEEffects18StopCreditFountainEv) extern void uvria_CFEEffects_StopCreditFountain(void);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_bAllowAdvertsE) extern bool uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts;
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t tipo, int32_t zona);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog13ms_bPlayVideoE) extern bool uvria_CFEPostMatchRewardDialog_ms_bPlayVideo;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bShowFullPageAdE) extern bool uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd;
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
static void sai_da_caixa(void)
{
    uvria_CFEEffects_StopCreditFountain();
    uvria_CFEPostMatchRewardDialog_ms_bRewardsStructTimersInitialised = false;
    if (uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts) {
        if (uvria_CConfig_GetShowAdvert(0, 4)) uvria_CFEPostMatchRewardDialog_ms_bPlayVideo = true;
        if (uvria_CConfig_GetShowAdvert(1, 4)) uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd = true;
    }
    uvria_CFEEffects_StopAllAnimations();
}

UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_iFrameCounterE) extern int32_t uvria_CFEPostMatchRewardDialog_quadro;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog14ms_iStartFrameE) extern int32_t uvria_CFEPostMatchRewardDialog_inicio;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
static void anima_total(void)
{
    int32_t passou = uvria_CFEPostMatchRewardDialog_quadro - uvria_CFEPostMatchRewardDialog_inicio;
    uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal = uvria_XMATH_InterpolateClamp(passou, 0, UVRIA_QUADROS_TOTAL, 0, uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal);
    int32_t creditos = uvria_XMATH_InterpolateClamp(passou, 0, UVRIA_QUADROS_TOTAL, 0, uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
    uvria_CFEPostMatchRewardDialog_ms_iRenderCreditTotal = uvria_CFEPostMatchRewardDialog_ms_iStartCreditTotal + creditos;
    if ((uint32_t)passou <= UVRIA_QUADROS_TOTAL) return;
    liga_botao(uvria_CFEPostMatchRewardDialog_continuar, true);
    if (pode_compartilhar()) {
        liga_botao(uvria_CFEPostMatchRewardDialog_facebook, true);
        liga_botao(uvria_CFEPostMatchRewardDialog_rede, true);
    }
    uvria_CFEPostMatchRewardDialog_ms_eAnimState = UVRIA_ANIMA_FIM;
}

UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
static void anima_linha(int32_t qual)
{
    uvria_RecompensaPartida *r = &uvria_CFEPostMatchRewardDialog_linhas[qual];
    int32_t quadro = uvria_CFEPostMatchRewardDialog_quadro;
    if (!r->creditos && !r->xp && !r->mostrar) return;
    if (quadro <= r->inicio || quadro >= r->inicio + UVRIA_INTERVALO_RECOMPENSA) return;
    if (qual != UVRIA_LINHA_VIP) {
        uvria_XMATH_InterpolateClamp(quadro - r->inicio, 0, UVRIA_INTERVALO_RECOMPENSA, 0, 255);
        r->desconhecido_210 = UVRIA_CINZA_ESCURO;
    }
    if (quadro == r->inicio + 1) uvria_SNDFE_PlaySFX(0x2c, 0.600000024f);
    else uvria_SNDFE_PlaySFX(0x29, 0.432000011f);
}

static void anima_linhas(void)
{
    for (int32_t i = 0; i < UVRIA_RECOMPENSAS_FIM; ++i) anima_linha(i);
    int32_t passou = uvria_CFEPostMatchRewardDialog_quadro - uvria_CFEPostMatchRewardDialog_inicio;
    int32_t dura = uvria_CFEPostMatchRewardDialog_ms_iEntryCount * UVRIA_INTERVALO_RECOMPENSA;
    uvria_CFEPostMatchRewardDialog_ms_iRenderMatchCreditTotal = uvria_XMATH_InterpolateClamp(passou, 0, dura - UVRIA_INTERVALO_RECOMPENSA, 0, uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
    if (passou <= dura) return;
    uvria_CFEPostMatchRewardDialog_inicio = uvria_CFEPostMatchRewardDialog_quadro;
    uvria_CFEPostMatchRewardDialog_ms_eAnimState = UVRIA_ANIMA_TOTAL;
}

UVRIA_JOGO(_ZN20CXGSSocialNetworking8LoggedInEi) extern bool uvria_CXGSSocialNetworking_LoggedIn(int32_t rede);
static void compartilha(void)
{
    if (acionado(uvria_CFEPostMatchRewardDialog_rede)) {
        if (uvria_CXGSSocialNetworking_LoggedIn(UVRIA_REDE_GOOGLE)) {
            uvria_CFEPostMatchRewardDialog_GetSocialMediaString();
            uvria_CXGSSocialNetworking_Post(UVRIA_REDE_GOOGLE, uvria_CFEPostMatchRewardDialog_ms_sSocialMediaString, 0, NULL, NULL);
        } else uvria_CXGSSocialNetworking_LogIntoGooglePlus();
    } else if (acionado(uvria_CFEPostMatchRewardDialog_facebook)) liga_botao(uvria_CFEPostMatchRewardDialog_facebook, false);
}

UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog22InitRewardStructTimersEv) extern void uvria_CFEPostMatchRewardDialog_InitRewardStructTimers(void);
/* _ZN24CFEPostMatchRewardDialog7ProcessEv @00205268

 *        ret(uvria_CConfig_GetShowAdvert)=0,1 uvria_CFEPostMatchRewardDialog_ms_eAnimState=0,1,1,1,2,2,3 uvria_CFEPostMatchRewardDialog_quadro=0,1,2,5,11,12,40,46,50,60,100 uvria_CFEPostMatchRewardDialog_inicio=0,0,1,5
 *        uvria_CFEPostMatchRewardDialog_linhas.inicio=0,0,1,4,11,39 uvria_CFEPostMatchRewardDialog_linhas.creditos=0,0,1 uvria_CFEPostMatchRewardDialog_linhas.xp=0,0,1 uvria_CFEPostMatchRewardDialog_linhas.mostrar=0,0,1
 *        uvria_CFEPostMatchRewardDialog_ms_iEntryCount=0..5 ret(uvria_CSeason_GetActive)=0,1,1 ret(uvria_CSeason_IsOver)=0,1 ret(uvria_CXGSSocialNetworking_LoggedIn)=0,1 */
int32_t uvria_CFEPostMatchRewardDialog_Process(void)
{
    if (!uvria_CFEPostMatchRewardDialog_ms_bRewardsStructTimersInitialised && uvria_CFEComponent_s_fTransitionTime == 0.0f) {
        uvria_CFEPostMatchRewardDialog_InitRewardStructTimers();
        uvria_CFEPostMatchRewardDialog_ms_bRewardsStructTimersInitialised = true;
    }
    if (acionado(uvria_CFEPostMatchRewardDialog_continuar)) {
        sai_da_caixa();
        return true;
    }
    if (uvria_CFEPostMatchRewardDialog_ms_bRewardsStructTimersInitialised) {
        if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_TOTAL) anima_total();
        else if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_LINHAS) anima_linhas();
    }
    compartilha();
    ++uvria_CFEPostMatchRewardDialog_quadro;
    return false;
}

typedef struct { float nome, xp, credito, moeda, desvio; } uvria_Colunas_14;

/* Cinza opaco: o brilho vai de 0 ao valor mais alto pela meia-volta do seno. */
static uint32_t cinza(float angulo, float maximo)
{
    uint32_t v = (uint32_t)(uvria_sinf(angulo) * maximo);
    return v | v << 8 | v << 16 | 0xff000000;
}

static void desenha_moeda(uvria_Imagem_2d *moeda, float x, float y, float tamanho)
{
    uvria_FTS2D_DrawTexScale_imagem(moeda, x - tamanho * 0.5f, y - tamanho * 0.5f, tamanho, tamanho);
}

UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
static uint32_t acende_moeda(const uvria_Imagem_2d *moeda, float x, float y, float tamanho, float angulo)
{
    uint32_t cor = cinza(angulo, 200.0f);
    uvria_FTS2D_SetBlendAdditive();
    uvria_FTS2D_DrawTexScaleCol_imagem(moeda, x - tamanho * 0.5f, y - tamanho * 0.5f, tamanho, tamanho, cor);
    uvria_FTS2D_SetBlendModulate();
    return cor;
}

UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void escreve_xp(float x, float y, int32_t xp)
{
    uvria_letra texto[256];
    const uvria_letra *sigla = uvria_FTSstring(0x8f4);
    if (xp >= 1) uvria_xsnprintf(texto, 256, u"%i %s", xp, sigla);
    else uvria_xsnprintf(texto, 256, u"- %s", sigla);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
}

UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
static void desenha_creditos(uvria_RecompensaPartida *r, uvria_Imagem_2d *moeda, const uvria_Colunas_14 *c, float y)
{
    uvria_letra texto[256];
    int32_t quadro = uvria_CFEPostMatchRewardDialog_quadro;
    float angulo = uvria_XMATH_InterpolateClampFloat((float)(uint64_t)(int64_t)(quadro - r->inicio), 0.0f, 11.0f, 0.0f, 3.14159274f);
    float tamanho = uvria_sinf(angulo) * 4.0f + 12.0f;
    if (r->creditos >= 1) uvria_xsnprintf(texto, 256, u"%i", r->creditos);
    else uvria_xsnprintf(texto, 256, u"-");
    uvria_XGSFont_PrintfUnicode(c->credito, y, u"%s", texto);
    desenha_moeda(moeda, c->moeda, y + 7.0f, tamanho);
    if (quadro <= r->inicio || quadro >= r->inicio + UVRIA_INTERVALO_RECOMPENSA) return;
    acende_moeda(moeda, c->moeda, y + 7.0f, tamanho, angulo);
    if (!r->brilho) r->brilho = uvria_CFEEffects_InitStaticTwinkle(c->moeda, y + 2.0f, 4.0f, 0.100000001f, 32, -1, -1);
}

UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
static void desenha_linha(uvria_RecompensaPartida *r, uvria_Imagem_2d *moeda, const uvria_Colunas_14 *c, float y)
{
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour((uint32_t)r->desconhecido_210, 0);
    uvria_FESU_SetFontScaleForWidth(r->linha, (int32_t)(c->xp - c->nome + -39.0f), -1.0f);
    uvria_XGSFont_PrintUnicode(c->nome, y, r->linha);
    uvria_XGSFont_SetAlign(1);
    if (r->xp || r->mostrar) escreve_xp(c->xp, y, r->xp);
    uvria_XGSFont_SetAlign(1);
    if (r->creditos || r->mostrar) desenha_creditos(r, moeda, c, y);
}

UVRIA_JOGO(_Z10FEBU_Bevelffffff) extern void uvria_FEBU_Bevel(float,float,float,float,float,float);
static float desenha_linhas(uvria_Imagem_2d *moeda, const uvria_Colunas_14 *c, float y)
{
    int32_t feitas = 0;
    for (int32_t i = 0; i < UVRIA_RECOMPENSAS_FIM; ++i) {
        uvria_RecompensaPartida *r = &uvria_CFEPostMatchRewardDialog_linhas[i];
        if (!r->creditos && !r->xp && !r->mostrar) continue;
        desenha_linha(r, moeda, c, y);
        y += 20.0f;
        const uvria_TRect *caixa = &uvria_CFEPostMatchRewardDialog_ms_tRect;
        if (++feitas < uvria_CFEPostMatchRewardDialog_ms_iEntryCount) uvria_FEBU_Bevel(caixa->x + 4.0f, y + -3.0f, caixa->largura + -8.0f, 0.5f, 0.100000001f, 0.300000012f);
    }
    return y;
}

/* Linha do total da partida; devolve a última cor do brilho, que a barra pode reaproveitar.
 * defeito da original: o nome e a experiência descem o desvio da caixa duas vezes. */
static uint32_t desenha_total(uvria_Imagem_2d *moeda, const uvria_Colunas_14 *c, float y)
{
    uvria_letra texto[256];
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_XGSFont_SetAlign(0);
    float mais_baixo = c->desvio + y;
    uvria_XGSFont_PrintfUnicode(c->nome, mais_baixo, u"%s", uvria_FTSstring(uvria_FE_bRewardDialogFromFrontend ? 0x8b2 : 0x95b));
    if (uvria_CFEPostMatchRewardDialog_ms_eAnimState >= UVRIA_ANIMA_TOTAL) {
        uvria_XGSFont_SetAlign(1);
        int32_t xp = uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal;
        if (xp) {
            uvria_xsnprintf(texto, 256, u"%i %s", xp, uvria_FTSstring(0x8f4));
            uvria_XGSFont_PrintfUnicode(c->xp, mais_baixo, u"%s", texto);
        }
    }
    uvria_XGSFont_SetAlign(1);
    float angulo = 0.0f;
    if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_LINHAS) {
        float passou = (float)(uvria_CFEPostMatchRewardDialog_quadro - uvria_CFEPostMatchRewardDialog_inicio);
        angulo = uvria_XMATH_InterpolateClampFloat(passou, 0.0f, (float)(uvria_CFEPostMatchRewardDialog_ms_iEntryCount * UVRIA_INTERVALO_RECOMPENSA), 0.0f, 3.14159274f);
    }
    uvria_xsnprintf(texto, 256, u"%i", uvria_CFEPostMatchRewardDialog_ms_iRenderMatchCreditTotal);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_XGSFont_PrintfUnicode(c->credito, y, u"%s", texto);
    float tamanho = uvria_sinf(angulo) * 4.0f + 12.0f;
    desenha_moeda(moeda, c->moeda, y + 7.0f, tamanho);
    return acende_moeda(moeda, c->moeda, y + 7.0f, tamanho, angulo);
}

UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z10FEBU_XPBarffffiRi22ECreditRewardAnimStateji) extern bool uvria_FEBU_XPBar(float x,float y,float w,float h,int32_t xp,int32_t *quadro,int32_t estado,uint32_t cor,int32_t nivel);
/* Barra de experiência. Devolve verdadeiro quando o jogador acaba de subir de nível. */
static bool desenha_barra(const uvria_Colunas_14 *c, float y, float angulo, uint32_t cor)
{
    const uvria_TRect *caixa = &uvria_CFEPostMatchRewardDialog_ms_tRect;
    int32_t minimo = 0, maximo = 0, xp;
    uvria_CMyProfile_GetCurXPLevelBoundaries(&uvria_MP_cMyProfile, &minimo, &maximo);
    int32_t nivel = uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile);
    if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_LINHAS) {
        xp = uvria_CFEPostMatchRewardDialog_ms_iStartRenderXPTotal;
        nivel = uvria_CMyProfile_GetXPLevel(&uvria_MP_cMyProfile, xp);
        cor = 0xff000000;
    } else if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_TOTAL) {
        xp = uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal + uvria_CFEPostMatchRewardDialog_ms_iStartRenderXPTotal;
        cor = cinza(angulo, 160.0f);
        nivel = uvria_CMyProfile_GetXPLevel(&uvria_MP_cMyProfile, uvria_CFEPostMatchRewardDialog_ms_iStartRenderXPTotal);
    } else xp = uvria_MP_cMyProfile.xp;
    uvria_FTS2D_DrawRectCol(caixa->x, y + 6.0f, caixa->largura, 24.0f, uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.5f));
    uvria_FEBU_Bevel(caixa->x, y + 4.0f, caixa->largura, 0.5f, 0.300000012f, 0.800000012f);
    uvria_FEBU_Bevel(caixa->x, y + 32.5f, caixa->largura, 0.5f, 0.300000012f, 0.800000012f);
    return uvria_FEBU_XPBar(c->xp + -64.0f + -10.0f, y + 10.0f, 128.0f, 16.0f, xp, &uvria_CFEPostMatchRewardDialog_ms_iLevelUpCounter, uvria_CFEPostMatchRewardDialog_ms_eAnimState, cor, nivel);
}

static void subiu_de_nivel(void)
{
    liga_botao(uvria_CFEPostMatchRewardDialog_continuar, false);
    liga_botao(uvria_CFEPostMatchRewardDialog_rede, false);
    liga_botao(uvria_CFEPostMatchRewardDialog_facebook, false);
    if (uvria_CFEPostMatchRewardDialog_ms_bLevelUpSfxPlayed) return;
    uvria_SNDFE_PlaySFX(0x2b, 2.9000001f);
    uvria_CFEPostMatchRewardDialog_ms_bLevelUpSfxPlayed = true;
}

UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDGEN_pPatchBank) extern void *uvria_SNDGEN_pPatchBank;
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer4PlayEfb) extern void uvria_CXGSAudio_SoundPlayer_Play(uvria_CXGSAudio_SoundPlayer *canal, float volume, bool repetir);
static void toca_enchendo(void)
{
    if (!uvria_CFEPostMatchRewardDialog_ms_bXPLoopPlayed && uvria_SNDGEN_fVolume[2] > 0.0f && !uvria_SNDFE_pXPFillSound) {
        uvria_CXGSAudio_GetPlayer(&uvria_SNDFE_pXPFillSound, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank, 0x2d));
        if (uvria_SNDFE_pXPFillSound) {
            uvria_CXGSAudio_SoundPlayer_Play(uvria_SNDFE_pXPFillSound, 0.300000012f, true);
            uvria_CFEPostMatchRewardDialog_ms_bXPLoopPlayed = true;
        }
    }
    uvria_SNDFE_PlaySFX(0x29, 0.432000011f);
}

UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CXGSAudio_SoundPlayer *este);
static void toca_fim(void)
{
    if (uvria_SNDFE_pXPFillSound) {
        uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDFE_pXPFillSound);
        uvria_SNDFE_pXPFillSound = NULL;
    }
    if (!uvria_CFEPostMatchRewardDialog_ms_bFinalSfxPlayed) {
        uvria_SNDFE_PlaySFX(0x2a, 1.30999994f);
        uvria_SNDFE_PlaySFX(0x2c, 0.600000024f);
        uvria_CFEPostMatchRewardDialog_ms_bFinalSfxPlayed = true;
    }
    liga_botao(uvria_CFEPostMatchRewardDialog_continuar, true);
    if (!pode_compartilhar()) return;
    liga_botao(uvria_CFEPostMatchRewardDialog_rede, true);
    liga_botao(uvria_CFEPostMatchRewardDialog_facebook, true);
}

UVRIA_JOGO(_ZN10CFEEffects20InitParticleFountainEff11EFEParticlei) extern void uvria_CFEEffects_InitParticleFountain(float x, float y, int32_t particula, int32_t quantas);
UVRIA_JOGO(_ZN10CFEEffects23InitHorizontalPulseAnimEffiiii) extern void *uvria_CFEEffects_InitHorizontalPulseAnim(float a,float b,int32_t c,int32_t d,int32_t e,int32_t f);
static void solta_fonte(const uvria_Colunas_14 *c, float y, float y_linhas)
{
    uvria_CFEEffects_InitParticleFountain(c->moeda, y, 3, uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal);
    uvria_CFEEffects_InitStaticTwinkle(c->moeda, y + 4.0f, 4.0f, 0.100000001f, 32, 60, 100);
    uvria_CFEEffects_InitStaticTwinkle(c->moeda, y + -16.0f, 4.0f, 0.100000001f, 32, 60, 100);
    const uvria_TRect *caixa = &uvria_CFEPostMatchRewardDialog_ms_tRect;
    uvria_CFEEffects_InitHorizontalPulseAnim(caixa->x + 4.0f, y_linhas, (int32_t)(caixa->largura + -8.0f), 1, 0, 0);
    uvria_CFEPostMatchRewardDialog_ms_bStartedTotalCreditFountain = true;
    uvria_SNDFE_PlaySFX(0x25, 2.0f);
}

UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern const uvria_letra *uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
/* Saldo de créditos do jogador, embaixo da barra. */
static void desenha_saldo(uvria_Imagem_2d *moeda, const uvria_Colunas_14 *c, float y, float y_linhas, float angulo)
{
    uvria_letra texto[256];
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_PrintfUnicode(c->nome, y, u"%s", uvria_FESU_Capitalize(texto, uvria_FTSstring(0x8b2), 256));
    int32_t creditos = uvria_CFEPostMatchRewardDialog_ms_iRenderCreditTotal;
    if (!creditos) return;
    uvria_xsnprintf(texto, 256, u"%i", creditos);
    uvria_XGSFont_SetAlign(1);
    uvria_FESU_SetFontScaleForWidth(texto, 64, -1.0f);
    uvria_XGSFont_PrintfUnicode(c->credito, y, u"%s", texto);
    if (uvria_CFEPostMatchRewardDialog_ms_eAnimState != UVRIA_ANIMA_TOTAL) angulo = 0.0f;
    float tamanho = uvria_sinf(angulo) * 10.0f + 16.0f;
    desenha_moeda(moeda, c->moeda, y + 9.0f, tamanho);
    if (uvria_CFEPostMatchRewardDialog_ms_eAnimState != UVRIA_ANIMA_TOTAL) return;
    acende_moeda(moeda, c->moeda, y + 9.0f, tamanho, angulo);
    if (!uvria_CFEPostMatchRewardDialog_ms_bStartedTotalCreditFountain) solta_fonte(c, y, y_linhas);
}

UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
static void desenha_botao(uvria_BotaoRecompensa_14 *const *lugar, float desvio)
{
    if (!*lugar) return;
    uvria_CFEComponent_SetManualOffset(&(*lugar)->peca, 0.0f, desvio);
    uvria_CFEComponent *botao = &(*lugar)->peca;
    botao->vt->Render(botao);
}

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN24CFEPostMatchRewardDialog6RenderEPv @00205914
 * versão segura: textos com limite e fora do formato.

 *        uvria_CFEPostMatchRewardDialog_linhas.creditos=0,0,1,25 uvria_CFEPostMatchRewardDialog_linhas.xp=0,0,1,30,-1 uvria_CFEPostMatchRewardDialog_linhas.mostrar=0,0,1 uvria_CFEPostMatchRewardDialog_linhas.inicio=0,1,11,22
 *        uvria_CFEPostMatchRewardDialog_quadro=0,1,5,11,12,13,20,30,60 uvria_CFEPostMatchRewardDialog_inicio=0,1,20 uvria_CFEPostMatchRewardDialog_ms_iEntryCount=0..8 uvria_CFEPostMatchRewardDialog_ms_eAnimState=0,1,1,2,2,2,2,3,3
 *        uvria_CFEPostMatchRewardDialog_ms_iRenderXPTotal=0,1,300 uvria_CFEPostMatchRewardDialog_ms_iRenderCreditTotal=0,5,900 ret(uvria_FEBU_XPBar)=0,0,1 uvria_CFEPostMatchRewardDialog_ms_bLevelUpSfxPlayed=0,1
 *        uvria_CFEPostMatchRewardDialog_ms_bXPLoopPlayed=0,0,1 uvria_SNDGEN_fVolume=0,1,2 uvria_SNDFE_pXPFillSound=0,0,1 uvria_CXGSAudio_GetPlayer.destino=? uvria_CFEPostMatchRewardDialog_ms_bFinalSfxPlayed=0,1
 *        ret(uvria_CSeason_GetActive)=0,1,1 ret(uvria_CSeason_IsOver)=0,1 uvria_CFEPostMatchRewardDialog_ms_bStartedTotalCreditFountain=0,0,1 ret(uvria_sinf)=0.0..1.0 ret(uvria_XMATH_InterpolateClampFloat)=0.0..3.1 */
void uvria_CFEPostMatchRewardDialog_Render(void *dados)
{
    (void)dados;
    uvria_letra texto[256];
    uvria_Imagem_2d moeda;
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CMessageBox *mensagem = uvria_CFEPostMatchRewardDialog_ms_pMessageBox;
    float desvio = mensagem ? mensagem->peca.vt->GetYOffset(&mensagem->peca) : 0.0f;
    uvria_FETU_GetImage(&moeda, "fe_credit.png", false, -1, false, false);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_TRect r = uvria_CFEPostMatchRewardDialog_ms_tRect;
    bool ganhou = uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal > 0 || uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal >= 1;
    const uvria_letra *titulo = uvria_FESU_Capitalize(texto, uvria_FTSstring(ganhou ? 0x23d : 0x23c), 256);
    uvria_XGSFont_PrintfUnicode(r.x + r.largura * 0.5f, desvio + (r.y + 4.0f), u"%s", titulo);
    uvria_XGSFont_SetAlign(0);

    r = uvria_CFEPostMatchRewardDialog_ms_tRect;
    uvria_Colunas_14 c = { r.x + 19.0f, r.x + r.largura * 0.5f + 10.0f, r.x + r.largura + -32.0f, r.x + r.largura + -32.0f + 12.0f, desvio };
    float y = desenha_linhas(&moeda, &c, desvio + (r.y + 26.0f));
    float passou = (float)(uint64_t)(int64_t)(uvria_CFEPostMatchRewardDialog_quadro - uvria_CFEPostMatchRewardDialog_inicio);
    float angulo = uvria_XMATH_InterpolateClampFloat(passou, 0.0f, 45.0f, 0.0f, 3.14159274f);
    y += -3.0f;
    uint32_t cor = desenha_total(&moeda, &c, y + 4.0f);
    float y_barra = y + 4.0f + 16.0f;
    if (desenha_barra(&c, y_barra, angulo, cor)) subiu_de_nivel();
    else if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_TOTAL) toca_enchendo();
    else if (uvria_CFEPostMatchRewardDialog_ms_eAnimState == UVRIA_ANIMA_FIM) toca_fim();
    desenha_saldo(&moeda, &c, y_barra + 8.0f, y, angulo);
    desenha_botao(&uvria_CFEPostMatchRewardDialog_continuar, desvio);
    desenha_botao(&uvria_CFEPostMatchRewardDialog_facebook, desvio);
    desenha_botao(&uvria_CFEPostMatchRewardDialog_rede, desvio);
}
