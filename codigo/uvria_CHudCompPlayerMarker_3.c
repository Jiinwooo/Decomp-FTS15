/* Marcador gráfico: somente a exibição da energia e da força do jogador. */
#include "uvria_CHudComponent.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"
typedef struct {
    uint8_t desconhecido_0[0x68];
    int32_t energia;uint8_t desconhecido_6c[2],lesao,desconhecido_6f[5];
} uvria_FichaMarcador;
UVRIA_TAMANHO32(uvria_FichaMarcador,0x74);
typedef struct {
    uint8_t inicio_do_item[0x18];
    uint8_t desconhecido_0[0x10d4];uvria_FichaMarcador *jogadores;uint8_t fim[0x8 + UVRIA_PONTEIROS(2)];
} uvria_TimeMarcador;
UVRIA_TAMANHO32(uvria_TimeMarcador,0x10f8);
typedef struct {
    uint8_t desconhecido_0[0x2d], jogador, desconhecido_2e[0xf8-0x2e + UVRIA_PONTEIROS(1)];int16_t forca;
} uvria_AtletaMarcador;
typedef struct {
    uint8_t desconhecido_0[6],indice,desconhecido_7[5];uvria_AtletaMarcador *atleta;
    uint8_t desconhecido_10[2];int8_t camera;
} uvria_ControleMarcador;
UVRIA_LAYOUT32(uvria_ControleMarcador,atleta,0x0c);
UVRIA_LAYOUT32(uvria_ControleMarcador,camera,0x12);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];uvria_TimeMarcador equipes[2];
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)], lado, desconhecido_863d[3];
    uvria_ControleMarcador *controle;
    uint8_t desconhecido_8644[0x9430-0x8644 + UVRIA_PONTEIROS(30)];bool cinematica;uint8_t desconhecido_9431[3];
    int32_t lado_cinema,desconhecido_9438,camera_cinema;
} uvria_JogoMarcador;
UVRIA_LAYOUT32(uvria_JogoMarcador,equipes[0].jogadores,0x392c);
UVRIA_LAYOUT32(uvria_JogoMarcador,equipes[1].jogadores,0x4a24);
UVRIA_LAYOUT32(uvria_JogoMarcador,lado,0x863c);
UVRIA_LAYOUT32(uvria_JogoMarcador,controle,0x8640);
UVRIA_LAYOUT32(uvria_JogoMarcador,cinematica,0x9430);
UVRIA_LAYOUT32(uvria_JogoMarcador,camera_cinema,0x943c);
typedef struct {uint8_t desconhecido_0[0x8c00 + UVRIA_PONTEIROS(6)];int32_t modo;} uvria_PerfilMarcador;
typedef struct {uvria_CHudComponent base;uvria_TPoint *pontos;} uvria_MarcadorJogador;
UVRIA_LAYOUT32(uvria_MarcadorJogador,pontos,0x14);
UVRIA_JOGO(tGame) extern uvria_JogoMarcador uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilMarcador uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_iNumConnected) extern int32_t uvria_XNET_iNumConnected;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_Imagem_2d *,float,float,float,float,uint32_t);
UVRIA_JOGO(_Z25FTS2D_DrawTexScaleColCropP6TImageffffjffff) extern void uvria_FTS2D_DrawTexScaleColCrop(uvria_Imagem_2d *,float,float,float,float,uint32_t,float,float,float,float);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
static void recorta(uvria_Imagem_2d *imagem,float x,float y,float fator,uint32_t cor,int32_t largura,int32_t altura)
{
    float restante=1.0f-fator;
    float dy=restante*12.0f,v=restante*(float)altura,dv=fator*(float)altura;
    uvria_FTS2D_DrawTexScaleColCrop(imagem,x,y+dy,12.0f,fator*12.0f,cor,0.0f,v+v,(float)(int32_t)((uint32_t)largura*2u),dv+dv);
}
static void desenha_seta(uvria_TPoint p,const uvria_FichaMarcador *ficha,int32_t i)
{
    uvria_Imagem_2d externa,interna;
    uvria_FETU_GetImage(&externa,"player_marker_arrow.png",false,-1,false,false);
    uvria_FETU_GetImage(&interna,"player_marker_arrow_inner.png",false,-1,false,false);
    uint32_t cor=ficha->lesao==1?0xffffc832u:UINT32_MAX;
    float x=(float)p.x-6.0f,y=(float)p.y-12.0f;
    uvria_FTS2D_DrawTexScaleCol_imagem(&externa,x,y,12.0f,12.0f,uvria_XMixCol(cor,0xff808080u,0.6f));
    float energia=uvria_XMATH_InterpolateClampFloat((float)ficha->energia,18374.0f,37500.0f,0.1f,1.0f);
    recorta(&externa,x,y,energia,cor,externa.meia_largura,externa.meia_altura);
    int32_t largura=externa.meia_largura,altura=externa.meia_altura;
    int16_t forca=uvria_tGame.controle->atleta->forca;
    cor=i>0?0xff2171bbu:0xffe6293bu;
    uvria_FTS2D_DrawTexScaleCol_imagem(&interna,x,y,12.0f,12.0f,uvria_XMixCol(cor,0xff000000u,0.5f));
    recorta(&interna,x,y,(float)forca/540.0f,cor,largura,altura);
}
/* _ZN20CHudCompPlayerMarker6RenderEv @00282330
*/
void uvria_CHudCompPlayerMarker_Render(uvria_MarcadorJogador *este)
{
    if(este->base.estado!=2||(uvria_XNET_iNumConnected<=0&&uvria_XNET_bAreLinked))return;
    const uvria_FichaMarcador *ficha=&uvria_tGame.equipes[uvria_tGame.lado].jogadores[uvria_tGame.controle->atleta->jogador];
    int32_t i=0;
    do{
        uvria_TPoint p=este->pontos[i];
        const uvria_ControleMarcador *c=uvria_tGame.controle;
        if(c->camera==-1||!uvria_tGame.cinematica||uvria_tGame.lado_cinema!=uvria_tGame.lado||
            uvria_tGame.camera_cinema!=c->camera||uvria_MP_cMyProfile.modo!=2||i!=c->indice)
            desenha_seta(p,ficha,i);
        float x=(float)p.x,y=(float)p.y;
        if(ficha->energia<18375){
            uvria_Imagem_2d ferido;
            uvria_FETU_GetImage(&ferido,"injured.png",false,-1,false,false);
            uvria_FTS2D_DrawTexScaleCol_imagem(&ferido,x+8.0f,y-9.0f,8.0f,8.0f,uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,1.0f));
        }else{
            uvria_TRect r;
            uvria_XMATH_SetupRect(&r,x-15.0f,y-16.0f,34.0f,8.0f);
        }
        ++i;
    }while(i<(uvria_XNET_bAreLinked?uvria_XNET_iNumConnected:1));
}
