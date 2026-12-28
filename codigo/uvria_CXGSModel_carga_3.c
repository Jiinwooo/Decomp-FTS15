/* Modelo: leitura do arquivo, parte por parte. */
#include "uvria_CXGSModel_inteiro_3.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSMaterial_3.h"
typedef struct uvria_DadosModelo_3 uvria_DadosModelo_3;
/* O leitor escolhe as funções pela versão do arquivo. "erro" é o último erro que não impede o uso do modelo. */
typedef struct { uint32_t versao; uvria_CXGSFile *arquivo; uint32_t desconhecido_08[2]; int32_t erro; } uvria_LeitorModelo_3;
UVRIA_LAYOUT32(uvria_LeitorModelo_3, erro, 0x10);
typedef struct { uint32_t desconhecido_00, tamanho, assinatura, versao; int32_t n_malhas, n_colisoes; } uvria_CabecalhoXGM_3;
UVRIA_TAMANHO_FIXO(uvria_CabecalhoXGM_3, 24);
typedef struct { uint16_t desconhecido_08, plataforma; float raio; uint32_t marcas; float menor[3], maior[3]; } uvria_DadosPlataforma_3;
typedef struct { uvria_Parte_3 parte; uvria_DadosPlataforma_3 dados; } uvria_ModeloPlataforma_3;
UVRIA_TAMANHO_FIXO(uvria_ModeloPlataforma_3, 0x2c);
/* Nome de um osso. O começo é o espaço do cabeçalho da parte, que já foi lido. */
typedef struct { uvria_Parte_3 parte; uint16_t osso; char nome[34]; } uvria_NomeLido_3;
UVRIA_TAMANHO_FIXO(uvria_NomeLido_3, 0x2c);
enum { UVRIA_LETRAS_NOME = 31, UVRIA_MAX_NOMES = 256 };
typedef struct {
    uint16_t tipo, desconhecido_02;
    int32_t bytes, desconhecido_08[2];
    uint32_t desconhecido_10;
    int32_t desconhecido_14[2];
    uint16_t desconhecido_1c;
    uint8_t parametros[0x100];
    char nome[64];
    uint8_t fim[10];
} uvria_MaterialXGM_3;
UVRIA_LAYOUT_FIXO(uvria_MaterialXGM_3, nome, 0x11e);
UVRIA_TAMANHO_FIXO(uvria_MaterialXGM_3, 0x168);
/* Listas de uma e duas vagas, para a prova. */
typedef struct { void *vagas[1]; } uvria_Lista1_3;
typedef struct { void *vagas[2]; } uvria_Lista2_3;
typedef struct { uvria_PesosMalha_3 vagas[2]; } uvria_Pesos2_3;

UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern uint16_t **uvria_CXGSMem_Reallocate_Internal(uint16_t **memoria, int32_t heap, uint32_t bytes);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
UVRIA_JOGO(_ZN14CXGS_XGMLoader10CanLoadXGSEP8CXGSFilej) extern bool uvria_CXGS_XGMLoader_CanLoadXGS(uvria_LeitorModelo_3 *leitor, uvria_CXGSFile *arquivo, uint32_t versao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader9LoadModelEiPP9TXGSModel) extern bool uvria_CXGS_XGMLoader_LoadModel(uvria_LeitorModelo_3 *leitor, int32_t bytes, uvria_MalhaModelo_3 **malha);
UVRIA_JOGO(_ZN14CXGS_XGMLoader14LoadAnimHeaderEPP14TXGSAnimHeader) extern int uvria_CXGS_XGMLoader_LoadAnimHeader(uvria_LeitorModelo_3 *leitor, uvria_AnimModelo_3 **animacao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader13LoadAnimBlockEP14TXGSAnimHeaderi) extern int uvria_CXGS_XGMLoader_LoadAnimBlock(uvria_LeitorModelo_3 *leitor, uvria_AnimModelo_3 *animacao, int32_t bloco);
UVRIA_JOGO(_ZN14CXGS_XGMLoader12LoadMaterialEPtRK16CXGSMatSetupData) extern int32_t uvria_CXGS_XGMLoader_LoadMaterial(uvria_LeitorModelo_3 *leitor, uint16_t *material, const uvria_DadosModelo_3 *dados);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadPhysiqueHeaderEPP14TXGSAnimHeaderiPP5TBoneii) extern int uvria_CXGS_XGMLoader_LoadPhysiqueHeader(uvria_LeitorModelo_3 *leitor, uvria_AnimModelo_3 **animacao, int32_t malhas, uvria_OssosMalha_3 **ossos, int32_t malha, int32_t bytes);
UVRIA_JOGO(_ZN14CXGS_XGMLoader17LoadPhysiqueBlockEP14TXGSAnimHeaderii) extern bool uvria_CXGS_XGMLoader_LoadPhysiqueBlock(uvria_LeitorModelo_3 *leitor, uvria_AnimModelo_3 *animacao, int32_t ossos, int32_t quadros);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadCameraHeaderEP10TXGSCamera) extern bool uvria_CXGS_XGMLoader_LoadCameraHeader(uvria_LeitorModelo_3 *leitor, uvria_ExtraA_3 *camera);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadCameraBlockEP10TXGSCamera) extern bool uvria_CXGS_XGMLoader_LoadCameraBlock(uvria_LeitorModelo_3 *leitor, uvria_ExtraA_3 *camera);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadHelperHeaderEP10TXGSHelper) extern bool uvria_CXGS_XGMLoader_LoadHelperHeader(uvria_LeitorModelo_3 *leitor, uvria_ExtraB_3 *ajudante);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadHelperBlockEP10TXGSHelper) extern bool uvria_CXGS_XGMLoader_LoadHelperBlock(uvria_LeitorModelo_3 *leitor, uvria_ExtraB_3 *ajudante);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadSplineHeaderEP10TXGSSpline) extern bool uvria_CXGS_XGMLoader_LoadSplineHeader(uvria_LeitorModelo_3 *leitor, uvria_ExtraC_3 *curva);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadLightHeaderEP9TXGSLight) extern bool uvria_CXGS_XGMLoader_LoadLightHeader(uvria_LeitorModelo_3 *leitor, uvria_ExtraD_3 *luz);
UVRIA_JOGO(_ZN14CXGS_XGMLoader14LoadLightBlockEP9TXGSLight) extern bool uvria_CXGS_XGMLoader_LoadLightBlock(uvria_LeitorModelo_3 *leitor, uvria_ExtraD_3 *luz);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadBlendWeightsEP14TBoneBlendInfoi) extern bool uvria_CXGS_XGMLoader_LoadBlendWeights(uvria_LeitorModelo_3 *leitor, uvria_PesosMalha_3 *pesos, int32_t bytes);
UVRIA_JOGO(_ZN14CXGS_XGMLoader13LoadHierarchyEPP19TXGSHierarchyHeader) extern bool uvria_CXGS_XGMLoader_LoadHierarchy(uvria_LeitorModelo_3 *leitor, uvria_HierarquiaAnim_3 **hierarquia);
UVRIA_JOGO(_ZN14CXGS_XGMLoader25LoadCollisionBlock_NormalEP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal(uvria_LeitorModelo_3 *leitor, uvria_Colisao_3 *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader23LoadCollisionBlock_HullEP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull(uvria_LeitorModelo_3 *leitor, uvria_Colisao_3 *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader27LoadCollisionHullVertexDataEP8CXGSFileP20TCollisionHullHeaderPPf) extern bool uvria_CXGS_XGMLoader_LoadCollisionHullVertexData(uvria_LeitorModelo_3 *leitor, uvria_CXGSFile *arquivo, const uvria_Parte_3 *parte, float **pontos);
UVRIA_JOGO(_ZN14CXGS_XGMLoader25LoadCollisionHullFaceDataEP8CXGSFileP20TCollisionHullHeaderPPt) extern bool uvria_CXGS_XGMLoader_LoadCollisionHullFaceData(uvria_LeitorModelo_3 *leitor, uvria_CXGSFile *arquivo, const uvria_Parte_3 *parte, uint16_t **faces);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadMarkupBlockEP12TMarkupBlock) extern bool uvria_CXGS_XGMLoader_LoadMarkupBlock(uvria_LeitorModelo_3 *leitor, uvria_Marcador_3 *marcador);
UVRIA_JOGO(_ZN14CXGS_XGMLoader12LoadPVSBlockEP9TPVSBlock) extern bool uvria_CXGS_XGMLoader_LoadPVSBlock(uvria_LeitorModelo_3 *leitor, uvria_Visibilidade_3 *visibilidade);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19FixupCollisionBlockEP10TCollBlockPfPt) extern void uvria_CXGS_XGMLoader_FixupCollisionBlock(uvria_LeitorModelo_3 *leitor, uvria_Colisao_3 *colisao, float *pontos, uint16_t *faces);
UVRIA_JOGO(_ZN9CXGSModel18LoadExtendedHeaderEP8CXGSFilei) extern bool uvria_CXGSModel_LoadExtendedHeader(uvria_ModeloInteiro_3 *este, uvria_CXGSFile *arquivo, int32_t bytes);
UVRIA_JOGO(_ZN9CXGSModel17LoadPlatformModelEP8CXGSFileP17TXGSPlatformModeliRPPtRi) extern int32_t uvria_CXGSModel_LoadPlatformModel(uvria_ModeloInteiro_3 *este, uvria_CXGSFile *arquivo, const uvria_ModeloPlataforma_3 *plataforma, int32_t malha, uint16_t ***usos, int32_t *n_usos);
UVRIA_JOGO(_ZN9CXGSModel21LoadMaterialResourcesERK16CXGSMatSetupData) extern void uvria_CXGSModel_LoadMaterialResources(uvria_ModeloInteiro_3 *este, const uvria_DadosModelo_3 *dados);
UVRIA_JOGO(_ZN9CXGSModel15BuildRenderDataEjPK16CXGSMatSetupData) extern void uvria_CXGSModel_BuildRenderData(uvria_ModeloInteiro_3 *este, uint32_t marcas, const uvria_DadosModelo_3 *dados);
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *este, uint16_t qual);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern uvria_CXGSMaterial_3 *uvria_CXGSMaterialManager_GetMaterial(void *este, uint16_t qual);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(void *este, const uvria_CXGSMaterial_3 *material, bool copiar, const uvria_DadosModelo_3 *dados);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern void uvria_CXGSMaterial_cria_de(uvria_CXGSMaterial_3 *destino, const uvria_MaterialXGM_3 *origem);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern void uvria_CXGSMaterial_destroi(uvria_CXGSMaterial_3 *material);

