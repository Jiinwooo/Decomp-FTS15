/* Desenho do controle analógico e dos três botões na tela de partida. */
#include "uvria_CHudComponent.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"
typedef struct {
    uint8_t tipo,desconhecido_1[5],camera,desconhecido_7[5];
    const void *id;
    uint8_t desconhecido_10[32],botoes,desconhecido_31;
    uint16_t angulo;
    uint8_t desconhecido_34[0x78-0x34];int32_t forca;
} uvria_ControleHUD_3;
UVRIA_LAYOUT32(uvria_ControleHUD_3,angulo,0x32);
UVRIA_LAYOUT32(uvria_ControleHUD_3,forca,0x78);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];const void *ids[2][11];
    uint8_t desconhecido_6c[0x8640-0x6c + UVRIA_PONTEIROS(49)];uvria_ControleHUD_3 *controle;
    uint8_t desconhecido_8644[0x8a00-0x8644 + UVRIA_PONTEIROS(18)];int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x8a3c-0x8a08];int32_t jogador,equipe;
    uint8_t desconhecido_8a44[0x8afc-0x8a44 + UVRIA_PONTEIROS(2)];bool ocultar_analogico;
} uvria_JogoBotoesHUD_3;
UVRIA_LAYOUT32(uvria_JogoBotoesHUD_3,controle,0x8640);
UVRIA_LAYOUT32(uvria_JogoBotoesHUD_3,fase,0x8a00);
UVRIA_LAYOUT32(uvria_JogoBotoesHUD_3,jogador,0x8a3c);
UVRIA_LAYOUT32(uvria_JogoBotoesHUD_3,ocultar_analogico,0x8afc);
typedef struct {uint8_t antigo[0x8c18 + UVRIA_PONTEIROS(6)];int32_t analogico;} uvria_PerfilHUD_3;
UVRIA_JOGO(tGame) extern uvria_JogoBotoesHUD_3 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilHUD_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker18ms_bSelectingTakerE) extern bool uvria_CHudCompSetPieceTaker_ms_bSelectingTaker;
UVRIA_JOGO(XCTRL_vAnalogueTouchPointCentre) extern uvria_TPoint uvria_XCTRL_vAnalogueTouchPointCentre;
UVRIA_JOGO(XCTRL_iAnalogueTouchPointRadius) extern int32_t uvria_XCTRL_iAnalogueTouchPointRadius;
UVRIA_JOGO(XCTRL_tTouchButtonRects) extern uvria_TRect uvria_XCTRL_tTouchButtonRects[8];
UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(GFXUTIL_eAspectRatio) extern int32_t uvria_GFXUTIL_eAspectRatio;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);
UVRIA_JOGO(_Z12CAM_GetAnglei) extern int32_t uvria_CAM_GetAngle(int32_t);
UVRIA_JOGO(_Z25FTS2D_DrawTexScaleColCropP6TImageffffjffff) extern void uvria_FTS2D_DrawTexScaleColCrop(uvria_Imagem_2d *,float,float,float,float,uint32_t,float,float,float,float);
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static int32_t multiplica_q14(int32_t a,int32_t b)
{
    return (int32_t)((uint32_t)a*(uint32_t)b)/16384;
}
static uint32_t cor_botao(uint32_t alfa,int32_t tutorial)
{
    if(uvria_G_iTutorialMessageMode==tutorial)alfa=alfa*2u-1u;
    return 0xffffffu|(alfa<<24);
}
static void analogico(uvria_Imagem_2d *imagem,uvria_TPoint centro)
{
    bool treino=uvria_CMatchSetup_InTrainingMessageBoxFlow();
    int32_t raio=uvria_XCTRL_iAnalogueTouchPointRadius;
    float r=((float)raio+(float)raio)*0.5f;
    float diametro=(float)(int32_t)((uint32_t)raio*2);
    float x=(float)centro.x-r,y=(float)centro.y-diametro*0.5f;
    float centro_x=r+x,centro_y=diametro*0.5f+y;
    float dx=centro_x-(float)(raio/2),dy=centro_y-(float)(raio/2);
    uint32_t cor=treino&&uvria_G_iTutorialMessageMode!=4?0x80ffffffu:UINT32_MAX;
    if(uvria_tGame.controle->angulo!=UINT16_MAX){
        int32_t forca=uvria_tGame.controle->forca;
        (void)uvria_CAM_GetAngle(uvria_tGame.controle->camera);
        float a=(float)((uvria_tGame.controle->angulo&0x3fffu)<<1)*3.1415927410125732421875f;
        a*=0.00006103515625f;
        float c=cosf(a),s=sinf(a);
        int32_t alcance=multiplica_q14(forca,raio);
        dx+=(float)multiplica_q14((int32_t)((double)c*16384.0),alcance);
        dy+=(float)multiplica_q14((int32_t)((double)s*16384.0),alcance);
    }
    uvria_FTS2D_DrawTexScaleColCrop(imagem,x,y,r,diametro,cor,0.0f,0.0f,120.0f,240.0f);
    uvria_FTS2D_DrawTexScaleColCrop(imagem,centro_x,y,r,diametro,cor,120.0f,0.0f,-120.0f,240.0f);
    float rr=(float)uvria_XCTRL_iAnalogueTouchPointRadius;
    uvria_FTS2D_DrawTexScaleColCrop(imagem,dx,dy,rr,rr,cor,121.0f,0.0f,120.0f,120.0f);
}
static void botoes(uvria_Imagem_2d *normal,uvria_Imagem_2d *pressionado,uint32_t alfa)
{
    float escala=uvria_GFXUTIL_eAspectRatio==2?0.75f:1.0f;
    uvria_TRect a=uvria_XCTRL_tTouchButtonRects[0];
    float altura=a.largura*146.0f/146.0f;
    uvria_FTS2D_DrawTexScaleColCrop(normal,a.x,a.y,a.largura,altura,cor_botao(alfa,6),256.0f,0.0f,146.0f,146.0f);
    if(uvria_tGame.controle->botoes&1u)uvria_FTS2D_DrawTexScaleColCrop(pressionado,a.x,a.y,a.largura,altura,cor_botao(alfa,6),256.0f,0.0f,146.0f,146.0f);
    float w=escala*79.0f,h=(float)trunca(w*67.0f/158.0f),margem=escala*73.0f;
    uvria_TRect b=uvria_XCTRL_tTouchButtonRects[1];
    float x=(uvria_CContext_s_fViewportWidth-margem)-w,y=b.y+((b.altura-h)-6.0f);
    uvria_FTS2D_DrawTexScaleColCrop(normal,x,y,w,h,cor_botao(alfa,5),256.0f,146.0f,158.0f,67.0f);
    if(uvria_tGame.controle->botoes&2u)uvria_FTS2D_DrawTexScaleColCrop(pressionado,x,y,w,h,cor_botao(alfa,6),256.0f,146.0f,158.0f,67.0f);
    uvria_TRect c=uvria_XCTRL_tTouchButtonRects[2];
    x=c.x+((c.largura-h)-6.0f);y=(uvria_CContext_s_fViewportHeight-w)-margem;
    uvria_FTS2D_DrawTexScaleColCrop(normal,x,y,h,w,cor_botao(alfa,7),414.0f,0.0f,67.0f,158.0f);
    if(uvria_tGame.controle->botoes&4u)uvria_FTS2D_DrawTexScaleColCrop(pressionado,x,y,h,w,cor_botao(alfa,7),414.0f,0.0f,67.0f,158.0f);
}
/* _ZN15CHudCompButtons6RenderEv @0027d840
*/
void uvria_CHudCompButtons_Render(uvria_CHudComponent *este)
{
    if(este->estado!=2||uvria_CHudCompSetPieceTaker_ms_bSelectingTaker)return;
    bool desenha=true;
    switch(uvria_tGame.fase){
        case 1:if(uvria_tGame.subfase==2)return;break;
        case 2:case 7:case 8:desenha=uvria_tGame.subfase!=0;break;
        case 9:case 10:return;
    }
    uvria_TPoint centro=uvria_XCTRL_vAnalogueTouchPointCentre;
    uvria_Imagem_2d normal,pressionado;
    uvria_FETU_GetImage(&normal,"PKG:/Data/HUD/buttons_all.png",false,-1,false,false);
    uvria_FETU_GetImage(&pressionado,"PKG:/Data/HUD/buttons_all_down.png",false,-1,false,false);
    uint32_t alfa=uvria_CMatchSetup_InTrainingMessageBoxFlow()?0x80:0xff;
    if(uvria_tGame.controle->tipo==1)return;
    if(uvria_MP_cMyProfile.analogico&&(!uvria_tGame.ocultar_analogico||
        uvria_tGame.controle->id!=uvria_tGame.ids[uvria_tGame.equipe][uvria_tGame.jogador]))analogico(&normal,centro);
    if(desenha)botoes(&normal,&pressionado,alfa);
}
