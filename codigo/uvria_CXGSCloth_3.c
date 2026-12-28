/* Tecido: vento dos corpos que passam, colisão com eles e desenho. */
#include "uvria_CXGSCloth_3.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { float x, y, z, w; } uvria_Constante4_3;
UVRIA_JOGO(dado_00935ea8) extern uvria_Tecido_3 *uvria_tecido_do_callback;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN13CXGSRigidBody12ForcePrecalcEv) extern void uvria_CXGSRigidBody_ForcePrecalc(uvria_CorpoTecido_3 *este);
UVRIA_JOGO(_ZN13CXGSRigidBody15ApplyWorldForceERK12CXGSVector32S2_b) extern void uvria_CXGSRigidBody_ApplyWorldForce(uvria_CorpoTecido_3 *este, const uvria_CXGSVector32 *forca, const uvria_CXGSVector32 *ponto, bool extra);
UVRIA_JOGO(_ZN8CXGSHull8FindHitsEPP12CXGSTriangleifP11TXGSHitInfoi) extern int32_t uvria_CXGSHull_FindHits_triangulos(uvria_CascoTecido_3 *este, uvria_PtrTriangulo_3 *lista, int32_t total, float raio, uvria_ContatoTecido_3 *saida, int32_t maximo);
UVRIA_JOGO(_ZN8CXGSHull17GetCollisionDepthERK12CXGSVector32S2_) extern float uvria_CXGSHull_GetCollisionDepth(uvria_CascoTecido_3 *este, const uvria_CXGSVector32 *ponto, const uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN8CXGSPhys15GetPhysMaterialEi) extern const float *uvria_CXGSPhys_GetPhysMaterial(uvria_MundoTecido_3 *este, int32_t indice);
UVRIA_JOGO(_ZN8CXGSPhys15GetApparentAreaERK12CXGSSphere32i) extern float uvria_CXGSPhys_GetApparentArea(uvria_MundoTecido_3 *este, const uvria_EsferaTecido_3 *esfera, int32_t indice);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaTecido_3 *esfera, bool *dentro);
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t, uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t);
UVRIA_JOGO(_ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture) extern uvria_CXGSTexture *uvria_CXGSTextureManager_GetDummyTexture(uvria_GestorTexturas *, int);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int, uvria_CXGSTexture *);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int, int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Constante4_3 *valor, uint32_t quantos);
UVRIA_JOGO(_Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii) extern void uvria_XGSGraphics_DrawVolatileArray(int32_t primitiva, int32_t formato, int32_t total_indices, uvria_IndiceTecido_3 *indices, int32_t total_vertices, uvria_VerticeTecido_3 *vertices, int32_t passo, int32_t total);
void uvria_CXGSCloth_DoCollisionResponse(uvria_Tecido_3 *este, uvria_MundoTecido_3 *mundo, uvria_CorpoTecido_3 *corpo, uvria_ContatoTecido_3 *contato);