enum { UVRIA_ERRO_FORMATO = 3, UVRIA_ERRO_VERSAO = 4, UVRIA_ERRO_LEITURA = 11 };
enum { UVRIA_SEGUE = 0, UVRIA_ACABOU = -1 };
enum { UVRIA_COM_NOMES = 2, UVRIA_COM_COR = 8, UVRIA_SEM_RECURSOS = 0x40, UVRIA_SEM_MONTAR = 0x80 };
enum { UVRIA_SEM_MATERIAL = 0xffff };
/* Tipos das partes do arquivo. */
enum {
    UVRIA_PARTE_MALHA = 0x11, UVRIA_PARTE_ANIM, UVRIA_PARTE_ANIM_BLOCO, UVRIA_PARTE_MATERIAL, UVRIA_PARTE_FIM = 0x16,
    UVRIA_PARTE_COLISAO, UVRIA_PARTE_COLISAO_ULTIMA = 0x1a, UVRIA_PARTE_PELE, UVRIA_PARTE_PELE_BLOCO, UVRIA_PARTE_NOMES_OSSOS = 0x1e,
    UVRIA_PARTE_EXTENSAO, UVRIA_PARTE_CAMERA, UVRIA_PARTE_CAMERA_BLOCO, UVRIA_PARTE_AJUDANTE, UVRIA_PARTE_AJUDANTE_BLOCO,
    UVRIA_PARTE_PESOS, UVRIA_PARTE_HIERARQUIA, UVRIA_PARTE_CURVA, UVRIA_PARTE_LUZ, UVRIA_PARTE_LUZ_BLOCO, UVRIA_PARTE_RECUSADA,
    UVRIA_PARTE_CASCO, UVRIA_PARTE_CASCO_PONTOS, UVRIA_PARTE_CASCO_FACES, UVRIA_PARTE_NOME_MALHA, UVRIA_PARTE_MARCADOR,
    UVRIA_PARTE_MARCADOR_2, UVRIA_PARTE_VISIBILIDADE, UVRIA_PARTE_PLATAFORMA
};
/* O que a leitura vai juntando. "usos" aponta para cada lugar do modelo que guarda um número de material do arquivo;
 * "novos" diz qual material do jogo ficou no lugar de cada um. */
typedef struct {
    uvria_ModeloInteiro_3 *modelo;
    uvria_CXGSFile *arquivo;
    const uvria_DadosModelo_3 *dados;
    uint32_t marcas;
    uvria_LeitorModelo_3 leitor;
    uvria_CabecalhoXGM_3 cabecalho;
    uvria_Parte_3 parte;
    int32_t malhas_restantes, blocos_anim;
    bool anima;
    int32_t n_usos;
    uint16_t **usos;
    uint16_t *novos;
    int32_t n_novos, lidos;
    uvria_NomeLido_3 nomes[UVRIA_MAX_NOMES];
} uvria_Carga_3;

/* A conta de tamanho estourada vira o pedido impossível, como no compilador da original. */
#define UVRIA_LISTA(n, tipo) uvria_novo_vetor(tamanho_lista((uint32_t)(n), sizeof(tipo)), 0, 0)
static inline uint32_t tamanho_lista(uint32_t n, uint32_t item)
{
    uint32_t bytes;
    return __builtin_mul_overflow(n, item, &bytes) ? UINT32_MAX : bytes;
}
static inline void *lista_limpa(int32_t n, uint32_t item)
{
    void *lista = uvria_novo_vetor(tamanho_lista((uint32_t)n, item), 0, 0);
    memset(lista, 0, (uint32_t)n * item);
    return lista;
}
static inline bool le(uvria_CXGSFile *f, void *destino, int64_t bytes) { return f->vt->Read(f, destino, bytes) == bytes; }
static inline int32_t resultado(bool deu_certo) { return deu_certo ? UVRIA_SEGUE : UVRIA_ERRO_LEITURA; }

static inline void poe_padrao(uvria_ModeloInteiro_3 *m, uint32_t marcas)
{
    m->passo = 0;
    m->formato = 0;
    m->placa = NULL;
    m->desconhecido_10[0] = 0;
    m->passes = 0;
    m->passes_ligados = UINT32_MAX;
    m->modo = 2;
    m->shader = -1;
    m->dono = m->copia = false;
    m->tempo = 0;
    m->estado = 0;
    m->desconhecido_30 = -1;
    m->desconhecido_34 = -1;
    m->animacoes = NULL;
    m->matrizes = NULL;
    m->duracao = 1;
    m->inverso = 0;
    m->repete = 0;
    m->escala = 20;
    m->segundos = 0;
    m->quadros = 0;
    m->quadro = -1;
    m->ossos = NULL;
    m->nomes_ossos = m->nomes_malhas = NULL;
    m->dono_animacoes = true;
    memset(&m->pesos, 0, offsetof(uvria_ModeloInteiro_3, escalas) - offsetof(uvria_ModeloInteiro_3, pesos));
    m->escalas[0] = m->escalas[1] = 1;
    memset(m->vetores, 0, sizeof m->vetores);
    m->escala_a = 1;
    memset(m->vetor_c, 0, sizeof m->vetor_c);
    m->escala_b = 1;
    memset(m->vetor_d, 0, sizeof m->vetor_d);
    m->escala_c = 1;
    memset(m->vetor_e, 0, sizeof m->vetor_e);
    m->escala_d = 1;
    m->espelha = 0;
    m->desconhecido_168 = 0;
    m->lista_16c = NULL;
    memset(m->desconhecido_170, 0, sizeof m->desconhecido_170);
    m->cor = marcas >> 3 & 1;
}

