/* Refletores: posições lidas do modelo do estádio e brilho desenhado na tela. */
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
enum { UVRIA_BAIXOS, UVRIA_ALTOS };
typedef struct { uvria_CXGSVector32 *pontos; uint16_t total; float tamanho, opacidade; } uvria_GrupoRefletores_3;

typedef struct { uint32_t letras_0, letras_4, letras_8, letras_12; uint8_t resto[0x48 - 16]; } uvria_NomePonto_3;
typedef struct { uvria_NomePonto_3 nome; const uvria_CXGSVector32 *posicao; uint8_t desconhecido_4c[12 + UVRIA_PONTEIROS(2)]; } uvria_PontoModelo_3;
UVRIA_LAYOUT32(uvria_PontoModelo_3, posicao, 0x48);
UVRIA_TAMANHO32(uvria_PontoModelo_3, 0x58);
typedef struct { uint8_t desconhecido_00[0xb4 + UVRIA_PONTEIROS(19)]; const uvria_PontoModelo_3 *pontos; uint8_t desconhecido_b8[12 + UVRIA_PONTEIROS(2)]; int32_t total; } uvria_ModeloRefletores_3;
UVRIA_LAYOUT32(uvria_ModeloRefletores_3, total, 0xc4);
typedef struct { float r, g, b, a; } uvria_CorRefletor_3;

