/* Arquibancada: monta as malhas dos torcedores e dos fiscais a partir das seções. */
#include "uvria_CGfxCrowdStand_3.h"
#include "uvria_GFXAID.h"
#include "uvria_CMatchSetup.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_LUGAR 0.709999979f                                    /* largura de um lugar, em metros */
#define UVRIA_ALTURA_TORCEDOR 2.5f
#define UVRIA_LIMITE 2147483648.0f
#define UVRIA_TEXTURA_V 0.03125f                                    /* uma das 32 poses da textura */
#define UVRIA_QUADROS_ONDA 41                                       /* começos possíveis na textura */
#define UVRIA_MAX_FISCAIS 3072

typedef struct { uvria_CXGSVector32 ponto; uint32_t cor; float u, v; } uvria_VerticeTorcida_3;
typedef struct { uvria_VerticeTorcida_3 v[4]; } uvria_BlocoTorcida_3;
UVRIA_TAMANHO_FIXO(uvria_BlocoTorcida_3, 0x60);
typedef struct { uvria_BlocoTorcida_3 bloco[UVRIA_MAX_FISCAIS]; } uvria_BlocosFiscais_3;
typedef struct { uint32_t dados[1]; } uvria_Sorteador_3;

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(GFXSHADOW_pStadiumShadowTex) extern uvria_CXGSTexture *uvria_textura_sombra_estadio;
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_Sorteador_3 *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(dado_006e33c4) extern void *uvria_travada_torcida;
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const void *config);
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t, int32_t);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN14CGfxCrowdStand8AddModelEP9CXGSModel12CXGSMatrix32PK20TEnvModelDescription) extern void uvria_CGfxCrowdStand_AddModel(uvria_CrowdStand_3 *este, void *modelo, uvria_CXGSMatrix32 matriz, const uvria_DescCrowd_3 *descricao);
UVRIA_JOGO(_ZN14CGfxCrowdStand12SortSectionsEv) extern void uvria_CGfxCrowdStand_SortSections(uvria_CrowdStand_3 *);
void uvria_CGfxCrowdStand_CalculateSectionAttendancePercentages(uvria_CrowdStand_3 *, int32_t);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float, float, float, float, float);
UVRIA_JOGO(fmod) extern double uvria_fmod(double, double);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(uvria_Sorteador_3 *este, float minimo, float maximo);
UVRIA_JOGO(_ZN10CGfxShadow22StadiumShadowLookUpColEP11CXGSTextureP12CXGSVector32fff) extern uint32_t uvria_CGfxShadow_StadiumShadowLookUpCol(uvria_CXGSTexture *t, uvria_CXGSVector32 *v, float x, float y, float z);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList9AddVertexEPv) extern void uvria_CXGSVertexList_AddVertex(uvria_CXGSVertexList *este, const uvria_VerticeTorcida_3 *vertice);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);

typedef struct {                                                    /* os blocos de cada time, antes de virar malha */
    uvria_BlocoTorcida_3 *blocos[2];
    int32_t usados[2];
    const uvria_CXGSTexture *sombra;
    float luz;
} uvria_Montagem_3;

static uint32_t bytes_vetor(int32_t quantos, uint32_t cada)         /* new[] do Clang: pedido impossível vira o maior número */
{
    uint64_t total = (uint64_t)(uint32_t)quantos * cada;
    return total >> 32 ? 0xffffffff : (uint32_t)total;
}

