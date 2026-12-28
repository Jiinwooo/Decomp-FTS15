/* Rede do gol: compactar e interpolar os nós para o replay e pôr tudo em repouso. */
#include "uvria_GFXNET.h"
#include "uvria_CXGSPhys_3.h"
#include "uvria_CXGSFile.h"
#pragma STDC FP_CONTRACT OFF
typedef struct {
    void *trave; uvria_CXGSVector32 *repouso; uvria_DeslocRede *atual, *proximo;
    float mistura; int32_t textura; void *modelo, *arvore; uvria_MundoFisico_3 *fisica[2];
} uvria_EstadoRede_3;
UVRIA_LAYOUT32(uvria_EstadoRede_3, fisica, 0x20);
UVRIA_JOGO(dado_00703d10) extern uvria_EstadoRede_3 uvria_estadoRede;
UVRIA_JOGO(dado_00703e68) extern uvria_CXGSVector32 uvria_repousoRede[2][109];
UVRIA_JOGO(G_tReplayGoalNet) extern uvria_DeslocRede uvria_G_tReplayGoalNet[240*2*109];
UVRIA_JOGO(GFXNET_bBallCollided) extern uint8_t uvria_GFXNET_bBallCollided;
UVRIA_JOGO(GFXNET_iBallCollidedFrames) extern int32_t uvria_GFXNET_iBallCollidedFrames;
typedef struct {            /* CXGSRigidBody: só o que a rede reinicia */
    uvria_CXGSVector32 posicao;
    uint8_t desconhecido_0c[0x10];
    uvria_CXGSVector32 impulso;                         /* 0x1c, metros por segundo */
    uint8_t desconhecido_28[0x48];
    struct { uint32_t opaco[66 + UVRIA_PONTEIROS(14) / 4]; } casco;
    uint8_t em_contato, desconhecido_179, desconhecido_17a[0x36];
    uvria_CXGSVector32 impulso_antes, velocidade;       /* 0x1b0 */
    uint8_t desconhecido_1c8[0x70], dormindo;
} uvria_CorpoBola_3;
UVRIA_LAYOUT32(uvria_CorpoBola_3, casco, 0x70);
UVRIA_LAYOUT32(uvria_CorpoBola_3, em_contato, 0x178);
UVRIA_LAYOUT32(uvria_CorpoBola_3, velocidade, 0x1bc);
UVRIA_LAYOUT32(uvria_CorpoBola_3, dormindo, 0x238);
UVRIA_JOGO(GFXNET_pFootballRigidBody) extern uvria_CorpoBola_3 *uvria_GFXNET_pFootballRigidBody[2];
UVRIA_JOGO(_ZN8CXGSHull11SetPositionERK12CXGSVector32) extern void uvria_CXGSHull_SetPosition(void *este, const uvria_CXGSVector32 *nova);
UVRIA_JOGO(_ZN8CXGSPhys24ProcessPhysParticlesWithEPFvP16CXGSPhysParticleE) extern void uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_MundoFisico_3 *este, void (*visita)(uvria_ParticulaRede *));
UVRIA_JOGO(func_0016d068) extern void uvria_GFXNET_RestaurarParticula(uvria_ParticulaRede *particula);

static int16_t compacta(float distancia)        /* dois metros em 16 bits, sem estourar */
{
    float x = distancia * 16383.5f;
    int32_t v = x != x ? 0 : x >= 0x1p31f ? INT32_MAX : x <= -0x1p31f ? INT32_MIN : (int32_t)x;
    return (int16_t)(v < -0x7fff ? -0x7fff : v > 0x7fff ? 0x7fff : v);
}
/* FUN_0017ce78 @0016ce78
*/
void uvria_GFXNET_CompactarParticula(const uvria_ParticulaRede *particula)
{
    if (uvria_estadoRede.atual < uvria_G_tReplayGoalNet || uvria_estadoRede.atual >= uvria_G_tReplayGoalNet + 240*2*109) return;
    uvria_CXGSVector32 p = particula->posicao;
    const uvria_CXGSVector32 *base = uvria_estadoRede.repouso;
    uvria_DeslocRede *d = uvria_estadoRede.atual;
    d->x = compacta(p.x - base->x);
    d->y = compacta(p.y - base->y);
    d->z = compacta(p.z - base->z);
    ++uvria_estadoRede.atual;
    ++uvria_estadoRede.repouso;
}

