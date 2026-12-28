/* Montagem da árvore de colisão e busca dos triângulos que tocam uma caixa. */
#include "uvria_CXGSKDTree_3.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_EventoKD_3 *lista, size_t quantos, size_t bytes, int (*compara)(const void *, const void *));
UVRIA_JOGO(_ZN10CXGSKDTree8CompressEP15TKDTreeTempNode) extern void uvria_CXGSKDTree_Compress(uvria_CXGSKDTree_3 *este, const uvria_NoKD_3 *raiz);
UVRIA_JOGO(_ZN10CXGSKDTree11AddTriangleEi) extern void uvria_CXGSKDTree_AddTriangle(uvria_CXGSKDTree_3 *este, int indice);
typedef struct { uvria_NoKD_3 nos[2]; uint32_t listas[64]; } uvria_BlocoKD_3;
UVRIA_JOGO(dado_00934250) extern const uvria_FaceKD_3 *uvria_kd_indice;
UVRIA_JOGO(dado_00934254) extern const uvria_VerticeKD_3 *uvria_kd_vertice;
UVRIA_JOGO(dado_00934258) extern const uint32_t *uvria_kd_ids;
UVRIA_JOGO(dado_00934270) extern uvria_BlocoKD_3 *uvria_kd_livre;
UVRIA_JOGO(dado_00934274) extern uvria_BlocoKD_3 *uvria_kd_memoria;
UVRIA_JOGO(dado_00934278) extern uvria_EventoKD_3 *uvria_kd_eventos[3];

/* O triângulo inteiro está de um lado só da caixa. */
static inline bool triangulo_fora(const uvria_TrianguloCasco_3 *t, const uvria_CXGSVector32 *minimo, const uvria_CXGSVector32 *maximo)
{
    const uvria_CXGSVector32 a = *t->vertices[0], b = *t->vertices[1], c = *t->vertices[2];
    return (a.x < minimo->x && b.x < minimo->x && c.x < minimo->x) || (a.y < minimo->y && b.y < minimo->y && c.y < minimo->y) ||
           (a.z < minimo->z && b.z < minimo->z && c.z < minimo->z) || (a.x > maximo->x && b.x > maximo->x && c.x > maximo->x) ||
           (a.y > maximo->y && b.y > maximo->y && c.y > maximo->y) || (a.z > maximo->z && b.z > maximo->z && c.z > maximo->z);
}
static inline float no_eixo(const uvria_CXGSVector32 *v, uint32_t eixo) { return eixo == 0 ? v->x : eixo == 1 ? v->y : v->z; }

/* _ZN10CXGSKDTree19FindTrianglesInAABBEP12CXGSVector32S1_PP12CXGSTriangleiiPjPFbtE @0043cb38
 * : "vistos" lembra o último triângulo testado de cada vaga (id % 256). Copiado da original: o triângulo aceito numa
 * : vaga vazia não é lembrado, só o recusado.
*/
int uvria_CXGSKDTree_FindTrianglesInAABB(const uvria_CXGSKDTree_3 *este, const uvria_CXGSVector32 *minimo, const uvria_CXGSVector32 *maximo,
    const uvria_TrianguloCasco_3 **saida, int limite, int total, uint32_t *vistos, bool (*filtro)(uint16_t))
{
    enum { UVRIA_VAGAS = 256, UVRIA_PILHA = 64 };
    uint32_t vistos_daqui[UVRIA_VAGAS];
    if (!vistos) {
        vistos = vistos_daqui;
        memset(vistos, 0, sizeof vistos_daqui);
    }
    if (total == limite || este->total_triangulos == 0) return total;
    if (maximo->x < este->minimo.x || minimo->x > este->maximo.x || maximo->y < este->minimo.y || minimo->y > este->maximo.y ||
        maximo->z < este->minimo.z || minimo->z > este->maximo.z) return total;
    const uvria_DivisaoKD_3 *pilha[UVRIA_PILHA];
    int na_pilha = 0;
    const uvria_DivisaoKD_3 *no = (const uvria_DivisaoKD_3 *)este->nos;
    for (;;) {
        while ((no->dados & 3) != 3) {
            const uint32_t eixo = no->dados & 3;
            const uvria_DivisaoKD_3 *esquerda = no + (no->dados >> 2);
            if (!(no_eixo(minimo, eixo) <= no->plano)) {
                no = esquerda + 1;
            } else {
                if (no_eixo(maximo, eixo) >= no->plano) pilha[na_pilha++] = esquerda + 1;
                no = esquerda;
            }
        }
        const uvria_FolhaKD_3 *folha = (const uvria_FolhaKD_3 *)no;
        for (uint32_t i = 0; i < folha->dados >> 2; i++) {
            const uvria_TrianguloCasco_3 *t = folha->lista[i];
            if (filtro && filtro(t->material) != true) continue;
            uint32_t *vaga = &vistos[(uint8_t)t->id];
            if (*vaga == 0) {
                if (triangulo_fora(t, minimo, maximo)) {
                    *vaga = t->id;
                    continue;
                }
                saida[total++] = t;
                if (total >= limite) return total;
                *vaga = t->id;
            } else if (*vaga != t->id) {
                *vaga = t->id;
                if (triangulo_fora(t, minimo, maximo)) continue;
                int k = 0;
                while (k < total && saida[k]->id != t->id) k++;
                if (k != total) continue;
                saida[total++] = t;
                if (total >= limite) return total;
            }
        }
        if (na_pilha == 0) return total;
        no = pilha[--na_pilha];
    }
}

