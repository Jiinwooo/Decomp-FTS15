/* Placas de publicidade: monta as cinco placas em volta do campo. */
#include "uvria_GFXAID.h"
#define UVRIA_PLACAS 5
#define UVRIA_MAX_VERTICES (8 * UVRIA_PLACAS)
#define UVRIA_MAX_INDICES (30 * UVRIA_PLACAS)
typedef struct { float tempo, deslocamento; } uvria_AnimacaoPainel;
typedef struct { uint16_t item[384]; } uvria_IndicesPainel;
typedef struct { uvria_CXGSVector32 v[UVRIA_MAX_VERTICES]; } uvria_VetoresPlaca_3;
typedef struct { uvria_CXGSVector32x2 v[UVRIA_MAX_VERTICES]; } uvria_UVPlaca_3;
typedef struct { uint16_t item[UVRIA_MAX_INDICES]; } uvria_IndicesPlaca_3;
typedef struct { int32_t valor; } uvria_ContadorPlaca_3;
typedef struct { uvria_CXGSVector32 posicao, normal; uvria_CXGSVector32x2 uv; } uvria_VerticePlaca_3;
UVRIA_TAMANHO_FIXO(uvria_VerticePlaca_3, 0x20);

UVRIA_JOGO(_ZN11CGfxAdboard14s_bInitialisedE) extern bool uvria_painel_iniciado;
UVRIA_JOGO(_ZN11CGfxAdboard17s_tAdboardAnimateE) extern uvria_AnimacaoPainel uvria_animacao_painel;
UVRIA_JOGO(_ZN11CGfxAdboard20s_pAdBoardVertexListE) extern uvria_CXGSVertexList *uvria_vertices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard13s_iIndexCountE) extern int uvria_total_indices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard10s_uIndicesE) extern uvria_IndicesPainel uvria_indices_painel;
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_Z8AddBoardP12CXGSVector32S0_PfRiPtS2_iiiiffff) extern void uvria_AddBoard(uvria_VetoresPlaca_3 *pos, uvria_VetoresPlaca_3 *normais, uvria_UVPlaca_3 *uv, uvria_ContadorPlaca_3 *vertices, uvria_IndicesPlaca_3 *indices, uvria_ContadorPlaca_3 *total, int x1, int y1, int x2, int y2, float u, float v0, float reservado, float v1);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN9CDataBase16CustomFileExistsE15ECustomFileTypei) extern bool uvria_CDataBase_CustomFileExists(int tipo, int qual);
UVRIA_JOGO(_ZN9CDataBase17GetCustomFilePathE15ECustomFileType) extern const char *uvria_CDataBase_GetCustomFilePath(int tipo);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);
enum { UVRIA_ARQUIVO_PLACAS = 7 };

static void cria_lista(int32_t vertices)
{
    uvria_MaterialIndicador material;
    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .normal = 3, .modo_uv = 2, .escala = 1.0f, .capacidade = vertices};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    memset(&material, 0, sizeof material);
    strcpy(material.shader, "stadium_adboards_anim");
    material.total_texturas = 1;
    char caminho[128];
    strcpy(caminho, uvria_CDataBase_CustomFileExists(UVRIA_ARQUIVO_PLACAS, -1) == 1 ? uvria_CDataBase_GetCustomFilePath(UVRIA_ARQUIVO_PLACAS) : "PKG:/data/env/textures/adboards.png");
    strcpy(material.caminho, caminho);
    config.material = &material;
    uvria_vertices_painel = uvria_CXGSVertexList_cria(uvria_novo(sizeof *uvria_vertices_painel, 0, 0), &config);
}

/* _ZN11CGfxAdboard4InitEv @0015b58c
 * AddBoard recebe um número que não usa; a original deixa lixo da pilha ali.
 * CDataBase_CustomFileExists devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
void uvria_CGfxAdboard_Init(void)
{
    if (uvria_painel_iniciado) return;
    uvria_ContadorPlaca_3 total = {0}, vertices = {0};
    uvria_animacao_painel = (uvria_AnimacaoPainel){0.0f, 0.0f};
    float v0 = (float)(uvria_XSYS_RandomNoSync(4) & 3) * 0.25f, v1 = v0 + 0.25f;       /* um dos quatro anúncios da textura */

    static const int32_t CANTOS[UVRIA_PLACAS][4] = {     /* x e y das duas pontas, em 1/32768 de metro */
        {-0x150000, 0x1b8000, -0x150000, -0x1b8000},
        {0x150000, -0x1b8000, 0x150000, -0x18000},
        {0x150000, 0x18000, 0x150000, 0x1b8000},
        {-0x128000, -0x1e0000, 0x128000, -0x1e0000},
        {0x128000, 0x1e0000, -0x128000, 0x1e0000},
    };
    uvria_VetoresPlaca_3 posicoes, normais;
    uvria_UVPlaca_3 uvs;
    uvria_IndicesPlaca_3 indices;
    for (int i = 0; i < UVRIA_PLACAS; i++)
        uvria_AddBoard(&posicoes, &normais, &uvs, &vertices, &indices, &total, CANTOS[i][0], CANTOS[i][1], CANTOS[i][2], CANTOS[i][3], 0.0f, v0, 0.0f, v1);

    cria_lista(vertices.valor);
    uvria_CXGSVertexList_Lock(uvria_vertices_painel);
    uvria_VerticePlaca_3 *v = uvria_vertices_painel->vt->ReserveVertex(uvria_vertices_painel, vertices.valor);
    for (int i = 0; i < vertices.valor; i++) v[i] = (uvria_VerticePlaca_3){posicoes.v[i], normais.v[i], uvs.v[i]};
    uvria_total_indices_painel = total.valor;
    uvria_CXGSVertexList_Unlock_todos(uvria_vertices_painel);
    memcpy(uvria_indices_painel.item, indices.item, (uint32_t)total.valor << 1);
    uvria_painel_iniciado = true;
}
