/* Estádio: visibilidade, torcida das seções, modelos, capacidade e texturas. */
#include "uvria_CGfxEnv_3.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSTextureManager.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_CAMPO_X 42.0f                                         /* metade do gramado com a faixa em volta, em metros */
#define UVRIA_CAMPO_Z 60.0f
#define UVRIA_PASTA_ESTADIO "PKG:data/env/stadium/%s"

typedef struct { int32_t lado; bool dividida; } uvria_DistribuicaoEnv_3;

UVRIA_JOGO(_ZN7CGfxEnv14ms_iModelCountE) extern int uvria_CGfxEnv_total_modelos;
UVRIA_JOGO(_ZN7CGfxEnv9ms_tModelE) extern uvria_ModeloEnv_3 uvria_CGfxEnv_modelos[UVRIA_MAX_MODELOS];
UVRIA_JOGO(_ZN7CGfxEnv10ms_tObjectE) extern uvria_ObjetoEnv_3 uvria_CGfxEnv_objetos[64];
UVRIA_JOGO(_ZN7CGfxEnv11ms_tStadiumE) extern uvria_EstadioEnv_3 uvria_CGfxEnv_estadio;
UVRIA_JOGO(_ZN7CGfxEnv19ms_tAvailableModelsE) extern uvria_CatalogoEnv_3 uvria_CGfxEnv_catalogos[UVRIA_CATALOGOS];
UVRIA_JOGO(_ZN7CGfxEnv25ms_iStadiumSectionIndicesE) extern int uvria_CGfxEnv_indices[UVRIA_SECOES];
UVRIA_JOGO(_ZN7CGfxEnv26ms_pStadiumDressingTextureE) extern uvria_CXGSTexture *uvria_CGfxEnv_ms_pStadiumDressingTexture[4];
UVRIA_JOGO(_ZN7CGfxEnv22ms_iStadiumSeatTextureE) extern int uvria_CGfxEnv_textura_assentos;
UVRIA_JOGO(dado_006c006c) extern uvria_DescricaoEnv_3 uvria_descricoes_env[UVRIA_DESCRICOES];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN10CXGSCamera18s_fWidthOverHeightE) extern float uvria_CXGSCamera_s_fWidthOverHeight;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisEnv_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(dado_006f6488) extern uint32_t uvria_id_padrao_env;
UVRIA_JOGO(dado_006f648c) extern uint32_t uvria_guarda_padrao_env;
UVRIA_JOGO(dado_006f6490) extern uint32_t uvria_id_alfa_env;
UVRIA_JOGO(dado_006f6494) extern uint32_t uvria_guarda_alfa_env;
UVRIA_JOGO(dado_006f6498) extern uint32_t uvria_id_assentos_env;
UVRIA_JOGO(dado_006f649c) extern uint32_t uvria_guarda_assentos_env;
UVRIA_JOGO(dado_006f64a0) extern uint32_t uvria_id_decoracao_env;
UVRIA_JOGO(dado_006f64a4) extern uint32_t uvria_guarda_decoracao_env;
UVRIA_JOGO(dado_006f64a8) extern uint32_t uvria_id_decoracao_1_env;
UVRIA_JOGO(dado_006f64ac) extern uint32_t uvria_guarda_decoracao_1_env;

UVRIA_JOGO(_ZN10CXGSCamera19GetForwardDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetForwardDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera17GetRightDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetRightDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera14GetUpDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetUpDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN10CXGSCamera6GetFOVEv) extern float uvria_CXGSCamera_GetFOV(void);
UVRIA_JOGO(_ZN9CGfxCrowd4InitEv) extern void uvria_CGfxCrowd_Init(void);
UVRIA_JOGO(_ZN9CGfxCrowd8AddStandEP9CXGSModel12CXGSMatrix32RK27TCrowdStandDistributionDescPK20TEnvModelDescription15EStadiumSection) extern void uvria_CGfxCrowd_AddStand(void *modelo, uvria_CXGSMatrix32 matriz, const uvria_DistribuicaoEnv_3 *dist, const uvria_DescricaoEnv_3 *desc, int secao);
UVRIA_JOGO(_ZN9CGfxCrowd22CalculateTotalCapacityEv) extern void uvria_CGfxCrowd_CalculateTotalCapacity(void);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float, float, float);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z6strlwrPc) extern char *uvria_strlwr(char *texto);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *, const char *, int, bool, bool);
UVRIA_JOGO(_ZN13CModelManager23CalculateBoundingSphereEP9CXGSModelR12CXGSVector32RfS4_PK12CXGSMatrix32) extern void uvria_CModelManager_CalculateBoundingSphere(void *modelo, uvria_CXGSVector32 *centro, float *raio, float *raio_plano, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN7CGfxEnv27CountModelDressingMaterialsEP9CXGSModel) extern int uvria_CGfxEnv_CountModelDressingMaterials(const void *modelo);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern const uvria_MaterialEnv_3 *uvria_CXGSMaterialManager_GetMaterial(void *, uint16_t);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *gerente, const char *caminho, const uvria_OpcoesTexEnv_3 *opcoes);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uint32_t *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t, int32_t);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj) extern void uvria_FTS2D_DrawTexScaleCol(uvria_CXGSTexture *, float, float, float, float, unsigned);