/* LAB_0044da6c @0043da6c
*/
int uvria_kd_compara_eventos(const uvria_EventoKD_3 *a, const uvria_EventoKD_3 *b)
{
    if (a->posicao < b->posicao) return -1;
    return a->posicao > b->posicao;
}

typedef struct { float custo, plano; int evento, eixo; } uvria_CorteKD_3;

/* Para cada triângulo do nó, um evento onde ele começa e outro onde termina naquele eixo, em ordem de posição. */
static inline void lista_eventos(const uvria_NoKD_3 *no, int32_t quantos, uint32_t eixo)
{
    const float minimo_grosso = 9.99999975e-06f;
    for (int32_t i = 0; i < quantos; i++) {
        const uint32_t qual = no->lista[i];
        const uvria_FaceKD_3 *f = &uvria_kd_indice[qual];
        const float a = no_eixo(&uvria_kd_vertice[f->vertice[0]].posicao, eixo);
        const float b = no_eixo(&uvria_kd_vertice[f->vertice[1]].posicao, eixo);
        const float c = no_eixo(&uvria_kd_vertice[f->vertice[2]].posicao, eixo);
        float menor = a, maior = a;
        if (b > maior) maior = b;
        if (b < menor) menor = b;
        if (c > maior) maior = c;
        if (c < menor) menor = c;
        float falta = minimo_grosso - __builtin_fabsf(menor - maior);
        if (falta > 0) {
            falta *= 0.5f;
            menor -= falta;
            maior += falta;
        }
        uvria_EventoKD_3 *e = &uvria_kd_eventos[eixo][2 * i];
        e[0].posicao = menor;
        e[0].comeca = 1;
        e[0].triangulo = qual;
        e[1].posicao = maior;
        e[1].comeca = 0;
        e[1].triangulo = qual;
    }
    uvria_qsort(uvria_kd_eventos[eixo], (uint32_t)quantos * 2, sizeof(uvria_EventoKD_3), (int (*)(const void *, const void *))uvria_kd_compara_eventos);
}

/* Custo de cortar em cada evento: área de cada lado vezes os triângulos que ficam nele. */
static inline void testa_cortes(uvria_CorteKD_3 *melhor, const uvria_CaixaKD_3 *caixa, int32_t quantos, uint32_t eixo)
{
    const float inicio = no_eixo(&caixa->minimo, eixo), fim = inicio + no_eixo(&caixa->tamanho, eixo);
    const float u = no_eixo(&caixa->tamanho, (eixo + 1) % 3), v = no_eixo(&caixa->tamanho, (eixo + 2) % 3);
    const float tampa = u * v, volta = u + v;
    float antes = 0, depois = (float)quantos, posicao = 0;
    for (int i = 0; i < quantos * 2; i++) {
        const uvria_EventoKD_3 *e = &uvria_kd_eventos[eixo][i];
        posicao = e->posicao;
        const uint8_t comeca = e->comeca;
        if (posicao > inicio && posicao < fim) {
            float custo = antes * (tampa + volta * (posicao - inicio)) + depois * (tampa + volta * (fim - posicao));
            if (custo < melhor->custo) *melhor = (uvria_CorteKD_3){custo, posicao, i, (int)eixo};
        }
        if (comeca) antes += 1.0f;
        else depois += -1.0f;
    }
    if (posicao > inicio && posicao < fim) {
        float custo = antes * (tampa + volta * (posicao - inicio)) + depois * (tampa + volta * (fim - posicao));
        if (custo < melhor->custo) *melhor = (uvria_CorteKD_3){custo, posicao, quantos * 2, (int)eixo};
    }
}