/* Confere o arquivo e cria as listas. Devolve o erro. */
static inline int32_t abre(uvria_Carga_3 *c)
{
    enum { UVRIA_XGSM = 0x4d534758, UVRIA_JFMM = 0x4d4d464a };
    uvria_ModeloInteiro_3 *m = c->modelo;
    const int32_t bytes = (int32_t)c->arquivo->vt->atributos(c->arquivo)->tamanho;
    if (bytes < 0) return UVRIA_ERRO_LEITURA;
    if (bytes < (int32_t)sizeof c->cabecalho) return UVRIA_ERRO_FORMATO;
    if (!le(c->arquivo, &c->cabecalho, sizeof c->cabecalho)) return UVRIA_ERRO_LEITURA;
    if (c->cabecalho.tamanho != sizeof c->cabecalho) return UVRIA_ERRO_FORMATO;
    if (c->cabecalho.assinatura != UVRIA_XGSM && c->cabecalho.assinatura != UVRIA_JFMM) return UVRIA_ERRO_FORMATO;
    if (!uvria_CXGS_XGMLoader_CanLoadXGS(&c->leitor, c->arquivo, c->cabecalho.versao)) return UVRIA_ERRO_FORMATO;
    const int32_t n = c->cabecalho.n_malhas;
    if (!n && !c->cabecalho.n_colisoes) return UVRIA_ERRO_FORMATO;
    if (n) {
        const uint32_t limpa = (uint32_t)n * (uint32_t)sizeof(void *);
        m->malhas = UVRIA_LISTA(n, *m->malhas);
        m->matrizes = UVRIA_LISTA(n, *m->matrizes);
        m->nomes_ossos = UVRIA_LISTA(n, *m->nomes_ossos);
        m->nomes_malhas = UVRIA_LISTA(n, *m->nomes_malhas);
        memset(m->malhas, 0, limpa);
        memset(m->matrizes, 0, limpa);
        memset(m->nomes_ossos, 0, limpa);
        memset(m->nomes_malhas, 0, limpa);
        m->placa = lista_limpa(n, sizeof *m->placa);
    }
    if (c->cabecalho.n_colisoes) m->colisoes = UVRIA_LISTA(c->cabecalho.n_colisoes, *m->colisoes);
    return UVRIA_SEGUE;
}

/* Aumenta a caixa do modelo. Defeito da original: quem baixa o mínimo de um eixo não chega a testar o máximo dele. */
static inline void junta_caixa(uvria_ModeloInteiro_3 *m, float raio, const float *menor, const float *maior)
{
    if (raio > m->raio) m->raio = raio;
    for (int i = 0; i < 3; i++) {
        if (!m->total) {
            m->menor[i] = menor[i];
            m->maior[i] = maior[i];
        } else if (menor[i] < m->menor[i]) {
            m->menor[i] = menor[i];
        } else if (maior[i] > m->maior[i]) {
            m->maior[i] = maior[i];
        }
    }
}

static inline int32_t le_malha(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    if (c->parte.bytes == sizeof c->parte) {        /* malha que já veio pronta para a placa */
        m->total++;
        c->anima = false;
        return UVRIA_SEGUE;
    }
    if (!uvria_CXGS_XGMLoader_LoadModel(&c->leitor, c->parte.bytes, &m->malhas[m->total])) return UVRIA_ERRO_LEITURA;
    uvria_MalhaModelo_3 *malha = m->malhas[m->total];
    if (!malha->vertices && !c->anima) {
        uvria_apaga_vetor(malha);
        m->malhas[m->total] = NULL;
        c->malhas_restantes--;
        return UVRIA_SEGUE;
    }
    const int32_t tiras = malha->tiras;
    if (tiras) {
        c->usos = uvria_CXGSMem_Reallocate_Internal(c->usos, 0, (uint32_t)(c->n_usos + tiras) * (uint32_t)sizeof *c->usos);
        for (int32_t i = tiras - 1; i >= 0; i--) c->usos[c->n_usos++] = &m->malhas[m->total]->grupos[i];
        malha = m->malhas[m->total];
    }
    junta_caixa(m, malha->raio, &malha->caixa[0], &malha->caixa[3]);
    malha->quadros = (uint16_t)m->quadros;
    m->marcas |= (uint32_t)malha->marcas;
    m->total++;
    c->anima = false;
    return UVRIA_SEGUE;
}

static inline void garante_animacoes(uvria_Carga_3 *c)
{
    if (!c->modelo->animacoes) c->modelo->animacoes = lista_limpa(c->cabecalho.n_malhas, sizeof *c->modelo->animacoes);
}

