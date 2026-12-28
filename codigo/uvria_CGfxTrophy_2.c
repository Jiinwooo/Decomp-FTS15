/* Troféu: modelo do torneio e posição entre as mãos na comemoração. */
#include "uvria_CPlayer.h"
#include "uvria_fts15_libc.h"
typedef struct {const void *const *vt;void *modelo;uintptr_t desconhecido_08;uvria_CXGSMatrix32 matriz;int estado;} uvria_Trophy_2;
typedef struct {uint32_t dados[2];const void *jogos;uint32_t dados_c[3];const char *nome;uint32_t flags;} uvria_TorneoTrophy_2;
typedef struct {uint8_t desconhecido_00[0x4a30 + UVRIA_PONTEIROS(41)];uvria_CPlayer jogadores[33];} uvria_GameTrophy_2;
typedef struct {float v[4];} uvria_CorTrophy_2;
UVRIA_TAMANHO32(uvria_Trophy_2,80);
UVRIA_JOGO(tGame) extern uvria_GameTrophy_2 uvria_tGame;
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern uvria_TorneoTrophy_2 uvria_MC_tTournamentHardCodedInfo;
UVRIA_JOGO(_ZTV10CGfxTrophy) extern const void *const uvria_vt_CGfxTrophy[];
UVRIA_JOGO(_ZN8CGfxPropC2Ev) extern uvria_Trophy_2 *uvria_CGfxProp_cria(uvria_Trophy_2 *);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_CorTrophy_2 *,unsigned);
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_CPlayer *);
UVRIA_JOGO(_ZN12CAnimManager20GetBoneWorldPositionEiP8TPoint3Di) extern void uvria_CAnimManager_GetBoneWorldPosition(int,uvria_TPoint3D *,int);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
static int32_t meio(int32_t a,int32_t b){
    return (int32_t)((uint32_t)a+(uint32_t)((int32_t)((uint32_t)b-(uint32_t)a)/2));
}
/* _ZN10CGfxTrophy6RenderEb @0018ce20
 * Clang/ASan, 33 jogadores sem animação de troféu:
 * mutante que lê o 34º reprova; base não chama render.
*/
void uvria_CGfxTrophy_Render(uvria_Trophy_2 *este,bool fixo){
    if(fixo){uvria_CXGSModel_Render(este->modelo,&este->matriz,-1.0f);return;}
    for(int i=0;i<33;i++){
        uvria_CPlayer *p=&uvria_tGame.jogadores[i];
        if((uint32_t)p->animacao-642u>=3u)continue;
        unsigned rot=p->rot,equipe=(uint16_t)p->desconhecido_102;
        const uvria_CorTrophy_2 cor={{0,0,0,0}};
        uvria_XGSSetShaderConstant(0x1c,&cor,1);
        uvria_CAnimManager_ApplyBoneAnimation(p);
        uvria_TPoint3D a,b;
        uvria_CAnimManager_GetBoneWorldPosition(10,&a,equipe);
        uvria_CAnimManager_GetBoneWorldPosition(26,&b,equipe);
        float r=(float)rot;
        uvria_CXGSMatrix32 matriz=uvria_MakeYRotationMatrix32((r+r)*3.1415927410125732f*0.00006103515625f);
        uvria_CXGSMatrix32 escala=uvria_MakeScaleMatrix32_eixos(0.0065f,0.0065f,0.0065f);
        uvria_MatrixMultiply32(&matriz,&escala,&matriz);
        matriz.m[3][0]=(float)meio(a.x,b.x)*(-1.0f/32768.0f);
        matriz.m[3][1]=((float)meio(a.z,b.z)-10465.28f)*(1.0f/32768.0f);
        matriz.m[3][2]=(float)meio(a.y,b.y)*(1.0f/32768.0f);
        uvria_CXGSModel_Render(este->modelo,&matriz,-1.0f);
        return;
    }
}
/* _ZN10CGfxTrophyC2Ev @0018ccb8
 * Única instrução não alcançada é falha do canário de pilha.
*/
uvria_Trophy_2 *uvria_CGfxTrophy_cria(uvria_Trophy_2 *este){
    uvria_CGfxProp_cria(este);este->vt=uvria_vt_CGfxTrophy+2;este->estado=0;
    char nome[256];
    sprintf(nome,"PKG:/data/models/trophies/trophy_%s.xgm",uvria_MC_tTournamentHardCodedInfo.nome);
    este->modelo=uvria_CModelManager_LoadModel(nome,"PKG:/data/models/trophies/",0,false,false);
    return este;
}
