/* Linhas do campo: faixas com a borda apagada, usadas no traçado branco. */
#include "uvria_GFXAID.h"
#pragma STDC FP_CONTRACT OFF
typedef struct {            /* contas do traçado enquanto ele é montado */
    int32_t vertices; uvria_CXGSVector32 *centros; int32_t triangulos, quantos_centros;
} uvria_TracadoCampo_3;
UVRIA_JOGO(dado_00704bc0) extern uvria_TracadoCampo_3 uvria_tracadoCampo;
typedef struct { float u, v; } uvria_UV_3;
typedef struct { uvria_CXGSVector32 posicao, normal; uint32_t cor; uvria_UV_3 uv; } uvria_VerticeLinha_3;
typedef struct { uvria_CXGSVector32 posicao; uint32_t cor; } uvria_VerticeCentro_3;
UVRIA_JOGO(GFXPITCH_pPitchLinesVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchLinesVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesOLVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchLinesOLVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesIndexList) extern uint16_t *uvria_GFXPITCH_pPitchLinesIndexList;
UVRIA_JOGO(GFXPITCH_iPitchLinesNumIndices) extern int32_t uvria_GFXPITCH_iPitchLinesNumIndices;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);

static int32_t inteiro(float x)
{
    return x != x ? 0 : x >= 0x1p31f ? INT32_MAX : x <= -0x1p31f ? INT32_MIN : (int32_t)x;
}
static float inverso(float dx, float dy2, float dz)     /* um sobre o comprimento */
{
    return 1.0f / sqrtf(dz * dz + (dx * dx + dy2));
}
static bool iguais(float xa, float za, float xb, float zb, float y)   /* mesmo canto; altura inválida nunca é igual */
{
    return za == zb && xa == xb && y == y;
}
static uvria_CXGSVector32 canto(float x, float y, float z) { return (uvria_CXGSVector32){x, y, z}; }
static void quadra(uint16_t **indices, int a, int b, int c, int d, int e, int f)    /* dois triângulos */
{
    const int32_t n[6] = {a, b, c, d, e, f};
    for (int i = 0; i < 6; i++) *(*indices)++ = (uint16_t)(uvria_tracadoCampo.vertices + n[i]);
    uvria_tracadoCampo.triangulos += 2;
}
static uvria_UV_3 textura(const uvria_CXGSVector32 *p)      /* posição no campo para a textura, em 1/32768 de metro */
{
    return (uvria_UV_3){(float)(int32_t)(-0x1c8000u - (uint32_t)inteiro(-(p->x * 32768.0f))) * 4.0f / 163840.0f,
                        (float)(int32_t)(-0x258000u - (uint32_t)inteiro(p->z * 32768.0f)) * 4.0f / 163840.0f};
}
static void pinta(uint32_t **cores, uvria_CXGSVector32 **normais, uvria_UV_3 **uvs, const uvria_CXGSVector32 *v)
{
    for (int i = 0; i < 8; i++) *(*uvs)++ = textura(v + i);
    for (int i = 0; i < 8; i++) {
        *(*normais)++ = canto(0, 1, 0);
        *(*cores)++ = i < 4 ? 0xffffffffu : 0x00ffffffu;       /* miolo opaco, borda transparente */
    }
}

/* FUN_00182d10 @00172d10: faixa que continua nas pontas, com borda só nos lados.
*/
void uvria_GFXPITCH_Faixa(float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4, float y,
                          uvria_CXGSVector32 **posicoes, uint32_t **cores, uvria_CXGSVector32 **normais, uvria_UV_3 **uvs, uint16_t **indices)
{
    float dy = y - y, dx = x1 - x2, dz = z1 - z2, ex = x4 - x3, ez = z4 - z3;
    float a = inverso(dx, dy * dy, dz), b = inverso(ex, dy * dy, ez);
    float ax = dx * a * 0.06f, ay = dy * a * 0.06f, az = dz * a * 0.06f;
    float bx = ex * b * 0.06f, by = dy * b * 0.06f, bz = ez * b * 0.06f;
    bool fim = iguais(x2, z2, x3, z3, y), comeco = iguais(x1, z1, x4, z4, y);
    uvria_CXGSVector32 *v = *posicoes;
    v[0] = comeco ? canto(x1, y, z1) : canto(x1 - ax, y - ay, z1 - az);
    v[1] = fim ? canto(x2, y, z2) : canto(ax + x2, ay + y, az + z2);
    v[2] = fim ? canto(x3, y, z3) : canto(bx + x3, by + y, bz + z3);
    v[3] = comeco ? canto(x4, y, z4) : canto(x4 - bx, y - by, z4 - bz);
    v[4] = canto(x1, y, z1);
    v[5] = canto(x2, y, z2);
    v[6] = canto(x3, y, z3);
    v[7] = canto(x4, y, z4);
    *posicoes += 8;
    quadra(indices, 0, 1, 2, 2, 3, 0);
    if (!comeco) quadra(indices, 4, 0, 3, 4, 3, 7);
    if (!fim) quadra(indices, 1, 5, 6, 1, 6, 2);
    pinta(cores, normais, uvs, v);
    uvria_tracadoCampo.vertices += 8;
    uvria_tracadoCampo.centros[uvria_tracadoCampo.quantos_centros++] = canto((x1 + x2) * 0.5f, (y + y) * 0.5f, (z1 + z2) * 0.5f);
    uvria_tracadoCampo.centros[uvria_tracadoCampo.quantos_centros++] = canto((x3 + x4) * 0.5f, (y + y) * 0.5f, (z3 + z4) * 0.5f);
}

