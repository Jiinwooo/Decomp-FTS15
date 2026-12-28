/* Janelas do tutorial por cima da partida: escolha do controle e as dicas de cada botão. */
#include "uvria_CHudComponent.h"
#include "uvria_CMessageBox.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"

enum { UVRIA_TUTORIAL_ESCOLHE = 1, UVRIA_TUTORIAL_TROCA = 2, UVRIA_LETRAS_BOTAO = 128 };
typedef uvria_letra uvria_BotaoTutorial_14[UVRIA_LETRAS_BOTAO];
UVRIA_JOGO(_ZN21CHudCompTutorialPopup16ms_iProcessTicksE) extern int32_t uvria_CHudCompTutorialPopup_ms_iProcessTicks;
UVRIA_JOGO(_Z36TUTORIAL_ChooseControlMethodCallbackiPv) extern bool uvria_TUTORIAL_ChooseControlMethodCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_Z36TUTORIAL_SwitchControlMethodCallbackiPv) extern bool uvria_TUTORIAL_SwitchControlMethodCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_Z32TUTORIAL_ViewSkipInDepthControlsiPv) extern bool uvria_TUTORIAL_ViewSkipInDepthControls(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN20CFEVirtualPadControl4InitEP11CMessageBox) extern void uvria_CFEVirtualPadControl_Init(void *caixa);
UVRIA_JOGO(_ZN18CFEOneTouchControl4InitEP11CMessageBox) extern void uvria_CFEOneTouchControl_Init(void *caixa);
UVRIA_JOGO(_ZN20CFEVirtualPadControl7ProcessEv) extern int32_t uvria_CFEVirtualPadControl_Process(void);
UVRIA_JOGO(_ZN18CFEOneTouchControl7ProcessEv) extern int32_t uvria_CFEOneTouchControl_Process(void);

UVRIA_JOGO(_ZN21CHudCompTutorialPopup31ms_iChooseControlMethodCallbackE) extern int uvria_CHudCompTutorialPopup_ms_iChooseControlMethodCallback;
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN20CFEVirtualPadControl8ShutdownEv) extern void uvria_CFEVirtualPadControl_Shutdown(void);
UVRIA_JOGO(_ZN20CFEVirtualPadControl6RenderEPv) extern void uvria_CFEVirtualPadControl_Render(void *p);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEOneTouchControl8ShutdownEv) extern void uvria_CFEOneTouchControl_Shutdown(void);
UVRIA_JOGO(_ZN18CFEOneTouchControl6RenderEPv) extern void uvria_CFEOneTouchControl_Render(void *p);
/* Depois da escolha, a janela que explica o controle escolhido. */
static void explica_controle(void)
{
    int32_t controle = uvria_CHudCompTutorialPopup_ms_iChooseControlMethodCallback;
    if (controle == -1) return;
    if (controle == 1) {
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_TUTORIAL_ViewSkipInDepthControls, NULL, uvria_CFEVirtualPadControl_Init, uvria_CFEVirtualPadControl_Shutdown,
                                                     uvria_CFEVirtualPadControl_Render, uvria_CFEVirtualPadControl_Process, uvria_FTSstring(0xa1a), 1, true);
    } else if (controle == 0) {
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_TUTORIAL_ViewSkipInDepthControls, NULL, uvria_CFEOneTouchControl_Init, uvria_CFEOneTouchControl_Shutdown,
                                                     uvria_CFEOneTouchControl_Render, uvria_CFEOneTouchControl_Process, uvria_FTSstring(0xa1a), 1, true);
    }
    uvria_CHudCompTutorialPopup_ms_iChooseControlMethodCallback = -1;
}

UVRIA_JOGO(_ZN15CFETouchPointer6UpdateEf) extern void uvria_CFETouchPointer_Update(float intervalo);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler7ProcessEv) extern bool uvria_CMessageBoxHandler_Process(void);
/* A partida roda duas vezes mais passos que os menus: a caixa anda um sim, um não. */
static void anda_caixa(void)
{
    uvria_CFETouchPointer_Update(10.0f);
    if (uvria_CMessageBoxHandler_GetActive() && !(uvria_CHudCompTutorialPopup_ms_iProcessTicks & 1)) uvria_CMessageBoxHandler_Process();
}

