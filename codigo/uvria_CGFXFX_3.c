/* Partículas do estádio: confete da festa do título, fontes de faíscas e a emissão de cada partícula na lista de vértices. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CGFXFX_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_PI 3.14159274f
#define UVRIA_METRO 3.05175781e-05f          /* 1/32768: ponto fixo do jogo para metro */
#define UVRIA_GIRO 0.000122070312f           /* 1/8192 de meia volta */
#define UVRIA_MAX_PARTICULAS 0xc00

typedef struct uvria_CNISScene uvria_CNISScene;
UVRIA_JOGO(_ZN6CGFXFX22ms_iNumActiveParticlesE) extern int32_t uvria_CGFXFX_ms_iNumActiveParticles;
UVRIA_JOGO(_ZN6CGFXFX12ms_tParticleE) extern uvria_ParticulaFx_3 uvria_CGFXFX_ms_tParticle[UVRIA_MAX_PARTICULAS];
UVRIA_JOGO(_ZN6CGFXFX18ms_vBillboardVertsE) extern uvria_CXGSVector32 uvria_CGFXFX_ms_vBillboardVerts[4];
UVRIA_JOGO(_ZN6CGFXFX22ms_pVertexListAdditiveE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexListAdditive;
UVRIA_JOGO(_ZN6CGFXFX14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexList;
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_ZN8CXGSTime13GetSystemTimeEv) extern uint32_t uvria_CXGSTime_GetSystemTime(void);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int inicio, int fim);
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CNISScene *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZNK9CNISScene7GetTeamENS_5ETeamE) extern int uvria_CNISScene_GetTeam(const uvria_CNISScene *este, int tipo);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float mistura);
UVRIA_JOGO(_Z26MakeVectorRotationMatrix3212CXGSVector32f) extern uvria_CXGSMatrix32 uvria_MakeVectorRotationMatrix32(uvria_CXGSVector32 eixo, float angulo);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN14CXGSVertexList18AddColourARGB_8888Ej) extern void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList *este, uint32_t argb);
UVRIA_JOGO(_ZN14CXGSVertexList5AddUVEff) extern void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList *este, float u, float v);
UVRIA_JOGO(_ZN14CXGSVertexList11AddPositionERK12CXGSVector32) extern void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList *este, const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN14CXGSVertexList9AddNormalERK12CXGSVector32) extern void uvria_CXGSVertexList_AddNormal(uvria_CXGSVertexList *este, const uvria_CXGSVector32 *normal);

static uvria_CXGSVector32 direcao_sorteada(void)      /* três zeros sorteados dão NaN, como na original */
{
    float x = (float)(uvria_XSYS_RandomNoSync(20) - 10), y = (float)(uvria_XSYS_RandomNoSync(20) - 10), z = (float)(uvria_XSYS_RandomNoSync(20) - 10);
    float inverso = 1.0f / sqrtf(x * x + y * y + z * z);
    return (uvria_CXGSVector32){x * inverso, y * inverso, z * inverso};
}

static void nova_particula(int32_t tipo, uvria_CXGSVector32 posicao, uvria_CXGSVector32 velocidade, float tamanho, float tamanho_fim, uint32_t cor, int giro, int passo_giro, int32_t vida)
{
    if (uvria_CGFXFX_ms_iNumActiveParticles == UVRIA_MAX_PARTICULAS) return;
    uvria_ParticulaFx_3 *p = &uvria_CGFXFX_ms_tParticle[uvria_CGFXFX_ms_iNumActiveParticles++];
    *p = (uvria_ParticulaFx_3){.tipo = tipo, .posicao = posicao, .velocidade = velocidade, .tamanho = tamanho, .tamanho_fim = tamanho_fim, .cor = cor,
                               .giro = (float)giro * UVRIA_PI * UVRIA_GIRO, .passo_giro = (float)passo_giro * UVRIA_PI * UVRIA_GIRO, .vida = vida, .vida_total = vida};
}

