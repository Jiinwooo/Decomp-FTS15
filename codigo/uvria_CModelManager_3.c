/* Guarda de modelos: carga de um modelo para um lugar livre da lista. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSModel_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_MODELOS_GUARDADOS 1024
#define UVRIA_ERRO_SEM_MOTIVO 13
enum { UVRIA_LUGAR_LIVRE, UVRIA_LUGAR_CARREGANDO, UVRIA_LUGAR_PRONTO, UVRIA_LUGAR_FALHOU };
typedef struct uvria_ModeloGuardado_3 uvria_ModeloGuardado_3;
typedef struct { void *(*destroi)(uvria_ModeloGuardado_3 *); void (*destroi_e_apaga)(uvria_ModeloGuardado_3 *); } uvria_ModeloGuardado_3_vt;
struct uvria_ModeloGuardado_3 {
    const uvria_ModeloGuardado_3_vt *vt; uint8_t desconhecido_04[0x24 - 0x4 + UVRIA_PONTEIROS(1)];
    bool carregou; uint8_t desconhecido_25[7]; int32_t erro; uint8_t desconhecido_30[0x80 - 0x30 + UVRIA_PONTEIROS(10)];
    uint16_t total_malhas; uint8_t desconhecido_82[6]; uvria_MalhaModelo_3 **malhas; uint8_t desconhecido_8c[0xe4 - 0x8c + UVRIA_PONTEIROS(11)];
    float caixa[6]; uint8_t desconhecido_fc[0x17c - 0xfc + UVRIA_PONTEIROS(1)];
};
UVRIA_LAYOUT32(uvria_ModeloGuardado_3, carregou, 0x24);
UVRIA_LAYOUT32(uvria_ModeloGuardado_3, malhas, 0x88);
UVRIA_LAYOUT32(uvria_ModeloGuardado_3, caixa, 0xe4);
UVRIA_TAMANHO32(uvria_ModeloGuardado_3, 0x17c);
typedef struct {
    int32_t estado, usos;
    uvria_ModeloGuardado_3 *modelo;                 /* se a carga falhar, fica aqui o número do erro */
    uint32_t desconhecido_0c, chave;
    uint16_t primeiro_material, materiais;
} uvria_LugarModelo_3;
UVRIA_TAMANHO32(uvria_LugarModelo_3, 0x18);
typedef struct {                    /* CXGSMatSetupData */
    uvria_MatNotificar antes; void *ctx_antes; uvria_MatNotificar depois; void *ctx_depois;
    const char *grupo; uint32_t *material; uvria_OpcoesTextura opcoes;
} uvria_PreparoModelo_3;
UVRIA_TAMANHO32(uvria_PreparoModelo_3, 0x38);
typedef struct { uint32_t cabecalho; uvria_OpcoesTextura opcoes; uvria_PreparoModelo_3 preparacao; } uvria_OpcoesModelo_3;
UVRIA_LAYOUT32(uvria_OpcoesModelo_3, preparacao, 0x24);

UVRIA_JOGO(_ZN13CModelManager8m_tMutexE) extern uint32_t uvria_CModelManager_m_tMutex[9];
UVRIA_JOGO(_ZN13CModelManager8m_tCacheE) extern uvria_LugarModelo_3 uvria_CModelManager_m_tCache[UVRIA_MODELOS_GUARDADOS];
UVRIA_JOGO(_ZN13CModelManager17m_pPreloadMtlFuncE) extern uvria_MatNotificar uvria_CModelManager_antes;
UVRIA_JOGO(_ZN13CModelManager17m_pPreloadMtlDataE) extern void *uvria_CModelManager_dados_antes;
UVRIA_JOGO(_ZN13CModelManager18m_pPostloadMtlFuncE) extern uvria_MatNotificar uvria_CModelManager_depois;
UVRIA_JOGO(_ZN13CModelManager18m_pPostloadMtlDataE) extern void *uvria_CModelManager_dados_depois;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesModelo_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_Z7XGSHashPKvi) extern uint32_t uvria_XGSHash_dados(const void *dados, int n);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN9CXGSModelC2EPKcRK16CXGSMatSetupData15EModelLoadFlags) extern uvria_ModeloGuardado_3 *uvria_CXGSModel_cria(uvria_ModeloGuardado_3 *, const char *nome, const uvria_PreparoModelo_3 *preparo, int marcas);
UVRIA_JOGO(_Z18AT_GenerateNormalsP9CXGSModel) extern void uvria_AT_GenerateNormals(uvria_ModeloGuardado_3 *);
UVRIA_JOGO(_Z18StripRedundantDataP9CXGSModelb) extern void uvria_StripRedundantData(uvria_ModeloGuardado_3 *, bool limpar_plataforma);
UVRIA_JOGO(_Z18GenerateBumpMapUVsPfS_PtttP3TUVS_) extern void uvria_GenerateBumpMapUVs(uvria_CXGSVector32 *posicoes, uvria_CXGSVector32 *normais, uint16_t *triangulos, uint16_t vertices, uint16_t total_triangulos, uvria_PontoTextura_3 *textura, uvria_CXGSVector32 *tangentes);

