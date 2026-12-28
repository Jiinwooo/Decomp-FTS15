/* Tecido: montagem da grade de partículas, das molas e dos triângulos, e cálculo prévio de cada passo. */
#include "uvria_CXGSCloth_3.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { int formato, filtro; uintptr_t opcoes; int descartar; uint8_t ativada, reservar, opcao8, opcao4, marcas, opcao2; int minimo, maximo; } uvria_OpcaoTexTecido_3;
typedef struct { char nome[32]; } uvria_FragmentoTecido_3;
typedef struct { int32_t tipo, uso, desconhecido_08, deslocamento, desconhecido_10; } uvria_AtributoTecido_3;
typedef struct { uvria_AtributoTecido_3 itens[4]; } uvria_DescritorTecido_3;
typedef struct {
    uvria_CXGSVector32 posicao;
    float massa, raio, arrasto;
    uint32_t material;
    bool fixa, especial, reusar, colide;
    uvria_CXGSVector32 velocidade, gravidade;
} uvria_ParamsParticulaTecido_3;
typedef struct {
    uvria_CXGSVector32 cantos[4];
    float por_metro;
    bool fixa, colide, reusar, luz, usa_vento, desconhecido_39;
    const char *textura;
    float repete_u, repete_v, massa_por_area, arrasto_por_area, raio;
    float rigidez, amortecimento, rigidez_diagonal, amortecimento_diagonal, rigidez_longa, amortecimento_longa;
    float viscosidade;
} uvria_ParamsTecido_3;
/* O new[] guarda o tamanho e a quantidade antes do primeiro triângulo. */
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[]; } uvria_LoteTriangulos_3;
/* Os tamanhos que a prova chega a pedir, um tipo para cada, porque ela guarda o objeto pelo nome do tipo. */
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[2]; } uvria_LoteProva2_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[4]; } uvria_LoteProva4_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[6]; } uvria_LoteProva6_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[8]; } uvria_LoteProva8_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[12]; } uvria_LoteProva12_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[16]; } uvria_LoteProva16_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[18]; } uvria_LoteProva18_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[24]; } uvria_LoteProva24_3;
typedef struct { uint32_t tamanho, total; uvria_TrianguloTecido_3 itens[32]; } uvria_LoteProva32_3;
typedef struct { uvria_LoteProva2_3 com_2; uvria_LoteProva4_3 com_4; uvria_LoteProva6_3 com_6; uvria_LoteProva8_3 com_8; uvria_LoteProva12_3 com_12; uvria_LoteProva16_3 com_16; uvria_LoteProva18_3 com_18; uvria_LoteProva24_3 com_24; uvria_LoteProva32_3 com_32; } uvria_LotesProva_3;
UVRIA_LAYOUT32(uvria_ParamsTecido_3, textura, 0x3c);
UVRIA_LAYOUT32(uvria_ParamsTecido_3, viscosidade, 0x6c);
UVRIA_LAYOUT32(uvria_ParamsParticulaTecido_3, velocidade, 0x20);
UVRIA_TAMANHO32(uvria_ParamsParticulaTecido_3, 0x38);
UVRIA_TAMANHO32(uvria_DescritorTecido_3, 0x50);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexTecido_3 *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexTecido_3 *este);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas *gerente, const char *caminho, const uvria_OpcaoTexTecido_3 *opcoes);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_CXGSTexture *, int novas);
UVRIA_JOGO(_ZN8CXGSPhys15AddPhysParticleER27CXGSPhysParticle_InitParams) extern uvria_ParticulaTecido_3 *uvria_CXGSPhys_AddPhysParticle(uvria_MundoTecido_3 *este, const uvria_ParamsParticulaTecido_3 *params);
UVRIA_JOGO(_ZN8CXGSPhys9AddSpringEP16CXGSPhysParticleS1_ff) extern uvria_MolaTecido_3 *uvria_CXGSPhys_AddSpring(uvria_MundoTecido_3 *este, uvria_ParticulaTecido_3 *a, uvria_ParticulaTecido_3 *b, float rigidez, float amortecimento);
UVRIA_JOGO(_Z15XGSCreateShaderPK16TFragmentRequestiP20TXGSVertexDescriptorbb) extern int32_t uvria_XGSCreateShader(const uvria_FragmentoTecido_3 *pedidos, int32_t quantos, const uvria_DescritorTecido_3 *descritor, bool opcao, bool sem_uso);
UVRIA_JOGO(_ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_) extern void uvria_CXGSTriangle_Setup(uvria_TrianguloTecido_3 *, const uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN16CXGSPhysParticle7SetDragEf) extern void uvria_CXGSPhysParticle_SetDrag(uvria_ParticulaTecido_3 *este, float arrasto);
void uvria_CXGSCloth_UpdatePrecalc(uvria_Tecido_3 *este);