static inline int32_t le_animacao(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    garante_animacoes(c);
    c->blocos_anim = uvria_CXGS_XGMLoader_LoadAnimHeader(&c->leitor, &m->animacoes[m->total]);
    if (c->blocos_anim == -1) return UVRIA_ERRO_LEITURA;
    m->matrizes[m->total] = uvria_novo_vetor(sizeof(uvria_CXGSMatrix32), 0, 0x10);
    m->quadros = 0;
    return UVRIA_SEGUE;
}

static inline int32_t le_bloco_animacao(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    const int32_t bloco = m->quadros;
    if (bloco >= c->blocos_anim) return UVRIA_SEGUE;
    m->quadros = bloco + 1;
    m->quadros = uvria_CXGS_XGMLoader_LoadAnimBlock(&c->leitor, m->animacoes[m->total], bloco);
    c->anima = true;
    return m->quadros == -1 ? UVRIA_ERRO_LEITURA : UVRIA_SEGUE;
}

static inline int32_t le_pele(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    garante_animacoes(c);
    c->blocos_anim = uvria_CXGS_XGMLoader_LoadPhysiqueHeader(&c->leitor, &m->animacoes[m->total], c->malhas_restantes, &m->ossos, m->total, c->parte.bytes);
    m->quadros = c->blocos_anim;
    if (c->blocos_anim == -1) return UVRIA_ERRO_LEITURA;
    const uint32_t ossos = m->ossos[m->total].ossos;
    if (ossos) m->matrizes[m->total] = uvria_novo_vetor(ossos * (uint32_t)sizeof(uvria_CXGSMatrix32), 0, 0x10);
    return UVRIA_SEGUE;
}

/* Guarda o material lido. A lista nasce do maior número usado pelas malhas; o que passa dela é solto. */
static inline int32_t le_material(uvria_Carga_3 *c)
{
    uint16_t material;
    const int32_t marcas = uvria_CXGS_XGMLoader_LoadMaterial(&c->leitor, &material, c->dados);
    if (marcas == -1) return UVRIA_ERRO_LEITURA;
    c->modelo->marcas |= (uint32_t)marcas;
    if (!c->novos) {
        for (int32_t i = 0; i < c->n_usos; i++) {
            const int32_t numero = *c->usos[i];
            if (numero != UVRIA_SEM_MATERIAL && numero > c->n_novos) c->n_novos = numero;
        }
        c->n_novos++;
        c->novos = UVRIA_LISTA(c->n_novos, *c->novos);
        memset(c->novos, 0xff, (uint32_t)c->n_novos * sizeof *c->novos);
    }
    if (c->lidos < c->n_novos) c->novos[c->lidos++] = material;
    else uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL, material);
    return UVRIA_SEGUE;
}

static inline int32_t pula(uvria_Carga_3 *c)
{
    return resultado(c->arquivo->vt->buscar(c->arquivo, (uint32_t)c->parte.bytes - (uint32_t)sizeof c->parte, 1) >= 0);
}

static inline void poe_nome(uvria_Nome_3 *destino, const char *nome)
{
    strncpy(destino->nome, nome, UVRIA_LETRAS_NOME);
}

static inline int32_t le_nome_malha(uvria_Carga_3 *c, bool sempre_novo)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    if (!le(c->arquivo, &c->nomes[0].osso, (uint32_t)c->parte.bytes - (uint32_t)sizeof c->parte)) return UVRIA_ERRO_LEITURA;
    if (sempre_novo || !m->nomes_malhas[m->total]) m->nomes_malhas[m->total] = uvria_novo_vetor(sizeof(uvria_Nome_3), 0, 0);
    poe_nome(m->nomes_malhas[m->total], c->nomes[0].nome);
    m->nomes_malhas[m->total]->nome[UVRIA_LETRAS_NOME] = 0;
    return UVRIA_SEGUE;
}

static inline int32_t le_nomes_ossos(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    if (!(c->marcas & UVRIA_COM_NOMES)) {
        if (m->ossos && m->ossos[m->total].ossos) c->parte.bytes *= m->ossos[m->total].ossos;
        return pula(c);
    }
    if (m->nomes_ossos[m->total]) return pula(c);
    if (!m->ossos || !m->ossos[m->total].ossos) return le_nome_malha(c, true);
    const int32_t bytes = m->ossos[m->total].ossos * (int32_t)sizeof c->nomes[0] - (int32_t)sizeof c->parte;
    if (!le(c->arquivo, &c->nomes[0].osso, bytes)) return UVRIA_ERRO_LEITURA;
    m->nomes_ossos[m->total] = uvria_novo_vetor(m->ossos[m->total].ossos * (uint32_t)sizeof(uvria_Nome_3), 0, 0);
    memset(m->nomes_ossos[m->total], 0, m->ossos[m->total].ossos * sizeof(uvria_Nome_3));
    for (int32_t i = 0; i < m->ossos[m->total].ossos; i++) {
        const uvria_NomeLido_3 *lido = &c->nomes[i];
        poe_nome(&m->nomes_ossos[m->total][lido->osso], lido->nome);
        m->nomes_ossos[m->total][lido->osso].nome[UVRIA_LETRAS_NOME] = 0;
    }
    return UVRIA_SEGUE;
}

