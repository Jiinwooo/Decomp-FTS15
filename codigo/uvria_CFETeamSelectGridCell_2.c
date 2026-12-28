/* Célula de seleção de clube/liga: ícone, fundo, contorno e nome. */
#include "uvria_pontos.h"
typedef struct {
    uvria_TRect area;
    int32_t tipo,id;
    bool alternativa,destaque,ativo;
    uint8_t desconhecido_1b;
} uvria_CFETeamSelectGridCell_2;
UVRIA_LAYOUT_FIXO(uvria_CFETeamSelectGridCell_2,ativo,0x1a);
typedef struct {
    void *textura,*atlas;
    uint32_t indice;
    uint16_t flags;
    uint8_t desconhecido_e[2];
    int32_t largura,altura;
} uvria_TImageTeamGrid_2;
UVRIA_TAMANHO32(uvria_TImageTeamGrid_2,0x18);

UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(uvria_TImageTeamGrid_2 *imagem,int32_t liga,int32_t modo,char *nome);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga,bool a,bool b);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(uvria_TImageTeamGrid_2 *imagem,int32_t equipe,int32_t modo);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t equipe,int32_t comprimento,bool nome,int32_t opcao);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *fmt,...);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t sombra);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z25FTS2D_DrawTexScaleColCropP6TImageffffjffff) extern void uvria_FTS2D_DrawTexScaleColCrop(uvria_TImageTeamGrid_2 *imagem,float x,float y,float w,float h,uint32_t cor,float cx,float cy,float cw,float ch);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_TImageTeamGrid_2 *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z13FTS2D_DrawBoxffffjf) extern void uvria_FTS2D_DrawBox(float x,float y,float largura,float altura,uint32_t cor,float espessura);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);

/* _ZN21CFETeamSelectGridCell6RenderEib @0021eaa0
*/
void uvria_CFETeamSelectGridCell_Render(uvria_CFETeamSelectGridCell_2 *este,int32_t selecionado,bool abreviado)
{
    uvria_TImageTeamGrid_2 imagem;
    const uvria_letra *nome;
    if(este->tipo==0) {
        uvria_FETU_GetLeagueLogo(&imagem,este->id,3,NULL);
        nome=uvria_FESU_GetLeagueName(este->id,abreviado,true);
    } else if(este->tipo==1) {
        uvria_FETU_GetTeamLogoThumb(&imagem,este->id,3);
        nome=uvria_CDataBase_GetTeamName(este->id,2,true,-1);
    } else return;
    uvria_letra texto[256];uvria_xsprintf_c(texto,"%s",nome);
    uint32_t fundo,cabecalho,marca,logo=UINT32_MAX;
    if(este->id==selecionado) {
        fundo=0xff1e1e1eu;cabecalho=este->alternativa?0xff2171bbu:0xffe6293bu;marca=0x3cffffffu;
    } else if(este->destaque) {
        fundo=0x78ffffffu;cabecalho=0x64323232u;marca=0x32ffffffu;
    } else {
        fundo=0xff464646u;cabecalho=0xff303030u;marca=0x0fffffffu;
    }
    bool ativo=este->ativo;
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetColour(ativo?UINT32_MAX:0xff303030u,0);
    uvria_FESU_SetFontScaleForWidth(texto,(int32_t)(este->area.largura-2.0f),1.0f);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    if(!ativo) { fundo=0x64000000u;cabecalho=0x64969696u;marca=0x05ffffffu;logo=0x64000000u; }
    float x=este->area.x,y=este->area.y,w=este->area.largura,h=este->area.altura;
    float sx=w<=h?(w/h)*0.6f:0.6f,sy=h<=w?(h/w)*0.6f:0.6f;
    float p=(float)(int32_t)(y+1.0f);
    uvria_FTS2D_DrawRectCol(x,y,w,h-1.0f,fundo);
    uvria_FTS2D_DrawRectCol(x,y,w,dim.y+3.0f,cabecalho);
    float iw=(float)(int32_t)((uint32_t)imagem.largura<<1),ih=(float)(int32_t)((uint32_t)imagem.altura<<1);
    float cw=sx*iw,ch=sy*ih;
    uvria_FTS2D_DrawTexScaleColCrop(&imagem,x,y,w,h,marca,(iw-cw)*0.5f,(ih-ch)/2.6f,cw,ch);
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x+(w-21.0f)*0.5f,(y+dim.y)+((h-dim.y)-21.0f)*0.5f,21.0f,21.0f,logo);
    if(este->id==selecionado) uvria_FTS2D_DrawBox(x,y,w,h-1.0f,UINT32_MAX,1.0f);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode(x+w*0.5f,p,texto);
}