UVRIA_JOGO(_ZN15CGfxFloodLights9ms_LightsE) extern uvria_GrupoRefletores_3 uvria_refletores[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(GFXCAMERA_vTarget) extern uvria_CXGSVector32 uvria_GFXCAMERA_vTarget;
UVRIA_JOGO(GFXCAMERA_vPos) extern uvria_CXGSVector32 uvria_GFXCAMERA_vPos;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(dado_006f64d0) extern uvria_CorRefletor_3 uvria_cor_refletor_alto;
UVRIA_JOGO(dado_006f64e0) extern uint32_t uvria_guarda_refletor_alto;
UVRIA_JOGO(dado_006f64e4) extern uint32_t uvria_guarda_refletor_baixo;
UVRIA_JOGO(dado_006f64e8) extern uint32_t uvria_guarda_refletor_minimo;
UVRIA_JOGO(dado_006f64ec) extern uint32_t uvria_guarda_refletor_maximo;
UVRIA_JOGO(dado_006f64f0) extern uvria_CXGSVector32 uvria_refletor_minimo;
UVRIA_JOGO(dado_006f64fc) extern uvria_CXGSVector32 uvria_refletor_maximo;
UVRIA_JOGO(dado_006f6508) extern uvria_CorRefletor_3 uvria_cor_refletor_baixo;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_PK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_ponteiro(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uint32_t *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *);
UVRIA_JOGO(_ZN16CGfxGlareManager11GetInstanceEv) extern void *uvria_CGfxGlareManager_GetInstance(void);
UVRIA_JOGO(_ZN16CGfxGlareManager12PrepareFrameEv) extern void uvria_CGfxGlareManager_PrepareFrame(void *este);
UVRIA_JOGO(_ZN16CGfxGlareManager8AddGlareEP12CXGSVector32R10CXGSColourfi) extern void uvria_CGfxGlareManager_AddGlare(void *este, const uvria_CXGSVector32 *ponto, const uvria_CorRefletor_3 *cor, float tamanho, int32_t figura);
UVRIA_JOGO(_ZN16CGfxGlareManager6RenderEv) extern void uvria_CGfxGlareManager_Render(void *este);
UVRIA_JOGO(_Z20GFX_FastOnScreenTestR12CXGSMatrix32R12CXGSVector32S2_) extern bool uvria_GFX_FastOnScreenTest(const uvria_CXGSMatrix32 *m, const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b);

static int32_t tipo_do_refletor(const uvria_PontoModelo_3 *ponto)
{
    const char *nome = (const char *)&ponto->nome;
    if (!strncmp(nome, "Light_Flood", 11)) return UVRIA_ALTOS;
    if (!strncmp(nome, "LowLight_Flood", 14) || !strncmp(nome, "Light_Flare", 11)) return UVRIA_BAIXOS;
    return -1;
}

static void aumenta_grupo(uvria_GrupoRefletores_3 *grupo, uint16_t antes)
{
    if (!grupo->total) return;
    uvria_CXGSVector32 *pontos = uvria_novo_vetor(grupo->total * sizeof *pontos, 0, 0);
    if (grupo->pontos) {
        memcpy(pontos, grupo->pontos, antes * sizeof *pontos);
        uvria_apaga_vetor(grupo->pontos);
    }
    grupo->pontos = pontos;
    grupo->total = antes;
}

/* _ZN15CGfxFloodLights14AddFloodLightsEPK9CXGSModelPK12CXGSMatrix32 @0016a880
*/
void uvria_CGfxFloodLights_AddFloodLights(const uvria_ModeloRefletores_3 *modelo, const uvria_CXGSMatrix32 *matriz)
{
    uint16_t antes[2] = { uvria_refletores[UVRIA_BAIXOS].total, uvria_refletores[UVRIA_ALTOS].total };
    for (int32_t i = 0; i < modelo->total; i++) {
        int32_t tipo = tipo_do_refletor(&modelo->pontos[i]);
        if (tipo >= 0) uvria_refletores[tipo].total++;
    }
    uvria_refletores[UVRIA_ALTOS].tamanho = 20.0f, uvria_refletores[UVRIA_ALTOS].opacidade = 1.0f;
    uvria_refletores[UVRIA_BAIXOS].tamanho = 8.0f, uvria_refletores[UVRIA_BAIXOS].opacidade = 2.0f;
    for (int32_t i = 0; i < 2; i++) aumenta_grupo(&uvria_refletores[i], antes[i]);
    for (int32_t i = 0; i < modelo->total; i++) {
        int32_t tipo = tipo_do_refletor(&modelo->pontos[i]);
        if (tipo < 0) continue;
        uvria_GrupoRefletores_3 *grupo = &uvria_refletores[tipo];
        uvria_CXGSVector32 *ponto = &grupo->pontos[grupo->total];
        *ponto = *modelo->pontos[i].posicao;
        if (matriz) uvria_VectorMatrixMultiply_ponteiro(ponto, ponto, matriz);
        grupo->total++;
    }
}

static bool primeira_vez(uint32_t *guarda) { return !(__atomic_load_n(guarda, __ATOMIC_ACQUIRE) & 1) && uvria_guard_acquire(guarda); }

static float distancia2(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b)
{
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    return x * x + y * y + z * z;
}

static void acende(void *brilhos, int32_t qual, const uvria_CorRefletor_3 *cor, float tamanho, float perto)
{
    for (int32_t i = 0; i < uvria_refletores[qual].total; i++) {
        uvria_CXGSMatrix32 matriz = uvria_matriz_identidade;
        uvria_CXGSVector32 ponto = uvria_refletores[qual].pontos[i];
        matriz.m[3][0] = ponto.x, matriz.m[3][1] = ponto.y, matriz.m[3][2] = ponto.z;
        if (uvria_GFX_FastOnScreenTest(&matriz, &uvria_refletor_minimo, &uvria_refletor_maximo) != 1) continue;
        if (distancia2(&ponto, &uvria_GFXCAMERA_vPos) > perto) uvria_CGfxGlareManager_AddGlare(brilhos, &ponto, cor, tamanho, qual == UVRIA_BAIXOS);
    }
}

/* _ZN15CGfxFloodLights6RenderEv @0016ad64
*/
void uvria_CGfxFloodLights_Render(void)
{
    const uvria_GrupoRefletores_3 *altos = &uvria_refletores[UVRIA_ALTOS], *baixos = &uvria_refletores[UVRIA_BAIXOS];
    if ((!altos->pontos && !baixos->pontos) || !uvria_CMatchSetup_ms_tInfo.hora_do_dia) return;
    if (primeira_vez(&uvria_guarda_refletor_alto)) {
        uvria_cor_refletor_alto = (uvria_CorRefletor_3){ 1.0f, 1.0f, 1.0f, 1.0f };
        uvria_guard_release(&uvria_guarda_refletor_alto);
    }
    if (primeira_vez(&uvria_guarda_refletor_baixo)) {
        uvria_cor_refletor_baixo = (uvria_CorRefletor_3){ 0.899999976f, 0.899999976f, 1.0f, 1.0f };
        uvria_guard_release(&uvria_guarda_refletor_baixo);
    }
    float perto = distancia2(&uvria_GFXCAMERA_vPos, &uvria_GFXCAMERA_vTarget), tamanho_alto = altos->tamanho, tamanho_baixo = baixos->tamanho;
    uvria_cor_refletor_alto.a = altos->opacidade;
    uvria_cor_refletor_baixo.a = baixos->opacidade;
    void *brilhos = uvria_CGfxGlareManager_GetInstance();
    uvria_CGfxGlareManager_PrepareFrame(brilhos);
    if (primeira_vez(&uvria_guarda_refletor_minimo)) {
        uvria_refletor_minimo = (uvria_CXGSVector32){ -1.5f, 0.0f, -1.5f };
        uvria_guard_release(&uvria_guarda_refletor_minimo);
    }
    if (primeira_vez(&uvria_guarda_refletor_maximo)) {
        uvria_refletor_maximo = (uvria_CXGSVector32){ 1.5f, 1.5f, 1.5f };
        uvria_guard_release(&uvria_guarda_refletor_maximo);
    }
    acende(brilhos, UVRIA_ALTOS, &uvria_cor_refletor_alto, tamanho_alto, perto);
    acende(brilhos, UVRIA_BAIXOS, &uvria_cor_refletor_baixo, tamanho_baixo, perto);
    uvria_CGfxGlareManager_Render(brilhos);
}