static inline uvria_Colisao_3 *nova_colisao(uvria_Carga_3 *c)
{
    uvria_Colisao_3 *colisao = &c->modelo->colisoes[c->modelo->n_colisoes++];
    colisao->parte = c->parte;
    return colisao;
}
static inline uvria_Marcador_3 *novo_marcador(uvria_Carga_3 *c)
{
    uvria_Marcador_3 *marcador = &c->modelo->marcadores[c->modelo->n_marcadores++];
    marcador->parte = c->parte;
    return marcador;
}

/* Malha já montada para a placa: só a caixa entra aqui, a contagem vem na parte seguinte. */
static inline int32_t le_plataforma(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    uvria_ModeloPlataforma_3 p;
    p.parte = c->parte;
    const int32_t inicio = (int32_t)c->arquivo->vt->posicao(c->arquivo);
    if (!le(c->arquivo, &p.dados, sizeof p.dados)) return UVRIA_ERRO_LEITURA;
    const int32_t erro = uvria_CXGSModel_LoadPlatformModel(m, c->arquivo, &p, m->total, &c->usos, &c->n_usos);
    if (erro && erro != UVRIA_ERRO_VERSAO) {
        /* 0x3818d0 grava o código inteiro, até se coincidir com UVRIA_ACABOU. */
        m->estado = (uint32_t)erro;
        return UVRIA_ACABOU;
    }
    if (erro) c->arquivo->vt->buscar(c->arquivo, (uint32_t)(c->parte.bytes + inicio), 0);
    junta_caixa(m, p.dados.raio, p.dados.menor, p.dados.maior);
    m->marcas |= p.dados.marcas;
    return UVRIA_SEGUE;
}

static inline int32_t le_parte(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    uvria_LeitorModelo_3 *l = &c->leitor;
    const int32_t restantes = c->malhas_restantes;
    switch (c->parte.tipo) {
    case UVRIA_PARTE_MALHA: return le_malha(c);
    case UVRIA_PARTE_ANIM: return le_animacao(c);
    case UVRIA_PARTE_ANIM_BLOCO: return le_bloco_animacao(c);
    case UVRIA_PARTE_MATERIAL: return le_material(c);
    case UVRIA_PARTE_FIM: return UVRIA_ACABOU;
    case UVRIA_PARTE_COLISAO ... UVRIA_PARTE_COLISAO_ULTIMA:
        return resultado(uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal(l, nova_colisao(c)));
    case UVRIA_PARTE_PELE: return le_pele(c);
    case UVRIA_PARTE_PELE_BLOCO: {
        const bool certo = uvria_CXGS_XGMLoader_LoadPhysiqueBlock(l, m->animacoes[m->total], m->ossos[m->total].ossos, m->quadros);
        c->anima = true;
        return resultado(certo);
    }
    case UVRIA_PARTE_NOMES_OSSOS: return le_nomes_ossos(c);
    case UVRIA_PARTE_EXTENSAO: return resultado(uvria_CXGSModel_LoadExtendedHeader(m, c->arquivo, c->parte.bytes));
    case UVRIA_PARTE_CAMERA:
        if (!uvria_CXGS_XGMLoader_LoadCameraHeader(l, &m->extra_a[m->n_extra_a])) return UVRIA_ERRO_LEITURA;
        m->n_extra_a++;
        return UVRIA_SEGUE;
    case UVRIA_PARTE_CAMERA_BLOCO: return resultado(uvria_CXGS_XGMLoader_LoadCameraBlock(l, &m->extra_a[m->n_extra_a - 1]));
    case UVRIA_PARTE_AJUDANTE:
        if (!uvria_CXGS_XGMLoader_LoadHelperHeader(l, &m->extra_b[m->n_extra_b])) return UVRIA_ERRO_LEITURA;
        m->n_extra_b++;
        return UVRIA_SEGUE;
    case UVRIA_PARTE_AJUDANTE_BLOCO: return resultado(uvria_CXGS_XGMLoader_LoadHelperBlock(l, &m->extra_b[m->n_extra_b - 1]));
    case UVRIA_PARTE_PESOS:
        if (!m->pesos) m->pesos = lista_limpa(restantes, sizeof *m->pesos);
        return resultado(uvria_CXGS_XGMLoader_LoadBlendWeights(l, &m->pesos[m->total], c->parte.bytes));
    case UVRIA_PARTE_HIERARQUIA:
        if (!m->hierarquias) m->hierarquias = lista_limpa(restantes, sizeof *m->hierarquias);
        return resultado(uvria_CXGS_XGMLoader_LoadHierarchy(l, &m->hierarquias[m->total]));
    case UVRIA_PARTE_CURVA:
        if (!uvria_CXGS_XGMLoader_LoadSplineHeader(l, &m->extra_c[m->n_extra_c])) return UVRIA_ERRO_LEITURA;
        m->n_extra_c++;
        return UVRIA_SEGUE;
    case UVRIA_PARTE_LUZ:
        if (!uvria_CXGS_XGMLoader_LoadLightHeader(l, &m->extra_d[m->n_extra_d])) return UVRIA_ERRO_LEITURA;
        m->n_extra_d++;
        return UVRIA_SEGUE;
    case UVRIA_PARTE_LUZ_BLOCO: return resultado(uvria_CXGS_XGMLoader_LoadLightBlock(l, &m->extra_d[m->n_extra_d - 1]));
    case UVRIA_PARTE_RECUSADA: return UVRIA_ERRO_VERSAO;
    case UVRIA_PARTE_CASCO: return resultado(uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull(l, nova_colisao(c)));
    case UVRIA_PARTE_CASCO_PONTOS: return resultado(uvria_CXGS_XGMLoader_LoadCollisionHullVertexData(l, c->arquivo, &c->parte, &m->pontos_colisao));
    case UVRIA_PARTE_CASCO_FACES: return resultado(uvria_CXGS_XGMLoader_LoadCollisionHullFaceData(l, c->arquivo, &c->parte, &m->faces_colisao));
    case UVRIA_PARTE_NOME_MALHA:
        if (c->marcas & UVRIA_COM_NOMES) return le_nome_malha(c, false);
        pula(c);        /* aqui a original não olha se deu certo */
        return UVRIA_SEGUE;
    case UVRIA_PARTE_MARCADOR:
    case UVRIA_PARTE_MARCADOR_2: return resultado(uvria_CXGS_XGMLoader_LoadMarkupBlock(l, novo_marcador(c)));
    case UVRIA_PARTE_VISIBILIDADE:
        if (!m->visibilidade) m->visibilidade = lista_limpa(restantes, sizeof *m->visibilidade);
        return resultado(uvria_CXGS_XGMLoader_LoadPVSBlock(l, &m->visibilidade[m->total]));
    case UVRIA_PARTE_PLATAFORMA: return le_plataforma(c);
    default: return pula(c);
    }
}