/* _ZN6CGFXFX14ConfettiUpdateE8TPoint3Df @0036a57c
 * Cobertura 97%: falta só a chamada de sqrtf para raiz que deu NaN, e a soma de quadrados de inteiros nunca é negativa.
*/
void uvria_CGFXFX_ConfettiUpdate(uvria_TPoint3D centro, float raio)
{
    uvria_CNISScene_GetTeam(uvria_NIS_GetCurrentScene(), 0);        /* o time não é usado: o confete é sempre branco e vermelho */
    int diametro = (int)(raio + raio);
    for (int i = 0; i < 16; i++) {
        uint32_t cor = uvria_XSYS_RandomNoSync(2) ? 0xffff0000u : 0xffffffffu;
        int x = uvria_XSYS_RandomNoSync(diametro), y = uvria_XSYS_RandomNoSync(diametro), giro = uvria_XSYS_RandomNoSync(135), queda = uvria_XSYS_RandomNoSync(8);
        uvria_CXGSVector32 normal = direcao_sorteada(), eixo = direcao_sorteada();
        if (uvria_CGFXFX_ms_iNumActiveParticles == UVRIA_MAX_PARTICULAS) continue;
        uvria_ParticulaFx_3 *p = &uvria_CGFXFX_ms_tParticle[uvria_CGFXFX_ms_iNumActiveParticles++];
        *p = (uvria_ParticulaFx_3){
            .tipo = 4,
            .posicao = {(float)(int)((float)centro.x - raio + (float)x) * -UVRIA_METRO, 6.0f, (float)(int)((float)centro.y - raio + (float)y) * UVRIA_METRO},
            .velocidade = {0.0f, (float)(queda + 2) * -0.00390625f, 0.0f},
            .normal = normal, .eixo = eixo, .angulo = (float)(giro * 180 + 0x1fa4) / UVRIA_PI,
            .tamanho = 0.06f, .tamanho_fim = 0.06f, .cor = cor, .cor_fim = cor, .vida = 1000, .vida_total = 1000};
    }
}

/* _ZN6CGFXFX15FountainsUpdateEP14TFountainsInfo8TPoint3DS2_i @0036a0b8

 *        uvria_CGFXFX_ms_iNumActiveParticles=0,1,100,3050,3056,3060,3071,3072 ret(uvria_XSYS_RandomNoSync)=0..255 */
void uvria_CGFXFX_FountainsUpdate(uvria_InfoFontes_3 *info, uvria_TPoint3D origem, uvria_TPoint3D jato, int32_t abertura)
{
    if (!info->inicio) info->inicio = uvria_CXGSTime_GetSystemTime();
    float jato_x = (float)jato.x * UVRIA_METRO, jato_y = (float)jato.y * UVRIA_METRO, jato_z = (float)jato.z * UVRIA_METRO;
    int faiscas = 16, meia = abertura / 2;
    if (uvria_CXGSTime_GetSystemTime() - info->inicio >= 500)
        faiscas = uvria_XMATH_InterpolateClamp((int)uvria_CXGSTime_GetSystemTime(), (int)(info->inicio + 500), (int)(info->inicio + 2000), 16, 12);
    for (int i = 0; i < 16; i++) {
        if (i < faiscas) {                                  /* faísca que sobe com o jato */
            int x = uvria_XSYS_RandomNoSync(abertura);
            for (int k = 0; k < 4; k++) uvria_XSYS_RandomNoSync(abertura);
            int z = uvria_XSYS_RandomNoSync(abertura);
            uvria_XSYS_RandomNoSync(abertura);
            int y = uvria_XSYS_RandomNoSync(abertura);
            uvria_XSYS_RandomNoSync(abertura);
            int claro = uvria_XSYS_RandomNoSync(0x100), azul = uvria_XSYS_RandomNoSync(claro + 1), giro = uvria_XSYS_RandomNoSync(0x400), passo = uvria_XSYS_RandomNoSync(0x1000);
            nova_particula(2, (uvria_CXGSVector32){(float)origem.x * -UVRIA_METRO, (float)origem.z * UVRIA_METRO, (float)origem.y * UVRIA_METRO},
                           (uvria_CXGSVector32){(float)(x - meia) * -UVRIA_METRO - jato_x, jato_z + (float)(z - meia) * UVRIA_METRO, jato_y + (float)(y - meia) * UVRIA_METRO},
                           0.25f, 0.25f, 0xff000000u | (uint32_t)claro << 16 | (uint32_t)claro << 8 | (uint32_t)azul, giro, passo, 60);
        } else {                                            /* brilho parado: a origem anda junto e vale para as próximas voltas */
            float x = (float)origem.x + -10922.0f, y = (float)origem.y + -10922.0f;
            x += (float)uvria_XSYS_RandomNoSync(0x5554);
            y += (float)uvria_XSYS_RandomNoSync(0x5554);
            origem.z += uvria_XSYS_RandomNoSync(0x10000) + 0x4000;
            int vermelho = uvria_XSYS_RandomNoSync(0x100), metade = (vermelho + 1) / 2, verde = uvria_XSYS_RandomNoSync(metade) + metade;
            origem.x = (int32_t)x;
            origem.y = (int32_t)y;
            int azul = uvria_XSYS_RandomNoSync(verde + 1), giro = uvria_XSYS_RandomNoSync(0x400), passo = uvria_XSYS_RandomNoSync(0x1000);
            nova_particula(3, (uvria_CXGSVector32){(float)origem.x * -UVRIA_METRO, (float)origem.z * UVRIA_METRO, (float)origem.y * UVRIA_METRO}, (uvria_CXGSVector32){0},
                           0.2f, 0.0f, 0xff000000u | (uint32_t)vermelho << 16 | (uint32_t)verde << 8 | (uint32_t)azul, giro, passo, 24);
        }
    }
}