static bool tem_lugar(const uvria_Secao_3 *secao) { return secao->lugares && secao->fileiras; }
static float comprimento(uvria_CXGSVector32 v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

static uvria_CXGSVector32 diferenca(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b)
{
    return (uvria_CXGSVector32){ a->x - b->x, a->y - b->y, a->z - b->z };
}

static uvria_CXGSVector32 anda(const uvria_CXGSVector32 *de, const uvria_CXGSVector32 *direcao, float quanto)
{
    return (uvria_CXGSVector32){ de->x + direcao->x * quanto, de->y + direcao->y * quanto, de->z + direcao->z * quanto };
}

static uint32_t sombra_em(const uvria_Montagem_3 *m, float x, float z, float luz)
{
    return uvria_CGfxShadow_StadiumShadowLookUpCol((uvria_CXGSTexture *)m->sombra, NULL, x, z, luz);
}

static void menor(float *atual, float novo) { if (novo < *atual) *atual = novo; }
static void maior(float *atual, float novo) { if (novo > *atual) *atual = novo; }

static void cresce(uvria_CXGSVector32 *minimo, uvria_CXGSVector32 *maximo, const uvria_CXGSVector32 *ponto)
{
    menor(&minimo->x, ponto->x), menor(&minimo->y, ponto->y), menor(&minimo->z, ponto->z);
    maior(&maximo->x, ponto->x), maior(&maximo->y, ponto->y), maior(&maximo->z, ponto->z);
}

static int32_t escolhe_lado(const uvria_CrowdStand_3 *este, const uvria_Secao_3 *secao, const uvria_DescCrowd_3 *descricao)
{
    if (este->distribuicao.dividida) {                              /* os dois times dividem a arquibancada pelo meio */
        if (descricao->tipo == 2) return secao->centro.z > 0.0f;
        if (descricao->tipo == 1) return secao->centro.x <= 0.0f;
    }
    return este->distribuicao.lado;
}

static void prepara_secao(uvria_CrowdStand_3 *este, uvria_Secao_3 *s, uvria_Fileira_3 *fileiras, const uvria_DescCrowd_3 *descricao)
{
    const uvria_CXGSVector32 *c = s->canto;
    uvria_CXGSVector32 a = diferenca(&c[1], &c[0]), b = diferenca(&c[2], &c[0]), d = diferenca(&c[2], &c[1]);
    s->normal.x = b.x * a.z - a.x * b.z;
    s->normal.y = a.x * b.y - b.x * a.y;                            /* defeito da original: normal.z nunca é gravada */
    s->centro = (uvria_CXGSVector32){ (c[2].x + c[1].x) * 0.5f, (c[2].y + c[1].y) * 0.5f, (c[2].z + c[1].z) * 0.5f };
    s->raio = comprimento(d) * 0.5f;
    s->blocos = 0;
    s->fileira = s->fileiras ? fileiras : NULL;
    for (int32_t i = 0; i < s->fileiras; i++) {
        s->fileira[i].blocos = 1;
        s->blocos++;
    }
    s->lado = escolhe_lado(este, s, descricao);
}

static void grava_bloco(uvria_BlocoTorcida_3 *bloco, const uvria_CXGSVector32 *pontos, const uint32_t *cor, float u0, float u1, float v0, float v1)
{
    for (int32_t i = 0; i < 4; i++)
        bloco->v[i] = (uvria_VerticeTorcida_3){ pontos[i], cor[i], i & 1 ? u1 : u0, i < 2 ? v0 : v1 };
}

typedef struct { uvria_CXGSVector32 inicio, direcao; float u, v; } uvria_LinhaTorcida_3;

/* Um retângulo de torcedores em pé sobre a fileira, de `de` até `de + tamanho`. */
static void poe_bloco(uvria_CrowdStand_3 *este, const uvria_Secao_3 *s, uvria_Montagem_3 *m, const uvria_LinhaTorcida_3 *l, float de, float tamanho)
{
    float ax = l->inicio.x + l->direcao.x * de, az = l->inicio.z + l->direcao.z * de;
    float bx = l->direcao.x * tamanho + ax, bz = l->direcao.z * tamanho + az;
    uint32_t cor[4];
    cor[0] = sombra_em(m, ax, az, m->luz);
    cor[1] = sombra_em(m, bx, bz, m->luz);
    cor[2] = sombra_em(m, ax, az, m->luz);
    cor[3] = sombra_em(m, bx, bz, m->luz);
    float ay = l->inicio.y + l->direcao.y * de, sobe = l->direcao.y * tamanho, topo = ay + UVRIA_ALTURA_TORCEDOR;
    uvria_CXGSVector32 pontos[4] = { { ax, topo, az }, { bx, sobe + topo, bz }, { ax, ay, az }, { bx, sobe + ay, bz } };
    grava_bloco(&m->blocos[s->lado][m->usados[s->lado]++], pontos, cor, l->u + 0.0f, l->u + tamanho / 40.0f, l->v + 0.0f, l->v + UVRIA_TEXTURA_V);
    este->total_blocos++;
    este->vertices[s->lado] += 4;
}

static uvria_CXGSVector32 na_beirada(const uvria_CXGSVector32 *alto, const uvria_CXGSVector32 *baixo, float f)
{
    uvria_CXGSVector32 d = diferenca(baixo, alto);
    return (uvria_CXGSVector32){ d.x * f + alto->x, d.y * f + alto->y, d.z * f + alto->z };
}

/* Devolve o começo sorteado na textura, para a fileira seguinte não repetir. */
static float monta_fileira(uvria_CrowdStand_3 *este, uvria_Secao_3 *s, int32_t qual, uvria_Montagem_3 *m, float u_anterior)
{
    const uvria_CXGSVector32 *c = s->canto;
    float f = ((float)qual + 0.899999976f) / (float)s->fileiras;
    int32_t blocos = s->fileira[qual].blocos;
    uvria_CXGSVector32 p = na_beirada(&c[UVRIA_ALTO_A], &c[UVRIA_BAIXO_A], f), q = na_beirada(&c[UVRIA_ALTO_B], &c[UVRIA_BAIXO_B], f);
    uvria_CXGSVector32 direcao = diferenca(&q, &p);
    float inverso = 1.0f / comprimento(direcao);
    direcao = (uvria_CXGSVector32){ direcao.x * inverso, direcao.y * inverso, direcao.z * inverso };

    float baixo = comprimento(diferenca(&c[UVRIA_BAIXO_B], &c[UVRIA_BAIXO_A])), alto = comprimento(diferenca(&c[UVRIA_ALTO_B], &c[UVRIA_ALTO_A]));
    double largura = uvria_XMATH_InterpolateClampFloat((float)qual, 0.0f, (float)s->fileiras, alto > baixo ? alto : baixo, alto > baixo ? baixo : alto);
    float comprido = (float)(largura - uvria_fmod(largura, UVRIA_LUGAR));       /* só lugares inteiros */
    if (comprido < UVRIA_LUGAR) comprido = UVRIA_LUGAR;

    uvria_Fileira_3 *fila = &s->fileira[qual];
    fila->comprimento = comprido;
    fila->posicao = (uvria_CXGSVector32){ p.x, p.y + UVRIA_ALTURA_TORCEDOR, p.z };
    fila->fim = anda(&fila->posicao, &direcao, comprido);
    fila->base = p;
    fila->fim_base = anda(&fila->base, &direcao, comprido);

    int32_t vazios = s->lugares - s->lotacao * s->lugares / 100;
    int32_t onde = uvria_XSYS_Random(vazios);
    float lugares = (float)s->lugares, vago = comprido * (float)vazios;
    int32_t lado = s->lado;
    uvria_LinhaTorcida_3 linha = { p, direcao, 0.0f, lado == 1 ? 0.5f : 0.0f };
    do linha.u = (float)uvria_XSYS_RandomNoSync(UVRIA_QUADROS_ONDA) * 0.024390243f; while (linha.u == u_anterior);
    float ocupado = comprido - vago / lugares;
    if (blocos >= 2) {                                              /* os lugares vagos viram um corredor no meio */
        vago = vago / (float)s->lugares;
        float primeiro = uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG, 1.0f, ocupado - vago), de = 0.0f;
        for (int32_t i = 0; i < blocos; i++) {
            if (i) de = primeiro + vago + de;
            poe_bloco(este, s, m, &linha, de, i ? comprido - primeiro - vago : primeiro);
        }
    } else if (blocos == 1) {
        poe_bloco(este, s, m, &linha, comprido * (float)onde / lugares, ocupado);
    }
    return linha.u;
}

