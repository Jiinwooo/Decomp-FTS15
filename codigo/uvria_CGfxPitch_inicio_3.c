/* Gramado: malha de 9 x 5 vértices que cobre o campo, com a cor tirada do clima e da grama. */
#include "uvria_GFXAID.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_LINHAS_GRAMADO 9
#define UVRIA_COLUNAS_GRAMADO 5
#define UVRIA_VERTICES_GRAMADO (UVRIA_LINHAS_GRAMADO * UVRIA_COLUNAS_GRAMADO)
#define UVRIA_INDICES_GRAMADO ((UVRIA_LINHAS_GRAMADO - 1) * (UVRIA_COLUNAS_GRAMADO - 1) * 6)
typedef struct { float desgaste, vermelho, verde, azul; } uvria_AparenciaPitch_3;
typedef struct { uint8_t desconhecido_0000[4]; int32_t gramado; uint8_t desconhecido_0008[0x1084 - 0x8]; int32_t clima; } uvria_InfoPartidaPitch_3;
typedef struct {            /* contas do traçado enquanto ele é montado */
    int32_t vertices; uvria_CXGSVector32 *centros; int32_t triangulos, quantos_centros;
} uvria_TracadoCampo_3;
typedef struct { uvria_CXGSVector32 posicao, normal; float u, v; } uvria_VerticeGramado_3;
UVRIA_TAMANHO_FIXO(uvria_VerticeGramado_3, 0x20);

UVRIA_JOGO(dado_006c3350) extern uvria_AparenciaPitch_3 uvria_pitch_escala;
UVRIA_JOGO(dado_00704bc0) extern uvria_TracadoCampo_3 uvria_tracadoCampo;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_InfoPartidaPitch_3 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(GFXPITCH_iWeatherCol) extern uint32_t uvria_GFXPITCH_iWeatherCol[3];
UVRIA_JOGO(GFXPITCH_iBaseColours) extern uint32_t uvria_GFXPITCH_iBaseColours[3];
UVRIA_JOGO(GFXPITCH_pPitchVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchVertexList;
UVRIA_JOGO(GFXPITCH_pPitchIndexList) extern uint16_t *uvria_GFXPITCH_pPitchIndexList;
UVRIA_JOGO(GFXPITCH_iPitchNumIndices) extern int32_t uvria_GFXPITCH_iPitchNumIndices;
UVRIA_JOGO(GFXPITCH_pPitchLinesVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchLinesVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesIndexList) extern uint16_t *uvria_GFXPITCH_pPitchLinesIndexList;
UVRIA_JOGO(_ZN9CGfxPitch11InitPatternE13EPitchPatterni) extern void uvria_CGfxPitch_InitPattern(int32_t gramado, int32_t opcoes);
UVRIA_JOGO(_Z8XMultColjj) extern uint32_t uvria_XMultCol(uint32_t a, uint32_t b);
UVRIA_JOGO(_Z12XSYS_RandomFf) extern float uvria_XSYS_RandomF(float limite);
UVRIA_JOGO(_Z25GFXPITCH_CreatePitchLinesv) extern void uvria_GFXPITCH_CreatePitchLines(void);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);

static void escolhe_cor(void)
{
    uvria_AparenciaPitch_3 *grama = &uvria_pitch_escala;
    uint32_t cor = uvria_XMultCol(uvria_GFXPITCH_iBaseColours[uvria_CMatchSetup_ms_tInfo.gramado], uvria_GFXPITCH_iWeatherCol[uvria_CMatchSetup_ms_tInfo.clima]);
    grama->vermelho = (float)(cor >> 16 & 0xff) / 106.0f;
    grama->verde = (float)(cor >> 8 & 0xff) / 140.0f;
    grama->azul = (float)(cor & 0xff) / 48.0f;
    grama->vermelho += uvria_XSYS_RandomF(0.0599999987f) + -0.0299999993f;
    grama->verde += uvria_XSYS_RandomF(0.0599999987f) + -0.0299999993f;
    grama->azul += uvria_XSYS_RandomF(0.0599999987f) + -0.0299999993f;
}