static inline void grava_eixo(uvria_CXGSVector32 *v, int eixo, float valor)
{
    if (eixo == 0) v->x = valor;
    else if (eixo == 1) v->y = valor;
    else v->z = valor;
}

/* FUN_0044bfa8 @0043bfa8
 * : divide o nó no plano de menor custo e repete em cada lado, até 40 níveis. Os dois filhos e as listas deles saem
 * : da mesma área, um atrás do outro.
 * : 0x43c424: só se um evento de fim vier antes do de começo, com coordenadas que perdem a folga no arredondamento.
 * : trecho_morto: só com nó vazio, que já saiu no começo.
 * : a prova começa no penúltimo nível, porque a original chama a si mesma de verdade e a área mistura nós e números.
*/
void uvria_CXGSKDTree_divide(uvria_NoKD_3 *no, const uvria_CaixaKD_3 *caixa, int profundidade)
{
    enum { UVRIA_FUNDO = 39 };
    const int32_t quantos = no->quantos;
    const uvria_CXGSVector32 t = caixa->tamanho;
    float area;
    if (profundidade > UVRIA_FUNDO || quantos < 1 || !((area = t.z * t.y + (t.x * t.z + t.x * t.y)) > 9.99999975e-06f)) {
        no->eixo = UVRIA_KD_FOLHA;
        return;
    }
    uvria_CorteKD_3 melhor = {((float)quantos * area + -2.0f) * 0.999899983f, 0, 0, -1};
    for (uint32_t eixo = 0; eixo < 3; eixo++) {
        lista_eventos(no, quantos, eixo);
        testa_cortes(&melhor, caixa, quantos, eixo);
    }
    if (melhor.eixo == -1) {
        no->eixo = UVRIA_KD_FOLHA;
        return;
    }
    if (no->quantos > 0) no->quantos = 0;
    no->eixo = (uint32_t)melhor.eixo;
    no->plano = melhor.plano;
    uint32_t *esquerda = uvria_novo_vetor((uint32_t)quantos * sizeof *esquerda, 0, 0);
    uint32_t *direita = uvria_novo_vetor((uint32_t)quantos * sizeof *direita, 0, 0);
    int32_t n_esquerda = 0, n_direita = 0;
    for (int i = 0; i < quantos * 2; i++) {
        const uvria_EventoKD_3 *e = &uvria_kd_eventos[melhor.eixo][i];
        if (i >= melhor.evento) {
            if (e->comeca) direita[n_direita++] = e->triangulo;
        } else if (e->comeca) {
            esquerda[n_esquerda++] = e->triangulo;
            direita[n_direita++] = e->triangulo;
        } else {
            for (int k = 0; k < n_direita; k++) {
                if (direita[k] == e->triangulo) {
                    direita[k] = direita[--n_direita];
                    break;
                }
            }
        }
    }
    uvria_BlocoKD_3 *bloco = uvria_kd_livre;
    uint32_t *destino = bloco->listas;
    if (n_esquerda > 0) {
        bloco->nos[0].lista = destino;
        memcpy(destino, esquerda, (uint32_t)n_esquerda * sizeof *destino);
        destino += n_esquerda;
    }
    if (n_direita > 0) {
        bloco->nos[1].lista = destino;
        memcpy(destino, direita, (uint32_t)n_direita * sizeof *destino);
        destino += n_direita;
    }
    uvria_kd_livre = (uvria_BlocoKD_3 *)destino;
    if (esquerda) uvria_apaga_vetor(esquerda);
    if (direita) uvria_apaga_vetor(direita);
    bloco->nos[0].quantos = n_esquerda;
    bloco->nos[1].quantos = n_direita;
    uvria_CaixaKD_3 perto = *caixa, longe = *caixa;
    const float inicio = no_eixo(&caixa->minimo, (uint32_t)melhor.eixo), tamanho = no_eixo(&caixa->tamanho, (uint32_t)melhor.eixo);
    grava_eixo(&perto.tamanho, melhor.eixo, melhor.plano - inicio);
    grava_eixo(&longe.minimo, melhor.eixo, melhor.plano);
    grava_eixo(&longe.tamanho, melhor.eixo, inicio + tamanho - melhor.plano);
    uvria_CXGSKDTree_divide(&bloco->nos[0], &perto, profundidade + 1);
    uvria_CXGSKDTree_divide(&bloco->nos[1], &longe, profundidade + 1);
    no->esquerda = &bloco->nos[0];
    no->direita = &bloco->nos[1];
}

