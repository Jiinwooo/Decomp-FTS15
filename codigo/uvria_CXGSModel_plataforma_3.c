/* Modelo: malha que já vem pronta para a placa de vídeo. */
#include "uvria_CXGSModel_inteiro_3.h"
typedef struct { uint16_t desconhecido_08, plataforma; float raio; uint32_t marcas; float menor[3], maior[3]; } uvria_DadosPlataforma_3;
typedef struct { uvria_Parte_3 parte; uvria_DadosPlataforma_3 dados; } uvria_ModeloPlataforma_3;
/* O resto do cabeçalho no arquivo. Os deslocamentos contam do começo da malha. */
typedef struct {
    int32_t bytes_vertices, bytes_indices;
    uint32_t descritor;
    int32_t n_grupos;
    uint32_t grupos;
    uint16_t passo;
    uint8_t tem_matriz, desconhecido_43;
    uint32_t reservas[2];
    float matriz[16], constantes[4];
    uint32_t vertices;
} uvria_ArqMalha_3;
typedef struct { uint16_t transparente, material; int32_t desenhos; uint32_t lista; } uvria_ArqGrupo_3;
UVRIA_TAMANHO_FIXO(uvria_ModeloPlataforma_3, 0x2c);
UVRIA_TAMANHO_FIXO(uvria_ArqMalha_3, 0x74);
UVRIA_TAMANHO_FIXO(uvria_ArqGrupo_3, 12);
enum { UVRIA_ARQ_CABECALHO = 0xa0, UVRIA_64 = sizeof(void *) == 8 };
/* A malha inteira: cabeçalho, grupos e o que veio do arquivo. Nas de 64 bits os grupos do arquivo ficam para trás,
 * porque o ponteiro deles não cabe no lugar do deslocamento. */
typedef struct {
    uvria_MalhaDesenho_3 malha;
    uvria_GrupoPlaca_3 grupos[2];
    uint8_t bruto[24 * UVRIA_64];
    uint32_t descritor[5];
    uvria_TrechoIndices_3 trechos[6];
} uvria_MalhaInteira_3;
typedef struct uvria_ArquivoMapeado_3 uvria_ArquivoMapeado_3;
typedef struct {
    void *destrutores[2];
    int64_t (*Read)(uvria_ArquivoMapeado_3 *, void *destino, int64_t bytes);
    void *Write, *posicao;
    int64_t (*buscar)(uvria_ArquivoMapeado_3 *, int64_t, int);
    void *outras[7];
    uint8_t *(*posicao_mapeada)(uvria_ArquivoMapeado_3 *);
} uvria_ArquivoMapeado_vt_3;
UVRIA_LAYOUT32(uvria_ArquivoMapeado_vt_3, posicao_mapeada, 0x34);
struct uvria_ArquivoMapeado_3 { const uvria_ArquivoMapeado_vt_3 *vt; };
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern uint16_t **uvria_CXGSMem_Reallocate_Internal(uint16_t **memoria, int32_t heap, uint32_t bytes);
UVRIA_JOGO(glGenBuffers) extern void uvria_glGenBuffers(int32_t quantos, uint32_t *nomes);
UVRIA_JOGO(glBindBuffer) extern void uvria_glBindBuffer(uint32_t alvo, uint32_t nome);
UVRIA_JOGO(glBufferData) extern void uvria_glBufferData(uint32_t alvo, intptr_t bytes, const void *dados, uint32_t uso);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);

static inline void *lugar(uvria_MalhaDesenho_3 *malha, uint32_t desloca, uint32_t folga)
{
    return desloca ? (uint8_t *)malha + folga + desloca : NULL;
}

static inline void manda_para_placa(uint32_t alvo, uint32_t nome, const uint8_t *dados, int32_t bytes)
{
    enum { UVRIA_GL_FIXO = 0x88e4 };
    uvria_glBindBuffer(alvo, nome);
    uvria_glBufferData(alvo, bytes, dados, UVRIA_GL_FIXO);
    uvria_glBindBuffer(alvo, 0);
}

/* Troca os deslocamentos por ponteiros e avisa onde está o número de material de cada grupo. */
static inline void liga_grupos(uvria_MalhaDesenho_3 *malha, uint32_t folga, uint16_t ***usos, int32_t *n_usos)
{
    const int32_t n = malha->n_grupos;
    *usos = uvria_CXGSMem_Reallocate_Internal(*usos, 0, (uint32_t)(*n_usos + n) * (uint32_t)sizeof **usos);
    const uvria_ArqGrupo_3 *lidos = (const uvria_ArqGrupo_3 *)malha->grupos;
    if (UVRIA_64) malha->grupos = lugar(malha, sizeof *malha, 0);
    for (int32_t i = n - 1; i >= 0; i--) {
        const uvria_ArqGrupo_3 lido = lidos[i];
        uvria_GrupoPlaca_3 *g = &malha->grupos[i];
        (*usos)[(*n_usos)++] = &g->material;
        *g = (uvria_GrupoPlaca_3){lido.transparente, lido.material, lido.desenhos, lugar(malha, lido.lista, folga)};
    }
}

