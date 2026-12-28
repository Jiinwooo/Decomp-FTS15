/* Linha de dois vértices no renderizador 3D. */
#include "uvria_pontos.h"
typedef struct {float x,y,z,w;} uvria_CorLinha_2;
typedef struct {uvria_CXGSVector32 v[2];} uvria_SegmentoLinha_2;
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_CorLinha_2 uvria_g_vMaterialAmbient;
UVRIA_JOGO(g_iXGS3DVertexShaderIndex) extern int uvria_g_iXGS3DVertexShaderIndex;
UVRIA_JOGO(g_iXGS3DPixelShaderIndex) extern int uvria_g_iXGS3DPixelShaderIndex;
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t,uint32_t);
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_CorLinha_2 *,unsigned);
UVRIA_JOGO(_Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii) extern void uvria_XGSGraphics_DrawVolatileArray(int,int,int,void *,int,const uvria_SegmentoLinha_2 *,int,int);
/* _Z16XGS3D_RenderLineRK12CXGSVector32S1_j @00376c40
*/
void uvria_XGS3D_RenderLine(const uvria_CXGSVector32 *a,const uvria_CXGSVector32 *b,uint32_t cor){
    uvria_CorLinha_2 c={(float)((cor>>16)&255u)/255.0f,(float)((cor>>8)&255u)/255.0f,(float)(cor&255u)/255.0f,(float)(cor>>24)/255.0f};
    uvria_SegmentoLinha_2 segmento={{*a,*b}};
    uvria_glEnable(0xbe2);uvria_glBlendFunc(0x302,0x303);
    uvria_XGSMatrix_SetWorldMatrix(&uvria_XGSInternalIdentity);
    uvria_XGSSetVertexShader(uvria_g_iXGS3DVertexShaderIndex,4);
    uvria_XGSSetPixelShader(uvria_g_iXGS3DPixelShaderIndex);
    uvria_XGSSetShaderConstant(0x19,&c,1);
    uvria_g_vMaterialAmbient.x=c.x;uvria_g_vMaterialAmbient.y=c.y;uvria_g_vMaterialAmbient.z=c.z;
    uvria_XGSSetShaderConstant(0x18,&uvria_g_vMaterialAmbient,1);
    uvria_XGSSetShaderConstant(0x1a,&c,1);
    uvria_XGSGraphics_DrawVolatileArray(1,1,2,NULL,2,&segmento,12,2);
}
