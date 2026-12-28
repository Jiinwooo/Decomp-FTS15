/* Calcula a pose de um osso num quadro da animação: escala, rotação e posição entre duas chaves. */
#include "uvria_pontos.h"
typedef struct { float x, y, z, w; } uvria_Quaternion_3;
typedef struct { uint32_t cabecalho[2]; uvria_CXGSVector32 escala; uvria_Quaternion_3 rotacao; uvria_CXGSVector32 posicao; } uvria_Amostra_3;
typedef struct { float ritmo; int32_t quadro; uvria_CXGSVector32 valor; } uvria_ChaveVetor_3;            /* ritmo: 1 / quadros desde a chave anterior */
typedef struct { float ritmo; int32_t quadro; uvria_Quaternion_3 valor; } uvria_ChaveRotacao_3;
typedef struct {
    const uint16_t *indice_posicao, *indice_rotacao, *indice_escala;    /* quadro -> chave */
    void *reserva;
    int32_t chaves_posicao, chaves_rotacao, chaves_escala, reserva2;
    const uvria_ChaveVetor_3 *posicoes;
    const uvria_ChaveRotacao_3 *rotacoes;
    const uvria_ChaveVetor_3 *escalas;
    uvria_Amostra_3 *amostra;
} uvria_AnimacaoOsso_3;
UVRIA_LAYOUT32(uvria_AnimacaoOsso_3, amostra, 0x2c);
extern float acosf(float);
extern float sinf(float);
UVRIA_JOGO(_Z6SlerpMR12CXGSMatrix32R16CXGSQuaternion32S2_f) extern void uvria_SlerpM(uvria_CXGSMatrix32 *saida, const uvria_Quaternion_3 *a, const uvria_Quaternion_3 *b, float fracao);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x, float y, float z);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b);

static float mistura(float a, float b, float fracao) { return a + fracao * (b - a); }
static uvria_CXGSVector32 vetor_no_quadro(const uvria_ChaveVetor_3 *chave, int32_t total, int32_t quadro)
{
    if (total < 2 || chave->quadro == quadro) return chave->valor;
    float fracao = (float)(quadro - chave->quadro) * chave[1].ritmo;
    return (uvria_CXGSVector32){mistura(chave->valor.x, chave[1].valor.x, fracao), mistura(chave->valor.y, chave[1].valor.y, fracao), mistura(chave->valor.z, chave[1].valor.z, fracao)};
}
static uvria_Quaternion_3 gira(uvria_Quaternion_3 a, uvria_Quaternion_3 b, float fracao)      /* pelo arco curto */
{
    float cosseno = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w, sinal = cosseno < 0 ? -1.0f : 1.0f;
    float peso_a = 1.0f - fracao, peso_b = sinal * fracao;
    cosseno *= sinal;
    if (cosseno < 0.99f) {
        float angulo = acosf(cosseno), seno = sinf(angulo);
        peso_a = sinf(peso_a * angulo) / seno;
        peso_b = sinal * sinf(fracao * angulo) / seno;
    }
    return (uvria_Quaternion_3){b.x * peso_b + a.x * peso_a, b.y * peso_b + a.y * peso_a, b.z * peso_b + a.z * peso_a, b.w * peso_b + a.w * peso_a};
}
static uvria_CXGSMatrix32 matriz_da_rotacao(uvria_Quaternion_3 q)
{
    float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z, xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z, xw = q.x * q.w, yw = q.y * q.w, zw = q.z * q.w;
    return (uvria_CXGSMatrix32){{{1.0f - 2.0f * (yy + zz), 2.0f * (xy - zw), 2.0f * (xz + yw), 0},
                                 {2.0f * (xy + zw), 1.0f - 2.0f * (zz + xx), 2.0f * (yz - xw), 0},
                                 {2.0f * (xz - yw), 2.0f * (yz + xw), 1.0f - 2.0f * (yy + xx), 0},
                                 {0, 0, 0, 1.0f}}};
}

/* _Z25XGSGenerateKeyFrameMatrixP16TXGSAnimKeyFrameS0_i @00377fa8
 * : defeito da original: entre duas chaves, o z da posição anda a partir do y da chave (z + f * (z seguinte - y)).

 *        posicoes=[4] rotacoes=[4] escalas=[4] chaves_posicao=0..4 chaves_rotacao=0..4 chaves_escala=0..4 posicoes.quadro=0..3 rotacoes.quadro=0..3 escalas.quadro=0..3 */