UVRIA_JOGO(_ZN21CHudCompTutorialPopup25ms_bShownChooseMessageBoxE) extern bool uvria_CHudCompTutorialPopup_ms_bShownChooseMessageBox;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
static void abre_escolha(void)
{
    uvria_BotaoTutorial_14 botoes[2];
    uvria_CHudCompTutorialPopup_ms_bShownChooseMessageBox = true;
    uvria_MP_cMyProfile.desconhecido_8b9c = 1;
    uvria_MP_cMyProfile.desconhecido_8b9d = 1;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    uvria_xstrlcpy(botoes[0], uvria_FTSstring(0xa18), UVRIA_LETRAS_BOTAO);
    uvria_xstrlcpy(botoes[1], uvria_FTSstring(0xa19), UVRIA_LETRAS_BOTAO);
    const uvria_letra *titulo = uvria_FTSstring(0xa1a);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_TUTORIAL_ChooseControlMethodCallback, NULL, 2, titulo, uvria_FTSstring(0xa24), 1, botoes[0], 2, 128, false);
}

UVRIA_JOGO(_ZN21CHudCompTutorialPopup25ms_bShownSwitchMessageBoxE) extern bool uvria_CHudCompTutorialPopup_ms_bShownSwitchMessageBox;
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
/* Oferece trocar para o controle que o jogador não está usando. */
static void abre_troca(void)
{
    uvria_BotaoTutorial_14 botoes[2];
    uvria_letra mensagem[256];
    uvria_CHudCompTutorialPopup_ms_bShownSwitchMessageBox = true;
    bool usa_toque = uvria_MP_cMyProfile.opcoes.desconhecido_70;
    int32_t atual = usa_toque ? 0xa19 : 0xa18, outro = usa_toque ? 0xa18 : 0xa19;
    const uvria_letra *formato = uvria_FTSstring(0xa34), *nome_atual = uvria_FTSstring(atual);
    uvria_xsnprintf(mensagem, 256, formato, nome_atual, uvria_FTSstring(outro));
    formato = uvria_FTSstring(0xa35);
    uvria_xsnprintf(botoes[0], UVRIA_LETRAS_BOTAO, formato, uvria_FTSstring(atual));
    formato = uvria_FTSstring(0xa36);
    uvria_xsnprintf(botoes[1], UVRIA_LETRAS_BOTAO, formato, uvria_FTSstring(outro));
    uvria_CMessageBoxHandler_NewMessageBox(uvria_TUTORIAL_SwitchControlMethodCallback, NULL, 2, uvria_FTSstring(0xa1a), mensagem, 1, botoes[0], 2, 128, false);
}

UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
/* _ZN21CHudCompTutorialPopup7ProcessEi @00289e14
 * versão segura: os textos dos botões têm limite de 128 letras, e a mensagem, de 256.

 *        uvria_CHudCompTutorialPopup_ms_iProcessTicks=0..9 ret(uvria_CMessageBoxHandler_GetActive)=0,1 uvria_MP_cMyProfile.opcoes.desconhecido_70=0,1 ret(uvria_CMatchSetup_InTrainingMessageBoxFlow)=0,0,1 uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0,0,1,256
 *        ret(uvria_FTSstring)=texto:Um~toque|Botoes ret(uvria_FTSstring)@0xa34=texto:De~%s~para~%s ret(uvria_FTSstring)@0xa35,0xa36=texto:Fica~em~%s */
void uvria_CHudCompTutorialPopup_Process(uvria_CHudComponent *este, int32_t jogador)
{
    (void)jogador;
    ++uvria_CHudCompTutorialPopup_ms_iProcessTicks;
    explica_controle();
    if (uvria_G_iTutorialMessageMode == UVRIA_TUTORIAL_ESCOLHE) {
        if (uvria_CHudCompTutorialPopup_ms_bShownChooseMessageBox) anda_caixa();
        else abre_escolha();
    }
    if (uvria_G_iTutorialMessageMode == UVRIA_TUTORIAL_TROCA) {
        if (uvria_CHudCompTutorialPopup_ms_bShownSwitchMessageBox) anda_caixa();
        else abre_troca();
    }
    bool aparece = uvria_CMatchSetup_InTrainingMessageBoxFlow() || uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade != 0;
    este->vt->SetState(este, aparece ? UVRIA_HUD_VISIVEL : UVRIA_HUD_ESCONDIDO, -1);
}

typedef struct {
    int16_t titulo, corpo, corpo_b;     /* textos; corpo_b na linha de baixo, 0 = nenhum */
    bool aponta;                        /* a caixa tem uma seta */
    int8_t lado_x, lado_y;              /* 0 = do canto de cima ou da esquerda, 1 = do outro canto, -1 = no meio da tela */
    float x, y;                         /* a distância do canto, que encolhe na tela larga */
    float folga_x, folga_y;             /* e a parte que não encolhe */
} uvria_Dica_14;