static float entre(float base, int16_t atual, int16_t proximo, float t)
{
    const float escala = 2.0f / 32767.0f;
    float fim = base + (float)proximo * escala;
    return fim + (base + (float)atual * escala - fim) * t;
}
/* FUN_0017d1dc @0016d1dc
*/
void uvria_GFXNET_InterpolarParticula(uvria_ParticulaRede *particula)
{
    uvria_DeslocRede a = *uvria_estadoRede.atual++, b = *uvria_estadoRede.proximo++;
    uvria_CXGSVector32 base = *uvria_estadoRede.repouso++;
    float t = uvria_estadoRede.mistura;
    particula->posicao = (uvria_CXGSVector32){ entre(base.x, a.x, b.x, t), entre(base.y, a.y, b.y, t), entre(base.z, a.z, b.z, t) };
}

static void repousa_bola(uvria_CorpoBola_3 *corpo, const uvria_CXGSVector32 *zero)
{
    corpo->posicao = *zero;
    uvria_CXGSHull_SetPosition(&corpo->casco, zero);
    corpo->em_contato = 0;
    corpo->dormindo = 1;
    corpo->velocidade = (uvria_CXGSVector32){0, 0, 0};
}
/* _Z12GFXNET_Resetv @0016dc3c
 * : defeito da original: o estado do replay fica apontando para um vetor local que já não existe.
*/
void uvria_GFXNET_Reset(void)
{
    uvria_CXGSVector32 zero = {0, 0, 0};
    uvria_GFXNET_iBallCollidedFrames = 0;
    uvria_GFXNET_bBallCollided = 0;
    repousa_bola(uvria_GFXNET_pFootballRigidBody[0], &zero);
    repousa_bola(uvria_GFXNET_pFootballRigidBody[1], &zero);
    uvria_DeslocRede parada[2][109];
    memset(parada, 0, sizeof parada);
    for (int32_t lado = 0; lado < 2; ++lado) {
        uvria_estadoRede.repouso = uvria_repousoRede[lado];
        uvria_estadoRede.atual = parada[lado];
        uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_estadoRede.fisica[lado], uvria_GFXNET_RestaurarParticula);
    }
}

typedef struct { uint8_t desconhecido_0[0x48 + UVRIA_PONTEIROS(1)]; uint8_t livre; } uvria_NoTecido_3;
typedef struct {
    uint8_t desconhecido_0[0x30 + UVRIA_PONTEIROS(6)];
    int32_t colunas, linhas;
    uint8_t desconhecido_38[0x50];
    uvria_NoTecido_3 **nos;                             /* 0x88 */
    uint8_t desconhecido_8c[0xc + UVRIA_PONTEIROS(1)];
    void (*bateu)(uvria_CXGSVector32 ponto, uvria_CXGSVector32 normal, void *corpo, void *usuario, uint16_t contato);
    void *usuario;                                      /* 0x9c */
} uvria_TecidoRede_3;
UVRIA_LAYOUT32(uvria_TecidoRede_3, colunas, 0x30);
UVRIA_LAYOUT32(uvria_TecidoRede_3, nos, 0x88);
UVRIA_LAYOUT32(uvria_TecidoRede_3, usuario, 0x9c);
UVRIA_JOGO(dado_00703d38) extern uvria_TecidoRede_3 *uvria_tecidosRede[2][4];
UVRIA_JOGO(dado_00703d68) extern char uvria_texturaRede[256];
UVRIA_JOGO(_ZN8CXGSPhys8AddClothER20CXGSCloth_InitParams) extern uvria_TecidoRede_3 *uvria_CXGSPhys_AddCloth(void *este, const uvria_ConfigTecido_3 *config);
UVRIA_JOGO(_Z24GFXNET_CollisionCallback12CXGSVector32S_P13CXGSRigidBodyPvt) extern void uvria_GFXNET_CollisionCallback(uvria_CXGSVector32 ponto, uvria_CXGSVector32 normal, void *corpo, void *usuario, uint16_t contato);

