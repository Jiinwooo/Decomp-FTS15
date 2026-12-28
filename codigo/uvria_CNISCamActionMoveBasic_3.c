/* Movimento interpolado da câmera cinematográfica. */
#include "uvria_CNISCamActionMoveBasic.h"
typedef struct {
    uvria_CNISCamAction acao;uint8_t d14[2];int16_t duracao;uint16_t d18,distancia_a,distancia_b,rotacao,delta_rotacao,altura_a;int32_t altura_b;uint16_t seno,campo_a,campo_b,d2e;uvria_TPoint3D alvo_a,alvo_b;uvria_CNISRelVariable alvo;uvria_CNISDirection direcao;
} uvria_MoveBasic_3;
UVRIA_LAYOUT32(uvria_MoveBasic_3,alvo,0x48);
typedef struct {uint8_t d0[0x28];int campo;uvria_TPoint3D alvo,eixo,posicao;uint8_t d50[0x18];uint8_t segue,d69[3];int distancia,rotacao;} uvria_CameraMove_3;
UVRIA_LAYOUT_FIXO(uvria_CameraMove_3,rotacao,0x70);
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_CameraMove_3 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction12ms_bX2CameraE) extern uint8_t uvria_CNISCamAction_camera_dupla;
UVRIA_JOGO(_Z22XMATH_InterpolatePos3DP8TPoint3DiiiS_S_) extern void uvria_XMATH_InterpolatePos3D(uvria_TPoint3D *saida,int v,int a,int b,uvria_TPoint3D inicio,uvria_TPoint3D fim);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v,float de,float ate,float a,float b);
UVRIA_JOGO(_Z30XMATH_SinInterpolateClampFloatfffff) extern float uvria_XMATH_SinInterpolateClampFloat(float v,float de,float ate,float a,float b);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
static float interpola_move_3(const uvria_MoveBasic_3 *e,float a,float b){
    float q=(float)(int16_t)e->acao.tempo;
    return e->seno?uvria_XMATH_SinInterpolateClampFloat(q,0.f,(float)e->duracao,a,b):uvria_XMATH_InterpolateClampFloat(q,0.f,(float)e->duracao,a,b);
}
/* _ZN22CNISCamActionMoveBasic7ProcessEi @002e9da0
*/
bool uvria_CNISCamActionMoveBasic_Process(uvria_MoveBasic_3 *este,int quadros){
    uvria_CameraMove_3 *c=&uvria_CNISCamAction_ms_tCamera;
    c->segue=1;
    c->rotacao=(int)((unsigned)(int)interpola_move_3(este,0.f,este->delta_rotacao)+este->rotacao);
    c->distancia=(int)(interpola_move_3(este,este->distancia_a,este->distancia_b)*1024.f);
    c->campo=(int)interpola_move_3(este,este->campo_a,este->campo_b);
    uvria_XMATH_InterpolatePos3D(&c->alvo,(int16_t)este->acao.tempo,0,este->duracao,este->alvo_a,este->alvo_b);
    if(uvria_CNISCamAction_camera_dupla){
       uvria_TPoint d=uvria_XMATH_Project(c->rotacao,c->distancia);
       c->posicao.z=(int)(interpola_move_3(este,este->altura_a,(float)este->altura_b)*1024.f);
       c->posicao.x=(int)((unsigned)c->alvo.x-(unsigned)d.x);c->posicao.y=(int)((unsigned)c->alvo.y-(unsigned)d.y);c->eixo=(uvria_TPoint3D){0,0,4096};
    }
    if((int16_t)este->acao.tempo>este->duracao)return true;
    este->acao.tempo=(uint16_t)((unsigned)este->acao.tempo+(unsigned)quadros);return false;
}
