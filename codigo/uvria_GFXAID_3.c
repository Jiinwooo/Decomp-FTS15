/* Marcadores desenhados no campo: seta do direcional, quique da bola, destino da corrida e linha de impedimento. */
#include "uvria_GFXAID.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { uint8_t desconhecido_0[4]; int32_t x, y, z; } uvria_JogadorMarcado_3;
typedef struct {
    uint8_t tipo, desconhecido_1[0xb];                  /* tipo 1: controlado pelo toque */
    uvria_JogadorMarcado_3 *jogador;                    /* 0xc */
    uint8_t desconhecido_10[0x6c];
    int16_t direcao; uint8_t desconhecido_7e[6];        /* 0x7c, -1 = parado */
    int32_t tem_destino, destino_x, destino_y;          /* 0x84 */
} uvria_ControleMarcado_3;
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorMarcado_3 *jogadores[2][11];           /* 0x14 */
    uint8_t desconhecido_6c[0x8640 - 0x6c + UVRIA_PONTEIROS(49)];
    uvria_ControleMarcado_3 *controle;                  /* 0x8640 */
    uint8_t desconhecido_8644[0x8a00 - 0x8644 + UVRIA_PONTEIROS(18)];
    int32_t estado;                                     /* 0x8a00 */
    uint8_t desconhecido_8a04[0x38];
    int32_t cobrador, time_cobrador;                    /* 0x8a3c */
    uint8_t desconhecido_8a44[0x68];
    uint8_t parada, desconhecido_8aad[3];               /* 0x8aac */
    int32_t desconhecido_8ab0;
    uint8_t desconhecido_8ab4[0x9210 - 0x8ab4 + UVRIA_PONTEIROS(12)];
    uint8_t time_impedido, jogador_impedido, desconhecido_9212[0xa];    /* 0x9210 */
    int32_t linha_impedimento[2];                       /* 0x921c */
    uint8_t desconhecido_9224[0x9430 - 0x9224];
    uint8_t desconhecido_9430;
} uvria_JogoMarcadores_3;
UVRIA_LAYOUT32(uvria_ControleMarcado_3, tem_destino, 0x84);
UVRIA_LAYOUT32(uvria_JogoMarcadores_3, controle, 0x8640);
UVRIA_LAYOUT32(uvria_JogoMarcadores_3, estado, 0x8a00);
UVRIA_LAYOUT32(uvria_JogoMarcadores_3, parada, 0x8aac);
UVRIA_LAYOUT32(uvria_JogoMarcadores_3, linha_impedimento, 0x921c);
UVRIA_LAYOUT32(uvria_JogoMarcadores_3, desconhecido_9430, 0x9430);
typedef struct { float x, y, z, w; } uvria_Constante4_3;
typedef struct { uint8_t desconhecido_0[0x18]; uint8_t ativa, desconhecido_19[3]; int32_t quadro; } uvria_CameraLenta_3;
UVRIA_TAMANHO_FIXO(uvria_CameraLenta_3, 0x20);
typedef struct { float x, y, z; uint32_t cor; } uvria_VerticeImpedimento_3;
typedef void (*uvria_ConstanteMaterial_3)(const void *, const void *, void *, int32_t);