static inline void fecha_medidas(uvria_Carga_3 *c)
{
    uvria_ModeloInteiro_3 *m = c->modelo;
    const float x = (m->maior[0] - m->menor[0]) * 0.5f, y = (m->maior[1] - m->menor[1]) * 0.5f, z = (m->maior[2] - m->menor[2]) * 0.5f;
    const float raio = __builtin_sqrtf(x * x + y * y + z * z);
    if (raio != 0) m->raio = raio;
    for (int32_t i = 0; i < m->n_colisoes; i++)
        uvria_CXGS_XGMLoader_FixupCollisionBlock(&c->leitor, &m->colisoes[i], m->pontos_colisao, m->faces_colisao);
    m->segundos = (float)m->quadros / m->escala;
    m->inverso = 1.0f / m->duracao;
    m->repete = 0;
    if (m->inverso != 1.0f || !m->animacoes || !m->animacoes[0]) return;
    const uint32_t tipo = m->animacoes[0]->tipo;
    if (tipo == UVRIA_ANIM_AMOSTRAS || tipo == UVRIA_ANIM_HIERARQUIA) m->repete = 1;
}

/* A lista foi criada para todas as malhas do arquivo: fica do tamanho certo, ou some se ninguém a usou. */
#define UVRIA_APERTA(lista, total, vazia) do { \
    if (vazia) { \
        if (lista) uvria_apaga_vetor(lista); \
        (lista) = NULL; \
    } else if (lista) { \
        void *nova = uvria_novo_vetor((uint32_t)(total) * (uint32_t)sizeof *(lista), 0, 0); \
        memcpy(nova, (lista), (total) * sizeof *(lista)); \
        if (lista) uvria_apaga_vetor(lista); \
        (lista) = nova; \
    } \
} while (0)

static inline void aperta_listas(uvria_ModeloInteiro_3 *m)
{
    bool sem_malhas = true, sem_matrizes = true, sem_ossos = true, sem_nomes = true;
    for (int32_t i = 0; i < m->total; i++) {
        if (m->malhas) sem_malhas &= m->malhas[i] == NULL;
        if (m->matrizes) sem_matrizes &= m->matrizes[i] == NULL;
        if (m->nomes_ossos) sem_ossos &= m->nomes_ossos[i] == NULL;
        if (m->nomes_malhas) sem_nomes &= m->nomes_malhas[i] == NULL;
    }
    UVRIA_APERTA(m->malhas, m->total, sem_malhas);
    UVRIA_APERTA(m->matrizes, m->total, sem_matrizes);
    UVRIA_APERTA(m->nomes_ossos, m->total, sem_ossos);
    UVRIA_APERTA(m->nomes_malhas, m->total, sem_nomes);
}

/* Posição (3), rotação (4) e escala (3) dos ajudantes passam para um bloco só. */
static inline void junta_ajudantes(uvria_ModeloInteiro_3 *m)
{
    static const uint8_t floats[3] = {3, 4, 3};
    m->itens_bloco_b = 0;
    for (int32_t i = 0; i < m->n_extra_b; i++)
        for (int j = 0; j < 3; j++)
            if (m->extra_b[i].listas[j]) m->itens_bloco_b += (uint32_t)m->extra_b[i].quadros * floats[j];
    if (!m->itens_bloco_b) return;
    uint32_t *vaga = UVRIA_LISTA(m->itens_bloco_b, uint32_t);
    m->bloco_b = vaga;
    for (int32_t i = 0; i < m->n_extra_b; i++) {
        for (int j = 0; j < 3; j++) {
            if (!m->extra_b[i].listas[j]) continue;
            memcpy(vaga, m->extra_b[i].listas[j], (uint32_t)m->extra_b[i].quadros * floats[j] * sizeof *vaga);
            if (m->extra_b[i].listas[j]) uvria_apaga_vetor(m->extra_b[i].listas[j]);
            m->extra_b[i].listas[j] = vaga;
            vaga += m->extra_b[i].quadros * floats[j];
        }
    }
}