static inline uint32_t bytes_de(uint32_t quantos, uint32_t tamanho)
{
    uint64_t bytes = (uint64_t)quantos * tamanho;
    return bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes;
}

static inline float distancia(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b)
{
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    return sqrtf((x * x + y * y) + z * z);
}

/* Partículas em um lado do tecido: pela menor das duas bordas, no mínimo 2. */
static inline int32_t divisoes(float a, float b, float por_metro)
{
    int32_t n = (int32_t)(por_metro * (a > b ? b : a) + 0.5f);
    return n < 2 ? 2 : n;
}

static inline uvria_MolaTecido_3 *mola(uvria_Tecido_3 *este, uvria_MundoTecido_3 *mundo, int a, int b, float rigidez, float amortecimento)
{
    return uvria_CXGSPhys_AddSpring(mundo, este->particulas[a].item, este->particulas[b].item, rigidez, amortecimento);
}

/* _ZN9CXGSClothC1EfP8CXGSPhysR20CXGSCloth_InitParams @00444a2c
 * : 0x445198, 0x4451cc e 0x4452b0 são mortos: linhas e colunas nunca são menos de 2.
*/
uvria_Tecido_3 *uvria_CXGSCloth_cria(uvria_Tecido_3 *este, float passo, uvria_MundoTecido_3 *mundo, uvria_ParamsTecido_3 *params)
{
    const uvria_CXGSVector32 *canto = params->cantos;
    const uvria_LotesProva_3 *tamanhos_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)tamanhos_da_prova;
    este->mundo = mundo;
    este->passo = passo;
    este->viscosidade = params->viscosidade;
    este->desconhecido_2e = true;
    este->desconhecido_2f = params->desconhecido_39;
    este->aviso = NULL;
    float topo = distancia(&canto[0], &canto[1]), base = distancia(&canto[2], &canto[3]);
    este->colunas = divisoes(topo, base, params->por_metro);
    float esquerda = distancia(&canto[0], &canto[2]), direita = distancia(&canto[1], &canto[3]);
    este->linhas = divisoes(esquerda, direita, params->por_metro);

    int32_t colunas = este->colunas, linhas = este->linhas;
    este->total_particulas = linhas * colunas;
    este->total_molas = 2 * colunas * linhas - colunas - linhas;
    if (params->rigidez_diagonal > 0.0f) este->total_molas += (2 * colunas - 2) * (linhas - 1);
    if (params->rigidez_longa > 0.0f) este->total_molas += (2 * colunas - 4) * (linhas - 2);
    este->particulas = uvria_novo_vetor(bytes_de((uint32_t)este->total_particulas, sizeof *este->particulas), 0, 0);
    este->molas = uvria_novo_vetor(bytes_de((uint32_t)este->total_molas, sizeof *este->molas), 0, 0);
    este->raio = params->raio;
    float area = (topo + base) * (esquerda + direita) * 0.25f;
    float arrasto = area * params->arrasto_por_area / (float)este->total_particulas;
    float massa = area * params->massa_por_area / (float)este->total_particulas;

    if (params->textura) {
        uvria_OpcaoTexTecido_3 opcoes;
        uvria_CXGSTexLoadOptions_cria(&opcoes);
        uvria_GestorTexturas *gerente = uvria_XGS_pTex;
        int32_t indice = uvria_CXGSTextureManager_LoadTexture(gerente, params->textura, &opcoes);
        este->textura = indice >= 0 && gerente->capacidade > indice ? gerente->entradas[indice].textura : NULL;
        if (params->repete_u <= 1.0f) uvria_CXGSTexture_AddFlags(este->textura, 1);
        if (params->repete_v <= 1.0f) uvria_CXGSTexture_AddFlags(este->textura, 2);
    } else {
        este->textura = NULL;
    }
    float ultima_coluna = (float)(este->colunas - 1), ultima_linha = (float)(este->linhas - 1);
    este->passo_u = params->repete_u / ultima_coluna;
    este->passo_v = params->repete_v / ultima_linha;
    este->colide = params->colide;
    este->usa_vento = params->usa_vento;
    este->arrasto = arrasto;

    uvria_ParamsParticulaTecido_3 nova = {.massa = massa, .raio = params->raio, .fixa = params->fixa, .reusar = params->reusar, .colide = true, .gravidade = {0.0f, -9.8f, 0.0f}};
    uvria_CXGSVector32 borda = {canto[1].x - canto[0].x, canto[1].y - canto[0].y, canto[1].z - canto[0].z};
    uvria_CXGSVector32 abre = {((canto[3].x - canto[2].x) - borda.x) / ultima_linha, ((canto[3].y - canto[2].y) - borda.y) / ultima_linha, ((canto[3].z - canto[2].z) - borda.z) / ultima_linha};
    uvria_CXGSVector32 desce = {(canto[2].x - canto[0].x) / ultima_linha, (canto[2].y - canto[0].y) / ultima_linha, (canto[2].z - canto[0].z) / ultima_linha};
    for (int c = 0; c < este->colunas; c++) {
        uvria_CXGSVector32 lado = canto[0];
        for (int l = 0; l < este->linhas; l++) {
            float parte = (float)c / (float)(este->colunas - 1), linha = (float)l;
            nova.posicao.x = (borda.x + abre.x * linha) * parte + lado.x;
            nova.posicao.y = (borda.y + abre.y * linha) * parte + lado.y;
            nova.posicao.z = (borda.z + abre.z * linha) * parte + lado.z;
            uvria_PtrParticula_3 *lugar = &este->particulas[este->colunas * l + c];
            lugar->item = uvria_CXGSPhys_AddPhysParticle(mundo, &nova);
            lado.x = desce.x + lado.x;
            lado.y = desce.y + lado.y;
            lado.z = desce.z + lado.z;
        }
    }

    int k = 0;
    for (int c = 0; c < este->colunas; c++) {
        for (int l = 0; l < este->linhas; l++) {
            int aqui = este->colunas * l + c;
            if (c > 0) este->molas[k++].item = mola(este, mundo, aqui - 1, aqui, params->rigidez, params->amortecimento);
            if (l > 0) este->molas[k++].item = mola(este, mundo, aqui - este->colunas, aqui, params->rigidez, params->amortecimento);
        }
    }
    if (params->rigidez_diagonal > 0.0f)
        for (int c = 1; c < este->colunas; c++)
            for (int l = 1; l < este->linhas; l++) {
                int aqui = este->colunas * l + c, acima = aqui - este->colunas;
                este->molas[k++].item = mola(este, mundo, acima - 1, aqui, params->rigidez_diagonal, params->amortecimento_diagonal);
                este->molas[k++].item = mola(este, mundo, acima, aqui - 1, params->rigidez_diagonal, params->amortecimento_diagonal);
            }
    if (params->rigidez_longa > 0.0f)
        for (int c = 2; c < este->colunas; c++)
            for (int l = 2; l < este->linhas; l++) {
                int aqui = este->colunas * l + c;
                este->molas[k++].item = mola(este, mundo, aqui - 2, aqui, params->rigidez_longa, params->amortecimento_longa);
                este->molas[k++].item = mola(este, mundo, aqui - 2 * este->colunas, aqui, params->rigidez_longa, params->amortecimento_longa);
            }

    int32_t triangulos = (este->linhas - 1) * (este->colunas - 1) * 2;
    uint64_t bytes = (uint64_t)(uint32_t)triangulos * sizeof(uvria_TrianguloTecido_3) + sizeof(uvria_LoteTriangulos_3);
    uvria_LoteTriangulos_3 *lote = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    lote->tamanho = sizeof(uvria_TrianguloTecido_3);
    lote->total = (uint32_t)triangulos;
    este->triangulos = lote->itens;
    este->lista = uvria_novo_vetor(bytes_de((uint32_t)triangulos, sizeof *este->lista), 0, 0);
    for (int i = 0; i < triangulos; i++) este->lista[i].item = &este->triangulos[i];

    /* Uma faixa só, com dois índices repetidos na virada de cada linha. */
    este->total_indices = 2 * ((este->linhas - 1) * este->colunas + este->linhas) - 4;
    uvria_IndiceTecido_3 *indice = este->indices = uvria_novo_vetor(bytes_de((uint32_t)este->total_indices, sizeof *indice), 0, 8);
    for (int l = 0; l < este->linhas - 1; l++) {
        for (int c = 0; c < este->colunas; c++) {
            (indice++)->valor = (uint16_t)(l * este->colunas + c);
            (indice++)->valor = (uint16_t)((l + 1) * este->colunas + c);
        }
        if (l < este->linhas - 2) {
            (indice++)->valor = (uint16_t)((l + 1) * este->colunas + este->colunas - 1);
            (indice++)->valor = (uint16_t)((l + 1) * este->colunas);
        }
    }
    este->vertices = uvria_novo_vetor(bytes_de((uint32_t)este->total_particulas, sizeof *este->vertices), 0, 8);

    uvria_FragmentoTecido_3 pedidos[7];
    memset(pedidos, 0, sizeof pedidos);
    uvria_DescritorTecido_3 descritor = {{{.tipo = 2}, {.tipo = 2, .uso = 3, .deslocamento = 12}, {.tipo = 1, .uso = 5, .deslocamento = 24}, {.tipo = -1}}};
    int quantos = 2;
    strcpy(pedidos[0].nome, "position");
    strcpy(pedidos[1].nome, "standardmaterial");
    if (params->luz) {
        sprintf(pedidos[quantos++].nome, "%s_prelighthelper", "pv");
        sprintf(pedidos[quantos++].nome, "%s_gllight", "pv");
    } else {
        sprintf(pedidos[quantos++].nome, "%s_nolight", "pv");
    }
    strcpy(pedidos[quantos++].nome, "colourdouble");
    if (este->textura) {
        strcat(pedidos[quantos++].nome, "simpletexture_x1");
        strcat(pedidos[quantos++].nome, "texturefunc_modulate");
    }
    este->shader = uvria_XGSCreateShader(pedidos, quantos, &descritor, false, false);
    uvria_CXGSCloth_UpdatePrecalc(este);
    return este;
}

