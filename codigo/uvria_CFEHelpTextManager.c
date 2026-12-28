/* Textos, navegação e indicadores do rodapé. */
#include "uvria_CFEHelpTextManager.h"

typedef struct {
    uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)];
    bool em_partida;
} uvria_TGame_ajuda;
UVRIA_LAYOUT32(uvria_TGame_ajuda, em_partida, 0x8abe);

/* A posição 5 da tabela da tela devolve um inteiro. */
typedef struct uvria_CFEScreen_ajuda uvria_CFEScreen_ajuda;
typedef struct {
    void (*destroi)(uvria_CFEScreen_ajuda *);
    void (*destroi_e_apaga)(uvria_CFEScreen_ajuda *);
    void (*Init)(uvria_CFEScreen_ajuda *);
    void (*InitHelpText)(uvria_CFEScreen_ajuda *);
    void (*InitCompControl)(uvria_CFEScreen_ajuda *);
    int32_t (*posicao_5)(uvria_CFEScreen_ajuda *);
    void (*Process)(uvria_CFEScreen_ajuda *);
    void (*Render)(uvria_CFEScreen_ajuda *);
    void (*RenderOver3D)(uvria_CFEScreen_ajuda *);
    void (*Render3D)(uvria_CFEScreen_ajuda *);
    void (*Exit)(uvria_CFEScreen_ajuda *);
} uvria_CFEScreen_ajuda_vt;
struct uvria_CFEScreen_ajuda {
    const uvria_CFEScreen_ajuda_vt *vt;
};
typedef struct {
    uint8_t desconhecido_0[4];
    uvria_CFEScreen_ajuda *telas[16]; int32_t ids[16], sentido, destino;
    int32_t total;
} uvria_CContext_ajuda;
UVRIA_LAYOUT32(uvria_CContext_ajuda, telas, 4);
UVRIA_LAYOUT32(uvria_CContext_ajuda, total, 0x8c);

typedef struct {
    uint8_t desconhecido_0[0x88];
    int32_t id_texto;
} uvria_Padrao_ajuda;
UVRIA_LAYOUT32(uvria_Padrao_ajuda, id_texto, 0x88);
UVRIA_TAMANHO32(uvria_Padrao_ajuda, 0x8c);

UVRIA_JOGO(HT_tButtonDefaultInfo) extern const uvria_Padrao_ajuda uvria_HT_tButtonDefaultInfo[24];
UVRIA_JOGO(_ZN18CFEHelpTextManager22GetButtonArrayLocationE15EHelpTextButton) extern int32_t uvria_CFEHelpTextManager_GetButtonArrayLocation(uvria_CFEHelpTextManager *este, int32_t tipo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN18CFEHelpTextManager16s_iCurrentOptionE) extern int32_t uvria_CFEHelpTextManager_s_iCurrentOption;
UVRIA_JOGO(_ZN18CFEHelpTextManager8ShutDownEv) extern void uvria_CFEHelpTextManager_ShutDown(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN14CFECompControl12AddComponentEiP12CFEComponentS1_S1_S1_S1_) extern void uvria_CFECompControl_AddComponent(
    int32_t id, uvria_CFEComponent *item, uvria_CFEComponent *acima, uvria_CFEComponent *abaixo,
    uvria_CFEComponent *esquerda, uvria_CFEComponent *direita);
UVRIA_JOGO(tGame) extern uvria_TGame_ajuda uvria_tGame;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_ajuda *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este, float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este, float y);

/* _ZN18CFEHelpTextManagerC2Ev @001e9598 */
uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_cria(uvria_CFEHelpTextManager *este)
{
    memset(este->botoes, 0, sizeof este->botoes);
    este->ligado = true;
    este->desenha_fundo = true;
    memset(este->desconhecido_28, 0, sizeof este->desconhecido_28);
    uvria_CFEHelpTextManager_s_iCurrentOption = -1;
    este->desvio_anuncio = 0;
    return este;
}

/* _ZN18CFEHelpTextManagerD2Ev @001e95ec */
uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_destroi(uvria_CFEHelpTextManager *este)
{
    uvria_CFEHelpTextManager_ShutDown(este);
    return este;
}