static const uvria_Dica_14 dicas[] = {
    { 0x6a4, 0x8e4, 0, false, 0, 1, 50, -40, 0, 0 },
    { 0x338, 0x2fd, 0, true, 0, 1, 78, -93, 0, 0 },
    { 0x68a, 0x2fe, 0, true, 1, 1, -131, -18, -8, -8 },
    { 0x689, 0x542, 0, true, 1, 1, -45, -35, -7, -9 },
    { 0x68b, 0x543, 0, true, 1, 1, -29, -120, -7, -8 },
    { 0x2a, 0x56b, 0, false, -1, -1, 0, 0, 0, 0 },
    { 0x68c, 0x544, 0, false, -1, -1, 0, 0, 0, 0 },
    { 0x14f, 0x545, 0, false, -1, -1, 0, 0, 0, 0 },
    { 0x9d, 0xa1c, 0, false, 0, 1, 50, -40, 0, 0 },
    { 0x19e, 0xa1d, 0xa1e, false, 0, 1, 50, -40, 0, 0 },
    { 0x19d, 0xa1f, 0, false, 0, 1, 50, -40, 0, 0 },
    { 0x68c, 0xa20, 0, false, 0, 1, 50, -40, 0, 0 },
    { 0x9e, 0xa21, 0, false, 0, 1, 50, -40, 0, 0 },
    { 0x1a0, 0xa22, 0xa23, false, 0, 1, 50, -40, 0, 0 },
};
enum { UVRIA_PRIMEIRA_DICA = 3, UVRIA_DICAS = sizeof dicas / sizeof *dicas, UVRIA_DICA_LONGA = 5, UVRIA_IDIOMA_LONGO = 6 };

UVRIA_JOGO(GFXUTIL_eAspectRatio) extern int uvria_GFXUTIL_eAspectRatio;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void posicao(const uvria_Dica_14 *dica, int32_t *x, int32_t *y)
{
    *x = *y = -1;
    if (dica->lado_x < 0) return;
    float escala = uvria_GFXUTIL_eAspectRatio == 2 ? 0.75f : 1.0f;
    float canto_x = dica->lado_x ? uvria_CContext_s_fViewportWidth : 0.0f;
    *x = (int32_t)(canto_x + escala * dica->x + dica->folga_x);
    *y = (int32_t)(uvria_CContext_s_fViewportHeight + escala * dica->y + dica->folga_y);
}

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_ZN18CMessageBoxHandler6RenderEv) extern void uvria_CMessageBoxHandler_Render(void);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff) extern void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *este, bool a, int32_t x, int32_t y, uvria_letra *titulo, float escala_titulo, uvria_letra *corpo, float escala_corpo, float extra);
/* Texto que não couber é cortado; o que cabe vai pela função da original. */
static void escreve(uvria_letra *destino, int32_t limite, const uvria_letra *texto)
{
    int32_t n = 0;
    while (n < limite && texto[n]) ++n;
    if (n < limite) {
        uvria_xsprintf_c(destino, "%s", texto);
        return;
    }
    memcpy(destino, texto, (size_t)(limite - 1) * sizeof *destino);
    destino[limite - 1] = 0;
}

/* _ZN21CHudCompTutorialPopup6RenderEv @0028a2f4
 * versão segura: título com limite de 256 letras e corpo com 512.
 * defeito da original: a caixa pede um décimo valor, que a original não passa e a função também não usa.

 *        ret(uvria_FTSstring)=texto:Passe|Chute~forte ignora=uvria_CHudCompTutorialPopup_DrawTutorialBox.extra */
void uvria_CHudCompTutorialPopup_Render(uvria_CHudComponent *este)
{
    uvria_letra titulo[256], corpo[512];
    int32_t modo = uvria_G_iTutorialMessageMode, x, y;
    if (este->estado != UVRIA_HUD_VISIVEL) return;
    if (modo == UVRIA_TUTORIAL_ESCOLHE || modo == UVRIA_TUTORIAL_TROCA) {
        uvria_CMessageBoxHandler_Render();
        return;
    }
    if (modo < UVRIA_PRIMEIRA_DICA || modo >= UVRIA_PRIMEIRA_DICA + UVRIA_DICAS) return;
    const uvria_Dica_14 *dica = &dicas[modo - UVRIA_PRIMEIRA_DICA];
    bool longa = modo == UVRIA_DICA_LONGA;
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    escreve(titulo, 256, uvria_FTSstring(dica->titulo));
    const uvria_letra *texto = uvria_FTSstring(dica->corpo);
    if (dica->corpo_b) uvria_xsnprintf(corpo, 512, u"%s\n%s", texto, uvria_FTSstring(dica->corpo_b));
    else escreve(corpo, 512, texto);
    float escala = longa && idioma == UVRIA_IDIOMA_LONGO ? 0.8f : 0.9f;
    posicao(dica, &x, &y);
    uvria_CHudCompTutorialPopup_DrawTutorialBox(este, dica->aponta, x, y, titulo, longa ? escala * 1.2f : 1.08f, corpo, escala, 0.0f);
}
