/* Modelo do jogador exibido nas telas de seleção. */
#include "uvria_CFE3DPlayer.h"

typedef struct uvria_CGfxCharacter_menu {
    uint8_t desconhecido_0[0x90 + UVRIA_PONTEIROS(31)];
    int32_t visitante;
} uvria_CGfxCharacter_menu;
UVRIA_LAYOUT32(uvria_CGfxCharacter_menu, visitante, 0x90);

UVRIA_JOGO(_ZN11CFE3DPlayer8ShutdownEv) extern void uvria_CFE3DPlayer_Shutdown(uvria_CFE3DPlayer *este);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN13CGfxCharacter11RenderPropsER12CXGSMatrix32) extern void uvria_CGfxCharacter_RenderProps(uvria_CGfxCharacter_menu *modelo, uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(GFXPLAYER_iKitTextureID) extern int32_t uvria_GFXPLAYER_iKitTextureID[7];
UVRIA_JOGO(_ZN13CGfxCharacter6SetKitEi) extern void uvria_CGfxCharacter_SetKit(uvria_CGfxCharacter_menu *modelo, int32_t textura);
UVRIA_JOGO(_ZN13CGfxCharacter17SetPlayerIsKeeperEb) extern void uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_CGfxCharacter_menu *modelo, bool goleiro);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_CGfxCharacter_menu *modelo, void *jogador, bool atualizar, int32_t indice);

/* _ZN11CFE3DPlayerC1Ev @001d7ae8 */
uvria_CFE3DPlayer *uvria_CFE3DPlayer_cria(uvria_CFE3DPlayer *este)
{
    este->modelo = NULL;
    este->texturas = NULL;
    este->retrato = NULL;
    este->jogador = NULL;
    este->uniforme = -1;
    este->giro_y = 0.0f;
    este->escala = 1.0f;
    return este;
}

/* _ZN11CFE3DPlayerD2Ev @001d7d6c */
uvria_CFE3DPlayer *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer *este)
{
    uvria_CFE3DPlayer_Shutdown(este);
    return este;
}

/* _ZN11CFE3DPlayer7GetYRotEv @001d7d80 */
float uvria_CFE3DPlayer_GetYRot(uvria_CFE3DPlayer *este)
{
    return este->giro_y;
}

/* _ZN11CFE3DPlayer14SetFaceForwardEv @001d7da0 */
void uvria_CFE3DPlayer_SetFaceForward(uvria_CFE3DPlayer *este)
{
    este->direcao = 1.57079637f;
}

/* _ZN11CFE3DPlayer15SetFaceBackwardEv @001d7db8 */
void uvria_CFE3DPlayer_SetFaceBackward(uvria_CFE3DPlayer *este)
{
    este->direcao = 4.71238898f;
}

/* _ZN11CFE3DPlayer13Render3DPropsEv @001d8578 */
void uvria_CFE3DPlayer_Render3DProps(uvria_CFE3DPlayer *este)
{
    if (este->modelo && este->acessorios)
        uvria_CGfxCharacter_RenderProps(este->modelo, &uvria_matriz_identidade);
}

/* _ZN11CFE3DPlayer16SetPlayerKitTypeE12EPlayerKitID @001d87cc
*/
void uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFE3DPlayer *este, uint32_t tipo)
{
    uvria_CGfxCharacter_SetKit(este->modelo, uvria_GFXPLAYER_iKitTextureID[tipo]);
    if (tipo < 4) {
        este->modelo->visitante = tipo & 1;
        uvria_CGfxCharacter_SetPlayerIsKeeper(este->modelo, tipo >= 2);
    }
}

/* _ZN11CFE3DPlayer17UpdatePlayerAtlasEP11TPlayerInfo @001d8858 */
void uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFE3DPlayer *este, void *jogador)
{
    uvria_CGfxCharacter_SetupPlayer(este->modelo, jogador, false, -1);
}

/* _ZN11CFE3DPlayer8SetScaleEf @001d8940 */
void uvria_CFE3DPlayer_SetScale(uvria_CFE3DPlayer *este, float escala)
{
    este->escala = escala;
}

/* _ZN11CFE3DPlayer6SetPosEffff @001d8948 */
void uvria_CFE3DPlayer_SetPos(uvria_CFE3DPlayer *este, float x, float y, float altura, float largura)
{
    if (largura == -1.0f) largura = 50.0f;
    este->origem_x = -x;
    este->origem_y = y;
    este->area.x = x - largura * 0.5f;
    este->area.y = y - altura;
    este->area.largura = largura;
    este->area.altura = altura;
}
