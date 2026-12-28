/* Seleção e visualização dos uniformes do mandante e visitante. */
#include "uvria_CFEKitSelector.h"
#include "uvria_CMatchSetup.h"
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEKitSelectorD2Ev) extern uvria_CFEKitSelector *uvria_CFEKitSelector_destroi(uvria_CFEKitSelector *este);
/* _ZN14CFEKitSelectorD0Ev @001eee80 */
void uvria_CFEKitSelector_destroi_e_apaga(uvria_CFEKitSelector *este)
{
    uvria_apaga(uvria_CFEKitSelector_destroi(este));
}
/* _ZN14CFEKitSelector8Render3DEv @001eee90 */
void uvria_CFEKitSelector_Render3D(uvria_CFEKitSelector *este)
{
    (void)este;
}
/* _ZN14CFEKitSelector7SetKitsEii @001ef8b4
*/
void uvria_CFEKitSelector_SetKits(uvria_CFEKitSelector *este,int32_t mandante,int32_t visitante)
{
    if (mandante==-1 && visitante==-1) {
        mandante=uvria_CMatchSetup_ms_tInfo.uniformes[0]; visitante=uvria_CMatchSetup_ms_tInfo.uniformes[1];
    }
    este->uniformes[0]=mandante; este->uniformes[1]=visitante;
}
#include "uvria_CXGSTexture.h"
#include "uvria_CTeam.h"
typedef struct { uint8_t desconhecido_0[0x1c]; int32_t resolucao; } uvria_Especificacao_uniforme;
typedef struct { uint8_t recursos[0x1c + UVRIA_PONTEIROS(5)]; } uvria_Texturas_time;
typedef struct { uint32_t cabecalho; uvria_OpcoesTextura uniforme; } uvria_Opcoes_uniformes;
UVRIA_LAYOUT32(uvria_Especificacao_uniforme,resolucao,0x1c);
UVRIA_LAYOUT32(uvria_Opcoes_uniformes,uniforme,4);
UVRIA_JOGO(_ZTV14CFEKitSelector) extern const void *const uvria_vt_CFEKitSelector[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern uvria_Modelo_uniforme *uvria_CModelManager_LoadModel(const char *nome,const char *pasta,int32_t opcoes,bool a,bool b);
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_uniforme *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern void uvria_CGfxKits_BeginBuildKit(int32_t resolucao);
/* _ZN14CFEKitSelectorC2Efb @001eebd4 */
uvria_CFEKitSelector *uvria_CFEKitSelector_cria(uvria_CFEKitSelector *este,float escala,bool duplo)
{
    (void)escala; uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEKitSelector + 2);
    este->times[0]=-1; este->times[1]=-1; este->duplo=duplo;
    este->rotacao_luz=0; este->direcao_luz.x=1.0f; este->direcao_luz.y=1.0f; este->direcao_luz.z=0;
    for (int32_t i=0;i<2;++i) {
        este->estados[i]=0; este->passos[i]=0;
        este->texturas[i][0]=-1; este->texturas[i][1]=-1;
        este->uniformes[i]=uvria_CMatchSetup_ms_tInfo.uniformes[i];
    }
    este->modelo=uvria_CModelManager_LoadModel("PKG:/Data/models/fe/kit_select_torso.xgm",NULL,0x40,true,true);
    este->angulo=3.14159265358979323846f; este->velocidade=0; este->selecao=-1;
    uvria_CGfxKits_BeginBuildKit(uvria_GFXSPEC_pSpecification->resolucao/2);
    este->alvos[0]=NULL; este->alvos[1]=NULL;
    return este;
}
UVRIA_JOGO(_ZN14CFEKitSelector23ms_tHomeTeamKitTexturesE) extern uvria_Texturas_time uvria_CFEKitSelector_texturas_mandante;
UVRIA_JOGO(_ZN14CFEKitSelector23ms_tAwayTeamKitTexturesE) extern uvria_Texturas_time uvria_CFEKitSelector_texturas_visitante;
void uvria_CFEKitSelector_ReleaseKitTextures(uvria_CFEKitSelector *este);
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *gerente,int32_t textura,bool forcar);
/* _ZN14CFEKitSelector18ReleaseKitTexturesEv @001eeda0
*/
void uvria_CFEKitSelector_ReleaseKitTextures(uvria_CFEKitSelector *este)
{
    for (int32_t lado=0;lado<2;++lado) for (int32_t kit=0;kit<2;++kit) {
        int32_t *textura=&este->texturas[lado][kit];
        if (*textura!=-1) { uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,*textura,false); *textura=-1; }
    }
}
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(uvria_Alvo_uniforme *alvo);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP11CXGSTextureffff) extern void uvria_FTS2D_DrawTexScale(uvria_CXGSTexture *textura,float x,float y,float largura,float altura);
/* _ZN14CFEKitSelector6RenderEv @001ef1cc */
void uvria_CFEKitSelector_Render(uvria_CFEKitSelector *este)
{
    for (int32_t i=0;i<2;++i) {
        if (!este->alvos[i]) continue;
        uvria_CXGSTexture *textura=uvria_CXGSRenderToTexture_GetTexture(este->alvos[i]);
        if (!textura) continue;
        uvria_TRect r=uvria_CFEComponent_GetDrawRect(este->paineis[i]);
        float lado=r.largura;
        if (lado>r.altura-20.0f) lado=r.altura-20.0f;
        uvria_FTS2D_DrawTexScale(textura,r.x+(r.largura-lado)*0.5f,r.y+(r.altura-lado),lado,lado);
    }
}
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_Opcoes_uniformes uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(uvria_CTeam *time,uvria_Texturas_time *texturas,const uvria_OpcoesTextura *opcoes,int32_t resolucao,int32_t tipo,bool flag);
UVRIA_JOGO(_ZN8CGfxKits10GetTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions) extern void uvria_CGfxKits_GetTexture(int32_t *saida,uvria_Texturas_time *texturas,int32_t kit,int32_t tipo,const uvria_OpcoesTextura *opcoes);
/* _ZN14CFEKitSelector8SetTeamsEii @001ef8fc */
void uvria_CFEKitSelector_SetTeams(uvria_CFEKitSelector *este,int32_t mandante,int32_t visitante)
{
    este->times[0]=mandante; este->times[1]=visitante;
    uvria_CTeam *casa=uvria_CDataBase_GetTeamByID(mandante);
    uvria_CTeam *fora=uvria_CDataBase_GetTeamByID(visitante);
    uvria_CFEKitSelector_ReleaseKitTextures(este);
    uvria_CGfxKits_LoadKitTeamTextures(casa,&uvria_CFEKitSelector_texturas_mandante,&uvria_g_tGlobalTexLoadOptions.uniforme,uvria_GFXSPEC_pSpecification->resolucao/2,5,false);
    uvria_CGfxKits_LoadKitTeamTextures(fora,&uvria_CFEKitSelector_texturas_visitante,&uvria_g_tGlobalTexLoadOptions.uniforme,uvria_GFXSPEC_pSpecification->resolucao/2,5,false);
    for (int32_t i=0;i<2;++i) {
        uvria_Texturas_time *tex=i==0 ? &uvria_CFEKitSelector_texturas_mandante : &uvria_CFEKitSelector_texturas_visitante;
        for (int32_t kit=0;kit<2;++kit) uvria_CGfxKits_GetTexture(&este->texturas[i][kit],tex,kit,0,NULL);
    }
}
typedef struct {
    float desconhecido_0[4],difusa[4],especular[4];
    uvria_CXGSVector32 direcao; float componente_direcao;
    uint8_t desconhecido_40[0x54-0x40]; uvria_CXGSVector32 atenuacao;
} uvria_Luz_uniforme;
UVRIA_LAYOUT32(uvria_Luz_uniforme,direcao,0x30);
UVRIA_LAYOUT32(uvria_Luz_uniforme,atenuacao,0x54);
UVRIA_TAMANHO32(uvria_Luz_uniforme,0x60);
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(uvria_Alvo_uniforme **saida,int32_t formato,int32_t largura,int32_t altura,uint32_t niveis,int32_t bits,int32_t profundidade);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_Alvo_uniforme *alvo,bool limpa);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool cor,uint32_t valor,bool profundidade,bool stencil,int32_t mascara);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool atualiza);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int32_t largura,int32_t altura,float x);
UVRIA_JOGO(_ZN10CXGSCamera11SetPositionERK12CXGSVector32) extern void uvria_CXGSCamera_SetPosition(const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN10CXGSCamera6LookAtERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_LookAt(const uvria_CXGSVector32 *alvo,const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera6SetFOVEf) extern void uvria_CXGSCamera_SetFOV(float abertura);
UVRIA_JOGO(_ZN10CXGSCamera19SetNearAndFarPlanesEff) extern void uvria_CXGSCamera_SetNearAndFarPlanes(float perto,float longe);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_Z26MakeVectorRotationMatrix3212CXGSVector32f) extern uvria_CXGSMatrix32 uvria_MakeVectorRotationMatrix32(uvria_CXGSVector32 eixo,float angulo);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *vetor,const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_Luz_uniforme uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern uint32_t uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(_ZN14CFEKitSelector9RenderKitEiif) extern void uvria_CFEKitSelector_RenderKit(uvria_CFEKitSelector *este,int32_t lado,int32_t kit,float percentual);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern void *uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_Alvo_uniforme *alvo,bool manter,bool b,bool c);
/* _ZN14CFEKitSelector22UpdateKitTextureRenderEibb @001ef634
*/
void *uvria_CFEKitSelector_UpdateKitTextureRender(uvria_CFEKitSelector *este,int32_t lado,bool apenas_atual,bool manter)
{
    /* A comparação ARM escolhe a resolução alta também para altura não ordenada. */
    int32_t dimensao=uvria_CContext_s_fHardwareHeight<=768.0f ? 256 : 512;
    uvria_Alvo_uniforme **alvo=&este->alvos[lado];
    if (!*alvo) uvria_CResourceManager_CreateRenderToTexture(alvo,0x1401,dimensao,dimensao,1,16,0);
    uvria_CXGSRenderToTexture_BeginRenderToTexture(*alvo,true);
    uvria_XGSClear(true,0,true,false,0); uvria_GFXSCENE_Apply(false);
    uvria_CXGSVector32 posicao={0,10,-230},olhar={0,10,0},cima={0,1,0};
    uvria_CXGSCamera_SetViewport(dimensao,dimensao,0.0f);
    uvria_CXGSCamera_SetPosition(&posicao); uvria_CXGSCamera_LookAt(&olhar,&cima);
    uvria_CXGSCamera_SetFOV(0.5235987901687622f); uvria_CXGSCamera_SetNearAndFarPlanes(1,500);
    uvria_CXGSCamera_ApplyCameraSettings();
    uvria_CXGSMatrix32 giro=uvria_MakeVectorRotationMatrix32(cima,este->rotacao_luz);
    uvria_CXGSVector32 direcao;
    uvria_VectorMatrixMultiply(&direcao,&este->direcao_luz,&giro);
    uvria_Luz_uniforme *luz=&uvria_CXGSLighting_ms_tLights[0];
    for (int32_t i=0;i<3;++i) { luz->difusa[i]=0.7f; luz->especular[i]=0.7f; }
    luz->difusa[3]=1.0f; luz->especular[3]=1.0f;
    luz->direcao=direcao; luz->componente_direcao=0;
    luz->atenuacao=(uvria_CXGSVector32){1,0,0};
    uvria_CXGSLighting_ms_uDirtyLights|=1u; uvria_CXGSLighting_Flush();
    if (!apenas_atual) uvria_CFEKitSelector_RenderKit(este,lado,1,(float)(12-este->passos[lado])*100.0f/12.0f);
    uvria_CFEKitSelector_RenderKit(este,lado,0,(float)este->passos[lado]*100.0f/12.0f);
    return uvria_CXGSRenderToTexture_EndRenderToTexture(*alvo,manter,false,false);
}
