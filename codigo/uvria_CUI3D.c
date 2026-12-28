/* Modelos tridimensionais exibidos nos menus do jogo. */
#include "uvria_CUI3D.h"
UVRIA_JOGO(_ZN5CUI3D22m_iModelRTTTextureHashE) extern int32_t uvria_CUI3D_hash_textura;
UVRIA_JOGO(_ZN5CUI3D9m_pRTTRTTE) extern uvria_AlvoUI3D *uvria_CUI3D_alvo;
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(uvria_AlvoUI3D *alvo);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int32_t unidade,uvria_CXGSTexture *textura);
/* _ZN5CUI3D14MaterialLoadCBEtP12CXGSMaterialPv @0036d87c */
uint16_t uvria_CUI3D_MaterialLoadCB(uint16_t indice,uvria_MaterialUI3D *material,void *dados)
{(void)material;(void)dados;return indice;}
/* _ZN5CUI3D13RTTMaterialCBEtP12CXGSMaterialPv @0036ec68
*/
int32_t uvria_CUI3D_RTTMaterialCB(uint16_t indice,uvria_MaterialUI3D *material,void *dados)
{
    (void)indice;(void)dados;
    if(material->hash_textura!=uvria_CUI3D_hash_textura)return -1;
    uvria_XGSSetTexture(0,uvria_CXGSRenderToTexture_GetTexture(uvria_CUI3D_alvo));return -17;
}
UVRIA_JOGO(_ZN5CUI3D8m_pModelE) extern uvria_ModeloUI3D *uvria_CUI3D_modelos[65];
UVRIA_JOGO(_ZN5CUI3D11m_pModelBoxE) extern uvria_ModeloUI3D *uvria_CUI3D_caixa;
UVRIA_JOGO(_ZN5CUI3D13m_pVertexListE) extern uvria_CXGSVertexList *uvria_CUI3D_vertices;
UVRIA_JOGO(_ZN5CUI3D11m_pModelRTTE) extern uvria_ModeloUI3D *uvria_CUI3D_modelo_alvo;
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(uvria_ModeloUI3D *modelo);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(uvria_AlvoUI3D *alvo);
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_CorUI3D uvria_g_vMaterialAmbient;
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual,const uvria_CorUI3D *vetor,uint32_t total);
static void liberar_modelo(uvria_ModeloUI3D **local)
{
    if(*local)uvria_CModelManager_FreeModel(*local);
    *local=NULL;
}
/* _ZN5CUI3D8ShutdownEv @0036daac
*/
void uvria_CUI3D_Shutdown(void)
{
    for(unsigned i=0; i < 65; ++i)liberar_modelo(&uvria_CUI3D_modelos[i]);
    liberar_modelo(&uvria_CUI3D_caixa);
    if(uvria_CUI3D_vertices){
        uvria_CUI3D_vertices->vt->destroi_e_apaga(uvria_CUI3D_vertices);uvria_CUI3D_vertices=NULL;
    }
    liberar_modelo(&uvria_CUI3D_modelo_alvo);
    if(uvria_CUI3D_alvo)uvria_CResourceManager_DeleteRenderToTexture(uvria_CUI3D_alvo);
    uvria_CUI3D_alvo=NULL;
}
static float canal(unsigned tom,unsigned ganho){return (float)((tom*ganho)/255u)/255.0f;}
/* _ZN5CUI3D10MaterialCBEtP12CXGSMaterialPv @0036eb00
*/
int32_t uvria_CUI3D_MaterialCB(uint16_t indice,uvria_MaterialUI3D *material,const uvria_TonalidadeUI3D *dados)
{
    (void)indice;(void)material;
    uint32_t c=dados->cor;
    unsigned r=(c>>16)&255,g=(c>>8)&255,b=c&255;
    uvria_CorUI3D difusa={canal(r,144),canal(g,144),canal(b,144),1.0f};
    const float cinza=64.0f/255.0f;
    const uvria_CorUI3D brilho={cinza,cinza,cinza,1.0f};
    uvria_XGSSetShaderConstant(25,&difusa,1);
    uvria_g_vMaterialAmbient.vermelho=canal(r,64);uvria_g_vMaterialAmbient.verde=canal(g,64);uvria_g_vMaterialAmbient.azul=canal(b,64);
    uvria_XGSSetShaderConstant(24,&uvria_g_vMaterialAmbient,1);uvria_XGSSetShaderConstant(26,&brilho,1);
    return -8;
}