/* O raio deste canto da tela bate no chão fora do gramado, ou passa por cima dele? */
static bool ve_fora_do_campo(const uvria_CXGSVector32 *olho, uvria_CXGSVector32 frente_cima, uvria_CXGSVector32 lado)
{
    float desce = frente_cima.y + lado.y;
    if (desce > -0.00999999978f) return true;
    if (!(olho->y > 0.0f)) return false;
    float t = olho->y / -desce;
    float z = (frente_cima.z + lado.z) * t + olho->z, x = olho->x + (frente_cima.x + lado.x) * t;
    return z > UVRIA_CAMPO_Z || x < -UVRIA_CAMPO_X || x > UVRIA_CAMPO_X || z < -UVRIA_CAMPO_Z;
}

static uvria_CXGSVector32 soma_escalada(const uvria_CXGSVector32 *a, float fa, const uvria_CXGSVector32 *b, float fb)
{
    return (uvria_CXGSVector32){ fa * a->x + fb * b->x, fa * a->y + fb * b->y, fa * a->z + fb * b->z };
}

/* _ZN7CGfxEnv22StadiumVisibilityCheckEv @00168914

 *        uvria_CXGSCamera_GetForwardDirection.direcao.x=-1.0..1.0 uvria_CXGSCamera_GetForwardDirection.direcao.y=-1.0..-0.2 uvria_CXGSCamera_GetForwardDirection.direcao.z=-1.0..1.0 uvria_CXGSCamera_GetRightDirection.direcao.x=-1.0..1.0 uvria_CXGSCamera_GetRightDirection.direcao.y=-0.5..0.5
 *        uvria_CXGSCamera_GetRightDirection.direcao.z=-1.0..1.0 uvria_CXGSCamera_GetUpDirection.direcao.x=-1.0..1.0 uvria_CXGSCamera_GetUpDirection.direcao.y=-1.0..1.0 uvria_CXGSCamera_GetUpDirection.direcao.z=-1.0..1.0 */
bool uvria_CGfxEnv_StadiumVisibilityCheck(void)
{
    uvria_CXGSVector32 frente, direita, cima, olho;
    uvria_CXGSCamera_GetForwardDirection(&frente);
    uvria_CXGSCamera_GetRightDirection(&direita);
    uvria_CXGSCamera_GetUpDirection(&cima);
    uvria_CXGSCamera_GetPosition(&olho);
    float vertical = uvria_CXGSCamera_GetFOV() * 0.5f, horizontal = vertical * uvria_CXGSCamera_s_fWidthOverHeight;
    float seno_v = sinf(vertical), cosseno_v = cosf(vertical), seno_h = sinf(horizontal), cosseno_h = cosf(horizontal);
    uvria_CXGSVector32 em_cima = soma_escalada(&frente, cosseno_v * cosseno_h, &cima, seno_v * cosseno_h);
    uvria_CXGSVector32 embaixo = soma_escalada(&frente, cosseno_v * cosseno_h, &cima, -(seno_v * cosseno_h));
    uvria_CXGSVector32 para_direita = { seno_h * direita.x, seno_h * direita.y, seno_h * direita.z };
    uvria_CXGSVector32 para_esquerda = { -seno_h * direita.x, -seno_h * direita.y, -seno_h * direita.z };
    return ve_fora_do_campo(&olho, em_cima, para_direita) || ve_fora_do_campo(&olho, em_cima, para_esquerda) ||
           ve_fora_do_campo(&olho, embaixo, para_direita) || ve_fora_do_campo(&olho, embaixo, para_esquerda);
}

