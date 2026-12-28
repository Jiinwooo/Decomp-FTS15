/* Monta na placa de vídeo os vértices e os índices de uma malha do modelo. */
#include "uvria_CXGSModel_3.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(glGenBuffers) extern void uvria_glGenBuffers(int32_t quantos, uint32_t *nomes);
UVRIA_JOGO(glBindBuffer) extern void uvria_glBindBuffer(uint32_t alvo, uint32_t nome);
UVRIA_JOGO(glBufferData) extern void uvria_glBufferData(uint32_t alvo, long bytes, const void *dados, uint32_t uso);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);
UVRIA_JOGO(_Z23XGSGetDescriptorFromFVFP20TXGSVertexDescriptorjjbb) extern void uvria_XGSGetDescriptorFromFVF(void *, unsigned, unsigned, bool, bool);
enum { UVRIA_ALVO_VERTICES = 0x8892, UVRIA_ALVO_INDICES = 0x8893, UVRIA_USO_FIXO = 0x88e4, UVRIA_DESCRITOR = 20 };

static uint8_t *poe(uint8_t *onde, const void *dado, uint32_t bytes)
{
    memcpy(onde, dado, bytes);
    return onde + bytes;
}
static void escreve_vertices(uint8_t *onde, const uvria_MalhaModelo_3 *m, uint32_t formato)
{                                   /* o que falta no modelo entra com o valor neutro */
    static const uvria_CXGSVector32 ZERO = {0, 0, 0}, CIMA = {0, 1.0f, 0}, LADO = {1.0f, 0, 0};
    static const uint32_t BRANCO = 0xffffffffu;
    const uvria_PontoTextura_3 *segunda = m->textura && m->camadas_textura > 1 ? m->textura + m->vertices : 0;
    for (int32_t i = 0; i < m->vertices; i++) {
        if ((formato & 0xf) == 1) onde = poe(onde, m->posicoes ? &m->posicoes[i] : &ZERO, 12);
        if ((formato & 0xf000) == 0x1000) onde = poe(onde, m->normais ? &m->normais[i] : &CIMA, 12);
        if ((formato & 0xf0) == 0x10) onde = poe(onde, m->cores ? &m->cores[i] : &BRANCO, 4);
        if ((formato & 0xf00) == 0x100) onde = poe(onde, m->textura ? (const void *)&m->textura[i] : &ZERO, 8);
        if ((formato & 0xf000000) == 0x2000000) onde = poe(onde, segunda ? (const void *)&segunda[i] : &ZERO, 8);
        if ((formato & 0xf00000) == 0x100000) onde = poe(onde, m->tangentes ? &m->tangentes[i] : &LADO, 12);
    }
}
static void manda(uint32_t alvo, uint32_t *nome, int32_t bytes, void *dados)
{
    uvria_glGenBuffers(1, nome);
    uvria_glBindBuffer(alvo, *nome);
    uvria_glBufferData(alvo, bytes, dados, UVRIA_USO_FIXO);
    uvria_glBindBuffer(alvo, 0);
    if (dados) uvria_apaga_vetor(dados);
}
static int32_t conta_trechos(uvria_MalhaPlaca_3 *placa, const uvria_MalhaModelo_3 *m, int32_t *trechos)
{
    int32_t indices = 0;
    *trechos = 0;
    for (int32_t i = 0; i < placa->partes; i++) {
        const uvria_TiraMalha_3 *t = &m->lista_tiras[i];
        uvria_ParteMalha_3 *p = &placa->lista_partes[i];
        p->material = t->material;
        p->grupo = m->grupos[i];
        p->trechos = (t->quantos != 0) + (t->triangulos != 0);
        *trechos += p->trechos;
        indices += t->quantos + t->triangulos * 3;
    }
    return indices;
}
static uvria_TrechoIndices_3 *copia_trecho(uvria_TrechoIndices_3 *trecho, uint32_t forma, uint16_t *indices, int32_t *inicio, const uint16_t *de, uint32_t quantos)
{
    if (!quantos) return trecho;
    *trecho = (uvria_TrechoIndices_3){forma, quantos, (uint32_t)*inicio * 2};
    for (uint32_t i = 0; i < quantos; i++) indices[*inicio + i] = de[i];
    *inicio += quantos;
    return trecho + 1;
}

/* _Z28PlatformMesh_CreateFromModelP9CXGSModeliP16CXGSPlatformMeshjj @00388854
*/
void uvria_PlatformMesh_CreateFromModel(const uvria_ModeloDesenho_3 *modelo, int32_t qual, uvria_MalhaPlaca_3 *placa, uint32_t formato, uint32_t passo)
{
    memset(placa, 0, sizeof *placa);
    const uvria_MalhaModelo_3 *m = modelo->malhas[qual];
    placa->marcas = m->marcas;
    placa->raio = m->raio;
    memcpy(placa->caixa, m->caixa, sizeof placa->caixa);
    placa->bytes_vertices = m->vertices * passo;
    placa->passo = passo;
    uint8_t *vertices = uvria_novo_vetor(placa->bytes_vertices < 0 ? UINT32_MAX : placa->bytes_vertices, 0, 0);
    escreve_vertices(vertices, m, formato);
    bool na_memoria = (modelo->marcas & 8) != 0;
    if (na_memoria) placa->vertices = vertices;
    else manda(UVRIA_ALVO_VERTICES, &placa->reserva_vertices, placa->bytes_vertices, vertices);

    int32_t trechos;
    placa->partes = m->tiras;
    placa->lista_partes = uvria_novo_vetor(placa->partes * sizeof *placa->lista_partes, 0, 0);
    int32_t total = conta_trechos(placa, m, &trechos), inicio = 0;
    uvria_TrechoIndices_3 *trecho = uvria_novo_vetor(trechos * sizeof *trecho, 0, 0);
    placa->bytes_indices = total * 2;
    uint16_t *indices = uvria_novo_vetor(total * 2, 0, 0);
    const uint16_t *soltos = m->triangulos;
    for (int32_t i = 0; i < placa->partes; i++) {
        placa->lista_partes[i].lista = trecho;
        const uvria_TiraMalha_3 *t = &m->lista_tiras[i];
        uint32_t quantos_soltos = t->triangulos * 3;
        trecho = copia_trecho(trecho, 5, indices, &inicio, t->indices, t->quantos);
        trecho = copia_trecho(trecho, 4, indices, &inicio, soltos, quantos_soltos);
        soltos += quantos_soltos;
    }
    manda(UVRIA_ALVO_INDICES, &placa->reserva_indices, placa->bytes_indices, indices);
    placa->descritor = uvria_novo_vetor(7 * UVRIA_DESCRITOR, 0, 0);
    uvria_XGSGetDescriptorFromFVF(placa->descritor, 7, formato, na_memoria, false);
    uvria_glFlush();
}
