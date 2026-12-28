/* Modelo: poses dos ossos a partir da animação, com e sem pele. */
#include "uvria_CXGSModel_inteiro_3.h"
UVRIA_JOGO(_ZNK9CXGSModel11GetNumBonesEi) extern uint16_t uvria_CXGSModel_GetNumBones(const uvria_ModeloInteiro_3 *este, int32_t malha);
UVRIA_JOGO(_Z31XGSGenerateKeyFrameMatrixSimpleP16TXGSAnimKeyFrameP19TXGSAnimKeySampleTMS2_f) extern void uvria_XGSGenerateKeyFrameMatrixSimple(uvria_OssoAnim_3 *osso, const uvria_AmostraAnim_3 *a, const uvria_AmostraAnim_3 *b, float fracao);
UVRIA_JOGO(_Z31XGSGenerateKeyFrameMatrixSimpleR12CXGSMatrix32P19TXGSAnimKeySampleTMS2_f) extern void uvria_XGSGenerateKeyFrameMatrixSimple_matriz(uvria_CXGSMatrix32 *matriz, const uvria_AmostraAnim_3 *a, const uvria_AmostraAnim_3 *b, float fracao);
UVRIA_JOGO(_Z25XGSGenerateKeyFrameMatrixP16TXGSAnimKeyFrameS0_i) extern void uvria_XGSGenerateKeyFrameMatrix_amostra(uvria_OssoAnim_3 *destino, const uvria_OssoAnim_3 *osso, int32_t quadro);
UVRIA_JOGO(_Z25XGSGenerateKeyFrameMatrixR12CXGSMatrix32P16TXGSAnimKeyFramei) extern void uvria_XGSGenerateKeyFrameMatrix_matriz(uvria_CXGSMatrix32 *saida, const uvria_OssoAnim_3 *osso, int32_t quadro);
UVRIA_JOGO(_Z19XGSResolveHierarchyP12CXGSMatrix32P19TXGSHierarchyHeader) extern void uvria_XGSResolveHierarchy(uvria_CXGSMatrix32 *matrizes, uvria_HierarquiaAnim_3 *hierarquia);
UVRIA_JOGO(_Z20XGSResolveHierarchy2P12CXGSMatrix32P19TXGSHierarchyHeader) extern void uvria_XGSResolveHierarchy2(uvria_CXGSMatrix32 *matrizes, uvria_HierarquiaAnim_3 *hierarquia);

static inline const uvria_CXGSMatrix32 *matrizes_de(const uvria_AnimModelo_3 *a) { return (const uvria_CXGSMatrix32 *)a->lista; }
static inline const uvria_AmostraAnim_3 *amostras_de(const uvria_AnimModelo_3 *a) { return (const uvria_AmostraAnim_3 *)a->lista; }
static inline const uvria_OssoAnim_3 *ossos_de(const uvria_AnimModelo_3 *a) { return (const uvria_OssoAnim_3 *)a->lista; }

/* Modelos de outro sistema de eixos: ou inverte o X, ou troca Y com Z. */
static inline void troca_eixos(uvria_CXGSMatrix32 *matriz, bool inverte_x, int linhas)
{
    for (int i = 0; i < linhas; i++) {
        float *linha = matriz->m[i];
        if (inverte_x) {
            linha[0] = -linha[0];
            continue;
        }
        const float y = linha[1];
        linha[1] = linha[2];
        linha[2] = y;
    }
}

static inline void copia_amostra(uvria_OssoAnim_3 *osso, const uvria_AmostraAnim_3 *a)
{
    osso->amostra->escala = a->escala;
    osso->amostra->rotacao = a->rotacao;
    osso->amostra->posicao = a->posicao;
}

/* _ZN9CXGSModel34GenerateAnimationData_HierarchicalEiifiPP14TXGSAnimHeader @0037975c
 * : o trecho morto é o caminho "fração zero", que o compilador deixou atrás de uma condição sempre verdadeira.
*/
void uvria_CXGSModel_GenerateAnimationData_Hierarchical(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t ciclo, float fracao, int32_t quadro, uvria_CabecalhoAnim_3 **cabecalhos)
{
    const uvria_AnimModelo_3 *a = este->animacoes[qual];
    if (a->tipo == UVRIA_ANIM_OSSO_UNICO) {
        if (cabecalhos) {
            uvria_XGSGenerateKeyFrameMatrix_amostra(cabecalhos[qual]->lista, ossos_de(a), quadro);
            return;
        }
        uvria_XGSGenerateKeyFrameMatrix_matriz(este->matrizes[qual], ossos_de(a), quadro);
        troca_eixos(este->matrizes[qual], este->espelha == 1, 3);
    } else if (a->tipo == UVRIA_ANIM_AMOSTRAS) {
        const uvria_AmostraAnim_3 *amostra = &amostras_de(a)[ciclo];
        if (cabecalhos) {
            uvria_XGSGenerateKeyFrameMatrixSimple(cabecalhos[qual]->lista, amostra, amostra + 1, fracao);
            return;
        }
        uvria_XGSGenerateKeyFrameMatrixSimple_matriz(este->matrizes[qual], amostra, amostra + 1, fracao);
        troca_eixos(este->matrizes[qual], este->espelha == 1, 4);
    } else if (a->tipo == UVRIA_ANIM_MATRIZES) {
        *este->matrizes[qual] = matrizes_de(a)[quadro];
    } else {
        return;
    }
    if (este->aviso_osso) este->aviso_osso(este->matrizes[qual], NULL, 0, este->ctx_aviso);
}

