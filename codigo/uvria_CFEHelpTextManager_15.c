/* Rodapé de botões: desenho da faixa e toque, com as janelas de nível e de créditos. */
#include "uvria_CFEHelpText_15.h"
#include "uvria_FTS2D.h"
#include "uvria_CFEScreen.h"

typedef struct { uvria_CFEHelpText_15 *botoes[8]; bool ligado, desenha_fundo, tela_superior; } uvria_CFEHelpTextManager_15;
UVRIA_LAYOUT32(uvria_CFEHelpTextManager_15, ligado, 0x20);
typedef struct { int32_t lugar; uint8_t desconhecido_4[0x88]; } uvria_LugarDaAjuda_15;
UVRIA_TAMANHO_FIXO(uvria_LugarDaAjuda_15, 0x8c);
typedef struct { uint8_t desconhecido_0[4]; uvria_CFEScreen *telas[16]; int32_t ids[16], proxima, retorno, total; } uvria_Contexto_do_rodape_15;
UVRIA_LAYOUT32(uvria_Contexto_do_rodape_15, total, 0x8c);
typedef struct { uint8_t desconhecido_0[0x8a94 + UVRIA_PONTEIROS(6)]; int32_t xp; } uvria_Perfil_rodape_15;
enum { TELA_DE_CREDITOS = 0x28, NIVEL_MAXIMO = 20, MUSICA_PARADA = 2 };

UVRIA_JOGO(HT_tButtonDefaultInfo) extern const uvria_LugarDaAjuda_15 uvria_HT_tButtonDefaultInfo[TOTAL_AJUDAS];
UVRIA_JOGO(_ZN18CFEHelpTextManager16s_iCurrentOptionE) extern int32_t uvria_CFEHelpTextManager_s_iCurrentOption;
UVRIA_JOGO(_ZN18CFEHelpTextManager19ms_iVideoFrameCountE) extern int32_t uvria_CFEHelpTextManager_ms_iVideoFrameCount;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_do_rodape_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_rodape_15 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN18CFEHelpTextManager21PurchaseCoinsCallbackEiPv) extern bool uvria_CFEHelpTextManager_PurchaseCoinsCallback(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *texto, int32_t botoes, const uvria_letra *opcoes, int32_t total, int32_t letras, bool vertical);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x, float a, float b, float c, float d);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z22FEBU_BlurredBackgroundffffffjj) extern void uvria_FEBU_BlurredBackground(float x, float y, float w, float h, float alpha, float extra, uint32_t c1, uint32_t c2);
UVRIA_JOGO(_ZN11CFEHelpText6RenderEbb) extern void uvria_CFEHelpText_Render_botao(void *este, bool aceso, bool completo);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnXEi) extern int32_t uvria_CFEPanel_GetColumnX(int32_t coluna);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnWEi) extern int32_t uvria_CFEPanel_GetColumnW(int32_t coluna);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float, float, float, float, uvria_letra *, uint32_t, bool, bool);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN10CMyProfile23GetCurXPLevelBoundariesERiS0_) extern void uvria_CMyProfile_GetCurXPLevelBoundaries(void *este, int32_t *minimo, int32_t *maximo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN10CMyProfile13GetCurXPLevelEv) extern int32_t uvria_CMyProfile_GetCurXPLevel(void *este);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN7CSeason4SackEv) extern bool uvria_CSeason_Sack(void);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(void *este, int32_t area);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10AdOnScreenEv) extern bool uvria_CXGSRewardedVideos_AdOnScreen(void);
UVRIA_JOGO(_ZN13CXGSBannerAds17IsDisplayingModalEv) extern bool uvria_CXGSBannerAds_IsDisplayingModal(void);
UVRIA_JOGO(_ZN17CXGSInterstitials11IsDisplayedEv) extern bool uvria_CXGSInterstitials_IsDisplayed(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer8GetStateEv) extern int uvria_CXGSMusicPlayer_GetState(void *este);
UVRIA_JOGO(_ZN8CContext21CheckAdvertFrameCountEv) extern bool uvria_CContext_CheckAdvertFrameCount(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(void *este);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);

