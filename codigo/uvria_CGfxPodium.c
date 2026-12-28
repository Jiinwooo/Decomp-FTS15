/* Posiciona o pódio no início da cena de apresentação. */
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_0[0xbc + UVRIA_PONTEIROS(38)], objetos; } uvria_CNISScene_podio;
UVRIA_JOGO(_ZN10CGfxPodium10ms_bActiveE) extern uint8_t uvria_CGfxPodium_ms_bActive;
UVRIA_JOGO(_ZN10CGfxPodium10ms_mMatrixE) extern uvria_CXGSMatrix32 uvria_CGfxPodium_ms_mMatrix;
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CNISScene_podio *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZN9CNISScene12GetPodiumPosEv) extern uvria_TPoint3D uvria_CNISScene_GetPodiumPos(uvria_CNISScene_podio *cena);
UVRIA_JOGO(_ZN9CNISScene12GetPodiumRotEv) extern int32_t uvria_CNISScene_GetPodiumRot(uvria_CNISScene_podio *cena);
UVRIA_JOGO(_Z23MakeTranslationMatrix32RK12CXGSVector32) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32_vetor(const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);

/* _ZN10CGfxPodium7ProcessEv @0018b3ac
*/
void uvria_CGfxPodium_Process(void)
{
    uvria_CNISScene_podio *cena = uvria_NIS_GetCurrentScene();
    if (!cena || !(cena->objetos & 8u)) {
        if (!cena || uvria_CGfxPodium_ms_bActive) uvria_CGfxPodium_ms_bActive = 0;
        return;
    }
    if (uvria_CGfxPodium_ms_bActive) return;
    uvria_CGfxPodium_ms_bActive = 1;
    uvria_TPoint3D p = uvria_CNISScene_GetPodiumPos(cena);
    int32_t rotacao = uvria_CNISScene_GetPodiumRot(cena);
    uvria_CXGSVector32 deslocamento = {(float)p.x * (-1.0f / 32768.0f), (float)p.z / 32768.0f, (float)p.y / 32768.0f};
    uvria_CGfxPodium_ms_mMatrix = uvria_MakeTranslationMatrix32_vetor(&deslocamento);
    int32_t graus = (int32_t)((uint32_t)rotacao * 360u) / 16384;
    uvria_CXGSMatrix32 giro = uvria_MakeYRotationMatrix32((float)graus * 0.0174532924f);
    uvria_MatrixMultiply32(&uvria_CGfxPodium_ms_mMatrix, &uvria_CGfxPodium_ms_mMatrix, &giro);
}
