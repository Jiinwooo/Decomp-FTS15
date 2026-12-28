/* Mistura de duas animações: calcula os dois quadros e junta osso por osso na pose do modelo. */
#include "uvria_CXGSAnim_3.h"
#pragma STDC FP_CONTRACT OFF
/* Na saída, o mesmo cabeçalho guarda as matrizes prontas no lugar das chaves. */
typedef struct { uint32_t tipo; uint8_t desconhecido_04[8]; uvria_CXGSMatrix32 *matrizes; int32_t ossos; } uvria_PoseAnim_3;
/* Uma posição por malha em cada parte: a pose pronta, a primeira animação e a segunda. Aqui, com duas malhas. */
#define UVRIA_MALHAS_DESENHO 2
typedef struct { uvria_PoseAnim_3 *poses[UVRIA_MALHAS_DESENHO]; uvria_CabecalhoAnim_3 *de[UVRIA_MALHAS_DESENHO], *para[UVRIA_MALHAS_DESENHO]; } uvria_ListaMistura_3;
typedef struct uvria_CXGSAnimBlend_3 uvria_CXGSAnimBlend_3;
typedef struct {
    uint8_t desconhecido_00[0x28 + UVRIA_PONTEIROS(2)]; float quadro_externo; uint8_t desconhecido_2c[4]; float cache_fracao; uint32_t cache_quadros; /* 0x28 */
    uvria_ListaMistura_3 *animacoes; uint8_t desconhecido_3c[0x4c - 0x3c + UVRIA_PONTEIROS(1)]; float escala; int32_t quadros_por_segundo, quadros; float quadro; /* 0x38 */
    uint8_t desconhecido_5c[0x70 - 0x5c + UVRIA_PONTEIROS(4)]; uvria_HierarquiaAnim_3 **hierarquia; uvria_CXGSAnimBlend_3 *mistura;      /* 0x70 */
    void (*ajusta_osso)(uvria_CXGSMatrix32 *matriz, int32_t tipo, int32_t osso, void *dados); void *dados_ajuste;
    uint16_t malhas; uint8_t desconhecido_82[0x164 - 0x82 + UVRIA_PONTEIROS(12)]; int32_t eixos;                                          /* 0x80 */
} uvria_ModeloMistura_3;
UVRIA_LAYOUT32(uvria_ModeloMistura_3, quadro, 0x58);
UVRIA_LAYOUT32(uvria_ModeloMistura_3, hierarquia, 0x70);
UVRIA_LAYOUT32(uvria_ModeloMistura_3, eixos, 0x164);
typedef struct { uvria_ModeloMistura_3 *modelo; } uvria_AnimMistura_3;
struct uvria_CXGSAnimBlend_3 {
    uvria_AnimMistura_3 *de, *para; float fracao; uvria_CXGSMatrix32 raiz;
    bool gira_raiz; uint8_t desconhecido_4d[3]; int32_t modo; float quadro_de, quadro_para; uvria_AnimMistura_3 *saida; /* 0x4c */
};
UVRIA_LAYOUT32(uvria_CXGSAnimBlend_3, saida, 0x5c);

UVRIA_JOGO(_ZN9CXGSModel21GenerateAnimationDataEfPP14TXGSAnimHeader) extern void uvria_CXGSModel_GenerateAnimationData(uvria_ModeloMistura_3 *, float quadro, uvria_CabecalhoAnim_3 **cabecalhos);
UVRIA_JOGO(_ZN8CXGSAnim11AssignToXGSEP9CXGSModel) extern int uvria_CXGSAnim_AssignToXGS(uvria_AnimMistura_3 *, uvria_ModeloMistura_3 *);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN16CXGSQuaternion32C2ERK12CXGSMatrix32) extern uvria_QuaternionAnim_3 *uvria_CXGSQuaternion32_cria(uvria_QuaternionAnim_3 *quaternion, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z31XGSGenerateKeyFrameMatrixSimpleR12CXGSMatrix32P19TXGSAnimKeySampleTMS2_f) extern void uvria_XGSGenerateKeyFrameMatrixSimple_matriz(uvria_CXGSMatrix32 *pose, const uvria_AmostraAnim_3 *a, const uvria_AmostraAnim_3 *b, float fracao);
UVRIA_JOGO(_Z19XGSResolveHierarchyP12CXGSMatrix32P19TXGSHierarchyHeader) extern void uvria_XGSResolveHierarchy(uvria_CXGSMatrix32 *matrizes, uvria_HierarquiaAnim_3 *);
UVRIA_JOGO(_Z20XGSResolveHierarchy2P12CXGSMatrix32P19TXGSHierarchyHeader) extern void uvria_XGSResolveHierarchy2(uvria_CXGSMatrix32 *matrizes, uvria_HierarquiaAnim_3 *);


typedef struct { uvria_ListaMistura_3 *lista; } uvria_ListaDaProva_3;
UVRIA_JOGO(_ZN10CGfxPodium9ms_pModelE) extern uvria_ListaDaProva_3 uvria_CGfxPodium_ms_pModel;

static float quadro_da_animacao(const uvria_ModeloMistura_3 *modelo, float quadro)
{
    if (quadro == -1.0f) quadro = modelo->quadro_externo;
    quadro *= modelo->escala;
    float ultimo = (float)(modelo->quadros - 1);
    return quadro > 0.0f && quadro >= ultimo ? ultimo : quadro;
}