/* FUN_00183820 @00173820: retângulo solto, com borda dos quatro lados.
*/
void uvria_GFXPITCH_Retangulo(float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4, float y,
                              uvria_CXGSVector32 **posicoes, uint32_t **cores, uvria_CXGSVector32 **normais, uvria_UV_3 **uvs, uint16_t **indices)
{
    float dy = y - y, ax = x1 - x2, az = z1 - z2, bx = x4 - x3, bz = z4 - z3, cx = x4 - x1, cz = z4 - z1, dx = x3 - x2, dz = z3 - z2;
    float a = inverso(ax, dy * dy, az), b = inverso(bx, dy * dy, bz), c = inverso(cx, dy * dy, cz), d = inverso(dx, dy * dy, dz);
    float ay = dy * a * 0.06f, by = dy * b * 0.06f, cy = dy * c * 0.06f, ey = dy * d * 0.06f;
    ax = ax * a * 0.06f; az = az * a * 0.06f;
    bx = bx * b * 0.06f; bz = bz * b * 0.06f;
    cx = cx * c * 0.06f; cz = cz * c * 0.06f;
    dx = dx * d * 0.06f; dz = dz * d * 0.06f;
    bool comeco = iguais(x1, z1, x4, z4, y), fim = iguais(x2, z2, x3, z3, y);
    uvria_CXGSVector32 *v = *posicoes;
    v[0] = comeco ? canto(x1, y, z1) : canto((x1 - ax) + cx, (y - ay) + cy, (z1 - az) + cz);
    v[1] = fim ? canto(x2, y, z2) : canto(ax + x2 + dx, ay + y + ey, az + z2 + dz);
    v[2] = fim ? canto(x3, y, z3) : canto((bx + x3) - dx, (by + y) - ey, (bz + z3) - dz);
    v[3] = comeco ? canto(x4, y, z4) : canto((x4 - bx) - cx, (y - by) - cy, (z4 - bz) - cz);
    v[4] = canto(x1, y, z1);
    v[5] = canto(x2, y, z2);
    v[6] = canto(x3, y, z3);
    v[7] = canto(x4, y, z4);
    *posicoes += 8;
    quadra(indices, 0, 1, 2, 2, 3, 0);
    if (!iguais(x1, z1, x2, z2, y)) quadra(indices, 4, 5, 1, 4, 1, 0);
    if (!iguais(x4, z4, x3, z3, y)) quadra(indices, 7, 3, 2, 7, 2, 6);
    if (!comeco) quadra(indices, 4, 0, 3, 4, 3, 7);
    if (!fim) quadra(indices, 1, 5, 6, 1, 6, 2);
    pinta(cores, normais, uvs, v);
    uvria_tracadoCampo.vertices += 8;
}

#define UVRIA_VERTICES_LINHA 0x4000
#define UVRIA_ALTURA_LINHA 0.001f           /* um milímetro acima do gramado */
#define UVRIA_METRO 0x1p-15f                /* as contas dos arcos são em 1/32768 de metro */
#define UVRIA_PI 3.14159274f
typedef struct {
    uvria_CXGSVector32 *posicoes, *normais; uvria_UV_3 *uvs; uint32_t *cores; uint16_t *indices;
} uvria_RascunhoLinhas_3;
typedef struct { float fora_x, fora_z, dentro_x, dentro_z; } uvria_PontaArco_3;