static int32_t reserva_lugar(uint32_t chave)
{
    uvria_XGSMutex_Lock(uvria_CModelManager_m_tMutex);
    int32_t livre = -1;
    for (int32_t i = 0; i < UVRIA_MODELOS_GUARDADOS && livre < 0; i++) if (uvria_CModelManager_m_tCache[i].estado == UVRIA_LUGAR_LIVRE) livre = i;
    uvria_LugarModelo_3 *lugar = &uvria_CModelManager_m_tCache[livre];
    lugar->estado = UVRIA_LUGAR_CARREGANDO;
    lugar->usos = 1;
    lugar->modelo = NULL;
    lugar->desconhecido_0c = 0;
    lugar->chave = chave;
    uvria_XGSMutex_Unlock(uvria_CModelManager_m_tMutex);
    return livre;
}

static uvria_ModeloGuardado_3 *cria_modelo(const char *nome, const char *grupo, int32_t marcas)
{
    uvria_OpcoesModelo_3 *globais = &uvria_g_tGlobalTexLoadOptions;
    globais->preparacao.opcoes = globais->opcoes;
    globais->preparacao.grupo = grupo;
    uvria_PreparoModelo_3 preparo = globais->preparacao;
    preparo.antes = uvria_CModelManager_antes;
    preparo.ctx_antes = uvria_CModelManager_dados_antes;
    preparo.depois = uvria_CModelManager_depois;
    preparo.ctx_depois = uvria_CModelManager_dados_depois;
    uvria_ModeloGuardado_3 *modelo = uvria_novo(sizeof *modelo, 0, 0);
    uvria_CXGSModel_cria(modelo, nome, &preparo, marcas);
    return modelo;
}

/* Defeito da original: o máximo da caixa também é calculado com o menor valor. */
static void junta_caixas(uvria_ModeloGuardado_3 *modelo)
{
    if (!modelo->malhas) return;
    for (int32_t i = 0; i < modelo->total_malhas; i++)
        for (int32_t j = 0; j < 6; j++) {
            float da_malha = modelo->malhas[i]->caixa[j];
            modelo->caixa[j] = modelo->caixa[j] < da_malha ? modelo->caixa[j] : da_malha;
        }
}

static void prepara_malhas(uvria_ModeloGuardado_3 *modelo, bool limpa, bool relevo)
{
    junta_caixas(modelo);
    uvria_AT_GenerateNormals(modelo);
    for (int32_t i = 0; i < modelo->total_malhas; i++) {
        uvria_MalhaModelo_3 *malha = modelo->malhas[i];
        for (int32_t j = 0; j < malha->vertices; j++) malha->textura[j].y += 1.0f;
    }
    uvria_StripRedundantData(modelo, limpa);
    if (!relevo) return;
    for (int32_t i = 0; i < modelo->total_malhas; i++) {
        uvria_MalhaModelo_3 *malha = modelo->malhas[i];
        malha->tangentes = uvria_novo_vetor(malha->vertices * sizeof *malha->tangentes, 0, 0);
        uvria_GenerateBumpMapUVs(malha->posicoes, malha->normais, malha->triangulos, malha->vertices, malha->reserva_0e, malha->textura, malha->tangentes);
    }
}

/* _ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb @00184bb4
 * : defeito da original: com os 1024 lugares ocupados ela escreve no lugar -1, antes do começo da lista.
*/
uvria_ModeloGuardado_3 *uvria_CModelManager_LoadModel(const char *nome, const char *grupo, int marcas, bool limpa, bool relevo)
{
    uint32_t chave = uvria_XGSHash_dados(nome, (int)strlen(nome));
    uvria_LugarModelo_3 *lugar = &uvria_CModelManager_m_tCache[reserva_lugar(chave)];
    int32_t antes = uvria_XGS_pMtlL->usados;
    uvria_ModeloGuardado_3 *modelo = cria_modelo(nome, grupo, marcas);
    int32_t depois = uvria_XGS_pMtlL->usados;
    uvria_XGSMutex_Lock(uvria_CModelManager_m_tMutex);
    if (modelo->carregou) {
        prepara_malhas(modelo, limpa, relevo);
        lugar->modelo = modelo;
        lugar->primeiro_material = (uint16_t)antes;
        lugar->materiais = (uint16_t)(depois - antes);
        lugar->estado = UVRIA_LUGAR_PRONTO;
    } else {
        lugar->modelo = (uvria_ModeloGuardado_3 *)(uintptr_t)(uint32_t)(modelo->erro ? modelo->erro : UVRIA_ERRO_SEM_MOTIVO);
        lugar->estado = UVRIA_LUGAR_FALHOU;
        modelo->vt->destroi_e_apaga(modelo);
        modelo = NULL;
        if (!--lugar->usos) lugar->estado = UVRIA_LUGAR_LIVRE;
    }
    uvria_XGSMutex_Unlock(uvria_CModelManager_m_tMutex);
    return modelo;
}