static uvria_CXGSVertexList *cria_malha(int32_t vertices, const char *shader, const char *textura)
{
    uvria_MaterialIndicador material;
    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .cor = 4, .modo_uv = 2, .escala = 1.0f, .capacidade = vertices};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    memset(&material, 0, sizeof material);
    strcpy(material.shader, shader);
    material.total_texturas = 1;
    strcpy(material.caminho, textura);
    config.material = &material;
    return uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_CXGSVertexList), 0, 0), &config);
}

static void monta_malha(uvria_CrowdStand_3 *este, int32_t lado, const uvria_BlocoTorcida_3 *blocos)
{
    if (!este->vertices[lado]) return;
    este->torcida[lado] = cria_malha(este->vertices[lado], "crowd_anim", "PKG:/Data/models/SpecialFX/crowd.png");
    uvria_CXGSVertexList_Lock(este->torcida[lado]);
    uvria_travada_torcida = este->torcida[lado]->dados;
    for (int32_t i = 0; i < este->vertices[lado] / 4; i++)
        for (int32_t j = 0; j < 4; j++) uvria_CXGSVertexList_AddVertex(este->torcida[lado], &blocos[i].v[j]);
    uvria_CXGSVertexList_Unlock_todos(este->torcida[lado]);
}

/* Um fiscal em pé numa das pontas da fileira. */
static void poe_fiscal(uvria_BlocoTorcida_3 *bloco, const uvria_Fileira_3 *fila, const uvria_Montagem_3 *m, float luz)
{
    int32_t figura = uvria_XSYS_RandomNoSync(2);
    bool na_outra_ponta = uvria_XSYS_RandomNoSync(2) != 0;
    uvria_CXGSVector32 d = diferenca(&fila->fim, &fila->posicao), pontos[4];
    float inverso = 1.0f / comprimento(d);
    d = (uvria_CXGSVector32){ d.x * inverso * 0.833333313f, d.y * inverso * 0.833333313f, d.z * inverso * 0.833333313f };
    if (na_outra_ponta) {
        pontos[0] = fila->fim;
        pontos[1] = anda(&fila->fim, &d, 1.0f);
        pontos[2] = fila->fim_base;
        pontos[3] = anda(&fila->fim_base, &d, 1.0f);
    } else {
        pontos[0] = diferenca(&fila->posicao, &d);
        pontos[1] = fila->posicao;
        pontos[2] = diferenca(&fila->base, &d);
        pontos[3] = fila->base;
    }
    uint32_t cor[4];
    cor[0] = sombra_em(m, fila->posicao.x, fila->posicao.z, luz);
    cor[1] = sombra_em(m, fila->fim.x, fila->fim.z, luz);
    cor[2] = sombra_em(m, fila->base.x, fila->base.z, luz);
    cor[3] = sombra_em(m, fila->fim_base.x, fila->fim_base.z, luz);
    float u = (float)figura * 0.5f;
    grava_bloco(bloco, pontos, cor, u, u + 0.5f, 0.0f, 1.0f);
}