/* Cabeçalhos de uma das partes da lista: 1 a primeira animação, 2 a segunda. */
static uvria_CabecalhoAnim_3 **parte(const uvria_ModeloMistura_3 *saida, int32_t qual) { return (uvria_CabecalhoAnim_3 **)saida->animacoes + qual * saida->malhas; }

static uvria_CXGSMatrix32 matriz_da_rotacao(uvria_QuaternionAnim_3 q)
{
    float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z, zw = q.z * q.w, xy = q.y * q.x, yw = q.y * q.w, xz = q.z * q.x, xw = q.x * q.w, yz = q.y * q.z;
    float a = zz + xx, b = yy + zz, c = yy + xx, d = xy - zw, e = xz + yw, f = xy + zw, g = yz - xw, h = xz - yw, i = yz + xw;
    return (uvria_CXGSMatrix32){{{b * -2.0f + 1.0f, d + d, e + e, 0.0f}, {f + f, 1.0f - (a + a), g + g, 0.0f}, {h + h, i + i, 1.0f - (c + c), 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}};
}

static void gira_raiz(const uvria_CXGSAnimBlend_3 *este, uvria_AmostraAnim_3 *amostra)
{
    uvria_CXGSMatrix32 rotacao = matriz_da_rotacao(amostra->rotacao), girada;
    uvria_QuaternionAnim_3 nova;
    uvria_MatrixMultiply32(&girada, &este->raiz, &rotacao);
    uvria_CXGSQuaternion32_cria(&nova, &girada);
    amostra->rotacao = nova;
}

static void troca_eixos(uvria_CXGSMatrix32 *matriz, bool espelha)
{
    for (int32_t i = 0; i < 4; i++) {
        if (espelha) {
            matriz->m[i][0] = -matriz->m[i][0];
            continue;
        }
        float y = matriz->m[i][1];
        matriz->m[i][1] = matriz->m[i][2];
        matriz->m[i][2] = y;
    }
}

static void mistura_malha(const uvria_CXGSAnimBlend_3 *este, const uvria_ModeloMistura_3 *modelo, uvria_PoseAnim_3 *pose, const uvria_OssoAnim_3 *de, const uvria_OssoAnim_3 *para, uvria_HierarquiaAnim_3 **hierarquia)
{
    if (!pose->ossos) {
        uvria_CXGSMatrix32 *matriz = pose->matrizes;
        uvria_XGSGenerateKeyFrameMatrixSimple_matriz(matriz, de->amostra, para->amostra, este->fracao);
        troca_eixos(matriz, modelo->eixos == 1);
        return;
    }
    for (int32_t i = 0; i < pose->ossos; i++) uvria_XGSGenerateKeyFrameMatrixSimple_matriz(&pose->matrizes[i], de[i].amostra, para[i].amostra, este->fracao);
    if (modelo->ajusta_osso)
        for (int32_t i = 0; i < pose->ossos; i++) modelo->ajusta_osso(&pose->matrizes[i], 0, i, modelo->dados_ajuste);
    if (modelo->eixos == 1) uvria_XGSResolveHierarchy2(pose->matrizes, *hierarquia);
    else uvria_XGSResolveHierarchy(pose->matrizes, *hierarquia);
}

bool uvria_CXGSAnimBlend_Update(uvria_CXGSAnimBlend_3 *este, float quadro, uvria_ModeloMistura_3 *modelo, bool refaz)
{
    float de = quadro_da_animacao(este->de->modelo, este->modo == 2 ? este->quadro_de : quadro);
    bool muda_de = refaz || este->de->modelo->quadro != de;
    float para = quadro_da_animacao(este->para->modelo, este->modo == 2 ? este->quadro_para : quadro);
    bool muda_para = refaz || este->para->modelo->quadro != para;
    uint32_t chave = ((uint32_t)(uintptr_t)este + (uint32_t)(int32_t)para) | (uint32_t)(int32_t)de << 16;
    if (modelo->cache_fracao == este->fracao && modelo->cache_quadros == chave && !muda_de && !muda_para) return false;
    modelo->cache_quadros = chave;
    modelo->cache_fracao = este->fracao;
    if (muda_de) uvria_CXGSModel_GenerateAnimationData(este->de->modelo, de, parte(este->saida->modelo, 1));
    este->de->modelo->quadro = de;
    if (muda_para) uvria_CXGSModel_GenerateAnimationData(este->para->modelo, para, parte(este->saida->modelo, 2));
    este->para->modelo->quadro = para;

    const uvria_ModeloMistura_3 *saida = este->saida->modelo;
    if (modelo->animacoes == saida->animacoes) modelo->quadros_por_segundo = saida->quadros_por_segundo;
    else if (este->saida && !uvria_CXGSAnim_AssignToXGS(este->saida, modelo)) modelo->mistura = este;
    for (int32_t i = 0; i < saida->malhas; i++) {
        uvria_PoseAnim_3 *pose = ((uvria_PoseAnim_3 **)saida->animacoes)[i];
        if (!pose) continue;
        const uvria_OssoAnim_3 *ossos_para = parte(saida, 2)[i]->lista, *ossos_de = parte(saida, 1)[i]->lista;
        if (este->gira_raiz && muda_de) gira_raiz(este, ossos_de[saida->hierarquia[i]->raiz].amostra);
        mistura_malha(este, modelo, pose, ossos_de, ossos_para, &saida->hierarquia[i]);
    }
    return true;
}
