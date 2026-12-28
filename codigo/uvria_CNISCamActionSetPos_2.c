/* Inicialização do alvo, posição e distância de uma câmera de cena. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable alvo,posicao;
    int16_t distancia;
} uvria_CNISCamActionSetPos_2;
UVRIA_LAYOUT32(uvria_CNISCamActionSetPos_2,alvo,0x14);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPos_2,distancia,0x2c);
typedef struct {
    uint8_t desconhecido_0[0x28];
    int32_t distancia;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x30];
} uvria_TCameraSetPos_2;
UVRIA_LAYOUT32(uvria_TCameraSetPos_2,alvo,0x44);
UVRIA_TAMANHO32(uvria_TCameraSetPos_2,0x80);
typedef struct {
    uint8_t desconhecido_0[0x8f24 + UVRIA_PONTEIROS(104)];
    uvria_TCameraSetPos_2 cameras[4];
} uvria_GameCamSetPos_2;
UVRIA_LAYOUT32(uvria_GameCamSetPos_2,cameras[0].posicao,0x8f50);
UVRIA_LAYOUT32(uvria_GameCamSetPos_2,cameras[0].alvo,0x8f68);
UVRIA_JOGO(tGame) extern uvria_GameCamSetPos_2 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraSetPos_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction20ms_bCamSameAsGameCamE) extern bool uvria_CNISCamAction_ms_bCamSameAsGameCam;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CNISScene *cena);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);

/* _ZN19CNISCamActionSetPos4InitEP13CNISCamActionP9CNISScene @002ea374
*/
void uvria_CNISCamActionSetPos_Init(uvria_CNISCamActionSetPos_2 *este,uvria_CNISCamAction *anterior,uvria_CNISScene *cena)
{
    uvria_CNISCamAction_ms_bCamSameAsGameCam=true;
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    if(!este->acao.valida)return;
    uvria_TCameraSetPos_2 *c=&uvria_CNISCamAction_ms_tCamera;
    if(este->alvo.tipo==2)c->alvo=uvria_tGame.cameras[uvria_XNET_iLinkNumber].alvo;
    else{
        c->alvo=uvria_CNISRelVariable_Get3D(&este->alvo,este->acao.cena);
        uvria_CNISCamAction_ms_bCamSameAsGameCam=false;
    }
    if(este->posicao.tipo==2)c->posicao=uvria_tGame.cameras[uvria_XNET_iLinkNumber].posicao;
    else{
        c->posicao=uvria_CNISRelVariable_Get3D(&este->posicao,este->acao.cena);
        uvria_CNISCamAction_ms_bCamSameAsGameCam=false;
    }
    if(este->distancia==-1)c->distancia=uvria_tGame.cameras[uvria_XNET_iLinkNumber].distancia;
    else{
        c->distancia=este->distancia;
        uvria_CNISCamAction_ms_bCamSameAsGameCam=false;
    }
    c->cima=(uvria_TPoint3D){0,0,0x8000};
}