/* _ZN18CFEHelpTextManager6RenderEv @001ea75c
*/
void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager_15 *este)
{
    if (!este->ligado) return;
    const float alfa = uvria_CFEComponent_s_fAlpha_General;
    /* estas três contas a original faz e não usa */
    uvria_XMATH_InterpolateClampFloat(alfa, 1.0f, 0.0f, uvria_CContext_s_fViewportHeight - 22.0f, uvria_CContext_s_fViewportHeight + 15.0f);
    uvria_XMATH_InterpolateClampFloat(alfa, 1.0f, 0.0f, uvria_CContext_s_fHardwareHeight - 22.0f, uvria_CContext_s_fHardwareHeight + 15.0f);
    uvria_XGSColour_AddPercentileAlpha(0xff000000, alfa);
    const float topo = uvria_CContext_s_fViewportHeight - 22.0f;
    if (uvria_CFEComponent_s_fTransitionTime == 0.0f || !este->tela_superior)
        uvria_FEBU_BlurredBackground(0.0f, topo, uvria_CContext_s_fViewportWidth, 22.0f, 1.0f, 0.0f, 0xffa0a0a0, 0xffa0a0a0);

    bool ocupada[4] = { false };
    for (int32_t i = 0; i < 8; ++i) {
        uvria_CFEHelpText_15 *botao = este->botoes[i];
        if (!botao || botao->inativo) continue;
        uvria_CFEHelpText_Render_botao(botao, i == uvria_CFEHelpTextManager_s_iCurrentOption, este->tela_superior);
        const int32_t coluna = uvria_HT_tButtonDefaultInfo[botao->tipo].lugar - 4;
        if (coluna >= 0) ocupada[coluna] = true;
        if (alfa == 1.0f && botao->tipo == AJUDA_SO_TEXTO) ocupada[1] = true;       /* esse vai até a segunda coluna */
    }
    if (!este->desenha_fundo) return;
    for (int32_t i = 0; i < 4; ++i) {                       /* coluna vazia ganha um botão apagado com o logotipo */
        if (ocupada[i]) continue;
        const int32_t x = uvria_CFEPanel_GetColumnX(i), largura = uvria_CFEPanel_GetColumnW(i);
        const int32_t y = (int32_t)(topo + 1.0f), largura_logo = largura / 2;
        uvria_FEBU_Button((float)x, (float)y, (float)largura, 18.0f, NULL, 0xffefefef, 0, 0);
        uvria_Imagem_2d logo;
        uvria_FETU_GetImage(&logo, "PKG:/Data/FE/fts_logo_short.png", 0, -1, 0, 0);
        const int32_t altura_logo = (int32_t)((float)largura_logo / (float)logo.meia_largura * (float)logo.meia_altura);
        uvria_FTS2D_DrawTexScaleCol_imagem(&logo, (float)(x + (largura - largura_logo) / 2), (float)(y + (18 - altura_logo) / 2), (float)largura_logo, (float)altura_logo, 0x10ffffff);
    }
}

/* nível atual, experiência e o que o próximo nível dá */
static void mostra_nivel(void)
{
    uvria_letra titulo[256], agora[256], proximo[256], texto[512];
    int32_t minimo, maximo;
    uvria_CFEEffects_StopAllAnimations();
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CMyProfile_GetCurXPLevelBoundaries(&uvria_MP_cMyProfile, &minimo, &maximo);
    const uvria_letra *nome = uvria_FTSstring(0x8f1);
    uvria_xsnprintf(titulo, 256, u"%s %i", nome, uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) + 1);
    nome = uvria_FTSstring(0x8f6);
    uvria_xsnprintf(agora, 256, u"%s - %i %s", nome, uvria_MP_cMyProfile.xp, uvria_FTSstring(0x8f4));
    if (uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) + 1 < NIVEL_MAXIMO) {
        const int32_t passo = uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) < NIVEL_MAXIMO - 1 ? 2 : 1;
        const int32_t nivel = uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) + passo;
        uvria_xsnprintf(proximo, 256, uvria_FTSstring(0x8f7), nivel);
        uvria_xsprintf_c(proximo, "%s - %i %s", proximo, maximo, uvria_FTSstring(0x8f4));
        const int32_t premio = uvria_CConfig_GetVar(nivel + 0x35);
        uvria_xsprintf_c(proximo, "%s - %i %s", proximo, premio, uvria_FTSstring(0x758));
        uvria_xsnprintf(texto, 512, u"%s\n%s\n\n%s", agora, proximo, uvria_FTSstring(0x937));
    } else uvria_xsnprintf(texto, 512, u"%s\n\n%s", agora, uvria_FTSstring(0x937));
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, texto, 0, NULL, 0, 0, 1);
}

static int32_t casas_do_saldo(int32_t saldo)
{
    if (saldo < 0) saldo = -saldo;
    return saldo < 10 ? 6 : saldo < 100 ? 5 : saldo < 1000 ? 4 : saldo < 10000 ? 3 : 2;
}