/* _ZN18CFEHelpTextManager15InitCompControlEP12CFEComponentiPi @001e9a0c
*/
void uvria_CFEHelpTextManager_InitCompControl(uvria_CFEHelpTextManager *este, uvria_CFEComponent *acima, int32_t base, const int32_t *ordem)
{
    for (int i = 0; i < 8; ++i) {
        if (!este->botoes[i]) continue;
        uvria_CFEComponent *esquerda = NULL, *direita = NULL;
        if (i > 0 && ordem[i - 1] != -1) esquerda = (uvria_CFEComponent *)este->botoes[ordem[i - 1]];
        if (i < 7 && ordem[i + 1] != -1) direita = (uvria_CFEComponent *)este->botoes[ordem[i + 1]];
        uvria_CFECompControl_AddComponent(base + i, (uvria_CFEComponent *)este->botoes[ordem[i]], acima, NULL, esquerda, direita);
    }
}

/* _ZN18CFEHelpTextManager6EnableEb @001ea744 */
void uvria_CFEHelpTextManager_Enable(uvria_CFEHelpTextManager *este, bool liga)
{
    este->ligado = liga;
}

/* _ZN18CFEHelpTextManager15TopScreenRenderEb @001ea74c */
void uvria_CFEHelpTextManager_TopScreenRender(uvria_CFEHelpTextManager *este, bool superior)
{
    este->tela_superior = superior;
}

/* _ZN18CFEHelpTextManager12EnableDrawBGEb @001ea754 */
void uvria_CFEHelpTextManager_EnableDrawBG(uvria_CFEHelpTextManager *este, bool liga)
{
    este->desenha_fundo = liga;
}

/* _ZN18CFEHelpTextManager29ShouldShowCreditsOnThisScreenEv @001ead48
*/
bool uvria_CFEHelpTextManager_ShouldShowCreditsOnThisScreen(const uvria_CFEHelpTextManager *este)
{
    if (uvria_tGame.em_partida || uvria_XNET_bAreLinked || !este->ligado) return false;
    for (int i = uvria_CContext_ms_pThis->total; i > 0; --i) {
        uvria_CFEScreen_ajuda *tela = uvria_CContext_ms_pThis->telas[i - 1];
        if (tela->vt->posicao_5(tela) == 1) break;
    }
    return true;
}

/* _ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw @001eac7c : defeito da original: usa o texto como formato e pressupõe que o botão existe.
*/
void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto)
{
    int32_t indice = uvria_CFEHelpTextManager_GetButtonArrayLocation(este, tipo);
    uvria_Botao_ajuda *botao = este->botoes[indice];
    if (!texto) texto = uvria_FTSstring(uvria_HT_tButtonDefaultInfo[tipo].id_texto);
    if (!texto) return;
    uvria_xsnprintf(botao->texto, 256, texto);
    uvria_FESU_Capitalize(botao->texto, botao->texto, 256);
}

/* _ZN18CFEHelpTextManager29ShouldShowTicketsOnThisScreenEv @001eae00 */
bool uvria_CFEHelpTextManager_ShouldShowTicketsOnThisScreen(const uvria_CFEHelpTextManager *este)
{
    (void)este;
    return false;
}

/* _ZN18CFEHelpTextManager24ShouldShowXPOnThisScreenEv @001eae08 */
bool uvria_CFEHelpTextManager_ShouldShowXPOnThisScreen(const uvria_CFEHelpTextManager *este)
{
    return este->ligado && !uvria_tGame.em_partida;
}

/* _ZN18CFEHelpTextManager11SetAdOffsetEi @001eae48
*/
void uvria_CFEHelpTextManager_SetAdOffset(uvria_CFEHelpTextManager *este, int32_t desvio)
{
    este->desvio_anuncio = desvio;
    for (int i = 0; i < 8; ++i) {
        uvria_Botao_ajuda *botao = este->botoes[i];
        if (!botao || !(0x115180u & (1u << botao->tipo))) continue;
        float y = 1.5f;
        if (este->desvio_anuncio > 0) y += este->desvio_anuncio;
        uvria_CFEComponent_SetDrawY(&botao->peca, y);
        uvria_CFEComponent_SetTouchY(&botao->peca, y);
    }
}
