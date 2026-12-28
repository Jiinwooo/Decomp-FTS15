/* Desenho por página de textura, com material temporário por grupo. */
#include "uvria_CXGSTexture.h"
typedef struct {
    const void *const *vt;uvria_letra **extras;int total_extras,total;
    uint32_t desconhecido_10,desconhecido_14;float altura;
    int (**comparadores)(uvria_letra,uvria_letra);
    int espaco,entrelinhas;uint8_t desconhecido_28[2];bool calcula_offset;uint8_t desconhecido_2b;
    int total_texturas;uvria_CXGSTexture **texturas;void *glifos;
} uvria_FonteBuffer_2;
typedef struct { int32_t inicio,quantidade,material; } uvria_GrupoFonte_2;
typedef struct { float x,y;uint32_t cor;float u,v; } uvria_VertFonte_2;
UVRIA_TAMANHO_FIXO(uvria_VertFonte_2,20);
typedef struct {
    const void *const *vt;uvria_FonteBuffer_2 *fonte;
    int total_glifos,total_grupos;uvria_GrupoFonte_2 *grupos;uvria_VertFonte_2 *vertices;
} uvria_BufferFonte_2;
UVRIA_LAYOUT32(uvria_FonteBuffer_2,texturas,0x30);
UVRIA_LAYOUT32(uvria_BufferFonte_2,grupos,0x10);
UVRIA_TAMANHO32(uvria_BufferFonte_2,0x18);
UVRIA_JOGO(XGS2D_iMatLib) extern int uvria_XGS2D_iMatLib;
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z18XGS2D_SetMatLibMtli) extern void uvria_XGS2D_SetMatLibMtl(int);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *,uint16_t);
UVRIA_JOGO(_Z26XGS2D_DrawTexturedVertListP19CXGS2D_TexturedVerti) extern void uvria_XGS2D_DrawTexturedVertList(uvria_VertFonte_2 *,int);
static void material_fonte(int material){
    uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();uvria_XGS2D_SetMatLibMtl(material);
}

void uvria_CXGSFontBuffer2D_PrintBuffer(uvria_BufferFonte_2 *este){
    if(!este->total_glifos)return;
    int inicial=uvria_XGS2D_iMatLib,atual=inicial;
    uvria_XGS2D_BeginScene();
    uvria_GrupoFonte_2 *grupo=este->grupos;
    for(int i=0;i<este->total_grupos;i++,grupo++){
        if(!grupo->quantidade)continue;
        int m=grupo->material==-1?inicial:grupo->material;
        if(m!=atual){
            if(uvria_XGS2D_iMatLib!=m)material_fonte(m);
            atual=m;
        }
        uvria_XGS2D_SetTexture(este->fonte->texturas[i],0);
        uvria_XGS2D_DrawTexturedVertList(este->vertices+grupo->inicio,(int32_t)((uint32_t)grupo->quantidade*6));
    }
    uvria_XGS2D_EndScene();
    if(inicial!=atual&&uvria_XGS2D_iMatLib!=inicial)material_fonte(inicial);
}
