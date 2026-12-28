/* Fonte 2D: liberação de glifos/texturas e offset dependente da escala. */
#include "uvria_CXGSTexture.h"
#include "uvria_fts15_libc.h"
typedef struct {
    const void *const *vt;uvria_letra **extras;int total_extras,total;
    uint32_t desconhecido_10,desconhecido_14;float altura;
    int (**comparadores)(uvria_letra,uvria_letra);
    int espaco,entrelinhas;uint8_t desconhecido_28[2];bool calcula_offset;uint8_t desconhecido_2b;
    int total_texturas;uvria_CXGSTexture **texturas;void *glifos;
} uvria_Fonte2D_2;
typedef struct { uint8_t desconhecido_00[16 + UVRIA_PONTEIROS(1)];float escala_x,escala_y; } uvria_Texto2D_2;
typedef struct { void *cor,*profundidade;int x,y,largura,altura;float aspecto;uint32_t framebuffer; } uvria_AlvoFonte2D_2;
UVRIA_LAYOUT32(uvria_Fonte2D_2,calcula_offset,0x2a);
UVRIA_LAYOUT32(uvria_Fonte2D_2,texturas,0x30);
UVRIA_TAMANHO32(uvria_Fonte2D_2,0x38);
UVRIA_JOGO(_ZTV10CXGSFont2D) extern const void *const uvria_vt_CXGSFont2D[];
UVRIA_JOGO(_ZN12CXGSFontBaseD1Ev) extern uvria_Fonte2D_2 *uvria_CXGSFontBase_destroi(uvria_Fonte2D_2 *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZN16CXGSRenderTarget17ms_pCurrentTargetE) extern uvria_AlvoFonte2D_2 *uvria_CXGSRenderTarget_ms_pCurrentTarget;
UVRIA_JOGO(_ZN10CXGSCamera16GetOrthoSettingsERfS0_S0_S0_) extern bool uvria_CXGSCamera_GetOrthoSettings(float *topo,float *fundo,float *esquerda,float *direita);
UVRIA_JOGO(_Z26XGSGraphics_GetScreenWidthv) extern int uvria_XGSGraphics_GetScreenWidth(void);
UVRIA_JOGO(_Z27XGSGraphics_GetScreenHeightv) extern int uvria_XGSGraphics_GetScreenHeight(void);
/* _ZN10CXGSFont2DD2Ev @003960a8
*/
uvria_Fonte2D_2 *uvria_CXGSFont2D_destroi(uvria_Fonte2D_2 *este){
    este->vt=uvria_vt_CXGSFont2D+2;
    if(este->total_extras>0){
        for(int i=0;i<este->total_extras;i++)if(este->extras[i])uvria_apaga_vetor(este->extras[i]);
        if(este->extras)uvria_apaga_vetor(este->extras);
    }
    if(este->glifos)uvria_apaga_vetor(este->glifos);
    for(int i=0;i<este->total_texturas;i++){
        uvria_CXGSTexture *t=este->texturas[i];
        if(t){uvria_CXGSTexture_destroi(t);uvria_apaga(t);}
    }
    if(este->texturas)uvria_apaga_vetor(este->texturas);
    uvria_CXGSFontBase_destroi(este);
    return este;
}
/* _ZNK10CXGSFont2D11CalcUOffsetEPK10TXGSString @003964a8
 * n<0 após sqrt+0.5 é impossível (NaN converte a zero); n=0
 * também retorna -100. Mutação 2147483648.0f->2147483648.5f
 * arredonda para o mesmo float. Duas provas de 200 casos cada:
 * viewport e ortho unitários, escala (100.497^2)/4000 e (201^2)/4000;
 * rejeitam fator 4000.5 e clamp no 101 respectivamente.
*/
float uvria_CXGSFont2D_CalcUOffset(const uvria_Fonte2D_2 *este,const uvria_Texto2D_2 *texto){
    if(!este->calcula_offset)return 0.0f;
    float escala=(texto->escala_x+texto->escala_y)*0.5f;
    float topo,fundo,esquerda,direita;
    uvria_CXGSCamera_GetOrthoSettings(&topo,&fundo,&esquerda,&direita);
    int largura,altura;
    if(uvria_CXGSRenderTarget_ms_pCurrentTarget){
        largura=uvria_CXGSRenderTarget_ms_pCurrentTarget->largura;
        altura=uvria_CXGSRenderTarget_ms_pCurrentTarget->altura;
    }else{
        largura=uvria_XGSGraphics_GetScreenWidth();altura=uvria_XGSGraphics_GetScreenHeight();
    }
    float pixels=((float)largura/__builtin_fabsf(direita-esquerda)+(float)altura/__builtin_fabsf(topo-fundo))*0.5f;
    float valor=sqrtf((escala*pixels)*4000.0f)+0.5f;
    /* Conversão VCVT.S32 da original: satura infinito e zera NaN. */
    int32_t n=valor!=valor?0:valor>=2147483648.0f?INT32_MAX:valor<=-2147483648.0f?INT32_MIN:(int32_t)valor;
    if(n<0)return -100.0f;
    n-=100;
    return n>100?100.0f:(float)n;
}