/* _ZN9CXGSModel17LoadPlatformModelEP8CXGSFileP17TXGSPlatformModeliRPPtRi @0038adc8
 * : devolve 0, 4 (malha de outra plataforma) ou 11 (erro de leitura).
 * : defeito da original: quando a última leitura falha, a lista de malhas continua apontando para a que foi apagada.
 * : o endereço de destino da leitura não é comparado: no ARM64 ele é outro.
 * : a prova daqui lê tudo sem falhas. As falhas da 1a, 2a e 3a leitura e malhas de 0 a 3 grupos foram conferidas à parte:
 * : 1.920 casos iguais nas duas ABIs. Só fica de fora o desvio de quando o new[] devolve nulo, que no jogo não devolve.
*/
int32_t uvria_CXGSModel_LoadPlatformModel(uvria_ModeloInteiro_3 *este, uvria_ArquivoMapeado_3 *arquivo, const uvria_ModeloPlataforma_3 *plataforma, int32_t qual, uint16_t ***usos, int32_t *n_usos)
{
    enum { UVRIA_OUTRA_PLATAFORMA = 4, UVRIA_ERRO_LEITURA = 11, UVRIA_GL_VERTICES = 0x8892, UVRIA_GL_INDICES = 0x8893 };
    const uvria_MalhaInteira_3 *malha_da_prova = NULL;
    (void)malha_da_prova;
    if (plataforma->dados.plataforma) return UVRIA_OUTRA_PLATAFORMA;
    uvria_ArqMalha_3 a;
    if (arquivo->vt->Read(arquivo, &a, sizeof a) != sizeof a) return UVRIA_ERRO_LEITURA;
    const int32_t bytes = plataforma->parte.bytes - a.bytes_vertices - a.bytes_indices;
    const uint32_t resto = (uint32_t)bytes - UVRIA_ARQ_CABECALHO;
    const uint32_t cresce = UVRIA_64 ? (uint32_t)sizeof(uvria_MalhaDesenho_3) - UVRIA_ARQ_CABECALHO + (uint32_t)a.n_grupos * (uint32_t)sizeof(uvria_GrupoPlaca_3) : 0;
    const uint32_t alinha = (uint32_t)sizeof(void *) - 1;
    uvria_MalhaDesenho_3 *malha = uvria_novo_vetor(bytes < 0 ? UINT32_MAX : UVRIA_64 ? ((uint32_t)bytes + cresce + alinha) & ~alinha : (uint32_t)bytes, 0, 0x10);
    memcpy(malha, plataforma, sizeof *plataforma);
    malha->bytes_vertices = a.bytes_vertices;
    malha->bytes_indices = a.bytes_indices;
    malha->n_grupos = a.n_grupos;
    malha->passo = a.passo;
    malha->tem_matriz = a.tem_matriz;
    malha->desconhecido_43 = a.desconhecido_43;
    memcpy(malha->reservas, a.reservas, sizeof a.reservas);
    memcpy(&malha->matriz, a.matriz, sizeof a.matriz);
    memcpy(malha->constantes, a.constantes, sizeof a.constantes);
    malha->vertices = (void *)(uintptr_t)a.vertices;
    malha->descritor = (void *)(uintptr_t)a.descritor;
    malha->grupos = (uvria_GrupoPlaca_3 *)(uintptr_t)a.grupos;
    if (arquivo->vt->Read(arquivo, (uint8_t *)malha + UVRIA_ARQ_CABECALHO + cresce, resto) != resto) {
        if (malha) uvria_apaga_vetor(malha);
        return UVRIA_ERRO_LEITURA;
    }
    este->placa[qual] = malha;
    malha->descritor = lugar(malha, a.descritor, cresce);
    malha->grupos = lugar(malha, a.grupos, cresce);
    liga_grupos(malha, cresce, usos, n_usos);

    uint8_t *mapeado = arquivo->vt->posicao_mapeada(arquivo), *dados = mapeado;
    if (!mapeado) {
        const int32_t total = malha->bytes_vertices + malha->bytes_indices;
        dados = uvria_novo_vetor(total < 0 ? UINT32_MAX : (uint32_t)total, 0, 0);
        if (arquivo->vt->Read(arquivo, dados, malha->bytes_indices + malha->bytes_vertices) != malha->bytes_vertices + malha->bytes_indices) {
            if (dados) uvria_apaga_vetor(dados);
            uvria_apaga_vetor(malha);
            return UVRIA_ERRO_LEITURA;
        }
    }
    uvria_glGenBuffers(2, malha->reservas);
    manda_para_placa(UVRIA_GL_VERTICES, malha->reservas[0], dados, malha->bytes_vertices);
    manda_para_placa(UVRIA_GL_INDICES, malha->reservas[1], dados + malha->bytes_vertices, malha->bytes_indices);
    if (mapeado) arquivo->vt->buscar(arquivo, malha->bytes_indices + malha->bytes_vertices, 1);
    else if (dados) uvria_apaga_vetor(dados);
    uvria_glFlush();
    return 0;
}
