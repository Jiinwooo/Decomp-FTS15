/* Inicialização e interação de botões. */
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_TRect clique;
    bool ativo,habilitado,selecionado,pressionado;
    uvria_letra texto[256];
    char imagem[257],imagem_interna[256];
    bool tem_texto,alternancia,repetir;
    uint32_t quadros,cor;
} uvria_CFEButton_2;
UVRIA_LAYOUT32(uvria_CFEButton_2,clique,0xa4);
UVRIA_LAYOUT32(uvria_CFEButton_2,ativo,0xb4);
UVRIA_LAYOUT32(uvria_CFEButton_2,tem_texto,0x4b9);
UVRIA_LAYOUT32(uvria_CFEButton_2,quadros,0x4bc);
UVRIA_TAMANHO32(uvria_CFEButton_2,0x4c4);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV9CFEButton) extern const void *const uvria_vt_CFEButton[];
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float w,float h);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);

/* _ZN9CFEButtonC1Ev @001dca44 */
uvria_CFEButton_2 *uvria_CFEButton_cria(uvria_CFEButton_2 *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEButton+2);
    este->ativo=true;
    uvria_CFEComponent_SetPosition(&este->peca,0.0f,0.0f,0,NULL);
    uvria_CFEComponent_SetDrawDimensions(&este->peca,100.0f,30.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,100.0f,30.0f);
    este->selecionado=false;este->pressionado=false;
    __builtin_memset(este->imagem,0,sizeof este->imagem);
    este->habilitado=true;este->ativo=true;
    este->alternancia=false;este->repetir=false;este->quadros=0;este->cor=0xff1c619fu;
    __builtin_memset(este->imagem_interna,0,sizeof este->imagem_interna);
    return este;
}

/* _ZN9CFEButton5SetupEPKwffffjbb @001dcb58
*/
void uvria_CFEButton_Setup(uvria_CFEButton_2 *este,const uvria_letra *texto,float x,float y,float largura,float altura,uint32_t cor,bool repetir,bool alternancia)
{
    static const uvria_letra vazio[]={0};
    este->cor=cor;
    uvria_xstrcpy(este->texto,texto?texto:vazio);
    este->tem_texto=texto!=NULL;
    uvria_FESU_SetFont(2);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(este->texto);
    float w=largura,h=altura;
    if(largura==-1.0f && altura==-1.0f) { w=dim.x+6.0f;h=dim.y+4.0f; }
    else if(largura==-1.0f) w=dim.x+6.0f;
    else if(altura==-1.0f) h=dim.y+8.0f;
    uvria_CFEComponent_SetDrawDimensions(&este->peca,w,h);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,w,h);
    uvria_CFEComponent_SetPosition(&este->peca,x,y,0,este->peca.painel);
    este->alternancia=alternancia;este->repetir=repetir;este->quadros=0;
    float X=uvria_CFEComponent_GetDrawX(&este->peca);
    float Y=uvria_CFEComponent_GetDrawY(&este->peca);
    w=uvria_CFEComponent_GetDrawW(&este->peca);
    h=uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_XMATH_SetupRect(&este->clique,X,Y,w,h);
}

static bool dentro_botao(uvria_TRect *r,float x,float y)
{
    return !(x<r->x || r->x+r->largura<x || y<r->y || r->y+r->altura<y);
}

/* _ZN9CFEButton7ProcessEv @001dcd70
*/
int32_t uvria_CFEButton_Process(uvria_CFEButton_2 *este)
{
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    float w=uvria_CFEComponent_GetDrawW(&este->peca);
    float h=uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_XMATH_SetupRect(&este->clique,x-1.0f,y-1.0f,w+2.0f,h+2.0f);
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if(!este->ativo||!este->habilitado) return 0;
    if(uvria_CFETouchPointer_HeldDown()) {
        uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
        if(!dentro_botao(&este->clique,x,y)) este->pressionado=false;
        else {
            ++este->quadros;este->pressionado=true;
            if(este->repetir && !(este->quadros&3u)) {uvria_SNDFE_PlaySFX(0,1.0f);return 1;}
        }
    }
    if(!uvria_CFETouchPointer_Released()) return 0;
    este->pressionado=false;este->quadros=0;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    if(!dentro_botao(&este->clique,x,y)) return 0;
    uvria_SNDFE_PlaySFX(0,1.0f);
    return 1;
}

typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t desconhecido_e[2];int32_t largura,altura;} uvria_ImagemBotao_2;
UVRIA_TAMANHO32(uvria_ImagemBotao_2,0x18);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_ImagemBotao_2 *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_ImagemBotao_2 *,float,float,float,float,uint32_t);
UVRIA_JOGO(_Z17FEBU_ToggleButtonffffPwjbbb) extern void uvria_FEBU_ToggleButton(float,float,float,float,uvria_letra *,uint32_t,bool,bool,bool);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwPcjbb) extern void uvria_FEBU_Button_imagem(float,float,float,float,uvria_letra *,char *,uint32_t,bool,bool);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
/* _ZN9CFEButton6RenderEv @001dcf30
*/
void uvria_CFEButton_Render(uvria_CFEButton_2 *este)
{
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&este->peca);
    uint32_t cor=este->cor;
    bool ativo=este->ativo&&este->habilitado;
    uint32_t tinta=uvria_XGSColour_AddPercentileAlpha(ativo?0xffffffffu:0xffa0a0a0u,uvria_CFEComponent_s_fAlpha_General);
    ativo=este->ativo&&este->habilitado;
    uvria_XGSColour_AddPercentileAlpha(ativo?0xff242424u:0xff404040u,uvria_CFEComponent_s_fAlpha_General);
    if(este->pressionado) uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    if(este->imagem[256]) {
        uvria_ImagemBotao_2 imagem;
        uvria_FETU_GetImage(&imagem,este->imagem,false,-1,false,false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,r.x,r.y,r.largura,r.altura,tinta);
        return;
    }
    bool bloqueado=!(este->ativo&&este->habilitado);
    if(este->alternancia) {
        uvria_FEBU_ToggleButton(r.x,r.y,r.largura,r.altura,este->texto,cor,este->pressionado,bloqueado,este->selecionado);
    } else if(este->imagem_interna[0]) {
        uvria_FEBU_Button_imagem(r.x,r.y,r.largura,r.altura,este->texto,este->imagem_interna,cor,este->pressionado||este->selecionado,bloqueado);
    } else uvria_FEBU_Button(r.x,r.y,r.largura,r.altura,este->texto,cor,este->pressionado||este->selecionado,bloqueado);
}
