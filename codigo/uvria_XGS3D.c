/* Inicialização da renderização 3D, três luzes e buffers por trabalhador. */
#include "uvria_fts15_tipos.h"
typedef struct {
    float parametros[15],intensidade,nao_alterado[3],inicio_cone,angulo,escala,queda,reserva;
} uvria_LuzXGS3D;
UVRIA_TAMANHO_FIXO(uvria_LuzXGS3D,96);
UVRIA_LAYOUT_FIXO(uvria_LuzXGS3D,nao_alterado,64);
UVRIA_JOGO(g_iXGSGlobalPhysiqueBufferSize) extern int uvria_g_iXGSGlobalPhysiqueBufferSize;
UVRIA_JOGO(g_iMaxPhysiqueThreads) extern int uvria_g_iMaxPhysiqueThreads;
UVRIA_JOGO(g_pXGSGlobalPhysiqueBufferFVF) extern void *uvria_g_pXGSGlobalPhysiqueBufferFVF[6];
UVRIA_JOGO(g_iXGS3DPixelShaderIndex) extern int uvria_g_iXGS3DPixelShaderIndex;
UVRIA_JOGO(g_iXGS3DVertexShaderIndex) extern int uvria_g_iXGS3DVertexShaderIndex;
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern unsigned uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(_ZN12CXGSLighting17ms_uEnabledLightsE) extern unsigned uvria_CXGSLighting_ms_uEnabledLights;
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_LuzXGS3D uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_Z14XGSInitShadersv) extern void uvria_XGSInitShaders(void);
UVRIA_JOGO(_Z14XGSFreeShadersv) extern void uvria_XGSFreeShaders(void);
UVRIA_JOGO(_Z22XGSCreateShaderFromFVFj) extern int uvria_XGSCreateShaderFromFVF(unsigned);
UVRIA_JOGO(_ZN10CXGSCamera10InitialiseEv) extern void uvria_CXGSCamera_Initialise(void);
UVRIA_JOGO(_ZN10CXGSCamera8ShutdownEv) extern void uvria_CXGSCamera_Shutdown(void);
UVRIA_JOGO(_ZN12CXGSLighting6EnableEv) extern void uvria_CXGSLighting_Enable(void);
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEj) extern void uvria_CXGSLighting_Disable_luz(unsigned);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEv) extern void uvria_CXGSLighting_Disable(void);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);

/* _Z13XGS3D_Cleanupv @00376a14 */
void uvria_XGS3D_Cleanup(void)
{
    uvria_XGSFreeShaders();uvria_g_iXGSGlobalPhysiqueBufferSize=0;uvria_CXGSCamera_Shutdown();
}

/* _Z27XGS3D_SetPhysiqueMaxThreadsi @00376b48 */
int uvria_XGS3D_SetPhysiqueMaxThreads(int quantidade){return quantidade;}

/* _Z30XGS3D_SetPhysiqueBufferMinSizeib @00376b4c
*/
void uvria_XGS3D_SetPhysiqueBufferMinSize(int bytes,bool imediato)
{
    (void)imediato;
    if(bytes<=uvria_g_iXGSGlobalPhysiqueBufferSize)return;
    uvria_g_iXGSGlobalPhysiqueBufferSize=bytes;
    for(int i=0;i<uvria_g_iMaxPhysiqueThreads;i++)
        if(uvria_g_pXGSGlobalPhysiqueBufferFVF[i])uvria_apaga_vetor(uvria_g_pXGSGlobalPhysiqueBufferFVF[i]);
    for(int i=0;i<uvria_g_iMaxPhysiqueThreads;i++)
        uvria_g_pXGSGlobalPhysiqueBufferFVF[i]=uvria_novo_vetor(bytes<0?UINT32_MAX:(uint32_t)bytes,0,32);
}

/* _Z16XGS3D_Initializev @0037681c */
void uvria_XGS3D_Initialize(void)
{
    uvria_XGSInitShaders();uvria_CXGSCamera_Initialise();
    int programa=uvria_XGSCreateShaderFromFVF(1);
    uvria_g_iXGS3DVertexShaderIndex=programa;uvria_g_iXGS3DPixelShaderIndex=programa;
    uvria_CXGSLighting_Enable();
    for(unsigned i=0;i<3;i++){
        uvria_CXGSLighting_ms_uEnabledLights|=1u<<i;
        uvria_LuzXGS3D *l=&uvria_CXGSLighting_ms_tLights[i];
        __builtin_memset(l->parametros,0,sizeof l->parametros);l->intensidade=1.0f;
        l->inicio_cone=0;l->angulo=0x1.921fb6p1f;l->escala=1.0f;l->queda=0;l->reserva=0;
    }
    uvria_CXGSLighting_ms_uDirtyLights|=7u;uvria_CXGSLighting_Flush();
    for(unsigned i=0;i<3;i++)uvria_CXGSLighting_Disable_luz(i);
    uvria_CXGSLighting_Disable();uvria_CXGSLighting_Flush();
}
