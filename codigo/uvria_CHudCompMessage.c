/* Mensagem da partida com título, texto e ícone. */
#include "uvria_CHudCompMessage.h"

typedef struct {
    uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)];
    bool lados_invertidos;
} uvria_TGame_mensagem;
UVRIA_LAYOUT32(uvria_TGame_mensagem, lados_invertidos, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_mensagem uvria_tGame;
UVRIA_JOGO(_ZTV15CHudCompMessage) extern const void *const uvria_vt_CHudCompMessage[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN12CGraphicsHUD8IsActiveE12EGameHudComp) extern bool uvria_CGraphicsHUD_IsActive(int32_t componente);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);

/* _ZN15CHudCompMessageC2Ev @0027fc1c */
uvria_CHudCompMessage *uvria_CHudCompMessage_cria(uvria_CHudCompMessage *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompMessage + 2);
    return este;
}

/* _ZN15CHudCompMessageD2Ev @0027fc48 */
uvria_CHudCompMessage *uvria_CHudCompMessage_destroi(uvria_CHudCompMessage *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN15CHudCompMessageD0Ev @0027fc4c */
void uvria_CHudCompMessage_destroi_e_apaga(uvria_CHudCompMessage *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN15CHudCompMessage4InitEi @0027fc5c */
void uvria_CHudCompMessage_Init(uvria_CHudCompMessage *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN15CHudCompMessage7ProcessEi @0027fc60
*/
void uvria_CHudCompMessage_Process(uvria_CHudCompMessage *este, int32_t jogador)
{
    (void)jogador;
    bool pausado = uvria_CGameLoop_IsPaused();
    if (uvria_MR_bReplayViewer || pausado || uvria_CReplay_Playing() ||
        uvria_CGraphicsHUD_IsActive(13) || uvria_CGraphicsHUD_IsActive(22) ||
        (!este->textura && !uvria_NIS_Active(true)))
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
    else
        uvria_CHudComponent_UpdateTransitionState(&este->peca);
}

/* _ZN15CHudCompMessage13SetNewMessageEPKwS1_b11EHudTexture @002803a8 : defeito da original: usa as mensagens como formatos sem limitar o tamanho.
*/
void uvria_CHudCompMessage_SetNewMessage(uvria_CHudCompMessage *este, const uvria_letra *titulo, const uvria_letra *texto, bool mandante, int32_t textura)
{
    if (titulo) uvria_xsprintf(este->titulo, titulo);
    else este->titulo[0] = 0;
    if (texto) uvria_xsprintf(este->texto, texto);
    else este->texto[0] = 0;
    este->lado = uvria_tGame.lados_invertidos ^ !mandante;
    este->cor = este->cores[este->lado];
    este->textura = textura;
    este->peca.vt->SetState(&este->peca, UVRIA_HUD_ENTRANDO, 120);
}

/* _ZN15CHudCompMessage5ClearEv @00280458
*/
void uvria_CHudCompMessage_Clear(uvria_CHudCompMessage *este)
{
    if (este->peca.estado == UVRIA_HUD_ENTRANDO || este->peca.estado == UVRIA_HUD_VISIVEL)
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
}