static inline void engrossa(float *menor, float *maior)
{
    if (__builtin_fabsf(*maior - *menor) < 9.99999975e-06f) {
        *maior += 4.99999987e-06f;
        *menor += -4.99999987e-06f;
    }
}

typedef struct { uint32_t tamanho_item, quantos; uvria_TrianguloCasco_3 itens[]; } uvria_LoteTriangulosKD_3;

/* _ZN10CXGSKDTree6CreateEP17CXGSCollisionVertiP13TXGSKDTreeTriiPjj @0043ba88
*/
void uvria_CXGSKDTree_Create(uvria_CXGSKDTree_3 *este, const uvria_VerticeKD_3 *vertices, int32_t n_vertices, const uvria_FaceKD_3 *faces, int32_t n_faces, const uint32_t *ids, uint32_t memoria)
{
    uvria_kd_indice = faces;
    uvria_kd_vertice = vertices;
    uvria_kd_ids = ids;
    uvria_NoKD_3 raiz;    /* a original deixa "eixo" sem valor: quem preenche é a divisão */
    raiz.plano = 0;
    raiz.esquerda = NULL;
    raiz.direita = NULL;
    raiz.lista = uvria_novo_vetor((uint32_t)n_faces * sizeof *raiz.lista, 0, 0);
    raiz.quantos = n_faces;
    este->total_triangulos = n_faces;
    uvria_CXGSVector32 menor = {500000, 500000, 500000}, maior = {-500000, -500000, -500000};
    for (int32_t i = 0; i < n_faces; i++) {
        for (int k = 0; k < 3; k++) {
            const uvria_CXGSVector32 v = uvria_kd_vertice[uvria_kd_indice[i].vertice[k]].posicao;
            if (v.z > maior.z) maior.z = v.z;
            if (v.z < menor.z) menor.z = v.z;
            if (v.y > maior.y) maior.y = v.y;
            if (v.y < menor.y) menor.y = v.y;
            if (v.x > maior.x) maior.x = v.x;
            if (v.x < menor.x) menor.x = v.x;
        }
        raiz.lista[i] = (uint32_t)i;
    }
    engrossa(&menor.x, &maior.x);
    engrossa(&menor.y, &maior.y);
    engrossa(&menor.z, &maior.z);
    este->minimo = menor;
    este->maximo = maior;
    const uvria_CaixaKD_3 caixa = {menor, {maior.x - menor.x, maior.y - menor.y, maior.z - menor.z}};
    for (int eixo = 0; eixo < 3; eixo++)
        uvria_kd_eventos[eixo] = uvria_novo_vetor((uint32_t)este->total_triangulos * 2 * sizeof(uvria_EventoKD_3), 0, 0);
    uvria_kd_livre = uvria_kd_memoria = uvria_novo_vetor(memoria, 0, 0);
    uvria_CXGSKDTree_divide(&raiz, &caixa, 0);
    for (int eixo = 2; eixo >= 0; eixo--)
        if (uvria_kd_eventos[eixo]) uvria_apaga_vetor(uvria_kd_eventos[eixo]);
    uvria_CXGSKDTree_Compress(este, &raiz);
    if (uvria_kd_memoria) uvria_apaga_vetor(uvria_kd_memoria);
    if (raiz.lista) uvria_apaga_vetor(raiz.lista);
    este->total_vertices = n_vertices;
    este->vertices = uvria_novo_vetor((uint32_t)n_vertices * sizeof *este->vertices, 0, 0);
    memcpy(este->vertices, vertices, (uint32_t)n_vertices * sizeof *este->vertices);
    const uint32_t n = (uint32_t)este->total_triangulos;
    uvria_LoteTriangulosKD_3 *lote = uvria_novo_vetor(n * sizeof(uvria_TrianguloCasco_3) + sizeof *lote, 0, 0);
    lote->tamanho_item = sizeof(uvria_TrianguloCasco_3);
    lote->quantos = n;
    este->triangulos = lote->itens;
    este->total_triangulos = 0;
    for (int32_t i = 0; i < n_faces; i++) uvria_CXGSKDTree_AddTriangle(este, i);
    /* A compactação deixa em cada vaga o número do triângulo. Aqui ele vira o endereço. */
    for (int32_t i = 0; i < este->total_indices; i++)
        este->indices[i].triangulo = &este->triangulos[(uintptr_t)este->indices[i].triangulo];
}