static float lado_x(float x) { return (float)inteiro(x) * -UVRIA_METRO; }      /* o x é truncado, o z não */
static void traca(uvria_RascunhoLinhas_3 *r, float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4)
{
    uvria_GFXPITCH_Faixa(x1, z1, x2, z2, x3, z3, x4, z4, UVRIA_ALTURA_LINHA, &r->posicoes, &r->cores, &r->normais, &r->uvs, &r->indices);
}
static void caixa(uvria_RascunhoLinhas_3 *r, float xa, float xb, float za, float zb)
{
    uvria_GFXPITCH_Retangulo(xa, za, xa, zb, xb, zb, xb, za, UVRIA_ALTURA_LINHA, &r->posicoes, &r->cores, &r->normais, &r->uvs, &r->indices);
}
static uvria_PontaArco_3 arco(uvria_RascunhoLinhas_3 *r, uvria_PontaArco_3 a, uvria_PontaArco_3 b)
{
    traca(r, lado_x(a.fora_x), a.fora_z * UVRIA_METRO, lado_x(a.dentro_x), a.dentro_z * UVRIA_METRO,
          lado_x(b.dentro_x), b.dentro_z * UVRIA_METRO, lado_x(b.fora_x), b.fora_z * UVRIA_METRO);
    return b;
}
static uvria_PontaArco_3 ponta_grande(float angulo, float z)       /* raio de 9,15 m, com meia linha para cada lado */
{
    float seno = sinf(angulo), cosseno = cosf(angulo);
    return (uvria_PontaArco_3){seno * 32768.0f * 10.0f + 0.0f, cosseno * 32768.0f * 10.0f + z, seno * 321536.0f + 0.0f, cosseno * 321536.0f + z};
}
static uvria_PontaArco_3 ponta_escanteio(float angulo, float x, float z)
{
    float seno = sinf(angulo), cosseno = cosf(angulo);
    return (uvria_PontaArco_3){x + seno * 32768.0f, z + cosseno * 32768.0f, x + seno * 26624.0f, z + cosseno * 26624.0f};
}
static void linhas_retas(uvria_RascunhoLinhas_3 *r)
{
    static const float RETAS[17][8] = {
        {36.90625f, 54.90625f, 37.09375f, 55.09375f, 37.09375f, -55.09375f, 36.90625f, -54.90625f},     /* contorno */
        {-36.90625f, -54.90625f, -37.09375f, -55.09375f, -37.09375f, 55.09375f, -36.90625f, 54.90625f},
        {36.90625f, -54.90625f, 37.09375f, -55.09375f, -37.09375f, -55.09375f, -36.90625f, -54.90625f},
        {37.09375f, 55.09375f, 36.90625f, 54.90625f, -36.90625f, 54.90625f, -37.09375f, 55.09375f},
        {37.0f, 0.09375f, 37.0f, -0.09375f, -37.0f, -0.09375f, -37.0f, 0.09375f},                       /* meio */
        {22.09375f, -54.9375f, 21.90625f, -54.9375f, 21.90625f, -37.09375f, 22.09375f, -36.90625f},     /* grande área */
        {22.09375f, -36.90625f, 21.90625f, -37.09375f, -21.90625f, -37.09375f, -22.09375f, -36.90625f},
        {-21.90625f, -54.9375f, -22.09375f, -54.9375f, -22.09375f, -36.90625f, -21.90625f, -37.09375f},
        {10.09375f, -54.9375f, 9.90625f, -54.9375f, 9.90625f, -49.09375f, 10.09375f, -48.90625f},       /* pequena área */
        {10.09375f, -48.90625f, 9.90625f, -49.09375f, -9.90625f, -49.09375f, -10.09375f, -48.90625f},
        {-9.90625f, -54.9375f, -10.09375f, -54.9375f, -10.09375f, -48.90625f, -9.90625f, -49.09375f},
        {22.09375f, 36.90625f, 21.90625f, 37.09375f, 21.90625f, 54.9375f, 22.09375f, 54.9375f},
        {-22.09375f, 36.90625f, -21.90625f, 37.09375f, 21.90625f, 37.09375f, 22.09375f, 36.90625f},
        {-21.90625f, 37.09375f, -22.09375f, 36.90625f, -22.09375f, 54.9375f, -21.90625f, 54.9375f},
        {10.09375f, 48.90625f, 9.90625f, 49.09375f, 9.90625f, 54.9375f, 10.09375f, 54.9375f},
        {-10.09375f, 48.90625f, -9.90625f, 49.09375f, 9.90625f, 49.09375f, 10.09375f, 48.90625f},
        {-9.90625f, 49.09375f, -10.09375f, 48.90625f, -10.09375f, 54.9375f, -9.90625f, 54.9375f},
    };
    for (int i = 0; i < 17; i++) {
        const float *p = RETAS[i];
        traca(r, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
    }
}
static void marca_redonda(uvria_RascunhoLinhas_3 *r, float centro, float z, float borda, bool centro_antes)
{                                                           /* bolinha cheia: do meio e as duas do pênalti */
    float x = 0;
    for (int i = 2; i != 34; i += 2) {
        float angulo = (float)i * UVRIA_PI * 0.0625f;
        float novo_x = sinf(angulo) * 5461.0f + 0.0f, nova = cosf(angulo) * 5461.0f + z;
        if (centro_antes) traca(r, -0.0f, centro, lado_x(x), borda * UVRIA_METRO, lado_x(novo_x), nova * UVRIA_METRO, -0.0f, centro);
        else traca(r, lado_x(x), borda * UVRIA_METRO, -0.0f, centro, -0.0f, centro, lado_x(novo_x), nova * UVRIA_METRO);
        x = novo_x;
        borda = nova;
    }
}
static void arcos(uvria_RascunhoLinhas_3 *r)
{
    uvria_PontaArco_3 p = {0, 327680.0f, 0, 321536.0f};
    for (int i = 2; i != 0x82; i += 2) p = arco(r, p, ponta_grande((float)i * UVRIA_PI * 0.015625f, 0.0f));
    marca_redonda(r, 0.0f, 0.0f, 5461.0f, true);
    marca_redonda(r, -43.0f, -1409024.0f, -1403563.0f, false);
    marca_redonda(r, 43.0f, 1409024.0f, 1414485.0f, false);

    static const float CANTO_X[4] = {-1212416.0f, 1212416.0f, -1212416.0f, 1212416.0f}, CANTO_Z[4] = {-1802240.0f, -1802240.0f, 1802240.0f, 1802240.0f};
    static const float DE[4] = {0, -0x1.9392c4p+0f, 0x1.9392c4p+0f, 0x1.9392c4p+1f}, ATE[4] = {0x1.9392c4p+0f, 0, 0x1.9392c4p+1f, 0x1.2eae14p+2f};
    for (int c = 0; c < 4; c++) {
        p = ponta_escanteio(DE[c], CANTO_X[c], CANTO_Z[c]);
        for (int i = 1; i != 9; i++) p = arco(r, p, ponta_escanteio(DE[c] + (ATE[c] - DE[c]) * (float)i * 0.125f, CANTO_X[c], CANTO_Z[c]));
    }
    p = (uvria_PontaArco_3){-259966.031f, -1209545.12f, -255091.672f, -1213285.25f};     /* meia-lua */
    for (int i = 1; i != 0x21; i++) p = arco(r, p, ponta_grande((float)i * 1.83259583f * 0.03125f + -0.916297913f, -1409024.0f));
    p = (uvria_PontaArco_3){259966.016f, 1209545.0f, 255091.656f, 1213285.25f};
    for (int i = 1; i != 0x21; i++) p = arco(r, p, ponta_grande((float)i * 1.83259583f * 0.03125f + 2.22529483f, 1409024.0f));
}
static void marcas_laterais(uvria_RascunhoLinhas_3 *r)       /* fora do campo: área técnica e tracejado do aquecimento */
{
    for (int metade = 0; metade < 2; metade++) {
        int32_t sentido = metade ? 1 : -1, passo = sentido * 0x8000;
        float base = (float)passo, grossura = (float)sentido * 6144.0f;
        for (int i = 0; i < 10; i++, passo += sentido * 0x9555) {
            float de = (float)passo, ate = base + de;
            if (metade) caixa(r, -39.0f, -38.8125f, de * UVRIA_METRO, ate * UVRIA_METRO);
            else caixa(r, -39.0f, -38.8125f, ate * UVRIA_METRO, de * UVRIA_METRO);
        }
        const float traves[2] = {base, (float)(sentido * 0x62aa8)};
        for (int i = 0; i < 2; i++) {
            float de = traves[i], ate = grossura + de;
            if (metade) { float troca = de; de = ate; ate = troca; }
            caixa(r, -39.1666565f, -40.1666565f, de * UVRIA_METRO, ate * UVRIA_METRO);
            caixa(r, -40.333313f, -41.333313f, de * UVRIA_METRO, ate * UVRIA_METRO);
        }
    }
}
static uvria_CXGSVertexList *cria_malha(uvria_ConfigListaIndicador *config)
{
    uvria_CXGSTexLoadOptions_cria(&config->tex);
    config->id_material = -1;
    config->total_auxiliares = 0;
    uvria_CXGSVertexList *malha = uvria_novo(sizeof *malha, 0, 0);
    return uvria_CXGSVertexList_cria(malha, config);
}
static void apaga(void *memoria) { if (memoria) uvria_apaga_vetor(memoria); }

/* _Z25GFXPITCH_CreatePitchLinesv @00171798
 * : defeito da original: só metade das coordenadas de textura é zerada (0x10000 de 0x20000 bytes).
*/
void uvria_GFXPITCH_CreatePitchLines(void)
{
    uvria_CXGSVector32 *posicoes = uvria_novo_vetor(UVRIA_VERTICES_LINHA * sizeof *posicoes, 0, 0);
    uvria_CXGSVector32 *normais = uvria_novo_vetor(UVRIA_VERTICES_LINHA * sizeof *normais, 0, 0);
    uvria_UV_3 *uvs = uvria_novo_vetor(UVRIA_VERTICES_LINHA * sizeof *uvs, 0, 0);
    uint32_t *cores = uvria_novo_vetor(UVRIA_VERTICES_LINHA * sizeof *cores, 0, 0);
    uint16_t *indices = uvria_novo_vetor(0x6000 * sizeof *indices, 0, 0);
    uvria_tracadoCampo.centros = uvria_novo_vetor(0x800 * sizeof *uvria_tracadoCampo.centros, 0, 0);
    memset(uvria_tracadoCampo.centros, 0, 0x6000);
    memset(posicoes, 0, 0x30000);
    memset(normais, 0, 0x30000);
    memset(uvs, 0, 0x10000);
    memset(cores, 0, 0x10000);
    memset(indices, 0, 0xc000);
    uvria_tracadoCampo.vertices = uvria_tracadoCampo.triangulos = uvria_tracadoCampo.quantos_centros = 0;

    uvria_RascunhoLinhas_3 r = {posicoes, normais, uvs, cores, indices};
    linhas_retas(&r);
    arcos(&r);
    marcas_laterais(&r);

    uvria_MaterialIndicador material;
    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .cor = 4, .normal = 3, .modo_uv = 2, .escala = 1.0f,
                                         .capacidade = uvria_tracadoCampo.vertices, .material = &material};
    memset(&material, 0, sizeof material);
    strcpy(material.shader, "pitchline");
    uvria_GFXPITCH_pPitchLinesVertexList = cria_malha(&config);
    uvria_CXGSVertexList_Lock(uvria_GFXPITCH_pPitchLinesVertexList);
    uvria_VerticeLinha_3 *v = uvria_GFXPITCH_pPitchLinesVertexList->vt->ReserveVertex(uvria_GFXPITCH_pPitchLinesVertexList, uvria_tracadoCampo.vertices);
    for (int i = 0; i < uvria_tracadoCampo.vertices; i++) v[i] = (uvria_VerticeLinha_3){posicoes[i], normais[i], cores[i], uvs[i]};
    uvria_CXGSVertexList_Unlock_todos(uvria_GFXPITCH_pPitchLinesVertexList);

    uint32_t total = (uint32_t)uvria_tracadoCampo.triangulos * 3;
    uvria_GFXPITCH_iPitchLinesNumIndices = (int32_t)total;
    uvria_GFXPITCH_pPitchLinesIndexList = uvria_novo_vetor(total * 2 < total ? UINT32_MAX : total * 2, 0, 0);
    memcpy(uvria_GFXPITCH_pPitchLinesIndexList, indices, (uint32_t)uvria_GFXPITCH_iPitchLinesNumIndices << 1);

    uvria_ConfigListaIndicador contorno = {.primitiva = 1, .cor = 4, .modo_uv = 2, .escala = 1.0f,
                                           .capacidade = uvria_tracadoCampo.quantos_centros, .material = &material};
    strcpy(material.shader, "pitchline_ol");
    uvria_GFXPITCH_pPitchLinesOLVertexList = cria_malha(&contorno);
    uvria_CXGSVertexList_Lock(uvria_GFXPITCH_pPitchLinesOLVertexList);
    uvria_VerticeCentro_3 *c = uvria_GFXPITCH_pPitchLinesOLVertexList->vt->ReserveVertex(uvria_GFXPITCH_pPitchLinesOLVertexList, uvria_tracadoCampo.quantos_centros);
    for (int i = 0; i < uvria_tracadoCampo.quantos_centros; i++) c[i] = (uvria_VerticeCentro_3){uvria_tracadoCampo.centros[i], 0x40ffffffu};
    uvria_CXGSVertexList_Unlock_todos(uvria_GFXPITCH_pPitchLinesOLVertexList);

    apaga(uvria_tracadoCampo.centros);
    uvria_tracadoCampo.centros = NULL;
    apaga(posicoes);
    apaga(normais);
    apaga(uvs);
    apaga(cores);
    apaga(indices);
}