static inline void avisa_osso(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t osso)
{
    const uvria_Nome_3 *nomes = este->nomes_ossos[qual];
    este->aviso_osso(&este->matrizes[qual][osso], nomes ? &nomes[osso] : NULL, osso, este->ctx_aviso);
}
static inline void avisa_todos(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t n)
{
    if (!este->aviso_osso) return;
    for (int32_t i = 0; i < n; i++) avisa_osso(este, qual, i);
}

/* Cada osso tem a própria lista de chaves: o quadro diz qual delas vale. */
static inline void anima_por_chaves(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t quadro, uvria_CabecalhoAnim_3 **cabecalhos)
{
    const uvria_AnimModelo_3 *a = este->animacoes[0];
    const int32_t n = a->ossos;
    if (n <= 0) return;
    const uvria_OssoAnim_3 *osso = ossos_de(a);
    uvria_OssoAnim_3 *destino = cabecalhos ? cabecalhos[qual]->lista : NULL;
    uvria_CXGSMatrix32 *matriz = cabecalhos ? NULL : este->matrizes[qual];
    for (int32_t i = 0; i < n; i++, osso++) {
        const uvria_AmostraAnim_3 *amostra = &osso->amostra[((const uint16_t *)osso->indices[3])[quadro]];
        if (osso->chaves[3] == 1) {
            if (destino) copia_amostra(&destino[i], amostra);
            else uvria_XGSGenerateKeyFrameMatrixSimple_matriz(&matriz[i], amostra, NULL, 0);
            continue;
        }
        float por_quadro;
        memcpy(&por_quadro, &amostra[1].cabecalho[0], sizeof por_quadro);
        const float fracao = por_quadro * (float)(int32_t)((uint32_t)quadro - amostra->cabecalho[1]);
        if (destino) uvria_XGSGenerateKeyFrameMatrixSimple(&destino[i], amostra, amostra + 1, fracao);
        else uvria_XGSGenerateKeyFrameMatrixSimple_matriz(&matriz[i], amostra, amostra + 1, fracao);
    }
}

/* Uma amostra por osso em cada ciclo. */
static inline void anima_por_amostras(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t ciclo, float fracao, uvria_CabecalhoAnim_3 **cabecalhos, int32_t n, bool troca)
{
    const bool entre_dois = fracao > 9.99999975e-06f;
    for (int32_t i = 0; i < n; i++) {
        const uvria_AmostraAnim_3 *a = &amostras_de(este->animacoes[0])[n * ciclo + i];
        const uvria_AmostraAnim_3 *b = entre_dois ? &amostras_de(este->animacoes[0])[n * (ciclo + 1) + i] : NULL;
        if (!cabecalhos) uvria_XGSGenerateKeyFrameMatrixSimple_matriz(&este->matrizes[qual][i], a, b, entre_dois ? fracao : 0);
        else if (entre_dois) uvria_XGSGenerateKeyFrameMatrixSimple(&cabecalhos[qual]->lista[i], a, b, fracao);
        else copia_amostra(&cabecalhos[qual]->lista[i], a);
        if (!troca) continue;
        if (este->aviso_osso) avisa_osso(este, qual, i);
        troca_eixos(&este->matrizes[qual][i], este->espelha == 1, 4);
    }
}

/* _ZN9CXGSModel30GenerateAnimationData_PhysiqueEiifiPP14TXGSAnimHeader @00378f90
*/
void uvria_CXGSModel_GenerateAnimationData_Physique(uvria_ModeloInteiro_3 *este, int32_t qual, int32_t ciclo, float fracao, int32_t quadro, uvria_CabecalhoAnim_3 **cabecalhos)
{
    const int32_t n = uvria_CXGSModel_GetNumBones(este, qual);
    const uint32_t tipo = este->animacoes[0]->tipo;
    bool pronta = cabecalhos != NULL;
    switch (tipo) {
    case UVRIA_ANIM_MATRIZES:
        memcpy(este->matrizes[qual], &matrizes_de(este->animacoes[0])[n * quadro], (uint32_t)n * sizeof(uvria_CXGSMatrix32));
        return;
    case UVRIA_ANIM_OSSOS:
        anima_por_chaves(este, qual, quadro, cabecalhos);
        break;
    case UVRIA_ANIM_AMOSTRAS:       /* cada osso já vem na posição final do modelo */
        anima_por_amostras(este, qual, ciclo, fracao, cabecalhos, n, !cabecalhos);
        pronta = true;
        break;
    case UVRIA_ANIM_HIERARQUIA:
        anima_por_amostras(este, qual, ciclo, fracao, cabecalhos, n, false);
        break;
    default:
        return;
    }
    if (pronta) return;
    avisa_todos(este, qual, n);
    if (tipo == UVRIA_ANIM_HIERARQUIA && este->espelha == 1) uvria_XGSResolveHierarchy2(este->matrizes[qual], este->hierarquias[0]);
    else uvria_XGSResolveHierarchy(este->matrizes[qual], este->hierarquias[0]);
}
