/* Reflexos do sol na lente: dez quadrados na linha que vai do sol ao centro da imagem. */
#include "uvria_CXGSVertexList.h"
#pragma STDC FP_CONTRACT OFF
typedef struct {
    float posicao, tamanho;                     /* 0 = no sol, 1 = no centro da imagem */
    float u0, v0, u1, v1;
    uint8_t cor[4];                             /* o primeiro byte não é usado */
} uvria_ItemReflexo_3;
UVRIA_TAMANHO_FIXO(uvria_ItemReflexo_3, 0x1c);
typedef struct { float v[4]; } uvria_Constante4_3;

UVRIA_JOGO(dado_007048e8) extern uvria_CXGSVertexList *uvria_lista_reflexos;
UVRIA_JOGO(_ZN13CGFXLensFlare13s_tFlareSetupE) extern const uvria_ItemReflexo_3 uvria_itens_reflexo[11];
UVRIA_JOGO(_ZN13CGFXLensFlare15s_vSunDirectionE) extern uvria_CXGSVector32 uvria_CGFXLensFlare_s_vSunDirection;
UVRIA_JOGO(_ZN13CGFXLensFlare17s_fLensFlareScaleE) extern float uvria_CGFXLensFlare_s_fLensFlareScale;
UVRIA_JOGO(_ZN13CGFXLensFlare12s_fIntensityE) extern float uvria_CGFXLensFlare_s_fIntensity;
UVRIA_JOGO(_ZN13CGFXLensFlare13s_fVisibilityE) extern float uvria_CGFXLensFlare_s_fVisibility;
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Constante4_3 *valor, uint32_t quantos);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN10CXGSCamera14GetUpDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetUpDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera17GetRightDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetRightDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera19GetForwardDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetForwardDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera6GetFOVEv) extern float uvria_CXGSCamera_GetFOV(void);
UVRIA_JOGO(_ZN14CXGSVertexList11AddPositionERK12CXGSVector32) extern void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList *este, const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN14CXGSVertexList5AddUVEff) extern void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList *este, float u, float v);
UVRIA_JOGO(_ZN14CXGSVertexList18AddColourARGB_8888Ej) extern void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList *este, uint32_t argb);

static uvria_CXGSVector32 soma(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z}; }
static uvria_CXGSVector32 tira(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z}; }
static uvria_CXGSVector32 vezes(uvria_CXGSVector32 a, float t) { return (uvria_CXGSVector32){a.x * t, a.y * t, a.z * t}; }
static float escalar(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static void ponto(uvria_CXGSVector32 p, float u, float v, uint32_t cor)
{
    uvria_CXGSVertexList_AddPosition(uvria_lista_reflexos, &p);
    uvria_CXGSVertexList_AddUV(uvria_lista_reflexos, u, v);
    uvria_CXGSVertexList_AddColourARGB_8888(uvria_lista_reflexos, cor);
}

/* _ZN13CGFXLensFlare12RenderFlaresEv @0016f45c
*/
void uvria_CGFXLensFlare_RenderFlares(void)
{
    uvria_CXGSVector32 camera, cima, direita, frente;
    uvria_glDisable(0xb71);                     /* GL_DEPTH_TEST */
    uvria_XGSSetShaderConstant(0x1c, &(uvria_Constante4_3){{1.0f, 1.0f, 0.0f, 0.0f}}, 1);
    float escala = uvria_CGFXLensFlare_s_fLensFlareScale, brilho = uvria_CGFXLensFlare_s_fVisibility * 9.0f * uvria_CGFXLensFlare_s_fIntensity * escala;
    if (brilho < 0.0f) brilho = 0.0f;
    else if (brilho > escala) brilho = escala;
    uvria_CXGSCamera_GetPosition(&camera);
    uvria_CXGSCamera_GetUpDirection(&cima);
    uvria_CXGSCamera_GetRightDirection(&direita);
    uvria_CXGSCamera_GetForwardDirection(&frente);
    float abertura = tanf(uvria_CXGSCamera_GetFOV() * 0.5f);

    if (uvria_lista_reflexos) {
        float claridade = brilho / escala, distancia = escalar(frente, uvria_CGFXLensFlare_s_vSunDirection);
        uvria_CXGSVector32 sol = {uvria_CGFXLensFlare_s_vSunDirection.x / distancia + camera.x, uvria_CGFXLensFlare_s_vSunDirection.y / distancia + camera.y, uvria_CGFXLensFlare_s_vSunDirection.z / distancia + camera.z};
        uvria_CXGSVector32 caminho = tira(soma(frente, camera), sol);
        uvria_lista_reflexos->vt->Empty(uvria_lista_reflexos);
        for (int i = 1; i <= 10; i++) {         /* o item 0 é o próprio sol e não é desenhado */
            const uvria_ItemReflexo_3 *item = &uvria_itens_reflexo[i];
            uvria_CXGSVector32 centro = soma(sol, vezes(caminho, item->posicao));
            float tamanho = item->tamanho * (abertura * escalar(tira(centro, camera), frente));
            uvria_CXGSVector32 lado = vezes(direita, tamanho), alto = vezes(cima, tamanho), esquerda = tira(centro, lado), outro = soma(centro, lado);
            uint32_t cor = 0xff000000u | (uint32_t)((int32_t)(claridade * (float)item->cor[1]) << 16) | (uint32_t)((int32_t)(claridade * (float)item->cor[2]) << 8)
                         | (uint32_t)(int32_t)(claridade * (float)item->cor[3]);
            ponto(soma(esquerda, alto), item->u0, item->v0, cor);
            ponto(soma(outro, alto), item->u1, item->v0, cor);
            ponto(tira(esquerda, alto), item->u0, item->v1, cor);
            ponto(tira(esquerda, alto), item->u0, item->v1, cor);
            ponto(soma(outro, alto), item->u1, item->v0, cor);
            ponto(tira(outro, alto), item->u1, item->v1, cor);
        }
        uvria_lista_reflexos->vt->InsertIntoDisplayList(uvria_lista_reflexos, NULL, 0, NULL);
    }
    uvria_XGSSetShaderConstant(0x1c, &(uvria_Constante4_3){{0.0f, 0.0f, 0.0f, 0.0f}}, 1);
    uvria_glEnable(0xb71);
    uvria_glDepthFunc(0x203);
    uvria_glDepthMask(1);
}