static void emite(uvria_CXGSVertexList *lista, uint32_t cor, float u, float v, const uvria_CXGSVector32 *posicao, const uvria_CXGSVector32 *normal)
{
    uvria_CXGSVertexList_AddColourARGB_8888(lista, cor);
    uvria_CXGSVertexList_AddUV(lista, u, v);
    uvria_CXGSVertexList_AddPosition(lista, posicao);
    if (normal) uvria_CXGSVertexList_AddNormal(lista, normal);
}
static uvria_CXGSVector32 cruz(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static uvria_CXGSVector32 anda(uvria_CXGSVector32 p, uvria_CXGSVector32 d, float t) { return (uvria_CXGSVector32){p.x + t * d.x, p.y + t * d.y, p.z + t * d.z}; }

/* _ZN6CGFXFX17ParticleRenderGenEP11TFXParticle @0036aabc
*/
void uvria_CGFXFX_ParticleRenderGen(uvria_ParticulaFx_3 *p)
{
    float passou = (float)(p->vida_total - p->vida), total = (float)p->vida_total;
    float metade = (p->tamanho + (p->tamanho_fim - p->tamanho) * passou / total) * 0.5f;
    uvria_CXGSVector32 centro = p->posicao, a, b, c, d;
    const uvria_CXGSVector32 *normal = NULL;
    uint32_t cor = uvria_XMixCol(p->cor, p->cor_fim, passou / total);

    if (p->tipo == 4) {                                     /* confete: retângulo solto no ar, com normal própria */
        uvria_CXGSVector32 n = p->normal;
        float subida = n.x * 0.0f + n.y + n.z * 0.0f;
        bool em_pe = subida == 1.0f || subida == -1.0f;     /* o apoio troca de eixo quando a normal é vertical */
        uvria_CXGSVector32 lado = cruz(n, (uvria_CXGSVector32){em_pe ? 1.0f : 0.0f, em_pe ? 0.0f : 1.0f, 0.0f}), cima = cruz(n, lado);
        uvria_CXGSVector32 baixo = anda(centro, cima, -metade), alto = anda(centro, cima, metade);
        a = anda(baixo, lado, metade); b = anda(alto, lado, metade); c = anda(baixo, lado, -metade); d = anda(alto, lado, -metade);
        uvria_CXGSMatrix32 giro = uvria_MakeVectorRotationMatrix32(p->eixo, p->angulo);
        uvria_VectorMatrixMultiply(&p->normal, &p->normal, &giro);
        normal = &p->normal;
    } else {
        float tamanho = metade + metade;
        a = anda(centro, uvria_CGFXFX_ms_vBillboardVerts[0], tamanho); b = anda(centro, uvria_CGFXFX_ms_vBillboardVerts[1], tamanho);
        c = anda(centro, uvria_CGFXFX_ms_vBillboardVerts[3], tamanho); d = anda(centro, uvria_CGFXFX_ms_vBillboardVerts[2], tamanho);
    }
    /* o primeiro e o último ponto saem repetidos para emendar as partículas numa tira só */
    uvria_CXGSVertexList *lista = p->tipo == 4 ? uvria_CGFXFX_ms_pVertexList : uvria_CGFXFX_ms_pVertexListAdditive;
    emite(lista, cor, 1.0f, 0.0f, &a, normal);
    emite(lista, cor, 0.0f, 1.0f, &a, normal);
    emite(lista, cor, 1.0f, 1.0f, &b, normal);
    emite(lista, cor, 0.0f, 0.0f, &c, normal);
    emite(lista, cor, 1.0f, 0.0f, &d, normal);
    emite(lista, cor, 1.0f, 0.0f, &d, normal);
}
