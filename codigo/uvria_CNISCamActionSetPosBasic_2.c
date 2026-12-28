/* Posição básica da câmera de uma cena. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"

typedef struct {
    uvria_CNISCamAction acao;
    int8_t porcentagem;
    uint8_t desconhecido_15[3];
    int16_t distancia,rotacao,desconhecido_1c,inclinacao;
    float altura;
    uvria_CNISRelVariable posicao;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionSetPosBasic_2;
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic_2,distancia,0x18);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic_2,inclinacao,0x1e);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic_2,posicao,0x24);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic_2,direcao,0x30);
typedef struct {
    uint8_t desconhecido_0[0x2c];
    uvria_TPoint3D posicao;
} uvria_TCameraBasic_2;
UVRIA_LAYOUT32(uvria_TCameraBasic_2,posicao,0x2c);
typedef struct {
    uint8_t desconhecido_0[0x9124 + UVRIA_PONTEIROS(104)];
    uvria_TPoint posicao_local[4];
} uvria_GameCameraBasic_2;
UVRIA_JOGO(tGame) extern uvria_GameCameraBasic_2 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraBasic_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISCamAction14GetMinDistanceEv) extern int uvria_CNISCamAction_GetMinDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZN13CNISCamAction14GetMaxDistanceEv) extern int uvria_CNISCamAction_GetMaxDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao,const uvria_CNISScene *cena,uvria_TPoint *ponto);

/* _ZN24CNISCamActionSetPosBasic4InitEP13CNISCamActionP9CNISScene @002ea928
 * Os métodos GetMinDistance e GetMaxDistance da base são constantes (160 e 3200) sem ler o receptor; o ARM original passa lixo em r0.
*/
void uvria_CNISCamActionSetPosBasic_Init(uvria_CNISCamActionSetPosBasic_2 *este,uvria_CNISCamAction *anterior,uvria_CNISScene *cena)
{
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    if (!este->acao.valida) return;
    if (este->porcentagem==-1) este->distancia=320;
    else {
        float f=este->porcentagem<0?0.0f:este->porcentagem>100?1.0f:(float)este->porcentagem*0.01f;
        int base=uvria_CNISCamAction_GetMinDistance(&este->acao);
        int maximo=uvria_CNISCamAction_GetMaxDistance(&este->acao);
        int minimo=uvria_CNISCamAction_GetMinDistance(&este->acao);
        int faixa=(int32_t)((uint32_t)maximo-minimo);
        este->distancia=(int16_t)((uint32_t)base+(int32_t)(f*(float)faixa));
    }
    uvria_TCameraBasic_2 *c=&uvria_CNISCamAction_ms_tCamera;
    if (este->posicao.tipo==2) {
        uvria_TPoint p=uvria_tGame.posicao_local[uvria_XNET_iLinkNumber];
        c->posicao=(uvria_TPoint3D){p.x,p.y,0};
    } else c->posicao=uvria_CNISRelVariable_Get3D(&este->posicao,cena);
    este->rotacao=este->direcao.variavel && este->direcao.variavel->tipo!=2?
        (int16_t)uvria_CNISDirection_GetRotation(&este->direcao,cena,(uvria_TPoint *)(void *)&c->posicao):0x2000;
    este->inclinacao=(int16_t)(int32_t)(este->altura*32768.0f*0.0009765625f);
    este->acao.vt->Process(&este->acao,0);
}
