/* Seta lateral da tela de transferência. */
#include "uvria_CFEButton.h"
#include "uvria_CFEStars.h"
typedef struct {uvria_CFEComponent peca;uint8_t antes[0xb7-0xa4];bool pressionado;uvria_letra texto[256];} uvria_BotaoSeta;
UVRIA_LAYOUT32(uvria_BotaoSeta,pressionado,0xb7);
UVRIA_LAYOUT32(uvria_BotaoSeta,texto,0xb8);
UVRIA_JOGO(_ZN9CFEButtonD2Ev) extern uvria_CFEButton *uvria_CFEButton_destroi(uvria_CFEButton *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN22CFETransferArrowButtonD0Ev @0022532c */
void uvria_CFETransferArrowButton_destroi_e_apaga(uvria_CFEButton *este)
{uvria_apaga(uvria_CFEButton_destroi(este));}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_ImagemEstrela *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_ImagemEstrela *imagem,float x,float y,float largura,float altura,uint32_t cor);
/* _ZN22CFETransferArrowButton11RenderArrowEb @00224fec */
void uvria_CFETransferArrowButton_RenderArrow(uvria_BotaoSeta *este,bool esquerda)
{
    float lado=uvria_CFEComponent_GetDrawH(&este->peca) * 0.7f;
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    float w=uvria_CFEComponent_GetDrawW(&este->peca);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    float h=uvria_CFEComponent_GetDrawH(&este->peca);
    x=x+(w-lado)*0.5f;y=(y+(h-lado)*0.5f)+1.0f;
    uvria_ImagemEstrela imagem;
    uvria_FETU_GetImage(&imagem,esquerda?"arrow_left.png":"arrow_right.png",false,-1,false,false);
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x,y,lado,lado,este->pressionado?0xff2171bbu:UINT32_MAX);
}