/* créditos (e saldo, na carreira) com as opções de compra */
static void mostra_creditos(void)
{
    uvria_letra creditos[256], saldo[256], texto[256], opcoes[8][256];
    const uvria_letra *formato = uvria_FTSstring(0x63b);
    uvria_xsnprintf(creditos, 256, formato, uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile));
    if (uvria_CSeason_GetActive() && uvria_CSeason_GetIsManagerMode()) {
        const int32_t dinheiro = uvria_CSeason_GetBalance();
        formato = uvria_FTSstring(0x9ae);
        uvria_xsnprintf(saldo, 256, formato, uvria_FESU_GetMoneyString(dinheiro, 3, casas_do_saldo(dinheiro), -1, 1));
        uvria_xsnprintf(texto, 256, u"%s \n %s", creditos, saldo);
    } else uvria_xsprintf_c(texto, "%s", creditos);

    /* na carreira, com o cargo garantido, também dá para comprar dinheiro do clube. As linhas de teste ficam de fora do total */
    const bool vende_dinheiro = uvria_CSeason_GetActive() && uvria_CSeason_GetIsManagerMode() && !uvria_CSeason_Sack();
    int32_t n = 0;
    uvria_xsnprintf(opcoes[n++], 256, u"%s", uvria_FTSstring(0x641));
    uvria_xsnprintf(opcoes[n++], 256, u"%s", uvria_FTSstring(0x642));
    if (vende_dinheiro) uvria_xsnprintf(opcoes[n++], 256, u"%s", uvria_FTSstring(0x89b));
    uvria_xsnprintf(opcoes[n++], 256, u"%s", uvria_FTSstring(0xe6));
    const int32_t total = n;
    uvria_xsnprintf(opcoes[n++], 256, u"Get Credits Testhook");
    uvria_xsnprintf(opcoes[n++], 256, u"Get Match Tickets Testhook");
    uvria_xsnprintf(opcoes[n++], 256, u"Reset Achievements Testhook");
    uvria_xsnprintf(opcoes[n], 256, u"Reset Keychain Testhook");
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFEHelpTextManager_PurchaseCoinsCallback, (void *)(intptr_t)vende_dinheiro, 2, uvria_FTSstring(0x641), texto, 1, opcoes[0], total, 256, vende_dinheiro);
}

static bool alcancado(uvria_CFEHelpText_15 *botao, int32_t i)
{
    if (i == AJUDA_INTERROGACAO && uvria_XNET_bAreLinked) return false;
    return botao && !botao->inativo && uvria_CFEComponent_InTouchRect(&botao->peca, 0);
}

/* a música volta sozinha uns quadros depois de um anúncio acabar */
static void retoma_musica(void)
{
    if (!uvria_SNDFE_Music_pSource || uvria_CXGSRewardedVideos_AdOnScreen() || uvria_CXGSBannerAds_IsDisplayingModal() || uvria_CXGSInterstitials_IsDisplayed()) return;
    if (uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource) != MUSICA_PARADA || !uvria_CContext_CheckAdvertFrameCount()) return;
    if (uvria_CFEHelpTextManager_ms_iVideoFrameCount >= 10) uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
    else ++uvria_CFEHelpTextManager_ms_iVideoFrameCount;
}

/* _ZN18CFEHelpTextManager7ProcessEv @001e9ac0 : devolve o botão que foi solto, -1 = nenhum

 * ret(uvria_CFETouchPointer_HeldDown)=0,0,1 ret(uvria_CFETouchPointer_Released)=0,1,1 ret(uvria_CMyProfile_GetCurXPLevel)=0..20 ret(uvria_FTSstring)=texto:Nome ret(uvria_FTSstring)@0x8f7,0x63b=texto:%i~x ret(uvria_FTSstring)@0x9ae=texto:%s
 * ret(uvria_CSeason_GetBalance)=-20000..20000 uvria_CFEHelpTextManager_ms_iVideoFrameCount=0..12 ret(uvria_CXGSMusicPlayer_GetState)=1,2,2 */
int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager_15 *este)
{
    if (!este->ligado) return -1;
    int32_t escolhido = -1;
    const bool encostou = uvria_CFETouchPointer_PressDown(), segura = uvria_CFETouchPointer_HeldDown(), soltou = uvria_CFETouchPointer_Released();
    if (segura) {
        for (int32_t i = 0; i < 8; ++i) {
            uvria_CFEHelpText_15 *botao = este->botoes[i];
            if ((i == AJUDA_INTERROGACAO && uvria_XNET_bAreLinked) || !botao || botao->inativo) continue;
            if (!uvria_CFEComponent_InTouchRect(&botao->peca, 0)) botao->apertado = false;
            else if (encostou) botao->apertado = true;
        }
    } else if (soltou) {
        for (int32_t i = 0; i < 8; ++i) {
            uvria_CFEHelpText_15 *botao = este->botoes[i];
            if (!alcancado(botao, i) || !botao->apertado) continue;
            if (botao->som) uvria_SNDFE_PlaySFX(botao->tipo == AJUDA_VOLTAR ? 2 : 0, 1.0f);
            botao->som = 0;
            escolhido = botao->tipo;
            if (escolhido == AJUDA_NIVEL) mostra_nivel();
            else if (escolhido == AJUDA_CREDITOS) {
                uvria_CFEPlayerInfoDialog_Hide3DPlayer();
                if (uvria_CContext_ms_pThis->ids[uvria_CContext_ms_pThis->total - 1] != TELA_DE_CREDITOS) mostra_creditos();
            }
        }
        for (int32_t i = 0; i < 8; ++i) {
            if (!este->botoes[i]) continue;
            este->botoes[i]->apertado = este->botoes[i]->solto = false;
            este->botoes[i]->som = -1;
        }
    }
    retoma_musica();
    return escolhido;
}