typedef struct { float angulo, escala_x; } uvria_TransformaSecao_3;
static uvria_CXGSMatrix32 matriz_da_secao(int32_t secao)
{
    static const uvria_TransformaSecao_3 SECOES[8] = {
        {0, 1}, {0, 1}, {0, -1}, {3.1415927410125732f, 1}, {3.1415927410125732f, 1}, {3.1415927410125732f, 1}, {3.1415927410125732f, -1}, {0, 1},
    };
    uvria_CXGSMatrix32 matriz = uvria_MakeScaleMatrix32_eixos(SECOES[secao].escala_x, 1.0f, 1.0f);
    uvria_CXGSMatrix32 giro = uvria_MakeYRotationMatrix32(SECOES[secao].angulo);
    uvria_MatrixMultiply32(&matriz, &giro, &matriz);
    return matriz;
}

static const uvria_DescricaoEnv_3 *acha_descricao(const char *nome)
{
    for (int32_t i = 0; i < UVRIA_DESCRICOES; i++)
        if (!strcmp(nome, uvria_descricoes_env[i].nome)) return &uvria_descricoes_env[i];
    return NULL;
}

/* A torcida visitante fica no primeiro setor com lugar entre 4, 5 e 6; fora da liga, sempre nesses três. */
static bool lado_da_secao(int32_t secao, bool sem_divisao, const uvria_DescricaoEnv_3 *descricao, bool *visitante, uvria_DistribuicaoEnv_3 *saida)
{
    if (sem_divisao) {
        saida->dividida = secao == 3 || secao == 7;
        saida->lado = secao >= 4 && secao <= 6;
        return saida->lado;
    }
    if (secao < 4 || secao > 6) return false;
    if (secao != 4 && *visitante) return false;
    if (secao != 4) *visitante = false;
    if (descricao->capacidade < 1) return false;
    saida->lado = 1;
    saida->dividida = secao == 5;
    return *visitante = true;
}

/* _ZN7CGfxEnv10SetupCrowdE15EStadiumSection @00164d6c
*/
void uvria_CGfxEnv_SetupCrowd(int secao)
{
    uvria_CGfxCrowd_Init();
    bool sem_divisao = uvria_CMatchSetup_ms_tInfo.desconhecido_14, visitante = false;
    for (int32_t i = 0; i < 8; i++) {
        int32_t qual = uvria_CGfxEnv_estadio.modelo[i];
        if (qual < 0) return;
        if (secao != -1 && i != secao) continue;
        const uvria_DescricaoEnv_3 *descricao = acha_descricao(uvria_CGfxEnv_modelos[qual].nome);
        uvria_DistribuicaoEnv_3 distribuicao = {0};
        uvria_CGfxEnv_estadio.torcida_visitante[i] = lado_da_secao(i, sem_divisao, descricao, &visitante, &distribuicao);
        uvria_CXGSMatrix32 matriz = matriz_da_secao(i);
        uvria_CGfxCrowd_AddStand(uvria_CGfxEnv_modelos[qual].modelo, matriz, &distribuicao, descricao, secao);
    }
    uvria_CGfxCrowd_CalculateTotalCapacity();
}

static bool modelo_em_uso(int32_t modelo)
{
    for (int32_t i = 0; i < UVRIA_SECOES; i++) if (uvria_CGfxEnv_estadio.modelo[i] == modelo) return true;
    for (int32_t i = 0; i < 32; i++) if (uvria_CGfxEnv_objetos[i].modelo == modelo) return true;
    return false;
}

static int32_t modelo_livre(void)
{
    for (int32_t i = 0; i < UVRIA_MAX_MODELOS; i++) if (!modelo_em_uso(i)) return i;
    return -1;
}