static inline uvria_CXGSVector32 mais(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline uvria_CXGSVector32 menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline uvria_CXGSVector32 vezes(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x * k, a.y * k, a.z * k}; }
static inline float interno(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
static inline uvria_CXGSVector32 externo(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
static inline uvria_CXGSVector32 unitario(uvria_CXGSVector32 a) { return vezes(a, 1.0f / sqrtf(interno(a, a))); }

/* Força do ar sobre a partícula: cresce até 1 metro do foco e cai com o cubo da distância depois dele. */
static inline bool empurra(uvria_CXGSVector32 distancia, float forca, float *k)
{
    float d2 = interno(distancia, distancia);
    if (d2 > 1.0f) *k = forca / (d2 * sqrtf(d2));
    else if (d2 > 0.01f) *k = forca * (1.0f / sqrtf(d2));
    else return false;
    return true;
}

/* _ZN9CXGSCloth14ApplyAeroForceEP13CXGSRigidBody @004446d0
*/
void uvria_CXGSCloth_ApplyAeroForce(uvria_CorpoTecido_3 *corpo)
{
    uvria_CXGSVector32 vel = corpo->velocidade;
    float vel2 = interno(vel, vel);
    if (!(vel2 > 0.0001f)) return;
    float rapidez = sqrtf(vel2);
    float raio = corpo->casco.raio;
    uvria_Tecido_3 *tecido = uvria_tecido_do_callback;
    uvria_CXGSVector32 pos = corpo->posicao, d = menos(pos, tecido->esfera.centro);
    float forca = vel2 * corpo->arrasto * tecido->passo * 0.05f;
    float distancia = sqrtf(interno(d, d)) - raio - tecido->esfera.raio;
    if (distancia < 0.01f) distancia = 0.01f;
    if (!(forca / (distancia * (distancia * distancia)) * tecido->particulas[0].item->inverso_massa > 0.05f)) return;
    float inverso = 1.0f / rapidez;
    uvria_CXGSVector32 meio = vezes(vezes(vel, raio), inverso);
    uvria_CXGSVector32 frente = mais(meio, pos), tras = menos(pos, meio);
    for (int i = 0; i < tecido->total_particulas; i++) {
        uvria_ParticulaTecido_3 *p = tecido->particulas[i].item;
        uvria_CXGSVector32 soma = {0.0f, 0.0f, 0.0f};
        float k;
        d = menos(p->posicao, frente);
        if (empurra(d, forca, &k)) soma = (uvria_CXGSVector32){d.x * k + 0.0f, d.y * k + 0.0f, d.z * k + 0.0f};
        d = menos(p->posicao, tras);
        if (empurra(d, forca, &k)) soma = menos(soma, vezes(d, k));
        p->velocidade = mais(vezes(soma, p->inverso_massa), p->velocidade);
    }
}

/* Quanto a velocidade do corpo passa da velocidade do tecido nesse eixo. */
static inline float sobra(float vel, float minimo, float maximo) { return vel > 0.0f ? vel - minimo : maximo - vel; }

/* _ZN9CXGSCloth11DoCollisionEP8CXGSPhysP13CXGSRigidBody @00446960
*/
void uvria_CXGSCloth_DoCollision(uvria_Tecido_3 *este, uvria_MundoTecido_3 *mundo, uvria_CorpoTecido_3 *corpo)
{
    uvria_ContatoTecido_3 contatos[200];
    uvria_CXGSVector32 relativa = {
        sobra(corpo->velocidade.x, este->vel_min.x, este->vel_max.x),
        sobra(corpo->velocidade.y, este->vel_min.y, este->vel_max.y),
        sobra(corpo->velocidade.z, este->vel_min.z, este->vel_max.z)};
    float rapidez = sqrtf(interno(relativa, relativa));
    if (corpo->pede_precalc) uvria_CXGSRigidBody_ForcePrecalc(corpo);
    float raio = este->raio;
    if (rapidez > corpo->limite_passo) raio += (rapidez - corpo->limite_passo) * corpo->passo;
    float alcance = raio + corpo->casco.raio + este->esfera.raio;
    uvria_CXGSVector32 d = menos(este->esfera.centro, corpo->posicao);
    if (!(interno(d, d) <= alcance * alcance)) return;
    int32_t total = uvria_CXGSHull_FindHits_triangulos(&corpo->casco, este->lista, (2 * este->colunas - 2) * (este->linhas - 1), raio, contatos, 200);
    if (total < 1) return;

    uvria_CXGSVector32 centro = {0.0f, 0.0f, 0.0f}, direcao = {0.0f, 0.0f, 0.0f};
    bool fundos = false;
    for (int32_t i = 0; i < total; i++) {
        uvria_ContatoTecido_3 *c = &contatos[i];
        centro = mais(c->ponto, centro);
        if (c->profundidade <= 0.0f) {
            c->normal = unitario(menos(c->ponto, corpo->posicao));
            direcao = mais(direcao, c->normal);
            fundos = true;
        }
    }
    centro = vezes(centro, 1.0f / (float)total);
    float profundidade = 0.0f;
    if (fundos) {
        float inverso = 1.0f / sqrtf(interno(direcao, direcao));
        uvria_CXGSVector32 contra = {-(direcao.x * inverso), -(direcao.y * inverso), -(direcao.z * inverso)};
        profundidade = uvria_CXGSHull_GetCollisionDepth(&corpo->casco, &centro, &contra);
    }
    for (int32_t i = 0; i < total; i++) {
        if (contatos[i].profundidade <= 0.0f) contatos[i].profundidade = profundidade;
        uvria_CXGSCloth_DoCollisionResponse(este, mundo, corpo, &contatos[i]);
    }
}

/* _ZN9CXGSCloth6RenderERK12CXGSVector32 @0044707c
*/
void uvria_CXGSCloth_Render(uvria_Tecido_3 *este, const uvria_CXGSVector32 *deslocamento)
{
    if (uvria_CXGSPhys_GetApparentArea(este->mundo, &este->esfera, -1) < 0.000625f) return;
    uvria_EsferaTecido_3 esfera = este->esfera;
    esfera.centro = mais(esfera.centro, *deslocamento);
    if (!uvria_CXGSCamera_IsSphereInFrustum(&esfera, NULL)) return;

    uvria_VerticeTecido_3 *v = este->vertices;
    uvria_XGSMatrix_SetWorldMatrix(&uvria_matriz_identidade);
    uvria_glEnable(0xbe2);
    uvria_glBlendEquation(0x8006);
    uvria_glBlendFunc(0x302, 0x303);
    uvria_glEnable(0xbe2);
    uvria_glDisable(0xb44);
    uvria_XGSSetTexture(0, uvria_CXGSTextureManager_GetDummyTexture(uvria_XGS_pTex, 0));
    uvria_glDisable(0xb44);
    uvria_XGSSetVertexShader(este->shader, 4);
    uvria_XGSSetPixelShader(este->shader);
    for (int l = 0; l < este->linhas; l++) {
        for (int c = 0; c < este->colunas; c++, v++) {
            int n = este->colunas;
            uvria_CXGSVector32 aqui = este->particulas[l * n + c].item->posicao;
            if (este->colide) {
                /* A normal já foi calculada com os triângulos. */
                int tl = l <= este->linhas - 2 ? l : este->linhas - 2, tc = c <= n - 2 ? c : n - 2;
                v->normal = este->lista[(tl * (n - 1) + tc) * 2].item->normal;
                v->posicao = mais(aqui, *deslocamento);
            } else {
                bool desce = l < este->linhas - 1, avanca = c < n - 1;
                uvria_CXGSVector32 a = menos(este->particulas[l * n + (avanca ? 1 : -1) + c].item->posicao, aqui);
                uvria_CXGSVector32 b = menos(este->particulas[(desce ? l + 1 : l - 1) * n + c].item->posicao, aqui);
                v->posicao = mais(aqui, *deslocamento);
                v->normal = unitario(desce == avanca ? externo(a, b) : externo(b, a));
            }
            v->u = (float)c * este->passo_u;
            v->v = (float)l * este->passo_v;
        }
    }
    if (este->textura) uvria_XGSSetTexture(0, este->textura);
    uvria_Constante4_3 cor = {1.0f, 1.0f, 1.0f, 1.0f};
    uvria_XGSSetShaderConstant(0x19, &cor, 1);
    uvria_XGSGraphics_DrawVolatileArray(5, 0x11011101, este->total_indices, este->indices, este->total_particulas, este->vertices, sizeof *este->vertices, este->total_indices);
    uvria_glEnable(0xb44);
    uvria_glFrontFace(uvria_XGS_eGraphicsState == 5 ? 0x901 : 0x900);
}

/* _ZN9CXGSCloth19DoCollisionResponseEP8CXGSPhysP13CXGSRigidBodyR11TXGSHitInfo @00446444
*/
void uvria_CXGSCloth_DoCollisionResponse(uvria_Tecido_3 *este, uvria_MundoTecido_3 *mundo, uvria_CorpoTecido_3 *corpo, uvria_ContatoTecido_3 *contato)
{
    int n = este->colunas, ultimo = contato->triangulo->indice, acima, outro;
    if (ultimo < este->total_particulas) {
        outro = (ultimo / n - 1) * n + ultimo % n;
        acima = outro - 1;
    } else {
        ultimo -= este->total_particulas;
        acima = (ultimo / n - 1) * n + ultimo % n;
        outro = ultimo;
    }
    uvria_ParticulaTecido_3 *a = este->particulas[acima].item, *b = este->particulas[outro].item, *c = este->particulas[ultimo - 1].item;
    const float *material = uvria_CXGSPhys_GetPhysMaterial(mundo, contato->material);

    uvria_CXGSVector32 braco = menos(contato->ponto, corpo->posicao), w = corpo->angular;
    uvria_CXGSVector32 media = vezes(mais(mais(a->velocidade, b->velocidade), c->velocidade), 0.333333343f);
    uvria_CXGSVector32 no_corpo = mais(corpo->velocidade, externo(w, braco));
    uvria_CXGSVector32 relativa = menos(media, no_corpo), normal = contato->normal;
    float entrada = interno(relativa, normal) + contato->profundidade * -100.0f;
    if (!(entrada < 0.0f)) return;

    float inversos = (a->inverso_massa + b->inverso_massa) + c->inverso_massa;
    float parada = -(entrada * material[0]);
    if (corpo->pede_precalc) uvria_CXGSRigidBody_ForcePrecalc(corpo);
    inversos = inversos + corpo->inverso_massa;
    if (corpo->pede_precalc) uvria_CXGSRigidBody_ForcePrecalc(corpo);
    float inercia = corpo->inverso_inercia;
    uvria_CXGSVector32 giro = externo(vezes(externo(braco, normal), inercia), braco);
    float forca = parada / (inversos + (normal.z * giro.z + (normal.x * giro.x + normal.y * giro.y)));
    uvria_CXGSVector32 impulso = vezes(normal, forca), desliza = menos(relativa, vezes(normal, entrada));
    if (__builtin_fabsf(desliza.x) > 0.02f || __builtin_fabsf(desliza.y) > 0.02f || __builtin_fabsf(desliza.z) > 0.02f) {
        uvria_CXGSVector32 lado = unitario(desliza);
        giro = externo(vezes(externo(braco, lado), inercia), braco);
        float atrito = (relativa.z * lado.z + (relativa.x * lado.x + relativa.y * lado.y)) / (inversos + (lado.z * giro.z + (lado.x * giro.x + lado.y * giro.y)));
        float limite = forca * material[1];
        if (atrito < 0.0f) atrito = 0.0f;
        if (atrito > limite) atrito = limite;
        impulso = menos(impulso, vezes(lado, atrito));
    }
    uvria_CXGSVector32 parte = vezes(impulso, 0.333333343f);
    a->velocidade = mais(vezes(parte, a->inverso_massa), a->velocidade);
    b->velocidade = mais(vezes(parte, b->inverso_massa), b->velocidade);
    c->velocidade = mais(vezes(parte, c->inverso_massa), c->velocidade);
    uvria_CXGSVector32 contra = {-impulso.x, -impulso.y, -impulso.z};
    if (este->aviso) este->aviso(impulso, contato->ponto, corpo, este->contexto, contato->material);
    uvria_CXGSRigidBody_ApplyWorldForce(corpo, &contra, &contato->ponto, false);
}