UVRIA_JOGO(tGame) extern uvria_JogoMarcadores_3 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN7CReplay18s_tSlowDownSectionE) extern uvria_CameraLenta_3 uvria_CReplay_s_tSlowDownSection;
UVRIA_JOGO(_ZN12CXGSVector3214s_vUnitVectorYE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vUnitVectorY;
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_Constante4_3 uvria_g_vMaterialAmbient;
UVRIA_JOGO(GFXAID_iAnalogueDirectionIndicatorWarning) extern int16_t uvria_GFXAID_iAnalogueDirectionIndicatorWarning;
UVRIA_JOGO(GFXAID_uBounceIndicatorIndices) extern uint16_t uvria_GFXAID_uBounceIndicatorIndices[12];
UVRIA_JOGO(GFXAID_bOffsideLineDraw) extern bool uvria_GFXAID_bOffsideLineDraw;
UVRIA_JOGO(GFXAID_pAnalogueDirectionIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pAnalogueDirectionIndicator[2];
UVRIA_JOGO(GFXAID_pBounceIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pBounceIndicator;
UVRIA_JOGO(GFXAID_pMoveIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pMoveIndicator;
UVRIA_JOGO(GFXAID_pOffsideLine1) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideLine1;
UVRIA_JOGO(GFXAID_pOffsideLine2) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideLine2;
UVRIA_JOGO(GFXAID_pOffsideBox) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideBox;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern bool uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_Z18GFXFADE_IsFadedOutv) extern bool uvria_GFXFADE_IsFadedOut(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int32_t rotacao, int32_t distancia);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t valor, int32_t de, int32_t ate, int32_t inicio, int32_t fim);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float valor, float de, float ate, float inicio, float fim);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z23MakeTranslationMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32(float x, float y, float z);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x, float y, float z);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Constante4_3 *valor, uint32_t quantos);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList11AddPositionERK12CXGSVector32) extern void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList *este, const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN14CXGSVertexList5AddUVEff) extern void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList *este, float u, float v);
UVRIA_JOGO(_ZN14CXGSVertexList18AddColourARGB_8888Ej) extern void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList *este, uint32_t argb);
UVRIA_JOGO(_Z20OffsideBoxConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_OffsideBoxConstantCB(const void *material, const void *parametro, void *destino, int32_t alfa);
UVRIA_JOGO(_Z21OffsideLineConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_OffsideLineConstantCB(const void *material, const void *parametro, void *destino, int32_t alfa);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *textura, uvria_ConstanteMaterial_3 constante, void *estado, intptr_t dado);

static const float METRO = 0x1p-15f;

/* _Z34GFXAID_PlayerDirectionMarkerRenderv @003681b0
*/
void uvria_GFXAID_PlayerDirectionMarkerRender(void)
{
    const uvria_JogoMarcadores_3 *jogo = &uvria_tGame;
    if (jogo->desconhecido_8ab0) return;
    if (!uvria_MP_cMyProfile.opcoes.desconhecido_30 || uvria_CReplay_Playing() || uvria_GFXFADE_IsFadingOut()
        || uvria_NIS_Active(false) || jogo->desconhecido_9430 || jogo->parada
        || (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO && uvria_TRAINING_GetMode() == 4)
        || ((uint32_t)jogo->estado <= 8 && (0x194u >> jogo->estado & 1)       /* bola parada: só quem não é o cobrador */
            && jogo->jogadores[jogo->time_cobrador][jogo->cobrador] == jogo->controle->jogador)) {
        uvria_GFXAID_iAnalogueDirectionIndicatorWarning = 0;
        return;
    }
    const uvria_ControleMarcado_3 *controle = jogo->controle;
    if (!controle || controle->tipo == 1 || controle->direcao == -1) return;
    const uvria_JogadorMarcado_3 *jogador = controle->jogador;
    uvria_TPoint frente = uvria_XMATH_Project(controle->direcao, 0x8000);
    uvria_CXGSMatrix32 rotacao = uvria_MakeYRotationMatrix32((float)(controle->direcao & 0x3fff) * 6.28318548f * 0x1p-14f);
    uvria_CXGSMatrix32 lugar = uvria_MakeTranslationMatrix32((float)(int32_t)((uint32_t)jogador->x + (uint32_t)frente.x) * -METRO, 0.0625f, (float)(int32_t)((uint32_t)jogador->y + (uint32_t)frente.y) * METRO);
    uvria_CXGSMatrix32 final;
    uvria_MatrixMultiply32(&final, &lugar, &rotacao);
    uvria_CXGSVertexList *seta = uvria_GFXAID_pAnalogueDirectionIndicator[0];
    seta->vt->InsertIntoDisplayList(seta, NULL, 0, &final);
}

/* _Z26GFXAID_BounceIndicatorInitv @00368530
*/
void uvria_GFXAID_BounceIndicatorInit(void)
{
    static const uvria_CXGSVector32 CRUZ[8] = {
        {0.5f, 0, 0.03125f}, {0.5f, 0, -0.03125f}, {-0.5f, 0, 0.03125f}, {-0.5f, 0, -0.03125f},
        {0.03125f, 0, 0.5f}, {0.03125f, 0, -0.5f}, {-0.03125f, 0, 0.5f}, {-0.03125f, 0, -0.5f},
    };
    static const uint16_t FAIXA[6] = {0, 1, 2, 2, 1, 3};
    uvria_Constante4_3 branco = {1, 1, 1, 1};
    uvria_XGSSetShaderConstant(0x19, &branco, 1);
    uvria_g_vMaterialAmbient.x = branco.x;
    uvria_g_vMaterialAmbient.y = branco.y;
    uvria_g_vMaterialAmbient.z = branco.z;
    uvria_XGSSetShaderConstant(0x18, &uvria_g_vMaterialAmbient, 1);
    uvria_XGSSetShaderConstant(0x1a, &branco, 1);

    uvria_ConfigListaIndicador config = {.primitiva = 4, .modo_uv = 2, .escala = 1.0f, .capacidade = 8};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    uvria_CXGSVertexList *lista = uvria_novo(sizeof *lista, 0, 0);
    uvria_GFXAID_pBounceIndicator = uvria_CXGSVertexList_cria(lista, &config);
    uvria_CXGSVertexList_Lock(uvria_GFXAID_pBounceIndicator);
    uvria_CXGSVector32 *vertices = uvria_GFXAID_pBounceIndicator->vt->ReserveVertex(uvria_GFXAID_pBounceIndicator, 8);
    for (int i = 0; i < 8; ++i) vertices[i] = CRUZ[i];
    uvria_CXGSVertexList_Unlock_todos(uvria_GFXAID_pBounceIndicator);
    for (int i = 0; i < 6; ++i) {
        uvria_GFXAID_uBounceIndicatorIndices[i] = FAIXA[i];
        uvria_GFXAID_uBounceIndicatorIndices[6 + i] = (uint16_t)(FAIXA[i] + 4);
    }
}

static void ponto_da_faixa(float x, float y, float z, float u, float v, uint32_t cor)
{
    uvria_CXGSVector32 posicao = {x, y, z};
    uvria_CXGSVertexList_AddPosition(uvria_GFXAID_pMoveIndicator, &posicao);
    uvria_CXGSVertexList_AddUV(uvria_GFXAID_pMoveIndicator, u, v);
    uvria_CXGSVertexList_AddColourARGB_8888(uvria_GFXAID_pMoveIndicator, cor);
}

/* _Z26GFXAID_MoveIndicatorRenderv @00368bb4
 * : as duas chamadas de sqrtf só acontecem com raiz inválida, o que uma soma de quadrados não produz.
*/
void uvria_GFXAID_MoveIndicatorRender(void)
{
    if (uvria_CReplay_Playing() || uvria_GFXFADE_IsFadingOut() || uvria_NIS_Active(false) || uvria_tGame.estado != 1) return;
    const uvria_ControleMarcado_3 *controle = uvria_tGame.controle;
    if (controle->tipo != 1 || !controle->tem_destino) return;
    const uvria_JogadorMarcado_3 *jogador = controle->jogador;
    float ate_x = (float)controle->destino_x * -METRO, ate_z = (float)controle->destino_y * METRO;
    float de_x = (float)jogador->x * -METRO, de_z = (float)jogador->y * METRO;
    float dx = ate_x - de_x, dy = 0.0f - (float)jogador->z * METRO, dz = ate_z - de_z;
    float inverso = 1.0f / sqrtf(dy * dy + dx * dx + dz * dz);
    dx = inverso * dx; dy = dy * inverso; dz = inverso * dz;
    const uvria_CXGSVector32 *cima = &uvria_CXGSVector32_s_vUnitVectorY;      /* lado da faixa: direção x vertical */
    float lado_z = (dx * cima->y - dy * cima->x) * 0.125f;
    float lado_y = (dz * cima->x - cima->z * dx) * 0.125f;
    float lado_x = (dy * cima->z - dz * cima->y) * 0.125f;
    float comprimento = sqrtf((de_x - ate_x) * (de_x - ate_x) + 0.0f + (de_z - ate_z) * (de_z - ate_z));
    uvria_GFXAID_pMoveIndicator->vt->Empty(uvria_GFXAID_pMoveIndicator);
    ponto_da_faixa(de_x - lado_x, 0.1f - lado_y, de_z - lado_z, 0.0f, -comprimento, 0x40ffffff);
    ponto_da_faixa(de_x + lado_x, lado_y + 0.1f, de_z + lado_z, 1.0f, -comprimento, 0x40ffffff);
    ponto_da_faixa(ate_x - lado_x, 0.1f - lado_y, ate_z - lado_z, 0.0f, 0.0f, 0x10ffffff);
    ponto_da_faixa(ate_x + lado_x, lado_y + 0.1f, ate_z + lado_z, 1.0f, 0.0f, 0x10ffffff);
    uvria_GFXAID_pMoveIndicator->vt->InsertIntoDisplayList(uvria_GFXAID_pMoveIndicator, NULL, 0, NULL);
}

static void configura_impedimento(uvria_ConfigListaIndicador *config, int32_t primitiva, int32_t vertices)
{
    *config = (uvria_ConfigListaIndicador){.primitiva = primitiva, .cor = 4, .modo_uv = 2, .capacidade = vertices};
    uvria_CXGSTexLoadOptions_cria(&config->tex);
    config->id_material = -1;
    config->total_auxiliares = 0;
}
static void material_impedimento(uvria_ConfigListaIndicador *config, uvria_MaterialIndicador *material, const char *shader, size_t letras)
{
    memset(material, 0, sizeof *material);
    memcpy(material->shader, shader, letras);
    config->material = material;
}

/* _Z22GFXAID_OffsideLineInitv @003675bc
 * A única instrução sem execução é a falha do protetor de pilha.
*/
void uvria_GFXAID_OffsideLineInit(void)
{
    static const uvria_VerticeImpedimento_3 LINHA[2] = {{37, 0x1p-15f, 0, UINT32_MAX}, {-37, 0x1p-15f, 0, UINT32_MAX}};
    static const uvria_VerticeImpedimento_3 CAIXA[4] = {
        {37, 0x1p-15f, 55, UINT32_MAX}, {37, 0x1p-15f, -55, UINT32_MAX},
        {-37, 0x1p-15f, 55, UINT32_MAX}, {-37, 0x1p-15f, -55, UINT32_MAX},
    };
    uvria_CXGSVertexList **linhas[2] = {&uvria_GFXAID_pOffsideLine1, &uvria_GFXAID_pOffsideLine2};
    uvria_ConfigListaIndicador config;
    uvria_MaterialIndicador material;
    configura_impedimento(&config, 1, 2);
    for (int i = 0; i < 2; ++i) {
        if (i == 0) material_impedimento(&config, &material, "offsideline_yellow", sizeof "offsideline_yellow");
        else material_impedimento(&config, &material, "offsideline_red", sizeof "offsideline_red");
        uvria_CXGSVertexList *lista = uvria_novo(sizeof *lista, 0, 0);
        uvria_CXGSVertexList_cria(lista, &config);
        uvria_CXGSVertexList_Lock(lista);
        uvria_VerticeImpedimento_3 *v = lista->vt->ReserveVertex(lista, 2);
        memcpy(v, LINHA, sizeof LINHA);
        uvria_CXGSVertexList_Unlock_todos(lista);
        *linhas[i] = lista;
    }
    configura_impedimento(&config, 5, 4);
    material_impedimento(&config, &material, "offsideline_yellow", sizeof "offsideline_yellow");
    uvria_CXGSVertexList *caixa = uvria_novo(sizeof *caixa, 0, 0);
    uvria_GFXAID_pOffsideBox = uvria_CXGSVertexList_cria(caixa, &config);
    uvria_CXGSVertexList_Lock(uvria_GFXAID_pOffsideBox);
    uvria_VerticeImpedimento_3 *v = uvria_GFXAID_pOffsideBox->vt->ReserveVertex(uvria_GFXAID_pOffsideBox, 4);
    memcpy(v, CAIXA, sizeof CAIXA);
    uvria_CXGSVertexList_Unlock_todos(uvria_GFXAID_pOffsideBox);
}

/* _Z24GFXAID_OffsideLineRenderv @00367a1c
*/
void uvria_GFXAID_OffsideLineRender(void)
{
    if (!uvria_CReplay_Playing() || uvria_GFXFADE_IsFadedOut() || !uvria_GFXAID_bOffsideLineDraw) return;
    uint8_t time = uvria_tGame.time_impedido;
    int32_t impedido = uvria_tGame.jogadores[time][uvria_tGame.jogador_impedido]->y;
    uvria_CXGSMatrix32 lugar;
    if (uvria_CReplay_s_tSlowDownSection.ativa) {
        int32_t linha = uvria_tGame.linha_impedimento[time], alfa_caixa = 0x80, alfa_linha = 0xff;
        if (uvria_CReplay_s_tSlowDownSection.quadro > 60) {
            alfa_caixa = uvria_XMATH_InterpolateClamp(uvria_CReplay_s_tSlowDownSection.quadro, 60, 90, 0x80, 0);
            alfa_linha = uvria_XMATH_InterpolateClamp(uvria_CReplay_s_tSlowDownSection.quadro, 60, 90, 0xff, 0);
        }
        int32_t distancia = linha < 0 ? (int32_t)(0u - (uint32_t)linha) : linha;
        float largura = uvria_XMATH_InterpolateClampFloat((float)uvria_CReplay_s_tSlowDownSection.quadro, 0.0f, 30.0f, 0.0f, (float)distancia * -METRO + 55.0f);
        lugar = uvria_MakeTranslationMatrix32(-0.0f, 500 * METRO, linha > 0 ? 55.0f - largura * 0.5f : largura * 0.5f + -55.0f);
        uvria_CXGSMatrix32 escala = uvria_MakeScaleMatrix32_eixos(1.0f, 1.0f, largura / 110.0f);
        uvria_MatrixMultiply32(&lugar, &lugar, &escala);
        uvria_CXGSMatLib_SetCallbacks(NULL, uvria_OffsideBoxConstantCB, NULL, alfa_caixa);
        uvria_GFXAID_pOffsideBox->vt->InsertIntoDisplayList(uvria_GFXAID_pOffsideBox, NULL, 0, &lugar);
        lugar = uvria_MakeTranslationMatrix32(-0.0f, 500 * METRO, linha > 0 ? 55.0f - largura : largura + -55.0f);
        uvria_CXGSMatLib_SetCallbacks(NULL, uvria_OffsideLineConstantCB, NULL, alfa_linha);
        uvria_GFXAID_pOffsideLine1->vt->InsertIntoDisplayList(uvria_GFXAID_pOffsideLine1, NULL, 0, &lugar);
    }
    lugar = uvria_MakeTranslationMatrix32(-0.0f, 650 * METRO, (float)impedido * METRO);
    uvria_CXGSMatLib_SetCallbacks(NULL, uvria_OffsideLineConstantCB, NULL, 0xff);
    uvria_GFXAID_pOffsideLine2->vt->InsertIntoDisplayList(uvria_GFXAID_pOffsideLine2, NULL, 0, &lugar);
}