/* _ZN7CGfxEnv8ModelGetEPKcbi @00165908
 * : defeito da original: com a lista cheia, sem lugar pedido e sem nenhum livre, usa o lugar -1.
*/
int uvria_CGfxEnv_ModelGet(char *nome, bool estadio, int trocar)
{
    int32_t total = uvria_CGfxEnv_total_modelos, qual = total;
    for (int32_t i = 0; i < total; i++) if (!strcasecmp(uvria_CGfxEnv_modelos[i].nome, nome)) return i;
    uvria_CGfxEnv_total_modelos = total + 1;
    if (total >= UVRIA_MAX_MODELOS) {
        qual = trocar == -1 && estadio ? modelo_livre() : trocar;
        uvria_CModelManager_FreeModel(uvria_CGfxEnv_modelos[qual].modelo);
        uvria_CGfxEnv_modelos[qual].modelo = NULL;
        memset(uvria_CGfxEnv_modelos[qual].nome, 0, sizeof uvria_CGfxEnv_modelos[qual].nome);
        uvria_CGfxEnv_total_modelos = UVRIA_MAX_MODELOS;
    }
    uvria_ModeloEnv_3 *modelo = &uvria_CGfxEnv_modelos[qual];
    strcpy(modelo->nome, uvria_strlwr(nome));
    char caminho[256], pasta[256], *barra = pasta;
    sprintf(caminho, estadio ? UVRIA_PASTA_ESTADIO : "PKG:data/env/dressing/%s", nome);
    strcpy(pasta, caminho);
    for (char *proxima = barra; proxima; proxima = strchr(barra + 1, '/')) barra = proxima;
    *barra = '\0';
    modelo->modelo = uvria_CModelManager_LoadModel(caminho, pasta, 0, false, false);
    uvria_CModelManager_CalculateBoundingSphere(modelo->modelo, &modelo->centro, &modelo->raio, &modelo->raio_plano, NULL);
    modelo->materiais_decorados = uvria_CGfxEnv_CountModelDressingMaterials(modelo->modelo);
    modelo->escala = 1.0f;
    return qual;
}

/* _ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig @001650f4
 * : defeito da original: a procura na tabela não tem fim; um nome que não está lá lê a memória seguinte.
*/
int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigEnv_3 *config)
{
    static const int32_t CATALOGO[UVRIA_SECOES] = { 0, 1, 0, 2, 0, 1, 0, 2, 4, 3 };
    int32_t total = 0;
    for (int32_t i = 0; i < UVRIA_SECOES; i++) {
        if (config) {
            const uvria_DescricaoEnv_3 *descricao = uvria_descricoes_env;
            while (strcmp(config->secoes[i], descricao->nome)) descricao++;
            total += descricao->capacidade;
        } else {
            total += uvria_CGfxEnv_catalogos[CATALOGO[i]].opcoes[uvria_CGfxEnv_indices[i]].capacidade;
        }
    }
    return total;
}

static void nome_uma_vez(uint32_t *guarda, uint32_t *id, const char *nome)
{
    if (!(__atomic_load_n(guarda, __ATOMIC_ACQUIRE) & 1) && uvria_guard_acquire(guarda)) {
        *id = uvria_XGSHash(nome);
        uvria_guard_release(guarda);
    }
}

static uvria_CXGSTexture *pega_textura(int32_t qual)
{
    return qual >= 0 && qual < uvria_XGS_pTex->capacidade ? uvria_XGS_pTex->entradas[qual].textura : NULL;
}

/* _ZN7CGfxEnv19LoadSectionTexturesEP9TEnvModeli @00165f08

 *        uvria_id_padrao_env=0..5 uvria_id_alfa_env=0..5 uvria_id_assentos_env=0..5 uvria_id_decoracao_env=0..5 uvria_id_decoracao_1_env=0..5 uvria_guarda_padrao_env=0,1 uvria_guarda_alfa_env=0,1 uvria_guarda_assentos_env=0,1 uvria_guarda_decoracao_env=0,1
 *        uvria_guarda_decoracao_1_env=0,1 ret(uvria_guard_acquire)=0,1 uvria_XGS_pTex=! capacidade=0..4 entradas=[4] uvria_CGfxEnv_textura_assentos=-1..4 ret(uvria_CXGSTextureManager_LoadTexture)=-1..4 */
