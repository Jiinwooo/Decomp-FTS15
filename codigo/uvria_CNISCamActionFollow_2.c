/* Ação de câmera que segue um ponto em cena. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"

typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable alvo,posicao;
    int16_t duracao;
    uint16_t distancia_fim,distancia_inicio;
    uint8_t seno,desconhecido_33;
    uint16_t tremor;
    uint8_t desconhecido_36[2];
    uvria_TPoint3D origem_tremor;
    uint8_t desconhecido_44[0xc];
    uint32_t contagem,periodo;
} uvria_CNISCamActionFollow_2;
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_2,alvo,0x14);
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_2,posicao,0x20);
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_2,duracao,0x2c);
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_2,origem_tremor,0x38);
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_2,contagem,0x50);
UVRIA_TAMANHO32(uvria_CNISCamActionFollow_2,0x58);

typedef struct {
    uint8_t desconhecido_0[0x28];
    int32_t distancia;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x18];
    uint8_t ativa,desconhecido_69[0x80-0x69];
} uvria_TCameraFollow_2;
UVRIA_LAYOUT32(uvria_TCameraFollow_2,alvo,0x44);
UVRIA_LAYOUT32(uvria_TCameraFollow_2,ativa,0x68);
UVRIA_TAMANHO32(uvria_TCameraFollow_2,0x80);

UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraFollow_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction20ms_bCamSameAsGameCamE) extern bool uvria_CNISCamAction_ms_bCamSameAsGameCam;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISCamAction7ProcessEi) extern int uvria_CNISCamAction_Process(uvria_CNISCamAction *este,int delta);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z25XMATH_SinInterpolateClampiiiii) extern int uvria_XMATH_SinInterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z18CAM_CalculateShakeP7TCamera8TPoint3Dj) extern void uvria_CAM_CalculateShake(uvria_TCameraFollow_2 *c,uvria_TPoint3D origem,uint32_t amplitude);
UVRIA_JOGO(_Z15CAM_UpdateShakeP7TCameraj) extern void uvria_CAM_UpdateShake(uvria_TCameraFollow_2 *c,uint32_t periodo);

/* _ZN19CNISCamActionFollow4InitEP13CNISCamActionP9CNISScene @002e82e0
*/
void uvria_CNISCamActionFollow_Init(uvria_CNISCamActionFollow_2 *este,uvria_CNISCamAction *anterior,uvria_CNISScene *cena)
{
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    if (este->acao.valida) {
        if (este->alvo.tipo==2) este->origem_tremor=(uvria_TPoint3D){-1,-1,-1};
        else {
            uvria_CNISCamAction_ms_tCamera.alvo=uvria_CNISRelVariable_Get3D(&este->alvo,este->acao.cena);
            este->origem_tremor=uvria_CNISCamAction_ms_tCamera.alvo;
        }
        uvria_CNISCamAction_ms_tCamera.ativa=1;
        uvria_CNISCamAction_ms_tCamera.posicao=uvria_CNISRelVariable_Get3D(&este->posicao,este->acao.cena);
        uvria_CNISCamAction_ms_tCamera.cima=(uvria_TPoint3D){0,0,0x8000};
        este->distancia_inicio=(uint16_t)uvria_CNISCamAction_ms_tCamera.distancia;
        if (!este->distancia_fim) este->distancia_fim=este->distancia_inicio;
    }
    uvria_CNISCamAction_ms_bCamSameAsGameCam=false;
}

/* _ZN19CNISCamActionFollow7ProcessEi @002e83f0
*/
bool uvria_CNISCamActionFollow_Process(uvria_CNISCamActionFollow_2 *este,int delta)
{
    uvria_TCameraFollow_2 *c=&uvria_CNISCamAction_ms_tCamera;
    c->ativa=1;
    c->posicao=uvria_CNISRelVariable_Get3D(&este->posicao,este->acao.cena);
    if (!este->seno) c->distancia=uvria_XMATH_InterpolateClamp((int16_t)este->acao.tempo,0,este->duracao,este->distancia_inicio,este->distancia_fim);
    else c->distancia=uvria_XMATH_SinInterpolateClamp((int16_t)este->acao.tempo,0,este->duracao,este->distancia_inicio,este->distancia_fim);
    uint16_t tremor=este->tremor;
    if (tremor) {
        if (este->origem_tremor.x==-1 || este->origem_tremor.y==-1 || este->origem_tremor.z==-1) este->origem_tremor=c->alvo;
        if (uvria_XSYS_Random(10)==0 || este->contagem>=este->periodo) {
            uvria_CAM_CalculateShake(c,este->origem_tremor,(uint32_t)tremor*10000+10000);
            este->contagem=0;
        } else este->contagem++;
        uvria_CAM_UpdateShake(c,este->periodo);
    }
    uvria_CNISCamAction_Process(&este->acao,delta);
    return (int16_t)este->acao.tempo>este->duracao;
}
