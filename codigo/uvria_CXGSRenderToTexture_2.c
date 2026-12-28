/* Renderização fora da tela, com cópia opcional e geração de mipmaps. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t largura,largura_base,altura,altura_base;
    uint8_t desconhecido_08[8];int mipmaps,formato;uint8_t desconhecido_18[8];
    uint8_t estado;void *dados;uint8_t desconhecido_28[16 + UVRIA_PONTEIROS(1)];uint32_t marcas;int minimo,maximo;
} uvria_TexturaRTT_2;
typedef struct {
    int largura,altura,formato;uint32_t id_textura,id_buffer;
    bool renderbuffer;uint8_t desconhecido_15[3];uvria_TexturaRTT_2 *textura;
} uvria_RenderBufferRTT_2;
typedef struct {
    uvria_RenderBufferRTT_2 *cor,*profundidade;
    int x,y,largura,altura;float aspecto;uint32_t framebuffer;
} uvria_AlvoRTT_2;
typedef struct {
    uvria_AlvoRTT_2 base;uvria_TexturaRTT_2 *textura,*tex_profundidade;
    int face;
} uvria_RTT_2;
UVRIA_TAMANHO32(uvria_TexturaRTT_2,68);
UVRIA_LAYOUT32(uvria_TexturaRTT_2,dados,0x24);
UVRIA_TAMANHO32(uvria_AlvoRTT_2,32);
UVRIA_TAMANHO32(uvria_RenderBufferRTT_2,28);
UVRIA_TAMANHO32(uvria_RTT_2,44);
UVRIA_LAYOUT32(uvria_RTT_2,face,0x28);
UVRIA_JOGO(_Z13XGSBeginSceneP16CXGSRenderTarget) extern void uvria_XGSBeginScene(uvria_AlvoRTT_2 *);
UVRIA_JOGO(_Z11XGSEndScenev) extern void uvria_XGSEndScene(void);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,uint32_t,bool,bool,int);
UVRIA_JOGO(glGetIntegerv) extern void uvria_glGetIntegerv(uint32_t,int *);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glIsEnabled) extern uint8_t uvria_glIsEnabled(uint32_t);
UVRIA_JOGO(glReadPixels) extern void uvria_glReadPixels(int,int,int,int,uint32_t,uint32_t,void *);
UVRIA_JOGO(glGenerateMipmap) extern void uvria_glGenerateMipmap(uint32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN16CXGSRenderTargetC2Ev) extern uvria_AlvoRTT_2 *uvria_CXGSRenderTarget_cria(uvria_AlvoRTT_2 *);
UVRIA_JOGO(_ZN16CXGSRenderTargetD1Ev) extern uvria_AlvoRTT_2 *uvria_CXGSRenderTarget_destroi(uvria_AlvoRTT_2 *);
UVRIA_JOGO(_ZN16CXGSRenderTarget19ExtractColourBufferEv) extern uvria_TexturaRTT_2 *uvria_CXGSRenderTarget_ExtractColourBuffer(uvria_AlvoRTT_2 *);
UVRIA_JOGO(_ZN16CXGSRenderBufferC1Eiibi) extern uvria_RenderBufferRTT_2 *uvria_CXGSRenderBuffer_cria(uvria_RenderBufferRTT_2 *,int,int,bool,int);
UVRIA_JOGO(_ZN16CXGSRenderBuffer16GetTextureDirectEv) extern uvria_TexturaRTT_2 *uvria_CXGSRenderBuffer_GetTextureDirect(uvria_RenderBufferRTT_2 *);
UVRIA_JOGO(_ZN16CXGSRenderBuffer8GetWidthEv) extern int uvria_CXGSRenderBuffer_GetWidth(uvria_RenderBufferRTT_2 *);
UVRIA_JOGO(_ZN16CXGSRenderBuffer9GetHeightEv) extern int uvria_CXGSRenderBuffer_GetHeight(uvria_RenderBufferRTT_2 *);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_TexturaRTT_2 *uvria_CXGSTexture_cria_dimensoes(uvria_TexturaRTT_2 *,int,int,int,int,int,bool);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_TexturaRTT_2 *,int);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_TexturaRTT_2 *,int);
UVRIA_JOGO(_ZN11CXGSTexture12SetMinFilterE17EXGSTex_MinFilter) extern void uvria_CXGSTexture_SetMinFilter(uvria_TexturaRTT_2 *,int);
UVRIA_JOGO(_Z20GetMaxNumMips_IPhoneiii) extern int uvria_GetMaxNumMips_IPhone(int,int,int);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int,uvria_TexturaRTT_2 *);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z18XGS2D_SetMatLibMtli) extern void uvria_XGS2D_SetMatLibMtl(int);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_TexturaRTT_2 *,uint16_t);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float,float,float,float,uint32_t,float,float,float);
/* _ZN19CXGSRenderToTexture20BeginRenderToTextureEb @003a7fd8
*/
void uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_RTT_2 *este,bool limpar){
    uvria_XGSBeginScene(&este->base);
    if(limpar)uvria_XGSClear(true,0,true,false,0);
    uvria_glGetIntegerv(0xb46,&este->face);
    uvria_glFrontFace(este->face==0x900?0x901:0x900);
}
/* _ZN19CXGSRenderToTextureC2Eiiiji15EXGSRTTZBufMode @003a7ecc
*/
uvria_RTT_2 *uvria_CXGSRenderToTexture_cria(uvria_RTT_2 *este,int formato,int largura,int altura,uint32_t flags,int z,int modo){
    (void)flags;
    uvria_CXGSRenderTarget_cria(&este->base);
    este->tex_profundidade=NULL;
    uvria_RenderBufferRTT_2 *b=uvria_novo(sizeof(*b),0,0);
    este->base.cor=uvria_CXGSRenderBuffer_cria(b,largura,altura,false,formato);
    if(z<1)este->base.profundidade=NULL;
    else{
        b=uvria_novo(sizeof(*b),0,0);
        este->base.profundidade=uvria_CXGSRenderBuffer_cria(b,largura,altura,modo!=2,0x81a5);
        if(modo==2)este->tex_profundidade=uvria_CXGSRenderBuffer_GetTextureDirect(este->base.profundidade);
    }
    este->base.largura=largura;este->base.altura=altura;este->base.aspecto=0;
    este->textura=uvria_CXGSRenderBuffer_GetTextureDirect(este->base.cor);
    return este;
}
/* _ZN19CXGSRenderToTexture18EndRenderToTextureEbbb @003a8038
 * O new alterna dois tipos de tamanho diferente no primeiro pedido.
 * Prova oficial em duas passagens do mesmo corpo: ler=0, novo RenderBuffer
 * 800 casos/74,81%; ler=1, novo Textura, 800 casos/42,96%. A segunda
 * retira as dicas ret(glIsEnabled) e ret(ExtractColourBuffer) não usadas.
 * Interseção dos endereços não cobertos vazia (100% na união).
 * Os seis erros plantados na leitura/heap foram rejeitados no segundo
 * ensaio; Clang com alvo temporário sintético rejeita aspecto=1.
*/
uvria_TexturaRTT_2 *uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_RTT_2 *este,bool copiar,bool mips,bool ler){
    uvria_XGSEndScene();
    uvria_glFrontFace(este->face);
    if(!copiar)return este->textura;
    int largura=uvria_CXGSRenderBuffer_GetWidth(este->base.cor),altura=uvria_CXGSRenderBuffer_GetHeight(este->base.cor);
    uvria_TexturaRTT_2 *t;
    if(ler){
        t=uvria_novo(sizeof(*t),0,0);
        uvria_CXGSTexture_cria_dimensoes(t,largura,altura,!mips,3,0,false);
        uvria_glReadPixels(0,0,largura,altura,0x1908,0x1401,t->dados);
        t->estado=1;
        uvria_CXGSTexture_AddFlags(t,8);
        uvria_CXGSTexture_RebuildMipMaps(t,1);
    }else{
        uvria_AlvoRTT_2 alvo;
        uvria_CXGSRenderTarget_cria(&alvo);
        uvria_RenderBufferRTT_2 *b=uvria_novo(sizeof(*b),0,0);
        alvo.cor=uvria_CXGSRenderBuffer_cria(b,largura,altura,false,0x1401);
        alvo.largura=largura;alvo.altura=altura;alvo.aspecto=0;
        uvria_XGSBeginScene(&alvo);uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();
        uvria_XGS2D_SetMatLibMtl(-1);uvria_XGS2D_SetTexture(este->textura,0);
        uvria_glDisable(0xbe2);bool cull=uvria_glIsEnabled(0xb44)!=0;uvria_glDisable(0xb44);
        uvria_XGS2D_DrawTexturedRect(0,0,(float)largura,(float)altura,UINT32_MAX,0,-999999.0f,-999999.0f);
        uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();uvria_glEnable(0xbe2);
        if(cull)uvria_glEnable(0xb44);
        uvria_XGSEndScene();
        t=uvria_CXGSRenderTarget_ExtractColourBuffer(&alvo);
        if(mips){
            uvria_XGSSetTexture(0,t);
            uvria_glGenerateMipmap(0xde1);
            t->mipmaps=uvria_GetMaxNumMips_IPhone(t->largura,t->altura,t->formato);
            uvria_CXGSTexture_SetMinFilter(t,4);
        }
        uvria_CXGSRenderTarget_destroi(&alvo);
    }
    return t;
}
