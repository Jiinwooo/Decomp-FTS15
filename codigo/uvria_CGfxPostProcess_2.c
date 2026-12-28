/* Pós-processamento: alvos, filtros de desfoque e composição. */
#include "uvria_fts15_tipos.h"
typedef struct {
    void *cor,*profundidade; uint32_t aux8,auxc;
    int largura,altura; uint32_t estado,framebuffer;
    void *textura_cor,*textura_profundidade;
} uvria_AlvoPost_2;
typedef struct {
    uvria_AlvoPost_2 *rtt; void *textura; int largura,altura; bool externo; uint8_t desconhecido_11[3];
} uvria_PassePost_2;
typedef struct {
    float escala_x,escala_y;
    bool profundidade_main,bloom; uint8_t desconhecido_a[2];
    float passo_bloom;
    uint8_t desconhecido_10[4];
    bool foco; uint8_t desconhecido_15[11];
    float passo_foco; bool nevoa; uint8_t desconhecido_25[3];
    uvria_PassePost_2 principal,linear,dof_a,dof_b,bloom_a,bloom_b;
    int material_profundidade,material_debug;
    float perto,longe;
    int mat_blur,mat_dof,mat_brilho,mat_bloom,mat_dof_bloom,mat_fog;
    float bloom_ganho,bloom_limiar;
    bool habilita_foco; uint8_t desconhecido_d1[3];
    float foco_inicio,foco_fim,foco_intensidade;
    bool habilita_nevoa; uint8_t desconhecido_e1[3];
    float nevoa_inicio,nevoa_fim,nevoa_densidade;
    uint32_t nevoa_cor;
    float constantes[3][4]; void *texturas[4];
} uvria_Post_2;
UVRIA_LAYOUT32(uvria_AlvoPost_2,textura_profundidade,0x24);
UVRIA_TAMANHO32(uvria_PassePost_2,0x14);
UVRIA_LAYOUT32(uvria_Post_2,principal,0x28);
UVRIA_LAYOUT32(uvria_Post_2,bloom_b,0x8c);
UVRIA_LAYOUT32(uvria_Post_2,material_profundidade,0xa0);
UVRIA_LAYOUT32(uvria_Post_2,bloom_ganho,0xc8);
UVRIA_LAYOUT32(uvria_Post_2,constantes,0xf4);
UVRIA_LAYOUT32(uvria_Post_2,texturas,0x124);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *);
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *,uint16_t);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern void *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z18FTS2D_SetBlendCopyv) extern void uvria_FTS2D_SetBlendCopy(void);
UVRIA_JOGO(_Z17FTS2D_SetBlendMati) extern void uvria_FTS2D_SetBlendMat(int);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP11CXGSTextureffff) extern void uvria_FTS2D_DrawTexScale(void *,float,float,float,float);
typedef void (*uvria_SamplerPost_2)(const void *,int,void **,void *);
typedef void (*uvria_ConstPost_2)(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN15CGfxPostProcess17ConstantCB_StaticEPK12CXGSMatLibIDS2_R15CShaderRegisterPv) extern void uvria_CGfxPostProcess_ConstantCB_Static(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN15CGfxPostProcess16SamplerCB_StaticEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxPostProcess_SamplerCB_Static(const void *,int,void **,void *);
UVRIA_JOGO(_ZN15CGfxPostProcess23LinearDepthMatCB_StaticEtP12CXGSMaterialPv) extern uint16_t uvria_CGfxPostProcess_LinearDepthMatCB_Static(uint16_t,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_SamplerPost_2,uvria_ConstPost_2,void *,void *);
UVRIA_JOGO(_ZN19CXGSMaterialManager25SetMaterialSwitchCallbackEPFttP12CXGSMaterialPvES2_) extern void uvria_CXGSMaterialManager_SetMaterialSwitchCallback(void *,uint16_t (*)(uint16_t,void *,void *),void *);
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float,float);
UVRIA_JOGO(_Z26GFXCAMERA_OverrideViewportbii) extern void uvria_GFXCAMERA_OverrideViewport(bool,int,int);
UVRIA_JOGO(_Z26GFXRENDER_RenderDepthScenev) extern void uvria_GFXRENDER_RenderDepthScene(void);
UVRIA_JOGO(_Z25GFXRENDER_RenderMainScenev) extern void uvria_GFXRENDER_RenderMainScene(void);
UVRIA_JOGO(_ZN10CXGSCamera11GetViewportERiS0_) extern void uvria_CXGSCamera_GetViewport(int *largura,int *altura);
UVRIA_JOGO(_ZN10CXGSCamera19GetNearAndFarPlanesERfS0_) extern void uvria_CXGSCamera_GetNearAndFarPlanes(float *perto,float *longe);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,unsigned,bool,bool,int);
UVRIA_JOGO(_ZN8CContext12Begin2DSceneEv) extern void uvria_CContext_Begin2DScene(void);
UVRIA_JOGO(_ZN8CContext10End2DSceneEv) extern void uvria_CContext_End2DScene(void);
void uvria_CGfxPostProcess_RenderScene(uvria_Post_2 *);