void uvria_CGfxEnv_LoadSectionTextures(uvria_ModeloEnv_3 *secao, int decoracao)
{
    const uvria_MalhasEnv_3 *modelo = secao->modelo;
    if (!modelo) return;
    secao->texturas = (uvria_TexturasSecao_3){0};
    for (int32_t i = 0; i < modelo->malhas; i++) {
        const uvria_MaterialEnv_3 *material = uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, modelo->materiais[i]->grupos->material);
        nome_uma_vez(&uvria_guarda_padrao_env, &uvria_id_padrao_env, "Stadium_default");
        nome_uma_vez(&uvria_guarda_alfa_env, &uvria_id_alfa_env, "Stadium_alpha");
        nome_uma_vez(&uvria_guarda_assentos_env, &uvria_id_assentos_env, "Stadium_seating");
        nome_uma_vez(&uvria_guarda_decoracao_env, &uvria_id_decoracao_env, "Stadium_dressing");
        nome_uma_vez(&uvria_guarda_decoracao_1_env, &uvria_id_decoracao_1_env, "Stadium_dressing_1");
        if (material->nome == uvria_id_padrao_env) {
            char caminho[256];
            sprintf(caminho, UVRIA_PASTA_ESTADIO, material->textura);
            secao->texturas.padrao = pega_textura(uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, &uvria_g_tGlobalTexLoadOptions.padrao));
        } else if (material->nome == uvria_id_alfa_env) {
            continue;
        } else if (material->nome == uvria_id_assentos_env) {
            secao->texturas.assentos = pega_textura(uvria_CGfxEnv_textura_assentos);
        } else if (material->nome == uvria_id_decoracao_env) {
            secao->texturas.decoracao = uvria_CGfxEnv_ms_pStadiumDressingTexture[decoracao];
        } else if (material->nome == uvria_id_decoracao_1_env) {
            secao->texturas.decoracao_1 = uvria_CGfxEnv_ms_pStadiumDressingTexture[decoracao];
        }
    }
}

static void retangulo(int32_t x, int32_t y, int32_t largura, int32_t altura, uint32_t cor)
{
    uvria_FTS2D_DrawRectCol((float)x, (float)y, (float)largura, (float)altura, cor);
}

static void xadrez(int32_t x, int32_t y, int32_t largura, int32_t altura, const uint32_t *cor)
{
    int32_t casa_y = altura / 5, casas = uvria_divisao_inteira(largura, casa_y), casa_x = uvria_divisao_inteira(largura, casas);
    for (int32_t linha = 0; linha < 5; linha++)
        for (int32_t i = 0; i < casas; i += 2) retangulo((linha & 1 ? casa_x : 0) + x + i * casa_x, y + casa_y * linha, casa_x, casa_y, *cor);
}

/* _ZN7CGfxEnv31CreateStadiumDressingBackgroundEiiiiiRjS0_bP11CXGSTexture @00169ef8
*/
void uvria_CGfxEnv_CreateStadiumDressingBackground(int32_t tipo, int32_t x, int32_t y, int32_t largura, int32_t altura, uint32_t *fundo, uint32_t *detalhe, bool troca, uvria_CXGSTexture *textura)
{
    if (troca && uvria_XSYS_Random(2) >= 1) {
        uint32_t cor = *fundo;
        *fundo = *detalhe;
        *detalhe = cor;
    }
    retangulo(x, y, largura, altura, *fundo);
    int32_t desenho = uvria_XSYS_Random(6);
    if (!tipo) return;
    switch (desenho) {
    case 1:                                                         /* faixas em cima e embaixo */
        retangulo(x, y, largura, altura / 8, *detalhe);
        retangulo(x, altura + y - altura / 8, largura, altura / 8, *detalhe);
        break;
    case 2:                                                         /* quatro quadrantes */
        retangulo(x, y, largura / 2, altura / 2, *detalhe);
        retangulo(x + largura / 2, y + altura / 2, largura / 2, altura / 2, *detalhe);
        break;
    case 3:
        xadrez(x, y, largura, altura, detalhe);
        break;
    case 4:
        uvria_FTS2D_DrawTexScaleCol(textura, (float)x, (float)y, (float)largura, (float)altura, *detalhe);
        break;
    case 5:
        if (tipo == 2) {
            retangulo(x, y, 48, altura, *detalhe);
            retangulo(x + largura - 48, y, 48, altura, *detalhe);
        } else {
            retangulo(x + largura / 2, y, largura / 2, altura, *detalhe);
        }
        break;
    }
}
