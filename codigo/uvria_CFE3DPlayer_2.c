/* Recursos, uniformes e rotação do jogador 3D. */
#include "uvria_pontos.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_CFE3DPlayer_2.h"

UVRIA_JOGO(_ZN13CGfxCharacterD1Ev) extern void *uvria_CGfxCharacter_destroi(void *este);
UVRIA_JOGO(_ZN19CXGSRenderToTextureD1Ev) extern void *uvria_CXGSRenderToTexture_destroi(void *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(GFXPLAYER_iKitTextureID) extern int32_t uvria_GFXPLAYER_iKitTextureID[7];
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *este,int32_t indice,bool a);

/* _ZN11CFE3DPlayer8ShutdownEv @001d7b0c
*/
void uvria_CFE3DPlayer_Shutdown(uvria_CFE3DPlayer_2 *este)
{
    este->time=-1;
    if(este->personagem) {
        uvria_apaga(uvria_CGfxCharacter_destroi(este->personagem));
        este->personagem=NULL;
    }
    if(este->alvo_texture) {
        uvria_apaga(uvria_CXGSRenderToTexture_destroi(este->alvo_texture));
        este->alvo_texture=NULL;
    }
    if(este->jogador) este->jogador=NULL;
    for(int32_t i=0;i<7;++i) {
        if(uvria_GFXPLAYER_iKitTextureID[i]!=-1) {
            uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_GFXPLAYER_iKitTextureID[i],false);
            uvria_GFXPLAYER_iKitTextureID[i]=-1;
        }
    }
}

UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern bool uvria_CGfxKits_BeginBuildKit(int32_t time);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern void *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN8CGfxKits10GetTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions) extern void uvria_CGfxKits_GetTexture(int32_t *saida,uvria_KitTexturas_2 *kit,int32_t tipo,int32_t uniforme,const void *opcoes);

/* _ZN11CFE3DPlayer9UpdateKitEP11TPlayerInfo12EPlayerKitID @001d8868
*/
void uvria_CFE3DPlayer_UpdateKit(uvria_CFE3DPlayer_2 *este,uvria_TPlayerInfo *info,int32_t uniforme)
{
    int32_t ativo=uvria_CGfxKits_BeginBuildKit(0);
    este->info=info;
    (void)uvria_CDataBase_GetTeamByID(este->time);
    int32_t *id=&uvria_GFXPLAYER_iKitTextureID[uniforme];
    bool tipo=este->alternativo ? uniforme!=2 : uniforme!=0;
    if(*id!=-1) {
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,*id,false);
        *id=-1;
    }
    uvria_CGfxKits_GetTexture(id,este->kit,tipo,uniforme>1,NULL);
    if(!ativo) uvria_CGfxKits_EndBuildKit();
}

/* _ZN11CFE3DPlayer15LoadKitTexturesERK18CXGSTexLoadOptions @001d80fc
*/
void uvria_CFE3DPlayer_LoadKitTextures(uvria_CFE3DPlayer_2 *este,const void *opcoes)
{
    if(este->alternativo) {
        if((este->kit->mascara&2u) && uvria_GFXPLAYER_iKitTextureID[2]==-1)
            uvria_CGfxKits_GetTexture(&uvria_GFXPLAYER_iKitTextureID[2],este->kit,0,1,opcoes);
        if((este->kit->mascara&8u) && uvria_GFXPLAYER_iKitTextureID[3]==-1)
            uvria_CGfxKits_GetTexture(&uvria_GFXPLAYER_iKitTextureID[3],este->kit,1,1,opcoes);
    } else {
        if((este->kit->mascara&1u) && uvria_GFXPLAYER_iKitTextureID[0]==-1)
            uvria_CGfxKits_GetTexture(&uvria_GFXPLAYER_iKitTextureID[0],este->kit,0,0,opcoes);
        if((este->kit->mascara&4u) && uvria_GFXPLAYER_iKitTextureID[1]==-1)
            uvria_CGfxKits_GetTexture(&uvria_GFXPLAYER_iKitTextureID[1],este->kit,1,0,opcoes);
    }
}