static void calcula_vertices(uvria_VerticeGramado_3 *vertices)
{
    for (int32_t linha = 0; linha < UVRIA_LINHAS_GRAMADO; linha++) {
        float z = (float)(linha * 0x8e000 - 0x238000) * 3.05175781e-05f;
        for (int32_t coluna = 0; coluna < UVRIA_COLUNAS_GRAMADO; coluna++) {
            uvria_VerticeGramado_3 *v = &vertices[linha * UVRIA_COLUNAS_GRAMADO + coluna];
            float x = (float)(coluna * 0xd4000 - 0x1a8000) * -3.05175781e-05f;
            v->posicao = (uvria_CXGSVector32){x, 0.0f, z};
            v->normal = (uvria_CXGSVector32){0.0f, 1.0f, 0.0f};
            v->u = (float)(-0x1c8000 - (int32_t)-(x * 32768.0f)) / 163840.0f;
            v->v = (float)(-0x258000 - (int32_t)(z * 32768.0f)) / 163840.0f;
        }
    }
}

static void monta_indices(void)
{
    uvria_GFXPITCH_iPitchNumIndices = UVRIA_INDICES_GRAMADO;
    uvria_GFXPITCH_pPitchIndexList = uvria_novo_vetor(UVRIA_INDICES_GRAMADO * sizeof(uint16_t), 0, 0);
    uint16_t *indice = uvria_GFXPITCH_pPitchIndexList;
    for (int32_t linha = 0; linha < UVRIA_LINHAS_GRAMADO - 1; linha++)
        for (int32_t coluna = 0; coluna < UVRIA_COLUNAS_GRAMADO - 1; coluna++) {
            uint16_t a = (uint16_t)(linha * UVRIA_COLUNAS_GRAMADO + coluna), b = (uint16_t)(a + UVRIA_COLUNAS_GRAMADO);
            *indice++ = a;
            *indice++ = (uint16_t)(a + 1);
            *indice++ = b;
            *indice++ = (uint16_t)(a + 1);
            *indice++ = (uint16_t)(b + 1);
            *indice++ = b;
        }
}

static void cria_lista(void)
{
    uvria_MaterialIndicador material;
    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .normal = 3, .modo_uv = 2, .escala = 1.0f, .capacidade = UVRIA_VERTICES_GRAMADO};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    memset(&material, 0, sizeof material);
    strcpy(material.shader, "pitch");
    config.material = &material;
    uvria_GFXPITCH_pPitchVertexList = uvria_CXGSVertexList_cria(uvria_novo(sizeof *uvria_GFXPITCH_pPitchVertexList, 0, 0), &config);
}

/* _ZN9CGfxPitch4InitE13EPitchPatternif @00171098
*/
void uvria_CGfxPitch_Init(int gramado, int opcoes, float desgaste)
{
    if (uvria_GFXPITCH_pPitchVertexList) return;
    uvria_pitch_escala.desgaste = desgaste;
    uvria_CGfxPitch_InitPattern(gramado, opcoes);
    escolhe_cor();
    uvria_tracadoCampo.vertices = 0;
    uvria_VerticeGramado_3 vertices[UVRIA_VERTICES_GRAMADO];
    calcula_vertices(vertices);
    monta_indices();
    cria_lista();
    uvria_CXGSVertexList_Lock(uvria_GFXPITCH_pPitchVertexList);
    uvria_VerticeGramado_3 *destino = uvria_GFXPITCH_pPitchVertexList->vt->ReserveVertex(uvria_GFXPITCH_pPitchVertexList, UVRIA_VERTICES_GRAMADO);
    for (int32_t i = 0; i < UVRIA_VERTICES_GRAMADO; i++) destino[i] = vertices[i];
    uvria_CXGSVertexList_Unlock_todos(uvria_GFXPITCH_pPitchVertexList);
    if (uvria_GFXPITCH_pPitchLinesVertexList) {
        uvria_GFXPITCH_pPitchLinesVertexList->vt->destroi_e_apaga(uvria_GFXPITCH_pPitchLinesVertexList);
        uvria_GFXPITCH_pPitchLinesVertexList = NULL;
    }
    if (uvria_GFXPITCH_pPitchLinesIndexList) {
        uvria_apaga_vetor(uvria_GFXPITCH_pPitchLinesIndexList);
        uvria_GFXPITCH_pPitchLinesIndexList = NULL;
    }
    uvria_GFXPITCH_CreatePitchLines();
}