static void monta_fiscais(uvria_CrowdStand_3 *este, const uvria_Montagem_3 *m)
{
    uvria_BlocosFiscais_3 *blocos = uvria_novo_vetor(sizeof *blocos, 0, 0);
    int32_t usados = 0;
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *s = &este->secoes[i];
        if (!s->lugares) continue;
        for (int32_t j = 0; j < s->fileiras; j++) {
            const uvria_Fileira_3 *fila = &s->fileira[j];
            if (fila->blocos > 1 || uvria_XSYS_RandomNoSync(4) || !(fila->comprimento > 12.0f)) continue;
            poe_fiscal(&blocos->bloco[usados++], fila, m, m->luz * 0.800000012f);
            este->vertices_fiscais += 4;
        }
    }
    if (este->vertices_fiscais) {
        este->fiscais = cria_malha(este->vertices_fiscais, "basic_alpha_col", "PKG:/Data/models/SpecialFX/stewards.png");
        uvria_CXGSVertexList_Lock(este->fiscais);
        for (int32_t i = 0; i < usados; i++)
            for (int32_t j = 0; j < 4; j++) uvria_CXGSVertexList_AddVertex(este->fiscais, &blocos->bloco[i].v[j]);
        uvria_CXGSVertexList_Unlock_todos(este->fiscais);
    }
    if (blocos) uvria_apaga_vetor(blocos);
}