/* _ZN15CGfxPostProcessD1Ev @00189118
*/
uvria_Post_2 *uvria_CGfxPostProcess_destroi(uvria_Post_2 *este)
{
    uvria_PassePost_2 *p[]={&este->principal,&este->linear,&este->dof_a,&este->dof_b,&este->bloom_a,&este->bloom_b};
    for(int i=0;i<6;i++)if(p[i]->rtt&&!p[i]->externo)uvria_CResourceManager_DeleteRenderToTexture(p[i]->rtt);
    if(este->material_profundidade!=-1){
        uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL,(uint16_t)este->material_profundidade);
        este->material_profundidade=-1;
    }
    return este;
}
static void constante_post(uvria_Post_2 *este,float a,float b,float c,float d)
{
    este->constantes[0][0]=a;este->constantes[0][1]=b;este->constantes[0][2]=c;este->constantes[0][3]=d;
}
static void passe_post(uvria_PassePost_2 *p,void *origem,int mat,bool copia)
{
    uvria_CXGSRenderToTexture_BeginRenderToTexture(p->rtt,true);
    uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();
    if(copia)uvria_FTS2D_SetBlendCopy();else uvria_FTS2D_SetBlendMat(mat);
    uvria_FTS2D_DrawTexScale(origem,0,0,(float)p->largura,(float)p->altura);
    uvria_FTS2D_SetBlendModulate();uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();
    p->textura=uvria_CXGSRenderToTexture_EndRenderToTexture(p->rtt,false,false,false);
}
static void limpa_post(void){uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);}
/* _ZN15CGfxPostProcess17PreRender_DOFBlurEv @0018950c
 * Dublê nativo verificou constantes durante cada passe; os três mutantes
 * de zero por um no primeiro registrador horizontal foram reprovados.
 * O argumento mat=0 do passe de cópia não é lido (mutante equivalente). */