static uvria_TecidoRede_3 *pano(void *fisica, uvria_ConfigTecido_3 *config, float largura, float altura,
                                uvria_CXGSVector32 a, uvria_CXGSVector32 b, uvria_CXGSVector32 c, uvria_CXGSVector32 d)
{
    config->quina[0] = a; config->quina[1] = b; config->quina[2] = c; config->quina[3] = d;
    config->largura = largura;
    config->altura = altura;
    uvria_TecidoRede_3 *tecido = uvria_CXGSPhys_AddCloth(fisica, config);
    tecido->bateu = uvria_GFXNET_CollisionCallback;
    tecido->usuario = NULL;
    return tecido;
}

/* FUN_0017d7ac @0016d7ac
 * Os quatro panos do gol (fundo, teto, esquerda e direita); as emendas ficam presas.
*/
void uvria_GFXNET_CriarPanos(void *fisica, int32_t lado, uvria_TecidoRede_3 **panos)
{
    const float x = 4.0f, alto = 0x1.55566cp+1f, comprimento = 11.2f, profundidade = 3.5f, altura = 0x1.dddf64p+1f;
    float sentido = (float)(lado * 2 - 1);
    float frente = sentido * 55.0f, fundo = frente + sentido * 2.5f;
    uvria_ConfigTecido_3 config = {
        .desconhecido_30 = 1.6f, .desconhecido_34 = 1, .desconhecido_35 = 1, .textura = uvria_texturaRede,
        .desconhecido_48 = 0.05f, .desconhecido_4c = 0.1f, .desconhecido_50 = 0.3f, .desconhecido_54 = 240.0f, .desconhecido_58 = 0.6f,
        .gravidade = {0, -9.8f, 0},
    };
    uvria_TecidoRede_3 *atras = pano(fisica, &config, comprimento, altura,
        (uvria_CXGSVector32){-x, alto, fundo}, (uvria_CXGSVector32){x, alto, fundo}, (uvria_CXGSVector32){-x, 0, fundo}, (uvria_CXGSVector32){x, 0, fundo});
    config.desconhecido_36 = 1;
    uvria_TecidoRede_3 *teto = pano(fisica, &config, comprimento, profundidade,
        (uvria_CXGSVector32){-x, alto, fundo}, (uvria_CXGSVector32){x, alto, fundo}, (uvria_CXGSVector32){-x, alto, frente}, (uvria_CXGSVector32){x, alto, frente});
    uvria_TecidoRede_3 *esquerda = pano(fisica, &config, profundidade, altura,
        (uvria_CXGSVector32){-x, alto, fundo}, (uvria_CXGSVector32){-x, alto, frente}, (uvria_CXGSVector32){-x, 0, fundo}, (uvria_CXGSVector32){-x, 0, frente});
    uvria_TecidoRede_3 *direita = pano(fisica, &config, profundidade, altura,
        (uvria_CXGSVector32){x, alto, frente}, (uvria_CXGSVector32){x, alto, fundo}, (uvria_CXGSVector32){x, 0, frente}, (uvria_CXGSVector32){x, 0, fundo});

    int32_t colunas = teto->colunas, linhas = teto->linhas, linhas_atras = atras->linhas;
    teto->nos[0]->livre = 0;
    teto->nos[colunas / 2]->livre = 0;
    teto->nos[colunas - 1]->livre = 0;
    for (int32_t i = 0; i < colunas; ++i) {
        teto->nos[(linhas - 1) * teto->colunas + i]->livre = 0;
        atras->nos[(linhas_atras - 1) * atras->colunas + i]->livre = 0;
    }
    for (int32_t i = 0; linhas_atras > 1 && i < linhas_atras - 1; ++i) {
        esquerda->nos[esquerda->colunas * i + linhas - 1]->livre = 0;
        direita->nos[direita->colunas * i]->livre = 0;
    }
    for (int32_t i = 0; linhas > 1 && i < linhas - 1; ++i) {
        esquerda->nos[(linhas_atras - 1) * esquerda->colunas + i + 1]->livre = 0;
        direita->nos[(linhas_atras - 1) * direita->colunas + i]->livre = 0;
    }
    panos[0] = atras;
    panos[1] = teto;
    panos[2] = esquerda;
    panos[3] = direita;
}