/* _ZN14CGfxCrowdStand5SetupEP9CXGSModel12CXGSMatrix32RK27TCrowdStandDistributionDescPK20TEnvModelDescription @0015fc28
 * : AddModel não usa a descrição, e o compilador da original nem a passou.

 *        uvria_CMatchSetup_ms_tInfo.publico=0..60000 ret(uvria_CGfxEnv_GetStadiumCapacity)=0,1,20000,50000 ret(uvria_XMATH_InterpolateClampFloat)=0.0..60.0 ret(uvria_fmod)=0.0..0.7 ret(uvria_CXGSRandomNumberGenerator_GetFloat)=1.0..10.0
 *        ret(uvria_XSYS_Random)=0..arg ret(uvria_XSYS_RandomNoSync)=0,0,1 ret(uvria_XSYS_RandomNoSync)@41=ciclo:0..40 novo=uvria_Fileira_3,uvria_BlocoTorcida_3|uvria_CXGSVertexList|uvria_BlocosFiscais_3 */
void uvria_CGfxCrowdStand_Setup(uvria_CrowdStand_3 *este, void *modelo, uvria_CXGSMatrix32 matriz, const uvria_DistribuicaoCrowd_3 *distribuicao, const uvria_DescCrowd_3 *descricao)
{
    volatile float nunca_gravado[6];                                /* defeito da original: a caixa local entra com o resto sem valor */
    int32_t capacidade = uvria_CGfxEnv_GetStadiumCapacity(NULL), ocupacao = 100, total = 0, por_lado[2] = {0, 0};
    if (capacidade) ocupacao = uvria_XMATH_Clamp(uvria_divisao_inteira(uvria_CMatchSetup_ms_tInfo.publico * 100, capacidade), 0, 100);
    este->distribuicao = *distribuicao;
    uvria_Montagem_3 m = {0};
    m.luz = uvria_CMatchSetup_ms_tInfo.hora_do_dia ? 0.699999988f : descricao->ao_sol ? 0.5f : 0.25f;
    m.sombra = uvria_textura_sombra_estadio;
    uvria_CGfxCrowdStand_AddModel(este, modelo, matriz, descricao);
    if (!este->quantas) return;
    uvria_CGfxCrowdStand_SortSections(este);
    este->total_fileiras = este->total_blocos = 0;
    for (int32_t i = 0; i < este->quantas; i++) {
        este->secoes[i].fileira = NULL;
        total += este->secoes[i].fileiras;
        este->secoes[i].lado = este->distribuicao.lado;
    }
    uvria_Fileira_3 *livre = este->fileiras = uvria_novo_vetor(bytes_vetor(total, sizeof *livre), 0, 0);
    uvria_CXGSVector32 minimo = { UVRIA_LIMITE, UVRIA_LIMITE, UVRIA_LIMITE }, maximo = { -UVRIA_LIMITE, -UVRIA_LIMITE, -UVRIA_LIMITE };
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *s = &este->secoes[i];
        if (!tem_lugar(s)) continue;
        for (int32_t j = 0; j < UVRIA_CANTOS; j++) cresce(&minimo, &maximo, &s->canto[j]);
        prepara_secao(este, s, livre, descricao);
        livre += s->fileiras;
        por_lado[s->lado] += s->fileiras;
        este->total_fileiras += s->fileiras;
    }
    uvria_CGfxCrowdStand_CalculateSectionAttendancePercentages(este, ocupacao);
    este->minimo = minimo;
    este->maximo = maximo;
    for (int32_t i = 0; i < 6; i++) este->desconhecido_18[i] = nunca_gravado[i];
    este->caixa_pronta = true;
    for (int32_t i = 0; i < este->quantas; i++) {                   /* metade das fileiras largas ganha um corredor */
        uvria_Secao_3 *s = &este->secoes[i];
        for (int32_t j = 0; j < s->fileiras; j++) {
            if (uvria_XSYS_RandomNoSync(2) || s->lugares <= 10) continue;
            s->fileira[j].blocos = 2;
            por_lado[s->lado]++;
            s->blocos++;
        }
    }
    este->vertices_fiscais = este->vertices[0] = este->vertices[1] = 0;
    for (int32_t i = 0; i < 2; i++)
        if (por_lado[i]) m.blocos[i] = uvria_novo_vetor(bytes_vetor(por_lado[i], sizeof(uvria_BlocoTorcida_3)), 0, 0);
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *s = &este->secoes[i];
        float u = 0.0f;
        if (!tem_lugar(s)) continue;
        s->primeiro_bloco = este->vertices[s->lado] / 4;
        for (int32_t j = 0; j < s->fileiras; j++) u = monta_fileira(este, s, j, &m, u);
    }
    for (int32_t i = 0; i < 2; i++) monta_malha(este, i, m.blocos[i]);
    for (int32_t i = 0; i < 2; i++)
        if (m.blocos[i]) uvria_apaga_vetor(m.blocos[i]);
    monta_fiscais(este, &m);
}

