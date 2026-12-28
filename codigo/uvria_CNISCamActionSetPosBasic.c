/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionSetPosBasic.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);
typedef struct {
    uint8_t desconhecido_0[0x2c];
    uvria_TPoint3D alvo, eixo, posicao;
    uint8_t desconhecido_50[0x18], igual_jogo, desconhecido_69[3];
    int32_t distancia, rotacao;
} uvria_Camera_cena;
UVRIA_LAYOUT32(uvria_Camera_cena, eixo, 0x38);
UVRIA_LAYOUT32(uvria_Camera_cena, posicao, 0x44);
UVRIA_LAYOUT32(uvria_Camera_cena, distancia, 0x6c);
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_Camera_cena uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_ZN13CNISCamAction12ms_bX2CameraE) extern uint8_t uvria_CNISCamAction_camera_dupla;
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao, int distancia);
UVRIA_JOGO(_ZTV24CNISCamActionSetPosBasic) extern const void *const uvria_vt_CNISCamActionSetPosBasic[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionSetPosBasic *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionSetPosBasic + 2);
    uvria_CNISDirection_destroi(&este->direcao);
    uvria_CNISRelVariable_destroi(&este->alvo);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN24CNISCamActionSetPosBasicD2Ev @002ea890 */
uvria_CNISCamActionSetPosBasic *uvria_CNISCamActionSetPosBasic_destroi(uvria_CNISCamActionSetPosBasic *este)
{
    return (uvria_CNISCamActionSetPosBasic *)limpa_componentes(este);
}

/* _ZN24CNISCamActionSetPosBasicD0Ev @002ea8d8 */
void uvria_CNISCamActionSetPosBasic_destroi_e_apaga(uvria_CNISCamActionSetPosBasic *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}

/* _ZN24CNISCamActionSetPosBasic7ProcessEi @002eaaec */
int uvria_CNISCamActionSetPosBasic_Process(uvria_CNISCamActionSetPosBasic *este, int delta)
{
    (void)delta;
    uvria_CNISCamAction_ms_tCamera.rotacao = este->rotacao;
    uvria_CNISCamAction_ms_tCamera.distancia = (int)este->distancia << 10;
    uvria_CNISCamAction_ms_tCamera.igual_jogo = 0;
    if (uvria_CNISCamAction_camera_dupla) {
        uvria_TPoint deslocamento = uvria_XMATH_Project(este->rotacao, este->distancia << 10);
        uvria_CNISCamAction_ms_tCamera.posicao.x = (uint32_t)uvria_CNISCamAction_ms_tCamera.alvo.x - (uint32_t)deslocamento.x;
        uvria_CNISCamAction_ms_tCamera.posicao.y = (uint32_t)uvria_CNISCamAction_ms_tCamera.alvo.y - (uint32_t)deslocamento.y;
        uvria_CNISCamAction_ms_tCamera.posicao.z = este->altura << 10;
        uvria_CNISCamAction_ms_tCamera.eixo = (uvria_TPoint3D){0,0,4096};
    }
    if (este->aplicada) return 1;
    este->aplicada = 1;
    return 0;
}
