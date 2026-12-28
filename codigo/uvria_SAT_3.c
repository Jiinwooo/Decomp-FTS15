/* Carga da animação esquelética e amostra de um instante. */
#include "uvria_SAT.h"
#pragma STDC FP_CONTRACT OFF
/* Cabeçalho como está no arquivo: ARQUIVO-32, os dois ponteiros ocupam 4 bytes cada e são refeitos na carga. */
typedef struct { uvria_DescritorSAT dados; uint32_t lugar_posicoes, lugar_chaves; } uvria_CabecalhoSAT_3;
UVRIA_TAMANHO_FIXO(uvria_CabecalhoSAT_3, 0x60);
typedef struct uvria_ArquivoSAT_3 uvria_ArquivoSAT_3;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_ArquivoSAT_3 *este);
    int64_t (*Read)(uvria_ArquivoSAT_3 *este, uvria_CabecalhoSAT_3 *destino, int64_t bytes);
} uvria_VtArquivoSAT_3;
struct uvria_ArquivoSAT_3 { const uvria_VtArquivoSAT_3 *vt; };
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoSAT_3 *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
/* bloco único: cabeçalho, chaves e posições */
typedef struct { uvria_AnimSAT anim; int16_t conteudo[4096]; } uvria_BlocoSAT_3;
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern uvria_BlocoSAT_3 *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo);

/* _Z17SAT_LoadAnimationPKcRi @00178ff0
 * O tamanho informado é o do arquivo; no ARM64 a memória pedida tem mais 8 bytes, por causa dos dois ponteiros (por isso o ignora).
 * : defeito da original: não confere se leu o cabeçalho inteiro nem se a memória veio.
*/
uvria_AnimSAT *uvria_SAT_LoadAnimation(const char *nome, int32_t *tamanho)
{
    uvria_ArquivoSAT_3 *arquivo = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!arquivo) return NULL;
    uvria_CabecalhoSAT_3 cab;
    arquivo->vt->Read(arquivo, &cab, sizeof cab);
    int32_t chaves = cab.dados.quadros * cab.dados.chaves_por_quadro;
    int32_t bytes_chaves = chaves * (int32_t)sizeof(uvria_ChaveSAT);
    int32_t bytes_posicoes = cab.dados.quadros * cab.dados.pos_por_quadro * (int32_t)sizeof(uvria_PosSAT);
    *tamanho = (int32_t)sizeof cab + bytes_chaves + bytes_posicoes;
    uvria_BlocoSAT_3 *bloco = uvria_CXGSMem_Allocate_Internal(0, (uint32_t)(*tamanho + (int32_t)(offsetof(uvria_BlocoSAT_3, conteudo) - sizeof cab)), 0, 0);
    uvria_AnimSAT *anim = &bloco->anim;
    anim->dados = cab.dados;
    anim->chaves = (uvria_ChaveSAT *)(void *)bloco->conteudo;
    arquivo->vt->Read(arquivo, (void *)anim->chaves, bytes_chaves);
    anim->posicoes = (uvria_PosSAT *)(void *)(anim->chaves + chaves);
    arquivo->vt->Read(arquivo, (void *)anim->posicoes, bytes_posicoes);
    arquivo->vt->destroi_e_apaga(arquivo);
    return anim;
}

static int inteiro(float x) { if (x != x) return 0; if (x >= 0x1p31f) return INT32_MAX; if (x <= -0x1p31f) return INT32_MIN; return (int)x; }
static void chave_pura(uvria_AmostraSAT *saida, const int16_t *v)
{
    for (int i = 0; i < 4; ++i) saida->q[i] = (float)v[i] * (1.0f / 16384.0f);
    for (int i = 0; i < 3; ++i) saida->posicao[i] = (float)v[4 + i] * (1.0f / 128.0f);
}
/* FUN_00189388 @00179388 : mistura duas chaves; t = 0 fica na primeira, 1 na segunda
*/
void uvria_SAT_MisturaChaves(uvria_AmostraSAT *saida, const uvria_ChaveSAT *a, const uvria_ChaveSAT *b, float t)
{
    if (t < 0.00001f) { chave_pura(saida, a->v); return; }
    if (t > 0.99999f) { chave_pura(saida, b->v); return; }
    uvria_AmostraSAT x, y;
    chave_pura(&x, a->v);
    chave_pura(&y, b->v);
    float d = x.q[0] * y.q[0] + x.q[1] * y.q[1] + x.q[2] * y.q[2] + x.q[3] * y.q[3];
    float pa = 1.0f - t, pb = t;
    double sinal = 1.0;
    if (d < 0.0f) { d = -d; pb = -t; sinal = -1.0; }
    if (d < 0.99f) {
        float angulo = acosf(d), seno = sinf(angulo);
        pa = sinf(pa * angulo) / seno;
        pb = (float)(sinal * sin((double)(angulo * t)) / (double)seno);
    }
    for (int i = 0; i < 4; ++i) saida->q[i] = y.q[i] * pb + x.q[i] * pa;
    int32_t f = inteiro(t * 1024.0f);
    for (int i = 0; i < 3; ++i) {
        int32_t de = a->v[4 + i];
        saida->posicao[i] = (float)(de + (int32_t)((uint32_t)(b->v[4 + i] - de) * (uint32_t)f) / 1024) * (1.0f / 128.0f);
    }
}

/* _Z17SAT_CreateSamplesP15TSATFrameSampleP12TSATAnim_TSXf @00179938
*/
void uvria_SAT_CreateSamples(uvria_AmostraSAT *amostras, const uvria_AnimSAT *anim, float tempo)
{
    float passo = (float)anim->dados.passo / 30.0f;
    int32_t bruto = inteiro(tempo / passo);
    int32_t quadro = bruto < 0 ? 0 : bruto;
    if (quadro >= anim->dados.quadros) quadro = anim->dados.quadros - 1;
    float t = (tempo - passo * (float)bruto) / passo;
    int32_t chave = 0;
    for (int32_t osso = 0; osso < anim->dados.ossos; ++osso) {
        if (anim->dados.usar[osso] < 0) continue;
        int32_t n = anim->dados.chaves_por_quadro;
        uvria_SAT_MisturaChaves(&amostras[osso], &anim->chaves[quadro * n + chave], &anim->chaves[(quadro + 1) * n + chave], t);
        ++chave;
    }
}