/* O arrasto da partícula cresce quando ela anda de frente para o pano. */
static inline void arrasta(const uvria_Tecido_3 *este, uvria_ParticulaTecido_3 *p, const uvria_CXGSVector32 *normal)
{
    float x = p->velocidade.x, y = p->velocidade.y, z = p->velocidade.z;
    float vel2 = (x * x + y * y) + z * z, arrasto = 0.0f;
    if (vel2 > 0.00001f) {
        float inverso = 1.0f / sqrtf(vel2);
        arrasto = __builtin_fabsf((x * inverso * normal->x + y * inverso * normal->y) + z * inverso * normal->z) * este->arrasto;
    }
    uvria_CXGSPhysParticle_SetDrag(p, arrasto);
}

static inline void monta_triangulo(uvria_TrianguloTecido_3 *t, uvria_ParticulaTecido_3 *a, uvria_ParticulaTecido_3 *b, uvria_ParticulaTecido_3 *c, int indice)
{
    uvria_CXGSTriangle_Setup(t, &a->posicao, &b->posicao, &c->posicao);
    t->cantos[0] = a;
    t->cantos[1] = b;
    t->cantos[2] = c;
    t->indice = indice;
    t->material = 1;
}

/* _ZN9CXGSCloth13UpdatePrecalcEv @00445778
*/
void uvria_CXGSCloth_UpdatePrecalc(uvria_Tecido_3 *este)
{
    const float infinito = __builtin_inff();
    uvria_CXGSVector32 min = {infinito, infinito, infinito}, max = {-infinito, -infinito, -infinito};
    for (int c = 0; c < este->colunas; c++)
        for (int l = 0; l < este->linhas; l++) {
            const uvria_CXGSVector32 *p = &este->particulas[l * este->colunas + c].item->posicao;
            if (p->x > max.x) max.x = p->x;
            if (p->y > max.y) max.y = p->y;
            if (p->z > max.z) max.z = p->z;
            if (p->x < min.x) min.x = p->x;
            if (p->y < min.y) min.y = p->y;
            if (p->z < min.z) min.z = p->z;
        }
    uvria_CXGSVector32 centro = {(min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f, (min.z + max.z) * 0.5f};
    float x = max.x - centro.x, y = max.y - centro.y, z = max.z - centro.z;
    float raio = sqrtf((x * x + y * y) + z * z);
    este->caixa_min = (uvria_CXGSVector32){min.x - este->raio, min.y - este->raio, min.z - este->raio};
    este->caixa_max = (uvria_CXGSVector32){max.x + este->raio, max.y + este->raio, max.z + este->raio};
    raio += este->raio;
    este->esfera = (uvria_EsferaTecido_3){centro, raio, raio * raio};

    if (este->colide || este->viscosidade > 0.00001f) {
        uvria_CXGSVector32 soma = {0.0f, 0.0f, 0.0f};
        min = (uvria_CXGSVector32){infinito, infinito, infinito};
        max = (uvria_CXGSVector32){-infinito, -infinito, -infinito};
        for (int c = 0; c < este->colunas; c++)
            for (int l = 0; l < este->linhas; l++) {
                const uvria_CXGSVector32 *v = &este->particulas[l * este->colunas + c].item->velocidade;
                soma.x += v->x;
                soma.y += v->y;
                soma.z += v->z;
                if (v->x > max.x) max.x = v->x;
                if (v->y > max.y) max.y = v->y;
                if (v->z > max.z) max.z = v->z;
                if (v->x < min.x) min.x = v->x;
                if (v->y < min.y) min.y = v->y;
                if (v->z < min.z) min.z = v->z;
            }
        este->vel_min = min;
        este->vel_max = max;
        if (este->viscosidade > 0.00001f && este->colunas > 0) {
            /* Aproxima a velocidade de cada partícula da média do pano. */
            float inverso = 1.0f / (float)(este->linhas * este->colunas), k = este->viscosidade * este->passo;
            soma.x *= inverso;
            soma.y *= inverso;
            soma.z *= inverso;
            for (int c = 0; c < este->colunas; c++)
                for (int l = 0; l < este->linhas; l++) {
                    uvria_CXGSVector32 *v = &este->particulas[este->colunas * l + c].item->velocidade;
                    v->x += k * (soma.x - v->x);
                    v->y += k * (soma.y - v->y);
                    v->z += k * (soma.z - v->z);
                }
        }
    }

    if (este->colide) {
        int t = 0;
        for (int l = 1; l < este->linhas; l++)
            for (int c = 0; c + 1 < este->colunas; c++, t += 2) {
                int n = este->colunas;
                uvria_ParticulaTecido_3 *a = este->particulas[(l - 1) * n + c].item, *b = este->particulas[(l - 1) * n + c + 1].item;
                uvria_ParticulaTecido_3 *d = este->particulas[l * n + c].item, *e = este->particulas[l * n + c + 1].item;
                monta_triangulo(este->lista[t].item, a, b, d, l * n + c + 1);
                if (este->arrasto > 0.00001f) {
                    const uvria_CXGSVector32 *normal = &este->lista[t].item->normal;
                    bool ultima = c + 1 == este->colunas - 1;
                    arrasta(este, a, normal);
                    if (ultima) arrasta(este, b, normal);
                    if (l == este->linhas - 1) {
                        arrasta(este, d, normal);
                        if (ultima) arrasta(este, e, normal);
                    }
                }
                monta_triangulo(este->lista[t + 1].item, b, e, d, este->total_particulas + l * este->colunas + c + 1);
            }
        return;
    }
    if (!(este->arrasto > 0.00001f)) return;
    for (int l = 1; l < este->linhas; l++)
        for (int c = 1; c < este->colunas; c++) {
            int n = este->colunas;
            uvria_ParticulaTecido_3 *b = este->particulas[(l - 1) * n + c].item, *e = este->particulas[l * n + c].item;
            uvria_ParticulaTecido_3 *a = este->particulas[(l - 1) * n + c - 1].item, *d = este->particulas[l * n + c - 1].item;
            uvria_CXGSVector32 u = {b->posicao.x - a->posicao.x, b->posicao.y - a->posicao.y, b->posicao.z - a->posicao.z};
            uvria_CXGSVector32 v = {d->posicao.x - a->posicao.x, d->posicao.y - a->posicao.y, d->posicao.z - a->posicao.z};
            uvria_CXGSVector32 normal = {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
            float inverso = 1.0f / sqrtf((normal.x * normal.x + normal.y * normal.y) + normal.z * normal.z);
            normal = (uvria_CXGSVector32){normal.x * inverso, normal.y * inverso, normal.z * inverso};
            bool ultima = c == este->colunas - 1;
            arrasta(este, a, &normal);
            if (ultima) arrasta(este, b, &normal);
            if (l == este->linhas - 1) {
                arrasta(este, d, &normal);
                if (ultima) arrasta(este, e, &normal);
            }
        }
}