UVRIA_JOGO(_ZN7CPlayer8UpdateFEEv) extern void uvria_CPlayer_UpdateFE(void *este);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6GetIntEii) extern int32_t uvria_CXGSRandomNumberGenerator_GetInt_intervalo(void *este,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(void *jogador,int32_t animacao);

/* _ZN11CFE3DPlayer7ProcessEv @001d8360
*/
void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_2 *este)
{
    if(!este->jogador) return;
    if(!este->arrastando && este->angulo!=este->angulo_alvo)
        este->angulo=este->angulo_alvo+((este->angulo-este->angulo_alvo)*7.0f)*0.125f;
    uvria_CPlayer_UpdateFE(este->jogador);
    uvria_CPlayer_UpdateFE(este->jogador);
    uvria_CXGSVector32x2 p;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&p.x,&p.y);
    if(uvria_CFETouchPointer_PressDown() && p.x>=este->area.x &&
        p.x<=este->area.x+este->area.largura && p.y>=este->area.y &&
        p.y<=este->area.y+este->area.altura && !este->arrastando) {
        este->arrastando=true;este->movimento=0;
        este->toque=este->origem=p;
    }
    if(uvria_CFETouchPointer_Released()) este->arrastando=false;
    if(uvria_CFETouchPointer_HeldDown()) {
        if(este->arrastando) {
            float dx=p.x-este->toque.x;
            este->movimento=-dx;
            este->angulo+=dx/-24.0f;
            este->toque=p;
        }
    } else este->arrastando=false;
    ++este->quadros;
    if(este->quadros>=este->limite) {
        static const int32_t animacoes[18]={816,817,818,819,820,821,822,823,824,825,826,835,641,638,639,640,641,857};
        int32_t nova;
        do nova=animacoes[uvria_CXGSRandomNumberGenerator_GetInt_intervalo(uvria_CXGSRandom_s_pDefaultRNG,0,17)];
        while(nova==este->animacao);
        este->animacao=nova;
        int32_t limite=uvria_XSYS_Random(180)+150;
        este->quadros=0;
        este->limite=limite;
        uvria_CPlayer_SetAnim(este->jogador,este->animacao);
    }
}

typedef struct {
    float desconhecido_0[4],difusa[4],especular[4],direcao[4],desconhecido_40[5],atenuacao[3];
} uvria_LuzPreview_2;
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_LuzPreview_2 uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern uint32_t uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(GFXSCENE_cDaySpecular) extern float uvria_GFXSCENE_cDaySpecular[4];
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z23MakeTranslationMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32(float x,float y,float z);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x,float y,float z);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *saida,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(_ZN13CGfxCharacter15UpdateAnimationEb) extern void uvria_CGfxCharacter_UpdateAnimation(uvria_CharacterEscala_2 *este,bool atualiza);
UVRIA_JOGO(_ZN13CGfxCharacter14UpdateMatricesEP12CXGSMatrix32) extern void uvria_CGfxCharacter_UpdateMatrices(uvria_CharacterEscala_2 *este,uvria_CXGSMatrix32 *m);
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(_ZN13CGfxCharacter11RenderBatchEv) extern void uvria_CGfxCharacter_RenderBatch(uvria_CharacterEscala_2 *este);
UVRIA_JOGO(_ZN19CXGSMaterialManager19SetMaterialCallbackEPFjtP12CXGSMaterialPvES2_PFvtS1_S2_ES2_) extern void uvria_CXGSMaterialManager_SetMaterialCallback(void *este,uint32_t (*antes)(uint16_t,void *,void *),void *a,void (*depois)(uint16_t,void *,void *),void *b);

/* _ZN11CFE3DPlayer6RenderEb @001d85b0 */
void uvria_CFE3DPlayer_Render(uvria_CFE3DPlayer_2 *este,bool retrato)
{
    if(!este->personagem || !este->visivel) return;
    este->matriz=uvria_MakeYRotationMatrix32(este->angulo);
    float escala=este->personagem->escala*este->escala;
    uvria_CXGSMatrix32 translacao=uvria_MakeTranslationMatrix32(este->deslocamento[0],este->deslocamento[1]+este->deslocamento[2],50.0f);
    uvria_MatrixMultiply32(&este->matriz,&translacao,&este->matriz);
    uvria_CXGSMatrix32 s=uvria_MakeScaleMatrix32_eixos(escala,-escala,escala);
    uvria_MatrixMultiply32(&este->matriz,&este->matriz,&s);
    uvria_CGfxCharacter_UpdateAnimation(este->personagem,true);
    uvria_CGfxCharacter_UpdateMatrices(este->personagem,&este->matriz);
    uvria_LuzPreview_2 *l=&uvria_CXGSLighting_ms_tLights[0];
    l->difusa[0]=l->difusa[1]=l->difusa[2]=0.7f;l->difusa[3]=1.0f;
    l->direcao[0]=0.1f;l->direcao[1]=-0.2f;l->direcao[2]=1.0f;l->direcao[3]=0.0f;
    l->atenuacao[0]=1.0f;l->atenuacao[1]=l->atenuacao[2]=0.0f;
    uvria_CXGSLighting_ms_uDirtyLights|=1u;
    if(retrato) { l->especular[0]=l->especular[1]=l->especular[2]=0.0f;l->especular[3]=1.0f; }
    else for(int32_t i=0;i<4;++i) l->especular[i]=uvria_GFXSCENE_cDaySpecular[i];
    uvria_CXGSLighting_ms_uDirtyLights|=1u;
    uvria_CXGSLighting_Flush();
    uvria_CGfxCharacter_RenderBatch(este->personagem);
    uvria_CXGSMaterialManager_SetMaterialCallback(uvria_XGS_pMtlL,NULL,NULL,NULL,NULL);
}
