/* Desenha a nota do time com estrelas cheias, meias e vazias. */
#include "uvria_CFEStars.h"
UVRIA_JOGO(_ZTV8CFEStars) extern const void *const uvria_vt_CFEStars[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void altura_da_estrela(uvria_CFEComponent *peca,float altura)
{
    peca->desenho.altura=peca->desenho_inicial.altura=altura;
    peca->toque.altura=peca->toque_inicial.altura=altura;
}
/* _ZN8CFEStarsC2Eiffif @0020d9d4 */
uvria_CFEStars *uvria_CFEStars_cria(uvria_CFEStars *este,int32_t time,float x,float y,int32_t estilo,float altura)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEStars+2);
    este->time=time;este->estilo=estilo;este->alfa=-1.0f;
    uvria_CFEComponent_SetPosition(&este->peca,x,y,0,NULL);
    /* A tabela de CFEStars herda SetH de CFEComponent; SetPosition não altera a tabela. */
    este->time=time;altura_da_estrela(&este->peca,altura);return este;
}
/* _ZN8CFEStarsD0Ev @0020dcac */
void uvria_CFEStars_destroi_e_apaga(uvria_CFEStars *este){uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
/* _ZN8CFEStars7ProcessEv @0020dcbc */
void uvria_CFEStars_Process(uvria_CFEStars *este){uvria_CFEComponent_Scroller_Process_Component(&este->peca);}
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_ImagemEstrela *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_ZN9CDataBase17GetStarRatingByIDEi) extern float uvria_CDataBase_GetStarRatingByID(int32_t time);
UVRIA_JOGO(_ZN12CFEComponent15GetDrawPositionERfS0_) extern void uvria_CFEComponent_GetDrawPosition(const uvria_CFEComponent *este,float *x,float *y);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent17s_fAlpha_MenuItemE) extern float uvria_CFEComponent_s_fAlpha_MenuItem;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_ImagemEstrela *imagem,float x,float y,float largura,float altura,uint32_t cor);
static float pixel(float x)
{
    if(x!=x)return 0.0f;
    if(x>=0x1p31f)return 0x1p31f;
    if(x<=-0x1p31f)return -0x1p31f;
    return (float)(int32_t)x;
}
/* _ZN8CFEStars6RenderEv @0020da68
*/
void uvria_CFEStars_Render(uvria_CFEStars *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca))return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    uvria_ImagemEstrela cheia,meia,vazia;
    uvria_FETU_GetImage(&cheia,"icon_star.png",false,-1,false,false);
    uvria_FETU_GetImage(&meia,"icon_halfstar.png",false,-1,false,false);
    uvria_FETU_GetImage(&vazia,"icon_nostar.png",false,-1,false,false);
    float nota=uvria_CDataBase_GetStarRatingByID(este->time),x,y;
    uvria_CFEComponent_GetDrawPosition(&este->peca,&x,&y);
    float tam=uvria_CFEComponent_GetDrawH(&este->peca);if(tam < 0.0f)tam=10.0f;
    y-=tam;
    float alfa=este->alfa;if(!(alfa>=0.0f))alfa=uvria_CFEComponent_s_fAlpha_MenuItem;
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alfa);
    for(int32_t i=0; i < 5; ++i){
        if((float)i<=nota-1.0f)uvria_FTS2D_DrawTexScaleCol_imagem(&cheia,pixel(x),y,tam,tam,cor);
        else{
            uvria_FTS2D_DrawTexScaleCol_imagem(&vazia,pixel(x),y,tam,tam,cor);
            if((float)i < nota)uvria_FTS2D_DrawTexScaleCol_imagem(&meia,pixel(x),y,tam,tam,cor);
        }
        x+=(tam + tam * 0.25f);
    }
}