UVRIA_JOGO(_Z18QSortSectionHeightPKvS0_) extern int uvria_QSortSectionHeight(const uvria_SecaoOrdenada_3 *a, const uvria_SecaoOrdenada_3 *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_SecaoOrdenada_3 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_SecaoOrdenada_3 *, const uvria_SecaoOrdenada_3 *));

/* Todas as seções começam com público - 50; as de baixo enchem primeiro, um degrau de 16 m por vez, até bater o público pedido. */
static int32_t separa_degraus(const uvria_CrowdStand_3 *este, uvria_SecaoOrdenada_3 *ordem, int32_t inicial)
{
    int32_t lugares = 0, degrau = 0;
    float base = -1.0f;
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *s = ordem[i].secao;
        ordem[i].degrau = degrau;
        s->lotacao = inicial;
        lugares += s->lugares * s->fileiras;
        if (base == -1.0f) base = ordem[i].altura;
        if (ordem[i].altura - base > 16.0f) {
            base = ordem[i].altura;
            degrau++;
        }
    }
    return lugares;
}
static bool enche_degrau(const uvria_CrowdStand_3 *este, const uvria_SecaoOrdenada_3 *ordem, int32_t degrau, int32_t *sentados)
{
    bool cheio = true;
    *sentados = 0;
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *s = ordem[i].secao;
        if (ordem[i].degrau == degrau) {
            s->lotacao = uvria_XMATH_Clamp(s->lotacao + 5, 0, 100);
            if (s->lotacao < 100) cheio = false;
        }
        *sentados += s->fileiras * s->lotacao * s->lugares / 100;
    }
    return cheio;
}

/* _ZN14CGfxCrowdStand37CalculateSectionAttendancePercentagesEi @001625f8
*/
void uvria_CGfxCrowdStand_CalculateSectionAttendancePercentages(uvria_CrowdStand_3 *este, int32_t publico)
{
    uvria_SecaoOrdenada_3 *ordem = uvria_novo_vetor((uint32_t)este->quantas * sizeof *ordem, 0, 0);
    for (int32_t i = 0; i < este->quantas; i++) ordem[i] = (uvria_SecaoOrdenada_3){&este->secoes[i], este->secoes[i].centro.y, 0};
    uvria_qsort(ordem, (uint32_t)este->quantas, sizeof *ordem, uvria_QSortSectionHeight);
    const int32_t pedido = separa_degraus(este, ordem, uvria_XMATH_Clamp(publico - 50, 0, 100)) * publico;
    if (pedido >= 100) {
        int32_t degrau = 0, sentados;
        do {
            if (enche_degrau(este, ordem, degrau, &sentados)) degrau++;
        } while (sentados < pedido / 100);
    }
    if (ordem) uvria_apaga_vetor(ordem);
}