typedef struct { uint32_t desconhecido_0; uint8_t padrao[0x58 + UVRIA_PONTEIROS(1)]; } uvria_OpcoesGlobais_3;
typedef struct { int32_t a, b, c, material; } uvria_TrianguloColisao_3;
typedef struct { float x, y, z, reserva; } uvria_VerticeColisao_3;
UVRIA_JOGO(dado_006c32f0) extern int32_t uvria_texturaRedeCarregada;
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXNET_bDoBallPhys) extern bool uvria_GFXNET_bDoBallPhys;
UVRIA_JOGO(GFXNET_STATIC_VERTS_FILE) extern const char *uvria_GFXNET_STATIC_VERTS_FILE;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *este, const char *caminho, const void *opcoes);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *arquivo, const char *pasta, int32_t opcoes, bool a, bool b);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CXGSPhysC2Efiiii) extern uvria_MundoFisico_3 *uvria_CXGSPhys_cria(uvria_MundoFisico_3 *este, float passo, int32_t corpos, int32_t particulas, int32_t molas, int32_t tecidos);
UVRIA_JOGO(_ZN8CXGSPhys19SetPhysMaterialListEPK16TXGSPhysMateriali) extern void uvria_CXGSPhys_SetPhysMaterialList(void *este, const uvria_MatFisico *lista, int32_t quantos);
UVRIA_JOGO(_ZN8CXGSPhys12AddRigidBodyEP9CXGSModelPKc) extern uvria_CorpoBola_3 *uvria_CXGSPhys_AddRigidBody(void *este, void *modelo, const char *nome);
UVRIA_JOGO(_ZN13CXGSRigidBody7SetMassEf) extern void uvria_CXGSRigidBody_SetMass(uvria_CorpoBola_3 *este, float massa);
UVRIA_JOGO(_ZN13CXGSRigidBody7SetDragEf) extern void uvria_CXGSRigidBody_SetDrag(uvria_CorpoBola_3 *este, float arrasto);
UVRIA_JOGO(_ZN13CXGSRigidBody10SetInertiaEf) extern void uvria_CXGSRigidBody_SetInertia(uvria_CorpoBola_3 *este, float inercia);
UVRIA_JOGO(_ZN10CXGSKDTreeC1EP17CXGSCollisionVertiP13TXGSKDTreeTriiPjj) extern uvria_ArvoreColisao_3 *uvria_CXGSKDTree_cria(uvria_ArvoreColisao_3 *este, const uvria_VerticeColisao_3 *vertices, int32_t nv, const uvria_TrianguloColisao_3 *triangulos, int32_t nt, uint32_t *indices, uint32_t opcoes);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);

/* _Z11GFXNET_Initv @0016d32c
*/
void uvria_GFXNET_Init(void)
{
    static const uvria_MatFisico MATERIAL = {1.7f, 0.5f, 0};
    const uvria_TrianguloColisao_3 CHAO[2] = {{0, 1, 2, 0}, {1, 3, 2, 0}};
    uvria_estadoRede.textura = uvria_XSYS_Random(5);
    bool quadrada = uvria_XSYS_Random(2) != 0;
    sprintf(uvria_texturaRede, quadrada ? "data/models/goal/net_square%i.png" : "data/models/goal/net%i.png", uvria_estadoRede.textura);
    uvria_texturaRedeCarregada = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, uvria_texturaRede, uvria_g_tGlobalTexLoadOptions.padrao);
    if (!uvria_estadoRede.modelo) uvria_estadoRede.modelo = uvria_CModelManager_LoadModel("data/models/physball/ball.xgm", "data/models/physball/", 0, false, false);
    for (int32_t lado = 0; lado < 2; ++lado) {
        if (uvria_estadoRede.fisica[lado]) continue;
        uvria_MundoFisico_3 *mundo = uvria_novo(sizeof *mundo, 0, 0);
        uvria_estadoRede.fisica[lado] = uvria_CXGSPhys_cria(mundo, 1.0f / 120.0f, 1, 109, 500, 8);
        uvria_CXGSPhys_SetPhysMaterialList(uvria_estadoRede.fisica[lado], &MATERIAL, 0);
        uvria_GFXNET_pFootballRigidBody[lado] = uvria_CXGSPhys_AddRigidBody(uvria_estadoRede.fisica[lado], uvria_estadoRede.modelo, NULL);
        uvria_CXGSRigidBody_SetMass(uvria_GFXNET_pFootballRigidBody[lado], 0.43f);
        uvria_CXGSRigidBody_SetDrag(uvria_GFXNET_pFootballRigidBody[lado], 0.1f);
        uvria_CXGSRigidBody_SetInertia(uvria_GFXNET_pFootballRigidBody[lado], 0.008f);
        uvria_GFXNET_pFootballRigidBody[lado]->desconhecido_179 = 0;
    }
    uvria_GFXNET_bDoBallPhys = false;
    uvria_GFXNET_bBallCollided = 0;
    uvria_GFXNET_iBallCollidedFrames = 0;
    if (!uvria_estadoRede.arvore) {
        const uvria_VerticeColisao_3 quinas[4] = {{100, 0, -100, 0}, {-100, 0, -100, 0}, {100, 0, 100, 0}, {-100, 0, 100, 0}};
        uvria_ArvoreColisao_3 *arvore = uvria_novo(sizeof *arvore, 0, 0);
        uvria_estadoRede.arvore = uvria_CXGSKDTree_cria(arvore, quinas, 4, CHAO, 2, NULL, 0x4000);
        uvria_estadoRede.fisica[0]->arvore = uvria_estadoRede.arvore;
        uvria_estadoRede.fisica[1]->arvore = uvria_estadoRede.arvore;
    }
    uvria_GFXNET_CriarPanos(uvria_estadoRede.fisica[0], 0, uvria_tecidosRede[0]);
    uvria_GFXNET_CriarPanos(uvria_estadoRede.fisica[1], 1, uvria_tecidosRede[1]);
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(uvria_GFXNET_STATIC_VERTS_FILE, "rb", 0);
    if (arquivo && arquivo->vt->aberto(arquivo)) {
        arquivo->vt->Read(arquivo, uvria_repousoRede, sizeof uvria_repousoRede);
        arquivo->vt->destroi_e_apaga(arquivo);
    }
}

