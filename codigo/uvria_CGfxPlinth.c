/* Ativa o pedestal da cena e aplica a transformação do modelo de apresentação. */
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_0[0xbc + UVRIA_PONTEIROS(38)], objetos; } uvria_CNISScene_pedestal;
UVRIA_JOGO(_ZN10CGfxPlinth10ms_bActiveE) extern uint8_t uvria_CGfxPlinth_ms_bActive;
UVRIA_JOGO(_ZN10CGfxPlinth10ms_mMatrixE) extern uvria_CXGSMatrix32 uvria_CGfxPlinth_ms_mMatrix;
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CNISScene_pedestal *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZN9CNISScene12GetPlinthPosEv) extern uvria_TPoint3D uvria_CNISScene_GetPlinthPos(uvria_CNISScene_pedestal *cena);
UVRIA_JOGO(_ZN9CNISScene12GetPlinthRotEv) extern int32_t uvria_CNISScene_GetPlinthRot(uvria_CNISScene_pedestal *cena);
UVRIA_JOGO(_ZN7CGfxNIS9SetActiveENS_8ENISPropEb) extern void uvria_CGfxNIS_SetActive(int32_t objeto, bool ativo);
UVRIA_JOGO(_ZN7CGfxNIS14SetWorldMatrixENS_8ENISPropE12CXGSMatrix32) extern void uvria_CGfxNIS_SetWorldMatrix(int32_t objeto, uvria_CXGSMatrix32 matriz);
UVRIA_JOGO(_Z23MakeTranslationMatrix32RK12CXGSVector32) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32_vetor(const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x, float y, float z);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
void uvria_CGfxPlinth_SetPos(uvria_TPoint3D *posicao, int32_t rotacao);

/* _ZN10CGfxPlinth7ProcessEv @0018b548
*/
void uvria_CGfxPlinth_Process(void)
{
    uvria_CNISScene_pedestal *cena = uvria_NIS_GetCurrentScene();
    bool mostrar = cena && (cena->objetos & 32u);
    if (cena && mostrar == (uvria_CGfxPlinth_ms_bActive != 0)) return;
    uvria_CGfxPlinth_ms_bActive = mostrar;
    uvria_CGfxNIS_SetActive(0, mostrar);
    if (mostrar) {
        uvria_TPoint3D posicao = uvria_CNISScene_GetPlinthPos(cena);
        int32_t rotacao = uvria_CNISScene_GetPlinthRot(cena);
        uvria_CGfxPlinth_SetPos(&posicao,rotacao);
    }
}

/* _ZN10CGfxPlinth6SetPosEP8TPoint3Di @0018bf08 */
void uvria_CGfxPlinth_SetPos(uvria_TPoint3D *posicao, int32_t rotacao)
{
    uvria_CXGSVector32 mundo = {(float)posicao->x * (-1.0f / 32768.0f), (float)posicao->z / 32768.0f, (float)posicao->y / 32768.0f};
    uvria_CGfxPlinth_ms_mMatrix = uvria_MakeTranslationMatrix32_vetor(&mundo);
    int32_t graus = (int32_t)((uint32_t)rotacao * 360u) / 16384;
    uvria_CXGSMatrix32 giro = uvria_MakeYRotationMatrix32((float)graus * 0.0174532924f);
    uvria_MatrixMultiply32(&uvria_CGfxPlinth_ms_mMatrix, &uvria_CGfxPlinth_ms_mMatrix, &giro);
    uvria_CGfxNIS_SetActive(0, true);
    uvria_CXGSMatrix32 modelo = uvria_CGfxPlinth_ms_mMatrix;
    uvria_CXGSMatrix32 escala = uvria_MakeScaleMatrix32_eixos(0.0065f, 0.0065f, 0.0065f);
    uvria_MatrixMultiply32(&modelo, &modelo, &escala);
    modelo.m[3][1] = 1.23f;
    uvria_CGfxNIS_SetWorldMatrix(0, modelo);
}
