/* Inicialização dos pontos de uma interpolação básica de câmera. */
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAct *ato;
    int32_t desconhecido_4;
    int16_t tempo,duracao;
    uint8_t desconhecido_c[4];
    void *sequencias,*acoes[33],*atores,*camera,*camera_inicial;
    uint8_t desconhecido_a4[0xc0-0xa4];
    uvria_CNISRelVariable fogos,fontes[2],podio;
    uvria_CNISDirection direcao_podio;
    uvria_CNISRelVariable confete;
    uvria_CNISDirection direcao_base;
    uvria_CNISRelVariable base;
    uint8_t desconhecido_110[4];
    uvria_CNISRelVariable *centro_area;
    uint8_t desconhecido_118[12];
    int8_t direcao;
} uvria_CenaMoveBasic_2;
UVRIA_LAYOUT32(uvria_CenaMoveBasic_2,direcao,0x124);
typedef struct {
    uvria_CNISCamAction acao;
    int8_t porcentagem;
    uint8_t desconhecido_15[3];
    int16_t distancia_pedida;
    int16_t afastamento_inicio,afastamento_fim,rotacao_inicio,rotacao_delta,altura_inicio;
    int32_t altura_fim;
    uint8_t desconhecido_28[2];
    int16_t distancia_inicio,distancia_fim;
    uint8_t desconhecido_2e[2];
    uvria_TPoint3D pos_inicio,pos_fim;
    uvria_CNISRelVariable posicao;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionMoveBasic_2;
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic_2,afastamento_inicio,0x1a);
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic_2,altura_fim,0x24);
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic_2,pos_inicio,0x30);
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic_2,direcao,0x54);
typedef struct {
    uint8_t desconhecido_0[0x28];
    int32_t distancia;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x6c-0x50];
    int32_t afastamento,rotacao;
} uvria_TCameraMoveBasic_2;
UVRIA_LAYOUT32(uvria_TCameraMoveBasic_2,afastamento,0x6c);
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_TCameraMoveBasic_2 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction12ms_bX2CameraE) extern bool uvria_CNISCamAction_camera_dupla;
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao,uvria_CNISCamAction *anterior,uvria_CenaMoveBasic_2 *cena);
UVRIA_JOGO(_ZN13CNISCamAction14GetMinDistanceEv) extern int uvria_CNISCamAction_GetMinDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZN13CNISCamAction14GetMaxDistanceEv) extern int uvria_CNISCamAction_GetMaxDistance(const uvria_CNISCamAction *este);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CenaMoveBasic_2 *cena);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao,const uvria_CenaMoveBasic_2 *cena,uvria_TPoint *ponto);

/* _ZN22CNISCamActionMoveBasic4InitEP13CNISCamActionP9CNISScene @002e9bb8
 * GetMinDistance e GetMaxDistance não leem o receptor.
*/
void uvria_CNISCamActionMoveBasic_Init(uvria_CNISCamActionMoveBasic_2 *este,uvria_CNISCamAction *anterior,uvria_CenaMoveBasic_2 *cena)
{
    uvria_CNISCamAction_Init(&este->acao,anterior,cena);
    uvria_TCameraMoveBasic_2 *c=&uvria_CNISCamAction_ms_tCamera;
    este->afastamento_inicio=(int16_t)(c->afastamento/1024);
    este->rotacao_inicio=(int16_t)c->rotacao;
    este->pos_inicio=c->posicao;
    este->altura_inicio=(int16_t)(c->alvo.z/1024);
    este->distancia_inicio=(int16_t)c->distancia;
    if(este->acao.valida){
        uint32_t r=(uint16_t)este->rotacao_inicio;
        if(este->direcao.variavel&&este->direcao.variavel->tipo!=2)
            r=(uint32_t)uvria_CNISDirection_GetRotation(&este->direcao,cena,(uvria_TPoint *)(void *)&este->pos_inicio);
        r-=(uint16_t)este->rotacao_inicio;
        if((uint16_t)r>0x2000)r=0x2000u-r;
        este->rotacao_delta=(int16_t)r;
        este->rotacao_delta=(int16_t)((uint32_t)r*(int)cena->direcao);
        int p=este->porcentagem;
        if(p==-1)este->afastamento_fim=este->afastamento_inicio;
        else{
            float f=p<0?0.0f:p>100?1.0f:(float)p*0.01f;
            int base=uvria_CNISCamAction_GetMinDistance(&este->acao);
            int maximo=uvria_CNISCamAction_GetMaxDistance(&este->acao);
            int minimo=uvria_CNISCamAction_GetMinDistance(&este->acao);
            int faixa=(int32_t)((uint32_t)maximo-minimo);
            este->afastamento_fim=(int16_t)((uint32_t)base+(int32_t)(f*(float)faixa));
        }
        este->pos_fim=este->posicao.tipo==2?este->pos_inicio:uvria_CNISRelVariable_Get3D(&este->posicao,cena);
        este->distancia_fim=este->distancia_pedida==-1?este->distancia_inicio:este->distancia_pedida;
        if(uvria_CNISCamAction_camera_dupla&&este->altura_fim<0)
            este->altura_fim=(uint16_t)este->altura_inicio;
    }
}
