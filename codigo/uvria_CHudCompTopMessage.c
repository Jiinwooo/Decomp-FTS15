/* Aviso na parte superior da tela de partida. */
#include "uvria_CHudCompTopMessage.h"

typedef struct {
    uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)];
    bool lados_invertidos;
} uvria_TGame_aviso;
UVRIA_LAYOUT32(uvria_TGame_aviso, lados_invertidos, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_aviso uvria_tGame;
UVRIA_JOGO(_ZTV18CHudCompTopMessage) extern const void *const uvria_vt_CHudCompTopMessage[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN12CGraphicsHUD8IsActiveE12EGameHudComp) extern bool uvria_CGraphicsHUD_IsActive(int32_t componente);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);

/* _ZN18CHudCompTopMessageC2Ev @00288dfc */
uvria_CHudCompTopMessage *uvria_CHudCompTopMessage_cria(uvria_CHudCompTopMessage *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompTopMessage + 2);
    return este;
}

/* _ZN18CHudCompTopMessageD1Ev @00288e28 */
uvria_CHudCompTopMessage *uvria_CHudCompTopMessage_destroi(uvria_CHudCompTopMessage *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN18CHudCompTopMessageD0Ev @00288e2c */
void uvria_CHudCompTopMessage_destroi_e_apaga(uvria_CHudCompTopMessage *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN18CHudCompTopMessage4InitEi @00288e3c */
void uvria_CHudCompTopMessage_Init(uvria_CHudCompTopMessage *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN18CHudCompTopMessage7ProcessEi @00288e40
*/
void uvria_CHudCompTopMessage_Process(uvria_CHudCompTopMessage *este, int32_t jogador)
{
    (void)jogador;
    bool pausado = uvria_CGameLoop_IsPaused();
    if (uvria_MR_bReplayViewer || pausado || uvria_CReplay_Playing() ||
        uvria_CGraphicsHUD_IsActive(13) || uvria_CGraphicsHUD_IsActive(22) ||
        uvria_CGraphicsHUD_IsActive(8))
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
    else
        uvria_CHudComponent_UpdateTransitionState(&este->peca);
}

/* _ZN18CHudCompTopMessage13SetNewMessageEPKwS1_b11EHudTexture @00289484 : defeito da original: usa as mensagens como formatos sem limitar o tamanho.
*/
void uvria_CHudCompTopMessage_SetNewMessage(uvria_CHudCompTopMessage *este, const uvria_letra *titulo, const uvria_letra *texto, bool mandante, int32_t textura)
{
    if (titulo) uvria_xsprintf(este->titulo, titulo);
    else este->titulo[0] = 0;
    if (texto) uvria_xsprintf(este->texto, texto);
    else este->texto[0] = 0;
    este->lado = uvria_tGame.lados_invertidos ^ !mandante;
    este->cor = este->cores[este->lado];
    este->textura = textura;
    este->peca.vt->SetState(&este->peca, UVRIA_HUD_ENTRANDO, 80);
}

/* _ZN18CHudCompTopMessage5ClearEv @00289534
*/
void uvria_CHudCompTopMessage_Clear(uvria_CHudCompTopMessage *este)
{
    if (este->peca.estado == UVRIA_HUD_ENTRANDO || este->peca.estado == UVRIA_HUD_VISIVEL)
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
}