typedef struct {
    uvria_TPoint3D posicao, velocidade;                 /* em 1/32768 de metro, por quadro */
    uint8_t desconhecido_18[0x6c];
    uvria_TPoint antes;                                 /* 0x84 */
    uint8_t desconhecido_8c[0x58];
} uvria_BolaRede_3;
UVRIA_TAMANHO_FIXO(uvria_BolaRede_3, 0xe4);
typedef struct {
    uint32_t quadro;
    uint8_t desconhecido_4[0x8a00 - 4 + UVRIA_PONTEIROS(93)];
    int32_t estado, situacao;                           /* 0x8a00 */
    uint8_t desconhecido_8a08[0x83];
    uint8_t dentro_do_gol;                              /* 0x8a8b */
} uvria_JogoRede_3;
UVRIA_LAYOUT32(uvria_JogoRede_3, dentro_do_gol, 0x8a8b);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(cBall) extern uvria_BolaRede_3 uvria_cBall;
UVRIA_JOGO(tGame) extern uvria_JogoRede_3 uvria_tGame;
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int32_t uvria_XMATH_Distance(const uvria_TPoint3D *a, const uvria_TPoint3D *b);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_ZN8CXGSPhys6UpdateEfPFvvE) extern void uvria_CXGSPhys_Update(uvria_MundoFisico_3 *este, float passo, void (*aviso)(void));
UVRIA_JOGO(_ZN5CBall9CalcSpeedEv) extern void uvria_CBall_CalcSpeed(uvria_BolaRede_3 *este);
UVRIA_JOGO(_ZN5CBall12PlayNetSoundEv) extern void uvria_CBall_PlayNetSound(uvria_BolaRede_3 *este);

static int32_t inteiro(float x) { if (x != x) return 0; if (x >= 0x1p31f) return INT32_MAX; if (x <= -0x1p31f) return INT32_MIN; return (int32_t)x; }
static int32_t modulo(int32_t x) { return x < 0 ? (int32_t)(0u - (uint32_t)x) : x; }
static int32_t menos(int32_t x, int32_t y) { return (int32_t)((uint32_t)x - (uint32_t)y); }
static void leva_corpo(uvria_CorpoBola_3 **lugar, float x, float y, float z, const uvria_CXGSVector32 *impulso)
{
    uvria_CorpoBola_3 *corpo = *lugar;
    uvria_CXGSVector32 posicao = {x, y, z};
    corpo->posicao = posicao;
    uvria_CXGSHull_SetPosition(&corpo->casco, &posicao);
    corpo->em_contato = 0;
    corpo->dormindo = 1;
    corpo->velocidade = (uvria_CXGSVector32){0, 0, 0};
    corpo->impulso = *impulso;
    corpo->impulso_antes = *impulso;
    corpo->em_contato = 0;
}
enum { META = 0x1b8000, FUNDO = 0x1cd555, TRAVE = 0x20000 };       /* linha do gol, fundo da rede e meia largura */
static bool dentro_da_rede(int32_t y) { return (uint32_t)menos(modulo(y), META + 1) <= 0x15553; }

