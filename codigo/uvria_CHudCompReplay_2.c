/* Desenho do indicador de replay. */
#include "uvria_CHudComponent.h"
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_TImageReplay_2;
UVRIA_TAMANHO32(uvria_TImageReplay_2,0x18);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageReplay_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_TImageReplay_2 *imagem,float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
/* _ZN14CHudCompReplay6RenderEv @00285068
*/
void uvria_CHudCompReplay_Render(uvria_CHudComponent *este)
{
    if(este->estado==UVRIA_HUD_VISIVEL) {
        uvria_TImageReplay_2 imagem;
        uvria_FETU_GetImage(&imagem,"HUD_Replay_Logo.png",false,-1,false,false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,12.0f,uvria_MR_bReplayViewer?12.0f:30.0f,(float)imagem.largura,(float)imagem.altura,0x80ffffffu);
    }
}
