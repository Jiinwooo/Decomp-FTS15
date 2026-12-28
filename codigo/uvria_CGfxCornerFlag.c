#include "uvria_CXGSTexture.h"
#include "uvria_CXGSModel.h"
UVRIA_JOGO(_ZN14CGfxCornerFlag10m_pFlagTexE) extern uvria_CXGSTexture *uvria_textura_bandeira;
UVRIA_JOGO(_ZN14CGfxCornerFlag9ms_pModelE) extern uvria_CXGSModel *uvria_CGfxCornerFlag_ms_pModel;
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);

/* _ZN14CGfxCornerFlag20CornerFlagMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv @0015cbec */
void uvria_CGfxCornerFlag_CornerFlagMaterialCB(const void *lib,int indice,uvria_CXGSTexture **textura,void *contexto)
{
    (void)lib; (void)indice; (void)contexto; *textura=uvria_textura_bandeira;
}

/* _ZN14CGfxCornerFlag8ShutdownEv @0015cdd0 */
void uvria_CGfxCornerFlag_Shutdown(void)
{
    if(uvria_textura_bandeira){uvria_apaga(uvria_CXGSTexture_destroi(uvria_textura_bandeira)); uvria_textura_bandeira=NULL;}
    if(uvria_CGfxCornerFlag_ms_pModel){uvria_CModelManager_FreeModel(uvria_CGfxCornerFlag_ms_pModel); uvria_CGfxCornerFlag_ms_pModel=NULL;}
}


