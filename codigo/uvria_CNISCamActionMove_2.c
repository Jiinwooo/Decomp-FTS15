/* Movimento entre dois enquadramentos de câmera e tremor opcional da cena. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    int16_t distancia_pedida,duracao;
    uint16_t distancia_inicio,distancia_fim;
    uint8_t seno,desconhecido_1d[3];
    uvria_TPoint3D alvo_inicio,alvo_fim,pos_inicio,pos_fim;
    uint16_t tremor;
    uint8_t desconhecido_52[2];
    uvria_TPoint3D origem_tremor;
    uint32_t contagem,periodo;
    uvria_CNISRelVariable alvo,posicao;
} uvria_CNISCamActionMove_2;
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,distancia_pedida,0x14);
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,alvo_inicio,0x20);
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,tremor,0x50);
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,origem_tremor,0x54);
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,alvo,0x68);
UVRIA_LAYOUT32(uvria_CNISCamActionMove_2,posicao,0x74);
typedef struct {
    uint8_t desconhecido_0[0x28];
    int32_t distancia;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x18];
    uint8_t ativa,desconhecido_69[0x80-0x69];
} uvria_TCameraMove_2;
UVRIA_LAYOUT32(uvria_TCameraMove_2,alvo,0x44);
UVRIA_LAYOUT32(uvria_TCameraMove_2,ativa,0x68);
UVRIA_TAMANHO32(uvria_TCameraMove_2,0x80);
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraMove_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction20ms_bCamSameAsGameCamE) extern bool uvria_CNISCamAction_ms_bCamSameAsGameCam;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISCamAction7ProcessEi) extern int uvria_CNISCamAction_Process(uvria_CNISCamAction *este,int delta);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_Z22XMATH_InterpolatePos3DP8TPoint3DiiiS_S_) extern void uvria_XMATH_InterpolatePos3D(uvria_TPoint3D *destino,int valor,int a,int b,uvria_TPoint3D inicio,uvria_TPoint3D fim);
UVRIA_JOGO(_Z25XMATH_SinInterpolatePos3DP8TPoint3DiiiS_S_) extern void uvria_XMATH_SinInterpolatePos3D(uvria_TPoint3D *destino,int valor,int a,int b,uvria_TPoint3D inicio,uvria_TPoint3D fim);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float valor,float a,float b,float inicio,float fim);
UVRIA_JOGO(_Z30XMATH_SinInterpolateClampFloatfffff) extern float uvria_XMATH_SinInterpolateClampFloat(float valor,float a,float b,float inicio,float fim);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z18CAM_CalculateShakeP7TCamera8TPoint3Dj) extern void uvria_CAM_CalculateShake(uvria_TCameraMove_2 *c,uvria_TPoint3D origem,uint32_t amplitude);
UVRIA_JOGO(_Z15CAM_UpdateShakeP7TCameraj) extern void uvria_CAM_UpdateShake(uvria_TCameraMove_2 *c,uint32_t periodo);

/* _ZN17CNISCamActionMove4InitEP13CNISCamActionP9CNISScene @002e9320
*/
void uvria_CNISCamActionMove_Init(uvria_CNISCamActionMove_2 *este,uvria_CNISCamAction *anterior,uvria_CNISScene *cena)
{
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    uvria_TCameraMove_2 *c=&uvria_CNISCamAction_ms_tCamera;
    este->alvo_inicio=este->alvo_fim=c->alvo;
    este->pos_inicio=este->pos_fim=c->posicao;
    este->distancia_inicio=(uint16_t)c->distancia;
    if(este->acao.valida){
        if(este->alvo.tipo!=2)este->alvo_fim=uvria_CNISRelVariable_Get3D(&este->alvo,cena);
        if(este->posicao.tipo!=2)este->pos_fim=uvria_CNISRelVariable_Get3D(&este->posicao,cena);
        este->distancia_fim=este->distancia_pedida==-1?este->distancia_inicio:(uint16_t)este->distancia_pedida;
        if(este->alvo.tipo==2)este->origem_tremor=(uvria_TPoint3D){-1,-1,-1};
        else{
            c->alvo=uvria_CNISRelVariable_Get3D(&este->alvo,este->acao.cena);
            este->origem_tremor=c->alvo;
        }
    }
    uvria_CNISCamAction_ms_bCamSameAsGameCam=false;
}

/* _ZN17CNISCamActionMove7ProcessEi @002e949c
*/
bool uvria_CNISCamActionMove_Process(uvria_CNISCamActionMove_2 *este,int delta)
{
    uvria_TCameraMove_2 *c=&uvria_CNISCamAction_ms_tCamera;
    if(!este->seno){
        uvria_XMATH_InterpolatePos3D(&c->alvo,(int16_t)este->acao.tempo,0,este->duracao,este->alvo_inicio,este->alvo_fim);
        uvria_XMATH_InterpolatePos3D(&c->posicao,(int16_t)este->acao.tempo,0,este->duracao,este->pos_inicio,este->pos_fim);
        c->distancia=(int32_t)uvria_XMATH_InterpolateClampFloat((float)(int16_t)este->acao.tempo,0.0f,(float)este->duracao,(float)este->distancia_inicio,(float)este->distancia_fim);
    }else{
        uvria_XMATH_SinInterpolatePos3D(&c->alvo,(int16_t)este->acao.tempo,0,este->duracao,este->alvo_inicio,este->alvo_fim);
        uvria_XMATH_SinInterpolatePos3D(&c->posicao,(int16_t)este->acao.tempo,0,este->duracao,este->pos_inicio,este->pos_fim);
        c->distancia=(int32_t)uvria_XMATH_SinInterpolateClampFloat((float)(int16_t)este->acao.tempo,0.0f,(float)este->duracao,(float)este->distancia_inicio,(float)este->distancia_fim);
        c->ativa=1;
    }
    uint16_t tremor=este->tremor;
    if(tremor){
        if(este->origem_tremor.x==-1||este->origem_tremor.y==-1||este->origem_tremor.z==-1)este->origem_tremor=c->alvo;
        if(uvria_XSYS_Random(10)==0||este->contagem>=este->periodo){
            uvria_CAM_CalculateShake(c,este->origem_tremor,(uint32_t)tremor*10000+10000);
            este->contagem=0;
        }else este->contagem++;
        uvria_CAM_UpdateShake(c,este->periodo);
    }
    uvria_CNISCamAction_Process(&este->acao,delta);
    return (int16_t)este->acao.tempo>=este->duracao;
}
