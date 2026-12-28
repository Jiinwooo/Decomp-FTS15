/* Identificação do jogador durante as cenas da partida. */
#include "uvria_CHudCompPlayer.h"

typedef struct {
    uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)];
    bool lados_invertidos;
} uvria_TGame_jogador_hud;
UVRIA_LAYOUT32(uvria_TGame_jogador_hud, lados_invertidos, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_jogador_hud uvria_tGame;
UVRIA_JOGO(_ZTV14CHudCompPlayer) extern const void *const uvria_vt_CHudCompPlayer[];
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

/* _ZN14CHudCompPlayerC1Ev @00281964 */
uvria_CHudCompPlayer *uvria_CHudCompPlayer_cria(uvria_CHudCompPlayer *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPlayer + 2);
    return este;
}

/* _ZN14CHudCompPlayerD1Ev @00281990 */
uvria_CHudCompPlayer *uvria_CHudCompPlayer_destroi(uvria_CHudCompPlayer *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN14CHudCompPlayerD0Ev @00281994 */
void uvria_CHudCompPlayer_destroi_e_apaga(uvria_CHudCompPlayer *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN14CHudCompPlayer4InitEi @002819a4 */
void uvria_CHudCompPlayer_Init(uvria_CHudCompPlayer *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN14CHudCompPlayer7ProcessEi @002819a8
*/
void uvria_CHudCompPlayer_Process(uvria_CHudCompPlayer *este, int32_t jogador)
{
    (void)jogador;
    bool pausado = uvria_CGameLoop_IsPaused();
    if (uvria_MR_bReplayViewer || pausado || uvria_CReplay_Playing() ||
        uvria_CGraphicsHUD_IsActive(13) || !uvria_NIS_Active(true))
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
    else
        uvria_CHudComponent_UpdateTransitionState(&este->peca);
}

/* _ZN14CHudCompPlayer13SetNewMessageEPKwS1_b11EHudTexture @00281fbc : defeito da original: usa as mensagens como formatos sem limitar o tamanho.
*/
void uvria_CHudCompPlayer_SetNewMessage(uvria_CHudCompPlayer *este, const uvria_letra *titulo, const uvria_letra *texto, bool mandante, int32_t textura)
{
    if (titulo) uvria_xsprintf(este->titulo, titulo);
    else este->titulo[0] = 0;
    if (texto) uvria_xsprintf(este->texto, texto);
    else este->texto[0] = 0;
    este->lado = uvria_tGame.lados_invertidos ^ !mandante;
    este->cor = este->cores[este->lado];
    este->textura = textura;
    este->peca.vt->SetState(&este->peca, UVRIA_HUD_ENTRANDO, 180);
}

/* _ZN14CHudCompPlayer5ClearEv @0028206c
*/
void uvria_CHudCompPlayer_Clear(uvria_CHudCompPlayer *este)
{
    if (este->peca.estado == UVRIA_HUD_ENTRANDO || este->peca.estado == UVRIA_HUD_VISIVEL)
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
}