void uvria_XGSGenerateKeyFrameMatrix_amostra(uvria_AnimacaoOsso_3 *destino, const uvria_AnimacaoOsso_3 *osso, int32_t quadro)
{
    destino->amostra->escala = vetor_no_quadro(&osso->escalas[osso->indice_escala[quadro]], osso->chaves_escala, quadro);

    const uvria_ChaveRotacao_3 *giro = &osso->rotacoes[osso->indice_rotacao[quadro]];
    if (osso->chaves_rotacao < 2 || giro->quadro == quadro) destino->amostra->rotacao = giro->valor;
    else destino->amostra->rotacao = gira(giro->valor, giro[1].valor, (float)(quadro - giro->quadro) * giro[1].ritmo);

    const uvria_ChaveVetor_3 *lugar = &osso->posicoes[osso->indice_posicao[quadro]];
    uvria_CXGSVector32 posicao = vetor_no_quadro(lugar, osso->chaves_posicao, quadro);
    if (osso->chaves_posicao >= 2 && lugar->quadro != quadro)
        posicao.z = lugar->valor.z + (float)(quadro - lugar->quadro) * lugar[1].ritmo * (lugar[1].valor.z - lugar->valor.y);
    destino->amostra->posicao = posicao;
}

/* _Z31XGSGenerateKeyFrameMatrixSimpleR12CXGSMatrix32P19TXGSAnimKeySampleTMS2_f @00378250
*/
void uvria_XGSGenerateKeyFrameMatrixSimple_matriz(uvria_CXGSMatrix32 *saida, const uvria_Amostra_3 *a, const uvria_Amostra_3 *b, float fracao)
{
    uvria_CXGSVector32 escala = a->escala, posicao = a->posicao;
    if (fracao != 0) {
        escala = (uvria_CXGSVector32){mistura(escala.x, b->escala.x, fracao), mistura(escala.y, b->escala.y, fracao), mistura(escala.z, b->escala.z, fracao)};
        posicao = (uvria_CXGSVector32){mistura(posicao.x, b->posicao.x, fracao), mistura(posicao.y, b->posicao.y, fracao), mistura(posicao.z, b->posicao.z, fracao)};
    }
    if (fracao > 1e-05f) {
        uvria_Quaternion_3 de = a->rotacao, para = b->rotacao;
        uvria_SlerpM(saida, &de, &para, fracao);
    } else *saida = matriz_da_rotacao(a->rotacao);
    for (int32_t i = 0; i < 3; i++) {
        saida->m[0][i] *= escala.x;
        saida->m[1][i] *= escala.y;
        saida->m[2][i] *= escala.z;
    }
    saida->m[3][0] += posicao.x;
    saida->m[3][1] += posicao.y;
    saida->m[3][2] += posicao.z;
}

/* _Z25XGSGenerateKeyFrameMatrixR12CXGSMatrix32P16TXGSAnimKeyFramei @003779dc

 *        posicoes=[4] rotacoes=[4] escalas=[4] chaves_posicao=0..4 chaves_rotacao=0..4 chaves_escala=0..4 posicoes.quadro=0..3 rotacoes.quadro=0..3 escalas.quadro=0..3 */
void uvria_XGSGenerateKeyFrameMatrix_matriz(uvria_CXGSMatrix32 *saida, const uvria_AnimacaoOsso_3 *osso, int32_t quadro)
{
    uvria_CXGSVector32 escala = vetor_no_quadro(&osso->escalas[osso->indice_escala[quadro]], osso->chaves_escala, quadro);
    *saida = uvria_MakeScaleMatrix32_eixos(escala.x, escala.y, escala.z);

    const uvria_ChaveRotacao_3 *giro = &osso->rotacoes[osso->indice_rotacao[quadro]];
    uvria_CXGSMatrix32 rotacao;
    if (osso->chaves_rotacao < 2 || giro->quadro == quadro) rotacao = matriz_da_rotacao(giro->valor);
    else {
        uvria_Quaternion_3 de = giro->valor, para = giro[1].valor;
        uvria_SlerpM(&rotacao, &de, &para, (float)(quadro - giro->quadro) * giro[1].ritmo);
    }
    uvria_MatrixMultiply32(saida, &rotacao, saida);

    uvria_CXGSVector32 posicao = vetor_no_quadro(&osso->posicoes[osso->indice_posicao[quadro]], osso->chaves_posicao, quadro);
    saida->m[3][0] += posicao.x;
    saida->m[3][1] += posicao.y;
    saida->m[3][2] += posicao.z;
}