static inline int32_t cria_material_vazio(const uvria_DadosModelo_3 *dados)
{
    uvria_MaterialXGM_3 origem = {.tipo = 0x14, .bytes = sizeof origem, .desconhecido_08 = {-1, -1}, .desconhecido_14 = {-1, -1}};
    strncpy(origem.nome, "DummyMaterial", sizeof origem.nome);
    uvria_CXGSMaterial_3 material;
    uvria_CXGSMaterial_cria_de(&material, &origem);
    const int32_t qual = uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL, &material, false, dados);
    uvria_CXGSMaterial_destroi(&material);
    return qual;
}

/* Troca os números de material do arquivo pelos do jogo e solta os materiais que ninguém usou. */
static inline void troca_materiais(uvria_Carga_3 *c)
{
    uint8_t *usado = uvria_novo_vetor(c->lidos >= 0 ? (uint32_t)c->lidos : UINT32_MAX, 0, 0);
    memset(usado, 0, (uint32_t)c->lidos);
    int32_t vazio = -1;
    for (int32_t i = 0; i < c->n_usos; i++) {
        const uint16_t numero = *c->usos[i];
        if (numero != UVRIA_SEM_MATERIAL) {
            usado[numero] = 1;
            *c->usos[i] = c->novos[*c->usos[i]];
            continue;
        }
        if (vazio == -1) vazio = cria_material_vazio(c->dados);
        *c->usos[i] = (uint16_t)vazio;
    }
    for (int32_t i = 0; i < c->lidos; i++)
        if (!usado[i]) uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL, c->novos[i]);
    if (usado) uvria_apaga_vetor(usado);
}

static inline void marca_transparentes(uvria_ModeloInteiro_3 *m)
{
    for (int32_t i = 0; i < m->total; i++) {
        uvria_MalhaModelo_3 *malha = m->malhas ? m->malhas[i] : NULL;
        if (!malha) continue;
        const int32_t n = malha->tiras ? malha->tiras : malha->reserva_0e;
        for (int32_t j = 0; j < n; j++) {
            if (malha->grupos[j] == UVRIA_SEM_MATERIAL) continue;
            if (uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, malha->grupos[j])->opcoes & 4) malha->lista_tiras[j].material |= 1;
        }
    }
}

/* _ZN9CXGSModel9InitModelEP8CXGSFileRK16CXGSMatSetupData15EModelLoadFlags @00380700
 * : a prova daqui sorteia as partes do arquivo e chega a 76% da original. O resto foi conferido com arquivos montados
 * : em ordem válida (câmeras, ajudantes, curvas, luzes, peles, nomes, malhas prontas, materiais): 2.880 casos iguais
 * : nas duas ABIs, todas as instruções vivas. Ali o tamanho pedido ao Reallocate não é comparado (muda no ARM64).
 * : trecho morto: lista que não existe e mesmo assim tem alguma vaga usada.
 * Só LoadModel é bool. Os cabeçalhos e LoadAnimBlock devolvem contagem ou -1 (cmn r0, #1).
*/
bool uvria_CXGSModel_InitModel(uvria_ModeloInteiro_3 *este, uvria_CXGSFile *arquivo, const uvria_DadosModelo_3 *dados, uint32_t marcas)
{
    const struct { uvria_Lista1_3 a; uvria_Lista2_3 b; uvria_PesosMalha_3 c; uvria_Pesos2_3 d; } *listas_da_prova = NULL;
    (void)listas_da_prova;
    uvria_Carga_3 c;
    c.modelo = este;
    c.arquivo = arquivo;
    c.dados = dados;
    c.marcas = marcas;
    c.n_usos = 0;
    c.usos = NULL;
    c.novos = NULL;
    c.n_novos = c.lidos = c.blocos_anim = 0;
    c.anima = false;
    poe_padrao(este, marcas);
    const int32_t erro = abre(&c);
    if (erro) {
        este->estado = (uint32_t)erro;
        return false;
    }
    c.malhas_restantes = c.cabecalho.n_malhas;
    while (le(arquivo, &c.parte, sizeof c.parte)) {
        const int32_t r = le_parte(&c);
        if (r > 0) este->estado = (uint32_t)r;
        if (r != UVRIA_SEGUE) break;
    }
    fecha_medidas(&c);
    if (este->estado) {
        if (c.novos) uvria_apaga_vetor(c.novos);
        if (c.usos) uvria_CXGSMem_Free_Internal(c.usos, 0);
        return false;
    }
    aperta_listas(este);
    junta_ajudantes(este);
    troca_materiais(&c);
    if (!(marcas & UVRIA_SEM_RECURSOS)) uvria_CXGSModel_LoadMaterialResources(este, dados);
    marca_transparentes(este);
    if (c.novos) uvria_apaga_vetor(c.novos);
    if (c.usos) uvria_CXGSMem_Free_Internal(c.usos, 0);
    if (!(marcas & UVRIA_SEM_MONTAR)) uvria_CXGSModel_BuildRenderData(este, marcas, dados);
    if (c.leitor.erro) este->estado = (uint32_t)c.leitor.erro;
    este->dono = true;
    return true;
}
