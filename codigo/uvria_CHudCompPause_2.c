/* Indicador e botão de pausa. */
#include "uvria_CHudComponent.h"
#include "uvria_pontos.h"
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_TImagePause_2;
UVRIA_TAMANHO32(uvria_TImagePause_2,0x18);
typedef struct { uint8_t desconhecido_0[0x3c]; int32_t adicional; uint8_t desconhecido_40[0x64-0x40]; } uvria_TimePausa_2;
UVRIA_TAMANHO32(uvria_TimePausa_2,0x64);
typedef struct { uint8_t desconhecido_0[0x8aac + UVRIA_PONTEIROS(93)]; bool penaltis; } uvria_GamePausa_2;
UVRIA_LAYOUT32(uvria_GamePausa_2,penaltis,0x8aac);
UVRIA_JOGO(tGame) extern uvria_GamePausa_2 uvria_tGame;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_TimePausa_2 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImagePause_2 *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z19XCTRL_GetButtonDowni7EButton) extern bool uvria_XCTRL_GetButtonDown(int32_t,int32_t);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
UVRIA_JOGO(_Z13FTS2D_DrawTexP6TImageff) extern void uvria_FTS2D_DrawTex(uvria_TImagePause_2 *,float,float);
/* _ZN13CHudCompPause6RenderEv @00280698
*/
void uvria_CHudCompPause_Render(uvria_CHudComponent *este)
{
    if(este->estado!=UVRIA_HUD_VISIVEL) return;
    int32_t a=uvria_STAT_tTeamStats[0].adicional,b=uvria_STAT_tTeamStats[1].adicional;
    uvria_TRect r;
    uvria_TImagePause_2 imagem;
    uvria_XMATH_SetupRect(&r,0.0f,0.0f,34.0f,34.0f);
    uvria_FETU_GetImage(&imagem,"HUD_Pause.png",false,-1,false,false);
    bool clicado=uvria_XCTRL_GetButtonDown(0,5);
    if(uvria_tGame.penaltis) r.y=3.0f;
    if(a>0 || b>0) r.y+=5.0f;
    uvria_FEBU_Button(r.x+4.0f,r.y+4.0f,r.largura-16.0f,r.altura-17.0f,NULL,0xffffffffu,clicado,false);
    uvria_FTS2D_DrawTex(&imagem,r.x+6.0f,(r.y+6.0f)+(clicado?2.0f:0.0f));
}
