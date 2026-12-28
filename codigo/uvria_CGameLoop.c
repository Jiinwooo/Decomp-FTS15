/* Pausa, mensagens e objetos da partida. */
#include "uvria_CPlayer.h"
typedef struct { uint8_t desconhecido_0[0x6e], situacao, desconhecido_6f[5]; } uvria_Situacao_jogador;
typedef struct { uint8_t inicio_do_item[0x90 + UVRIA_PONTEIROS(1)]; uint8_t pausa, desconhecido_1[0x3]; } uvria_Controle_pausa;
typedef struct {
    uint8_t desconhecido_0[4]; int proximo_objeto;
    uint8_t desconhecido_8[0x392c-8 + UVRIA_PONTEIROS(35)];
    uvria_Situacao_jogador *situacao_a;
    uint8_t desconhecido_3930[0x10f8-4 + UVRIA_PONTEIROS(2)];
    uvria_Situacao_jogador *situacao_b;
    uint8_t desconhecido_4a28[8 + UVRIA_PONTEIROS(2)];
    uvria_CPlayer objetos[33];
    uint8_t desconhecido_7a24[0x8644 - 0x7a24 + UVRIA_PONTEIROS(1)];
    uvria_Controle_pausa controles[4];
    uint8_t desconhecido_8894[0x8ab0 - 0x8894 + UVRIA_PONTEIROS(14)];
    int terminar;
    uint8_t desconhecido_8ab4[0x9206-0x8ab4 + UVRIA_PONTEIROS(12)];
    uint16_t mensagem_tempo;
    int16_t mensagem;
} uvria_TGame_fluxo;
UVRIA_LAYOUT32(uvria_TGame_fluxo, situacao_b, 0x4a24);
UVRIA_LAYOUT32(uvria_TGame_fluxo, objetos, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_fluxo, controles, 0x8644);
UVRIA_LAYOUT32(uvria_TGame_fluxo, terminar, 0x8ab0);
UVRIA_LAYOUT32(uvria_TGame_fluxo, mensagem, 0x9208);
UVRIA_JOGO(tGame) extern uvria_TGame_fluxo uvria_tGame;
UVRIA_JOGO(_ZN9CGameLoop9s_bPausedE) extern uint8_t uvria_CGameLoop_s_bPaused;
UVRIA_JOGO(_ZN9CGameLoop19s_bSelectingCaptainE) extern uint8_t uvria_CGameLoop_s_bSelectingCaptain;
UVRIA_JOGO(_ZN9CGameLoop19s_iPauserLinkNumberE) extern int uvria_CGameLoop_s_iPauserLinkNumber;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager17KeyShareSetActiveEbb) extern void uvria_CXNetworkKeyShareManager_KeyShareSetActive(bool ativo, bool limpar);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14DataShareClearEb) extern void uvria_CXNetworkDataShareManager_DataShareClear(bool completo);
UVRIA_JOGO(_Z11XCTRL_Resetv) extern void uvria_XCTRL_Reset(void);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern void uvria_GFXFADE_FadeOut(int tipo);
UVRIA_JOGO(_ZN12CGraphicsHUD13HudMessageSetE12EGameHudCompPKwS2_b11EHudTexture) extern void uvria_CGraphicsHUD_HudMessageSet(int componente, const uvria_letra *titulo, const uvria_letra *texto, bool mostra, int textura);
UVRIA_JOGO(_ZN7CPlayer4InitEv) extern void uvria_CPlayer_Init(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);

/* _ZN9CGameLoop8IsPausedEv @0028bc9c */
bool uvria_CGameLoop_IsPaused(void)
{
    return (uvria_CGameLoop_s_bSelectingCaptain | uvria_CGameLoop_s_bPaused) != 0;
}
/* _ZN9CGameLoop11SetToFinishEb @0028bda8 */
void uvria_CGameLoop_SetToFinish(bool escurece)
{
    uvria_tGame.terminar = 1;
    if (escurece) uvria_GFXFADE_FadeOut(0);
}
/* _ZN9CGameLoop7UnPauseEv @0028bf4c */
void uvria_CGameLoop_UnPause(void)
{
    uvria_CGameLoop_s_bPaused = 0;
    uvria_CGameLoop_s_iPauserLinkNumber = -1;
    for (int i=0; i<4; ++i) uvria_tGame.controles[i].pausa = 0;
    if (uvria_XNET_bAreLinked) {
        uvria_CXNetworkKeyShareManager_KeyShareSetActive(true, false);
        uvria_CXNetworkDataShareManager_DataShareClear(true);
    } else uvria_XCTRL_Reset();
}
/* _ZN9CGameLoop16GameMessageClearEv @0028c0c4 */
void uvria_CGameLoop_GameMessageClear(void)
{
    uvria_tGame.mensagem_tempo = 0;
    uvria_tGame.mensagem = -1;
    uvria_CGraphicsHUD_HudMessageSet(23, NULL, NULL, false, 6);
}
/* _ZN9CGameLoop9ObjectAddEii @0028c59c
*/
uvria_CPlayer *uvria_CGameLoop_ObjectAdd(int x, int y)
{
    uvria_tGame.proximo_objeto %= 33;
    uvria_CPlayer *jogador = &uvria_tGame.objetos[uvria_tGame.proximo_objeto];
    uvria_CPlayer_Init(jogador);
    uvria_CPlayer_SetPos(jogador, x, y, jogador->posicao.z);
    ++uvria_tGame.proximo_objeto;
    return jogador;
}
/* _ZN9CGameLoop13ExcludePlayerEP7CPlayerb @0028dcd8
*/
void uvria_CGameLoop_ExcludePlayer(uvria_CPlayer *jogador, bool retira)
{
    jogador->trava_estado = true;
    unsigned time = jogador->desconhecido_2c, camisa = jogador->desconhecido_2d;
    if (time > 1 || camisa > 10 || !retira) return;
    jogador->posicao.x = 0x3f0000;
    uvria_Situacao_jogador *registros = time ? uvria_tGame.situacao_b : uvria_tGame.situacao_a;
    registros[camisa].situacao = 2;
}
