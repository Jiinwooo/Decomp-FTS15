#include "uvria_CFEKitSelector_2.h"
#include "uvria_CXGSTextureManager.h"
typedef struct {uvria_EntradaTextura *entradas;int32_t desconhecido_4,limite;} uvria_GestorKit_2;
UVRIA_LAYOUT32(uvria_GestorKit_2,limite,8);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorKit_2 *uvria_XGS_pTex;
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN13CGfxCharacter21s_iKitSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iKitSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter19s_iKitNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iKitNormalTexture;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *,int32_t,bool);
UVRIA_JOGO(_ZN21CXGSBatchModelManager10SetTextureEiiP11CXGSTexture) extern void uvria_CXGSBatchModelManager_SetTexture(void *,int32_t,int32_t,uvria_CXGSTexture *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager8AddModelEP9CXGSModelP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_AddModel(void *,void *,const uvria_CXGSMatrix32 *,void *);
static uvria_CXGSTexture *textura_kit(int32_t id)
{
    if(id<0||id>=uvria_XGS_pTex->limite) return NULL;
    return uvria_XGS_pTex->entradas[id].textura;
}
/* _ZN14CFEKitSelector9RenderKitEiif @001eee94
*/
void uvria_CFEKitSelector_RenderKit(uvria_KitSelector_2 *este,int32_t lado,int32_t kit,float deslocamento)
{
    int32_t i=(lado==0?0:2)+(este->kits[lado]!=kit);
    int32_t id=este->texturas[i];
    uvria_CXGSMatrix32 m=uvria_matriz_identidade;
    if(deslocamento!=0.0f) {
        m.m[3][0]=(lado==0?deslocamento:-deslocamento)/3.0f;
        m.m[3][2]=deslocamento;
    }
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch,1,0,textura_kit(uvria_CGfxCharacter_s_iKitSpecularTexture));
    uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch,1,1,textura_kit(uvria_CGfxCharacter_s_iKitNormalTexture));
    uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch,1,2,textura_kit(id));
    uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch,2,0,textura_kit(id));
    uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch,2,1,textura_kit(uvria_CGfxCharacter_s_iKitSpecularTexture));
    uvria_CXGSBatchModelManager_AddModel(uvria_GFXPLAYER_pBatch,este->modelo,&m,NULL);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch,-1,true);
}

UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t,float);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(cosf) extern float uvria_cosf(float);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_ZN8CXGSTime14s_uFrameNumberE) extern uint32_t uvria_CXGSTime_s_uFrameNumber;
UVRIA_JOGO(_ZN14CFEKitSelector22UpdateKitTextureRenderEibb) extern void uvria_CFEKitSelector_UpdateKitTextureRender(uvria_KitSelector_2 *,int32_t,bool,bool);
static bool toque_kit(uvria_CFEComponent *p,float x,float y)
{
    if(x<uvria_CFEComponent_GetDrawRect(p).x) return false;
    float inicio=uvria_CFEComponent_GetDrawRect(p).x;
    float fim=inicio+uvria_CFEComponent_GetDrawRect(p).largura;
    if(x>fim) return false;
    if(y<uvria_CFEComponent_GetDrawRect(p).y) return false;
    inicio=uvria_CFEComponent_GetDrawRect(p).y;
    fim=inicio+uvria_CFEComponent_GetDrawRect(p).altura;
    return y<=fim;
}
/* _ZN14CFEKitSelector7ProcessEv @001ef2f8
*/
bool uvria_CFEKitSelector_Process(uvria_KitSelector_2 *este)
{
    (void)uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if(!uvria_CFEComponent_IsOnScreen(&este->peca)||uvria_CFEComponent_IsScrolling(&este->peca)) return false;
    if(uvria_CFETouchPointer_PressDown()) {
        float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
        for(int32_t i=0;i<2;++i) {
            if((!uvria_XNET_bAreLinked||uvria_XNET_iLinkNumber==i)&&toque_kit(este->botoes[i],x,y)) {
                este->kits[i]=este->kits[i]==0;este->mescla[i]=12-este->mescla[i];
                uvria_SNDFE_PlaySFX(1,1.0f);
                return true;
            }
        }
    }
    float v=uvria_cosf((float)uvria_SYSCORE_GetTick()*0.0009765625f);
    este->angulo_luz=uvria_XMATH_InterpolateClampFloat(v,-1.0f,1.0f,3.141592741f,0x1.41b2f8p+2f);
    uint32_t quadro=uvria_CXGSTime_s_uFrameNumber,anterior=(uint32_t)este->selecao;
    if(quadro!=anterior) {
        if(este->mescla[0]) --este->mescla[0];
        if(anterior==UINT32_MAX||!(anterior&1u)) (void)uvria_CFEKitSelector_UpdateKitTextureRender(este,0,false,false);
        if(este->mescla[1]) --este->mescla[1];
        if(((uint32_t)este->selecao)&1u) (void)uvria_CFEKitSelector_UpdateKitTextureRender(este,1,false,false);
        este->selecao=(int32_t)quadro;
    }
    return false;
}
