/* Desenho de título e logotipo no estado atual da interface. */
#include "uvria_CFETitle.h"
#include "uvria_CMyProfile.h"

typedef struct { uint8_t desconhecido_0[4]; void *telas[16]; int32_t ids[16], sentido, destino, total; } uvria_ContextTitle_2;
UVRIA_LAYOUT32(uvria_ContextTitle_2,total,0x8c);
typedef struct {
    void *textura,*atlas;
    uint32_t indice;
    uint16_t flags;
    uint8_t desconhecido_e[2];
    int32_t largura,altura;
} uvria_TImageTitle_2;
UVRIA_TAMANHO32(uvria_TImageTitle_2,0x18);

UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t capacidade);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alpha);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t sombra);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);

/* _ZN8CFETitle15RenderTitleTextEv @0022378c
*/
float uvria_CFETitle_RenderTitleText(uvria_CFETitle *este)
{
    uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();
    const uvria_letra *origem=este->id_texto==-1?este->texto:uvria_FTSstring(este->id_texto);
    uvria_letra texto[128];
    uvria_FESU_Capitalize(texto,origem,128);
    uvria_XGSFont_SetAlign(2);uvria_FESU_SetFont(3);
    float quarta=uvria_CContext_s_fViewportWidth*0.25f;
    uvria_FESU_SetFontScaleForWidth(texto,(int32_t)(quarta+quarta-4.0f),-1.0f);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    float alpha=uvria_CFEComponent_s_fAlpha_General;
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alpha);
    uint32_t sombra=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alpha);
    float y=(float)este->desvio_anuncio;
    uvria_XGSFont_SetColour(cor,sombra);
    uvria_XGSFont_PrintfUnicode(uvria_CContext_s_fViewportWidth*0.25f,y+(22.0f-dim.y)*0.5f,texto);
    uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();
    return dim.x;
}

UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_Z22FEBU_BlurredBackgroundffffffjj) extern void uvria_FEBU_BlurredBackground(float x,float y,float w,float h,float alpha,float extra,uint32_t c1,uint32_t c2);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *este,int32_t item);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageTitle_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnWEi) extern int32_t uvria_CFEPanel_GetColumnW(int32_t coluna);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextTitle_2 *uvria_CContext_ms_pThis;
/* A tela aberta (1) ou a anterior (2). Com a pilha curta a original lia a lista ao lado, que nunca vale 1. */
static int32_t tela_do_fim(const uvria_ContextTitle_2 *c,int32_t quantas) { return c->total>=quantas?c->ids[c->total-quantas]:0; }
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_TImageTitle_2 *imagem,float x,float y,float w,float h);

/* _ZN8CFETitle6RenderEv @002234c0
*/
void uvria_CFETitle_Render(uvria_CFETitle *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca)||!este->ligado) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    uvria_FEBU_BlurredBackground(0.0f,(float)este->desvio_anuncio,uvria_CContext_s_fViewportWidth,22.0f,1.0f,0.0f,0xffa0a0a0u,0xffa0a0a0u);
    float titulo=uvria_CFETitle_RenderTitleText(este);
    uvria_TImageTitle_2 imagem;
    const char *logo=uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile,0)?"PKG:/Data/FE/fts_logo_gold.png":"PKG:/Data/FE/fts_logo.png";
    uvria_FETU_GetImage(&imagem,logo,false,-1,false,false);
    int32_t coluna=uvria_CFEPanel_GetColumnW(0);
    float viewport=uvria_CContext_s_fViewportWidth;
    uvria_ContextTitle_2 *contexto=uvria_CContext_ms_pThis;
    bool vazio=false;
    if(este->id_texto==-1) {
        int32_t modo=tela_do_fim(contexto,1);
        int32_t len=uvria_xstrlen(este->texto);
        vazio=modo==1&&len==0;
    }
    float w=0.0f,h=0.0f;
    if(vazio) {
        float escala=((float)coluna-36.0f)/(float)imagem.largura;
        h=escala*(float)imagem.altura;
        if(h>22.0f) { escala=22.0f/(float)imagem.altura;h=22.0f; }
        w=escala*(float)imagem.largura;
    } else {
        int32_t modo=tela_do_fim(contexto,2);
        float alpha=modo==1?uvria_CFEComponent_s_fAlpha_General:1.0f;
        float escala=((float)coluna+(alpha*22.0f+18.0f)*-2.0f)/(float)imagem.largura;
        h=escala*(float)imagem.altura;
        if(h>22.0f) { escala=22.0f/(float)imagem.altura;h=22.0f; }
        w=escala*(float)imagem.largura;
        if(modo!=1 || alpha==1.0f) {
            float limite=(float)(int32_t)((viewport*0.5f-titulo)*0.5f);
            if(!(w+4.0f<limite)) return;
        }
    }
    uvria_FTS2D_DrawTexScale_imagem(&imagem,2.0f,(22.0f-h)*0.5f+(float)este->desvio_anuncio,w,h);
}