void uvria_CGfxPostProcess_PreRender_DOFBlur(uvria_Post_2 *este)
{
    passe_post(&este->dof_a,este->principal.textura,0,true);
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
    constante_post(este,este->passo_foco,0,0,0);
    passe_post(&este->dof_b,este->dof_a.textura,este->mat_blur,false);
    constante_post(este,0,este->passo_foco,0,0);
    passe_post(&este->dof_a,este->dof_b.textura,este->mat_blur,false);
    limpa_post();
}
/* _ZN15CGfxPostProcess19PreRender_BloomBlurEv @001896bc */
void uvria_CGfxPostProcess_PreRender_BloomBlur(uvria_Post_2 *este)
{
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
    constante_post(este,-(este->bloom_limiar*este->bloom_ganho),0,0,este->bloom_ganho);
    passe_post(&este->bloom_a,este->principal.textura,este->mat_brilho,false);
    constante_post(este,este->passo_bloom,0,0,0);
    passe_post(&este->bloom_b,este->bloom_a.textura,este->mat_blur,false);
    constante_post(este,0,este->passo_bloom,0,0);
    passe_post(&este->bloom_a,este->bloom_b.textura,este->mat_blur,false);
    limpa_post();
}
/* _ZN15CGfxPostProcess21PreRender_LinearDepthEv @0018934c */
void uvria_CGfxPostProcess_PreRender_LinearDepth(uvria_Post_2 *este)
{
    uvria_CXGSRenderToTexture_BeginRenderToTexture(este->linear.rtt,true);
    uvria_GFXCAMERA_ApplyIngameSettings(-1.0f,-1.0f);
    float d=este->longe-este->perto;
    constante_post(este,-1.0f/d,1.0f-este->perto/d,0,0);
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
    uvria_CXGSMaterialManager_SetMaterialSwitchCallback(uvria_XGS_pMtlL,uvria_CGfxPostProcess_LinearDepthMatCB_Static,este);
    uvria_GFXRENDER_RenderDepthScene();
    uvria_CXGSMaterialManager_SetMaterialSwitchCallback(uvria_XGS_pMtlL,NULL,NULL);
    este->linear.textura=uvria_CXGSRenderToTexture_EndRenderToTexture(este->linear.rtt,false,false,false);
    limpa_post();
}
static void *profundidade_post(uvria_Post_2 *este)
{
    return este->profundidade_main?este->principal.rtt->textura_profundidade:este->linear.textura;
}
/* _ZN15CGfxPostProcess11RenderSceneEv @00189af8
*/
void uvria_CGfxPostProcess_RenderScene(uvria_Post_2 *este)
{
    uvria_GFXRENDER_RenderMainScene();
    if(!(este->nevoa&&este->habilita_nevoa))return;
    void *z=profundidade_post(este);
    float d=este->longe-este->perto, q=este->longe/este->perto;
    float f=d*(este->nevoa_densidade/(este->nevoa_fim-este->nevoa_inicio));
    este->constantes[0][0]=f;
    este->constantes[0][1]=-(f*((este->nevoa_inicio-este->perto)/d));
    este->constantes[0][2]=este->nevoa_densidade;
    uint32_t cor=este->nevoa_cor;
    este->constantes[1][0]=(float)((cor>>16)&255)/255.0f;
    este->constantes[1][1]=(float)((cor>>8)&255)/255.0f;
    este->constantes[1][2]=(float)(cor&255)/255.0f;
    este->constantes[2][0]=1.0f-q;este->constantes[2][1]=q;
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
    uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();
    int largura,altura;
    uvria_CXGSCamera_GetViewport(&largura,&altura);
    uvria_FTS2D_SetBlendMat(este->mat_fog);
    uvria_FTS2D_DrawTexScale(z,0,0,(float)largura,(float)altura);
    uvria_FTS2D_SetBlendModulate();uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();
}
/* _ZN15CGfxPostProcess19PreRender_MainSceneEv @00189434
*/
void uvria_CGfxPostProcess_PreRender_MainScene(uvria_Post_2 *este)
{
    if(!este->principal.rtt)return;
    uvria_CXGSRenderToTexture_BeginRenderToTexture(este->principal.rtt,false);
    float w=(float)este->principal.largura,h=(float)este->principal.altura;
    uvria_GFXCAMERA_OverrideViewport(true,(int)((((w*uvria_CContext_s_fViewportWidth)/uvria_CContext_s_fViewportHeight)*h)/w),este->principal.altura);
    uvria_XGSClear(true,0xff000000u,true,true,0);
    uvria_CGfxPostProcess_RenderScene(este);
    este->principal.textura=uvria_CXGSRenderToTexture_EndRenderToTexture(este->principal.rtt,false,false,false);
    uvria_GFXCAMERA_OverrideViewport(false,0,0);
}
/* _ZN15CGfxPostProcess6RenderEv @00189890
*/
void uvria_CGfxPostProcess_Render(uvria_Post_2 *este)
{
    bool bloom=este->bloom&&este->bloom_ganho>0;
    if(este->foco&&este->habilita_foco){
        float d=este->longe-este->perto,q=este->longe/este->perto;
        float f=este->foco_fim*d;
        este->constantes[0][0]=f;este->constantes[0][1]=-(f*((este->foco_inicio-este->perto)/d));
        este->constantes[0][2]=este->foco_intensidade;
        este->constantes[1][0]=1.0f-q;este->constantes[1][1]=q;
        este->texturas[1]=profundidade_post(este);este->texturas[2]=este->dof_a.textura;
        uvria_CXGSMatLib_SetCallbacks(uvria_CGfxPostProcess_SamplerCB_Static,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
        uvria_CContext_Begin2DScene();
        if(bloom)este->texturas[3]=este->bloom_a.textura;
        uvria_FTS2D_SetBlendMat(bloom?este->mat_dof_bloom:este->mat_dof);
    }else if(bloom){
        este->texturas[1]=este->bloom_a.textura;
        uvria_CXGSMatLib_SetCallbacks(uvria_CGfxPostProcess_SamplerCB_Static,NULL,NULL,este);
        uvria_CContext_Begin2DScene();
        uvria_FTS2D_SetBlendMat(este->mat_bloom);
    }else{
        if(!este->principal.textura){uvria_CGfxPostProcess_RenderScene(este);return;}
        uvria_CContext_Begin2DScene();uvria_FTS2D_SetBlendCopy();
        uvria_FTS2D_DrawTexScale(este->principal.textura,0,0,uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight);
        uvria_FTS2D_SetBlendModulate();uvria_CContext_End2DScene();return;
    }
    uvria_FTS2D_DrawTexScale(este->principal.textura,0,0,uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight);
    uvria_FTS2D_SetBlendModulate();uvria_CContext_End2DScene();limpa_post();
}
/* _ZN15CGfxPostProcess9PreRenderEv @0018924c
*/
void uvria_CGfxPostProcess_PreRender(uvria_Post_2 *este)
{
    bool bloom=este->bloom&&este->bloom_ganho>0;
    bool dof=este->foco&&este->habilita_foco;
    bool fog=este->nevoa&&este->habilita_nevoa;
    uvria_CXGSCamera_GetNearAndFarPlanes(&este->perto,&este->longe);
    if((dof||fog)&&!este->profundidade_main)uvria_CGfxPostProcess_PreRender_LinearDepth(este);
    if(bloom||dof||(fog&&este->profundidade_main)||este->escala_x!=1.0f||este->escala_y!=1.0f)
        uvria_CGfxPostProcess_PreRender_MainScene(este);
    else este->principal.textura=NULL;
    if(dof)uvria_CGfxPostProcess_PreRender_DOFBlur(este);
    if(bloom)uvria_CGfxPostProcess_PreRender_BloomBlur(este);
}
