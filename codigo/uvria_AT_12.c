/* Refaz as normais de um modelo com ossos: põe a malha na pose, calcula e volta. */
#include "uvria_Modelo_12.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z20NormalMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_NormalMatrixMultiply(uvria_CXGSVector32 *destino, const uvria_CXGSVector32 *normal, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN9CXGSModel21GenerateAnimationDataEfPP14TXGSAnimHeader) extern void uvria_CXGSModel_GenerateAnimationData(uvria_Modelo_12 *este, float quadro, void **cabecalhos);
UVRIA_JOGO(_Z13GenerateNormsP9TXGSModelP12CXGSVector32i) extern void uvria_GenerateNorms(uvria_Malha_12 *malha, const uvria_CXGSVector32 *posicoes, int parte);

/* Os vértices vêm em ordem de osso; a lista diz quantos são de cada um. */
typedef struct { const uvria_OssosMalha_12 *malha; int osso, usados; } uvria_CursorOsso_12;

static int osso_do_proximo(uvria_CursorOsso_12 *cursor)
{
    const uint16_t *quantos = cursor->malha->vertices_por_osso;
    if (quantos && cursor->usados == quantos[cursor->osso])
        do {
            if (cursor->osso + 1 >= cursor->malha->ossos) break;
            ++cursor->osso;
            cursor->usados = 0;
        } while (quantos[cursor->osso] == 0);
    ++cursor->usados;
    return cursor->osso;
}

/* _Z18AT_GenerateNormalsP9CXGSModel @00185110 : guarda: mais vértices que os da lista de ossos e memória que não veio
*/
void uvria_AT_GenerateNormals(uvria_Modelo_12 *modelo)
{
    if (!modelo->animacao || !modelo->matrizes) return;
    uvria_CXGSModel_GenerateAnimationData(modelo, 0.f, 0);
    for (int i = 0; i < modelo->malhas; ++i) {
        uvria_CXGSVector32 *na_pose = uvria_novo_vetor(modelo->lista_malhas[i]->vertices * 12u, 0, 32);
        uvria_CursorOsso_12 cursor = {&modelo->ossos[i], 0, 0};
        const uvria_Malha_12 *malha = modelo->lista_malhas[i];
        const uvria_CXGSMatrix32 *matrizes = *modelo->matrizes;
        for (int j = 0; j < malha->vertices && na_pose; ++j) {
            const uvria_CXGSVector32 ponto = malha->posicoes[j];
            uvria_VectorMatrixMultiply(&na_pose[j], &ponto, &matrizes[osso_do_proximo(&cursor)]);
        }
        uvria_GenerateNorms(modelo->lista_malhas[i], na_pose, -1);
        if (na_pose) uvria_apaga_vetor(na_pose);
    }
    for (int i = 0; i < modelo->ossos->ossos; ++i) (*modelo->matrizes)[i] = uvria_MakeMatrix32Inverse(&(*modelo->matrizes)[i]);
    for (int i = 0; i < modelo->malhas; ++i) {
        uvria_CursorOsso_12 cursor = {&modelo->ossos[i], 0, 0};
        const uvria_Malha_12 *malha = modelo->lista_malhas[i];
        const uvria_CXGSMatrix32 *matrizes = *modelo->matrizes;
        for (int j = 0; j < malha->vertices; ++j) {
            const uvria_CXGSVector32 normal = malha->normais[j];
            uvria_NormalMatrixMultiply(&malha->normais[j], &normal, &matrizes[osso_do_proximo(&cursor)]);
        }
    }
}
