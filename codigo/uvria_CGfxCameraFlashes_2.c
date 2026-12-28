/* Flashes da torcida: geometria do billboard e evolução de cada flash. */
#include "uvria_pontos.h"
#include "uvria_fts15_libc.h"
typedef struct {
    uvria_CXGSVector32 posicao;float intensidade;
    bool ativo;uint8_t desconhecido_11[3];int tempo,quadro;uint32_t desconhecido_1c;
} uvria_FlashCamera_2;
typedef struct { uint8_t desconhecido_00[0x8a00 + UVRIA_PONTEIROS(93)];int fase; } uvria_GameFlashCamera_2;
UVRIA_TAMANHO_FIXO(uvria_FlashCamera_2,32);
UVRIA_JOGO(tGame) extern uvria_GameFlashCamera_2 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_iNumFlashesE) extern int uvria_CGfxCameraFlashes_ms_iNumFlashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_pCamFlashesE) extern uvria_FlashCamera_2 *uvria_CGfxCameraFlashes_ms_pCamFlashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes15ms_iFlashStartsE) extern int uvria_CGfxCameraFlashes_ms_iFlashStarts[128];
UVRIA_JOGO(_ZN17CGfxCameraFlashes9ms_vVertsE) extern uvria_CXGSVector32 uvria_CGfxCameraFlashes_ms_vVerts[4];
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern bool uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_Z16GFXFADE_IsFadingv) extern bool uvria_GFXFADE_IsFading(void);
UVRIA_JOGO(_Z11CAM_GetModei) extern int uvria_CAM_GetMode(int);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int);
UVRIA_JOGO(_ZN9CGfxCrowd19GetNumCrowdSectionsE15EStadiumSection) extern int uvria_CGfxCrowd_GetNumCrowdSections(int);
UVRIA_JOGO(_Z39GFXSTADIUMEFFECT_GetRandomFlashPositioniiR12CXGSVector32) extern bool uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition(int,int,uvria_CXGSVector32 *);
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z21MakeZRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeZRotationMatrix32(float);
UVRIA_JOGO(_Z20MatrixMultiply32_4x3R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32_4x3(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
/* _ZN17CGfxCameraFlashes12PrepareFrameEv @0015c818
 * Mutante vetor local de cinco elementos equivalente: só quatro são usados. */
void uvria_CGfxCameraFlashes_PrepareFrame(void){
    uvria_CXGSMatrix32 m=uvria_CXGSCamera_s_tViewMatrix;
    float angulo=m.m[0][0]*3.1415927410125732f*0.5f;
    m.m[3][0]=m.m[3][1]=m.m[3][2]=0;
    m=uvria_MakeMatrix32Inverse(&m);
    uvria_CXGSMatrix32 rot=uvria_MakeZRotationMatrix32(angulo),saida;
    uvria_MatrixMultiply32_4x3(&saida,&m,&rot);
    const uvria_CXGSVector32 v[4]={{-0.5f,-0.5f,0},{0.5f,-0.5f,0},{0.5f,0.5f,0},{-0.5f,0.5f,0}};
    for(int i=0;i<4;i++)uvria_VectorMatrixMultiply_4x3(&uvria_CGfxCameraFlashes_ms_vVerts[i],&v[i],&saida);
}

void uvria_CGfxCameraFlashes_Process(void){
    if(uvria_CReplay_Playing()||uvria_GFXFADE_IsFadingOut())return;
    bool ativo;
    if(uvria_CAM_GetMode(uvria_XNET_iLinkNumber)>1&&uvria_tGame.fase!=1&&!uvria_GFXFADE_IsFading())ativo=true;
    else ativo=uvria_NIS_Active(false);
    if(!ativo||!uvria_CGfxCameraFlashes_ms_pCamFlashes)return;
    for(int i=0;i<uvria_CGfxCameraFlashes_ms_iNumFlashes;i++){
        uvria_FlashCamera_2 *f=uvria_CGfxCameraFlashes_ms_pCamFlashes+i;
        if(!f)continue;
        if(!f->ativo){
            f->tempo=(int)((uint32_t)f->tempo+1u);
            if(f->tempo>=uvria_CGfxCameraFlashes_ms_iFlashStarts[i]){
                f->tempo=0;f->ativo=true;
                uvria_CGfxCameraFlashes_ms_iFlashStarts[i]=uvria_XSYS_RandomNoSync(100);
            }
        }
        if(f->ativo){
            f->intensidade=sinf((float)f->quadro*3.1415927410125732f*0.125f);
            f->quadro=(int)((uint32_t)f->quadro+1u);
            if(f->quadro==8){
                f->ativo=false;f->quadro=0;
                do{
                    int grupo=uvria_XSYS_RandomNoSync(8);
                    int secao=uvria_XSYS_RandomNoSync(uvria_CGfxCrowd_GetNumCrowdSections(grupo));
                    if(uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition(grupo,secao,&f->posicao))break;
                }while(true);
            }
        }
    }
}