/* _Z13GFXNET_Updatev @0016df34

 * uvria_cBall.posicao.x=-300000,-196608,-131073,-131072,0,5,131072,196607,300000 uvria_cBall.posicao.y=-1880000,-1808487,-1802240,-655361,-655360,0,655360,655361,1802240,1808486,1808487,1808488,1880000,1890000 uvria_cBall.posicao.z=0,90000,152916,152917,200000
 * uvria_cBall.velocidade.x=-40000..40000 uvria_cBall.velocidade.y=-40000..40000 uvria_cBall.velocidade.z=-40000..40000
 * uvria_GFXNET_pFootballRigidBody.posicao.x=-6.0..6.0 uvria_GFXNET_pFootballRigidBody.posicao.y=1.8..3.6 uvria_GFXNET_pFootballRigidBody.posicao.z=-60,-58,-57,-56,-55,-50,50,55,56,57,58,60
 * impulso.x=-60.0..60.0 impulso.y=-1.0..1.0 impulso.z=-60.0..60.0
 * antes.x=-140000,-131072,-126977,-126976,-126975,0,126975,126976,126977,131072,140000 antes.y=-1900000,-1889622,-1889621,-1889620,0,1889620,1889621,1889622,1900000 */
void uvria_GFXNET_Update(void)
{
    if (uvria_CReplay_Playing()) return;
    uvria_BolaRede_3 *bola = &uvria_cBall;
    const float METRO = 0x1p-15f;
    uint32_t lado = bola->posicao.y > 20 * 0x8000 ? 1 : bola->posicao.y < -20 * 0x8000 ? 0 : uvria_tGame.quadro & 1;
    uvria_CorpoBola_3 **corpo = &uvria_GFXNET_pFootballRigidBody[lado];
    if (uvria_GFXNET_iBallCollidedFrames != 0) {
        uvria_TPoint3D onde = {inteiro(-((*corpo)->posicao.x * 32768.0f)), inteiro((*corpo)->posicao.z * 32768.0f), inteiro((*corpo)->posicao.y * 32768.0f)};
        if (uvria_XMATH_Distance(&onde, &bola->posicao) > 0x1000) uvria_GFXNET_iBallCollidedFrames = 0;
    }
    if (uvria_GFXNET_iBallCollidedFrames == 0) {        /* a bola do jogo manda na bola da física */
        uvria_TPoint3D p = bola->posicao;
        uvria_CXGSVector32 impulso;
        float vz = (float)bola->velocidade.y * METRO * 60.0f, vy = (float)bola->velocidade.z * METRO * 60.0f;
        impulso.x = uvria_XMATH_ClampFloat((float)bola->velocidade.x * -METRO * 60.0f, -60.0f, 60.0f);
        impulso.y = uvria_XMATH_ClampFloat(vy, -60.0f, 60.0f);
        impulso.z = uvria_XMATH_ClampFloat(vz, -60.0f, 60.0f);
        leva_corpo(corpo, (float)p.x * -METRO, (float)p.z * METRO, (float)p.y * METRO, &impulso);
    }
    bool perto = modulo(bola->posicao.y) >= META && bola->posicao.z <= 0x25554 && modulo(bola->posicao.x) < 0x30000;
    uvria_CXGSPhys_Update(uvria_estadoRede.fisica[lado], perto ? 1.0f / 60.0f : 1.0f / 120.0f, NULL);
    if (uvria_GFXNET_iBallCollidedFrames == 0 || modulo(bola->posicao.y) < 0x1b9867) return;
    if (uvria_tGame.estado == 1 && uvria_tGame.situacao == 1) return;

    --uvria_GFXNET_iBallCollidedFrames;                 /* e agora a bola da física manda na do jogo */
    uvria_CXGSVector32 p = (*corpo)->posicao, v = (*corpo)->impulso;
    bola->velocidade.y = inteiro(v.z / 60.0f * 32768.0f);
    bola->velocidade.z = inteiro(v.y / 60.0f * 32768.0f);
    bola->posicao.x = inteiro(-(p.x * 32768.0f));
    bola->posicao.y = inteiro(p.z * 32768.0f);
    bola->posicao.z = inteiro(p.y * 32768.0f);
    bola->velocidade.x = inteiro(-(v.x / 60.0f * 32768.0f));
    uvria_CBall_CalcSpeed(bola);
    uvria_CBall_PlayNetSound(bola);
    uvria_GFXNET_bBallCollided = 0;

    bool bateu = false;
    if (!uvria_tGame.dentro_do_gol) {                   /* por fora da rede: não deixa entrar */
        if (bola->posicao.x > -TRAVE && bola->antes.x <= -0x1f000 && dentro_da_rede(bola->posicao.y)) {
            bola->posicao.x = -TRAVE;
            bola->velocidade.x = -modulo(bola->velocidade.x / 8);
            bateu = true;
        }
        if (bola->posicao.x < TRAVE && bola->antes.x >= 0x1f000 && dentro_da_rede(bola->posicao.y)) {
            bola->posicao.x = TRAVE;
            bola->velocidade.x = modulo(bola->velocidade.x / 8);
            bateu = true;
        }
        if (bola->posicao.y > -FUNDO && bola->antes.y <= -FUNDO && modulo(bola->posicao.x) < TRAVE) {
            bola->posicao.y = -FUNDO;
            bola->velocidade.y = -modulo(bola->velocidade.y / 8);
            bateu = true;
        }
        if (bola->posicao.y < FUNDO && bola->antes.y >= FUNDO && modulo(bola->posicao.x) < TRAVE) {
            bola->posicao.y = FUNDO;
            bola->velocidade.y = modulo(bola->velocidade.y / 8);
            bateu = true;
        }
        if (bola->posicao.z < 0x17555 && modulo(bola->posicao.x) < TRAVE && dentro_da_rede(bola->posicao.y)) {
            bola->posicao.z = 0x17555;
            if (bola->velocidade.z <= 0xc4) bola->velocidade.z = modulo(bola->velocidade.z / 2) + 0xc4;
            bateu = true;
        }
    } else {                                            /* por dentro: não deixa sair */
        if (bola->posicao.x < -TRAVE) {
            bola->posicao.x = -TRAVE;
            bola->velocidade.x = modulo(bola->velocidade.x / 8);
            bateu = true;
        } else if (bola->posicao.x > TRAVE) {
            bola->posicao.x = TRAVE;
            bola->velocidade.x = -modulo(bola->velocidade.x / 8);
            bateu = true;
        }
        if (bola->posicao.y < -FUNDO) {
            bola->posicao.y = -FUNDO;
            bola->velocidade.y = modulo(bola->velocidade.y / 8);
            bateu = true;
        } else if (bola->posicao.y > FUNDO) {
            bola->posicao.y = FUNDO;
            bola->velocidade.y = -modulo(bola->velocidade.y / 8);
            bateu = true;
        }
        int32_t teto = 0x13555 - menos(modulo(bola->posicao.y), META) / 3;
        if (bola->posicao.z > teto) {
            bola->posicao.z = teto;
            if (bola->velocidade.z >= -0x62) bola->velocidade.z = -0x62 - modulo(bola->velocidade.z / 2);
            bateu = true;
        }
    }
    if (bateu) {
        uvria_TPoint3D q = bola->posicao, w = bola->velocidade;
        uvria_CXGSVector32 impulso = {(float)w.x * -METRO * 60.0f, (float)w.z * METRO * 60.0f, (float)w.y * METRO * 60.0f};
        leva_corpo(corpo, (float)q.x * -METRO, (float)q.z * METRO, (float)q.y * METRO, &impulso);
    }
    bola->posicao.x = menos(bola->posicao.x, bola->velocidade.x);
    bola->posicao.y = menos(bola->posicao.y, bola->velocidade.y);
    bola->posicao.z = menos(bola->posicao.z, bola->velocidade.z);
}
