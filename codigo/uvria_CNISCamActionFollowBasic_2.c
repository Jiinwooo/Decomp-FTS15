/* Parâmetros iniciais da câmera de acompanhamento básico. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t porcentagem,desconhecido_15;
    int16_t distancia_pedida;
    uint8_t desconhecido_18[2];
    int16_t afastamento_inicio,afastamento_fim,rotacao_inicio,rotacao_delta,altura_inicio;
    uint8_t desconhecido_24[4];
    int16_t distancia_inicio,distancia_fim;
    uint8_t desconhecido_2c[4];
    uvria_TPoint3D alvo_inicio;
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionFollowBasic_2;
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic_2,afastamento_inicio,0x1a);
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic_2,alvo_inicio,0x30);
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic_2,direcao,0x48);
typedef struct {
    uint8_t desconhecido_0[0x28];
    int32_t distancia;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x6c-0x50];
    int32_t afastamento,rotacao;
} uvria_TCameraFollowBasic_2;
UVRIA_LAYOUT32(uvria_TCameraFollowBasic_2,afastamento,0x6c);
UVRIA_LAYOUT32(uvria_TCameraFollowBasic_2,rotacao,0x70);
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraFollowBasic_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISCamAction14GetMinDistanceEv) extern int uvria_CNISCamAction_GetMinDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZN13CNISCamAction14GetMaxDistanceEv) extern int uvria_CNISCamAction_GetMaxDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao,const uvria_CNISScene *cena,uvria_TPoint *ponto);

/* _ZN24CNISCamActionFollowBasic4InitEP13CNISCamActionP9CNISScene @002e8a40
 * GetMinDistance e GetMaxDistance não leem este (constantes 160 e 3200).
*/
void uvria_CNISCamActionFollowBasic_Init(uvria_CNISCamActionFollowBasic_2 *este,uvria_CNISCamAction *anterior,uvria_CNISScene *cena)
{
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    uvria_TCameraFollowBasic_2 *c=&uvria_CNISCamAction_ms_tCamera;
    este->afastamento_inicio=(int16_t)(c->afastamento/1024);
    este->rotacao_inicio=(int16_t)c->rotacao;
    este->altura_inicio=(int16_t)(c->alvo.z/1024);
    este->distancia_inicio=(int16_t)c->distancia;
    if(este->acao.valida){
        uint32_t r=(uint16_t)este->rotacao_inicio;
        if(este->direcao.variavel&&este->direcao.variavel->tipo!=2)
            r=(uint32_t)uvria_CNISDirection_GetRotation(&este->direcao,cena,(uvria_TPoint *)(void *)&c->posicao);
        r-=(uint16_t)este->rotacao_inicio;
        este->rotacao_delta=(int16_t)((uint16_t)r>1024?1024u-r:r);
        uint8_t p=este->porcentagem;
        int base=uvria_CNISCamAction_GetMinDistance(&este->acao);
        int maximo=uvria_CNISCamAction_GetMaxDistance(&este->acao);
        int minimo=uvria_CNISCamAction_GetMinDistance(&este->acao);
        float f=p>100?1.0f:(float)p*0.01f;
        int faixa=(int32_t)((uint32_t)maximo-minimo);
        este->afastamento_fim=(int16_t)((uint32_t)base+(int32_t)(f*(float)faixa));
        este->alvo_inicio=uvria_CNISRelVariable_Get3D(&este->alvo,cena);
        este->distancia_fim=este->distancia_pedida==-1?este->distancia_inicio:este->distancia_pedida;
    }
}
