/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionSetPos.h"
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
UVRIA_JOGO(_ZN13CNISCamAction20ms_bCamSameAsGameCamE) extern uint8_t uvria_CNISCamAction_ms_bCamSameAsGameCam;
UVRIA_JOGO(_ZN13CNISCamAction7ProcessEi) extern int uvria_CNISCamAction_Process(uvria_CNISCamAction *acao, int delta);
UVRIA_JOGO(_ZTV19CNISCamActionSetPos) extern const void *const uvria_vt_CNISCamActionSetPos[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionSetPos *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionSetPos + 2);
    uvria_CNISRelVariable_destroi(&este->alvo);
    uvria_CNISRelVariable_destroi(&este->origem);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN19CNISCamActionSetPosD2Ev @002ea2dc */
uvria_CNISCamActionSetPos *uvria_CNISCamActionSetPos_destroi(uvria_CNISCamActionSetPos *este)
{
    return (uvria_CNISCamActionSetPos *)limpa_componentes(este);
}

/* _ZN19CNISCamActionSetPosD0Ev @002ea324 */
void uvria_CNISCamActionSetPos_destroi_e_apaga(uvria_CNISCamActionSetPos *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}

/* _ZN19CNISCamActionSetPos7ProcessEi @002ea58c */
int uvria_CNISCamActionSetPos_Process(uvria_CNISCamActionSetPos *este, int delta)
{
    uvria_CNISCamAction_ms_tCamera.igual_jogo = uvria_CNISCamAction_ms_bCamSameAsGameCam;
    uvria_CNISCamAction_Process(&este->acao, delta);
    if (este->aplicada) return 1;
    este->aplicada = 1;
    return 0;
}
