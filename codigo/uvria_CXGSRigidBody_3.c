/* Corpo rígido: choque com outro corpo, choque com o cenário e o passo da simulação. */
#include "uvria_CXGSRigidBody_3.h"
enum { UVRIA_MAX_CONTATOS = 200 };
UVRIA_JOGO(dado_00934284) extern uvria_Contato_3 uvria_hits_corpo[UVRIA_MAX_CONTATOS];
UVRIA_JOGO(dado_00935ea4) extern uvria_MundoFisico_3 *uvria_fisica_do_filtro;
UVRIA_JOGO(dado_006d0198) extern int32_t uvria_material_do_filtro;
UVRIA_JOGO(_ZN8CXGSPhys15GetPhysMaterialEi) extern const uvria_MatFisico *uvria_CXGSPhys_GetPhysMaterial(uvria_MundoFisico_3 *fisica, int32_t qual);
UVRIA_JOGO(_ZN8CXGSHull8FindHitsEPS_P11TXGSHitInfoi) extern int32_t uvria_CXGSHull_FindHits_casco(uvria_CXGSHull_3 *este, uvria_CXGSHull_3 *outro, uvria_Contato_3 *saida, int32_t limite);
UVRIA_JOGO(_ZN8CXGSHull17GetCollisionDepthERK12CXGSVector32S2_) extern float uvria_CXGSHull_GetCollisionDepth(uvria_CXGSHull_3 *este, const uvria_CXGSVector32 *ponto, const uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_ZN8CXGSHull11SetPositionERK12CXGSVector32) extern void uvria_CXGSHull_SetPosition(uvria_CXGSHull_3 *este, const uvria_CXGSVector32 *nova);
UVRIA_JOGO(_ZN8CXGSHull14SetOrientationERK16CXGSQuaternion32) extern void uvria_CXGSHull_SetOrientation(uvria_CXGSHull_3 *este, const float *orientacao);
UVRIA_JOGO(_ZN13CXGSRigidBody14ApplyBodyForceERK12CXGSVector32S2_) extern void uvria_CXGSRigidBody_ApplyBodyForce(uvria_Corpo_3 *este, const uvria_CXGSVector32 *forca, const uvria_CXGSVector32 *ponto);
UVRIA_JOGO(_ZN13CXGSRigidBody11DoCollisionEP8CXGSPhysP10CXGSKDTree) extern int32_t uvria_CXGSRigidBody_DoCollision(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, void *arvore);
UVRIA_JOGO(_ZN13CXGSRigidBody15ProcessWallHitsEP8CXGSPhysi) extern void uvria_CXGSRigidBody_ProcessWallHits(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, int32_t total);

static inline float maior(float a, float b) { return a > b ? a : b; }
static inline float raiz(float x) { return __builtin_sqrtf(x); }

/* Velocidade do ponto do corpo que está nesse braço. */
static inline uvria_CXGSVector32 velocidade_no_braco(const uvria_Corpo_3 *c, uvria_CXGSVector32 braco)
{
    return uvria_v3_mais(uvria_v3_cruz(c->giro, braco), c->velocidade);
}

/* Avisa quem escuta e soma o empurrão ao movimento e ao giro. */
static inline void empurra(uvria_Corpo_3 *c, uvria_CXGSVector32 empurrao, const uvria_CXGSVector32 *ponto, uvria_Corpo_3 *outro, uint16_t material, bool parede)
{
    if (c->aviso) empurrao = uvria_v3_vezes(empurrao, c->aviso(empurrao, *ponto, outro, c->contexto_aviso, material));
    const uvria_CXGSVector32 dv = uvria_v3_vezes(empurrao, c->inverso_massa);
    c->impulso = uvria_v3_mais(dv, c->impulso);
    c->velocidade = uvria_v3_mais(dv, c->velocidade);
    const uvria_CXGSVector32 torque = uvria_v3_cruz(uvria_v3_menos(*ponto, c->posicao), empurrao);
    c->giro = uvria_v3_mais(c->giro, uvria_v3_vezes(torque, parede ? c->giro_parede : c->giro_corpo));
    c->dorme = false;
}

/* _ZN13CXGSRigidBody25DoObjectCollisionResponseEP8CXGSPhysPS_P12CXGSVector32S4_tff @00442668
 * : defeito da original: o giro do outro corpo usa a inércia deste nas contas da força.
 * : o caso sem deslize foi conferido à parte, com choques de frente: 200 iguais, 100% com os daqui.
*/
void uvria_CXGSRigidBody_DoObjectCollisionResponse(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, uvria_Corpo_3 *outro, uvria_CXGSVector32 *normal, uvria_CXGSVector32 *ponto, uint16_t material, float peso, float quique)
{
    const uvria_MatFisico *mat = uvria_CXGSPhys_GetPhysMaterial(fisica, material);
    const uvria_CXGSVector32 n = *normal, a = uvria_v3_menos(*ponto, este->posicao), b = uvria_v3_menos(*ponto, outro->posicao);
    const uvria_CXGSVector32 v = uvria_v3_menos(velocidade_no_braco(este, a), velocidade_no_braco(outro, b));
    const float contra = uvria_v3_ponto(v, n), volta = quique - mat->coeficiente * contra;
    if (!(volta > 0.0f)) return;
    const float massas = este->inverso_massa + outro->inverso_massa, inercia = este->inverso_inercia;
    const float forca = volta / ((massas + uvria_cede_giro(a, n, inercia)) + uvria_cede_giro(b, n, inercia)) * peso;
    const uvria_CXGSVector32 desliza = uvria_v3_menos(v, uvria_v3_vezes(n, contra));
    uvria_CXGSVector32 empurrao = uvria_v3_vezes(n, forca);
    if (uvria_v3_passa_de(desliza, 0.02f)) {
        const uvria_CXGSVector32 d = uvria_v3_vezes(desliza, 1.0f / raiz(uvria_v3_ponto(desliza, desliza)));
        const float freio = uvria_v3_ponto(v, d) / ((massas + uvria_cede_giro(a, d, inercia)) + uvria_cede_giro(b, d, inercia));
        const float atrito = maior(maior(mat->atrito, este->atrito), outro->atrito);
        empurrao = uvria_v3_menos(empurrao, uvria_v3_vezes(d, uvria_freia(freio, forca * atrito)));
    }
    empurra(este, empurrao, ponto, outro, material, false);
    empurra(outro, uvria_v3_oposto(empurrao), ponto, este, material, false);
}

/* A rotação do corpo, montada da orientação: v + 2 * (conta de v). */
typedef struct { uvria_CXGSVector32 linha[3]; } uvria_GiroMeio_3;
static inline uvria_GiroMeio_3 giro_da_orientacao(const float *q)
{
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    return (uvria_GiroMeio_3){{{-(y * y) - z * z, x * y - z * w, x * z + y * w}, {x * y + z * w, -(x * x) - z * z, y * z - x * w}, {x * z - y * w, y * z + x * w, -(y * y) - x * x}}};
}
static inline uvria_CXGSVector32 gira(uvria_GiroMeio_3 g, uvria_CXGSVector32 v)
{
    const uvria_CXGSVector32 m = {uvria_v3_ponto(v, g.linha[0]), uvria_v3_ponto(v, g.linha[1]), uvria_v3_ponto(v, g.linha[2])};
    return uvria_v3_mais(v, uvria_v3_mais(m, m));
}

/* _ZN13CXGSRigidBody23DoWallCollisionResponseEP8CXGSPhysP12CXGSVector32S3_tf @00442e98
*/
void uvria_CXGSRigidBody_DoWallCollisionResponse(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, uvria_CXGSVector32 *normal, uvria_CXGSVector32 *ponto, uint16_t material, float peso)
{
    const uvria_MatFisico *mat = uvria_CXGSPhys_GetPhysMaterial(fisica, material);
    const uvria_CXGSVector32 n = *normal, braco = uvria_v3_menos(*ponto, este->posicao), v = velocidade_no_braco(este, braco);
    const uvria_GiroMeio_3 g = giro_da_orientacao(este->orientacao);
    const uvria_CXGSVector32 v_corpo = gira(g, v), n_corpo = gira(g, n);
    const float contra = mat->coeficiente * uvria_v3_ponto(v_corpo, n_corpo);
    if (!(contra < 0.0f)) return;
    const uvria_CXGSVector32 braco_corpo = gira(g, braco);
    const float inercia = este->inverso_inercia, massa = este->inverso_massa;
    const float forca = -contra / (massa + uvria_cede_giro(braco_corpo, n_corpo, inercia)) * peso;
    const uvria_CXGSVector32 desliza = uvria_v3_menos(v, uvria_v3_vezes(n, uvria_v3_ponto(v, n)));
    uvria_CXGSVector32 empurrao = uvria_v3_vezes(n, forca);
    const float desliza2 = uvria_v3_ponto(desliza, desliza);
    if (desliza2 > 0.0004f) {
        const uvria_CXGSVector32 d = uvria_v3_vezes(desliza, 1.0f / raiz(desliza2)), d_corpo = gira(g, d);
        const float freio = uvria_v3_ponto(v_corpo, d_corpo) / (massa + uvria_cede_giro(braco_corpo, d_corpo, inercia));
        empurrao = uvria_v3_menos(empurrao, uvria_v3_vezes(d, uvria_freia(freio, forca * maior(mat->atrito, este->atrito))));
    }
    empurra(este, empurrao, ponto, NULL, material, true);
}

/* _ZN13CXGSRigidBody11DoCollisionEP8CXGSPhysPS_ @0044354c
*/
void uvria_CXGSRigidBody_DoCollision_corpo(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, uvria_Corpo_3 *outro)
{
    if (!este->colide || !outro->colide) return;
    const int32_t n = uvria_CXGSHull_FindHits_casco(&este->casco, &outro->casco, uvria_hits_corpo, UVRIA_MAX_CONTATOS);
    if (n < 1) return;
    este->tempo_choque = outro->tempo_choque = 0.0f;
    const uvria_CXGSVector32 entre = uvria_v3_menos(outro->posicao, este->posicao);
    const float entre2 = uvria_v3_ponto(entre, entre);
    uvria_CXGSVector32 meio = {0, 0, 0}, normal = {0, 0, 0};
    if (entre2 > 0.01f) {
        const uvria_CXGSVector32 rumo = uvria_v3_vezes(entre, 1.0f / raiz(entre2));
        for (int32_t i = 0; i < n; i++) {                    /* a normal sempre aponta deste para fora do outro */
            uvria_Contato_3 *c = &uvria_hits_corpo[i];
            float vale = uvria_v3_ponto(rumo, c->normal);
            if (vale > 0.0f) c->normal = uvria_v3_oposto(c->normal);
            else vale = -vale;
            meio = uvria_v3_mais(c->ponto, meio);
            normal = uvria_v3_mais(normal, uvria_v3_vezes(c->normal, vale));
        }
    } else {
        for (int32_t i = 0; i < n; i++) {
            meio = uvria_v3_mais(uvria_hits_corpo[i].ponto, meio);
            normal = uvria_v3_mais(normal, uvria_hits_corpo[i].normal);
        }
    }
    float peso = 1.0f / (float)n;
    const float normal2 = uvria_v3_ponto(normal, normal);
    meio = uvria_v3_vezes(meio, peso);
    normal = uvria_v3_vezes(normal, 1.0f / raiz(normal2));
    const uvria_CXGSVector32 sai = uvria_v3_vezes(normal, uvria_CXGSHull_GetCollisionDepth(&este->casco, &meio, &normal));
    const float massas = este->massa + outro->massa;
    este->afasta = uvria_v3_mais(este->afasta, uvria_v3_vezes(sai, outro->massa / massas));
    outro->afasta = uvria_v3_menos(outro->afasta, uvria_v3_vezes(sai, este->massa / massas));
    if (normal2 > 1.0f) peso = 1.0f / raiz(normal2);
    const float ritmo = este->passo * 60.0f, livre = este->tempo_livre * 10.0f;
    const float quique = este->coef_quique * (ritmo > 0.0f ? ritmo : 0.0f) * (livre < 1.0f ? livre : 1.0f);
    for (int32_t i = 0; i < n; i++) {
        uvria_Contato_3 *c = &uvria_hits_corpo[i];
        uvria_CXGSRigidBody_DoObjectCollisionResponse(este, fisica, outro, &c->normal, &c->ponto, c->material, peso, quique);
    }
}

static inline void refaz_contas(uvria_Corpo_3 *c)
{
    c->inverso_massa = 1.0f / c->massa;
    c->gravidade_passo = uvria_v3_vezes(uvria_v3_vezes(c->gravidade, c->massa), c->passo);
    const float giro = c->massa * c->inercia;
    c->inverso_inercia = 1.0f / giro;
    c->giro_parede = c->coef_parede / giro;
    c->giro_corpo = c->coef_corpo / giro;
    c->arrasto_passo = c->passo * c->arrasto;
    c->limite_passo = c->limite_passo2 = __builtin_inff();
    if (c->limita) {
        c->limite_passo = c->casco.raio_maximo * 0.8f / c->passo;
        c->limite_passo2 = c->limite_passo * c->limite_passo;
    }
    c->pede_precalc = false;
}

/* Quanto o corpo levou de tranco no passo: sobe na hora e desce aos poucos. */
static inline void mede_tranco(uvria_Corpo_3 *c)
{
    const uvria_CXGSVector32 total = uvria_v3_mais(c->impulso, c->impulso_extra);
    c->impulso_extra = (uvria_CXGSVector32){0, 0, 0};
    const uvria_CXGSVector32 muda = c->mudanca_por_choque = uvria_v3_menos(total, c->impulso_anterior);
    const float agora = raiz(uvria_v3_ponto(muda, muda)) / (c->passo * c->passo) * 0.0003f;
    float t = maior(c->tranco, agora) - c->passo * 4.0f;
    if (t < 0.0f) t = 0.0f;
    t -= c->passo * (t * 4.0f);
    if (t < 0.0f) t = 0.0f;
    c->tranco = t;
    c->impulso_anterior = total;
    c->impulso = (uvria_CXGSVector32){0, 0, 0};
}

/* Soma meio giro à orientação e volta ela para tamanho 1. */
static inline void roda(uvria_Corpo_3 *c)
{
    const uvria_CXGSVector32 g = uvria_v3_vezes(c->giro, c->passo);
    const float parado = 0.0f, x = c->orientacao[0], y = c->orientacao[1], z = c->orientacao[2], w = c->orientacao[3];
    const float dx = ((x * parado - w * g.x) - y * g.z) + z * g.y;
    const float dy = ((x * g.z - w * g.y) + y * parado) - z * g.x;
    const float dz = ((-(g.z * w) - x * g.y) + y * g.x) + z * parado;
    const float dw = ((w * parado + x * g.x) + y * g.y) + z * g.z;
    const float nx = x + dx * 0.5f, ny = y + dy * 0.5f, nz = z + dz * 0.5f, nw = w + dw * 0.5f;
    const float tamanho = raiz(((nx * nx + ny * ny) + nz * nz) + nw * nw);
    c->orientacao[0] = nx / tamanho;
    c->orientacao[1] = ny / tamanho;
    c->orientacao[2] = nz / tamanho;
    c->orientacao[3] = nw / tamanho;
}

static inline uvria_CXGSVector32 aproxima(uvria_CXGSVector32 media, uvria_CXGSVector32 v)
{
    return uvria_v3_mais(media, uvria_v3_vezes(uvria_v3_menos(v, media), 0.25f));
}
static inline float soma_modulos(uvria_CXGSVector32 v) { return (uvria_modulo(v.x) + uvria_modulo(v.y)) + uvria_modulo(v.z); }

/* Corpo quase parado e encostado em alguma coisa dorme: para de ser calculado. */
static inline void dorme_ou_segue(uvria_Corpo_3 *c)
{
    c->velocidade_media = aproxima(c->velocidade_media, c->velocidade);
    c->giro_medio = aproxima(c->giro_medio, c->giro);
    const float giro = soma_modulos(c->giro_medio), movimento = soma_modulos(c->velocidade_media) + (giro + giro);
    if (movimento < 0.5f && (c->tempo_parede < 0.05f || c->tempo_choque < 0.05f)) {
        c->impulso_extra = c->mudanca = c->mudanca_por_choque = (uvria_CXGSVector32){0, 0, 0};
        c->dorme = true;
        return;
    }
    c->mudanca = uvria_v3_menos(c->velocidade, c->velocidade_anterior);
    c->velocidade_anterior = c->velocidade;
}

static inline void bate_no_cenario(uvria_Corpo_3 *c, uvria_MundoFisico_3 *fisica, void *arvore)
{
    uvria_fisica_do_filtro = fisica;
    uvria_material_do_filtro = c->material;
    if (!arvore) return;
    const int32_t n = uvria_CXGSRigidBody_DoCollision(c, fisica, arvore);
    if (n > 0) uvria_CXGSRigidBody_ProcessWallHits(c, fisica, n);
}

/* _ZN13CXGSRigidBody9IntegrateEP8CXGSPhysP10CXGSKDTree @00443d1c
 * : a original chama DoCollision com sobra no lugar da física, porque aquela função não usa esse valor.
*/
void uvria_CXGSRigidBody_Integrate(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, void *arvore)
{
    if (este->antes) este->antes(este->contexto_antes);
    este->tempo_livre = este->tempo_choque != 0.0f && este->tempo_parede != 0.0f ? 0.0f : este->passo + este->tempo_livre;
    este->tempo_choque = este->passo + este->tempo_choque;
    este->tempo_parede = este->passo + este->tempo_parede;
    if (este->dorme) return;
    este->posicao = uvria_v3_mais(este->afasta, este->posicao);
    este->afasta = (uvria_CXGSVector32){0, 0, 0};
    este->andou = true;
    if (este->pede_precalc) refaz_contas(este);

    const uvria_CXGSVector32 freio = {0, -(este->passo * (este->arrasto_vertical * uvria_v3_ponto(este->velocidade, este->velocidade))), 0};
    uvria_CXGSRigidBody_ApplyBodyForce(este, &freio, &este->ponto_arrasto);
    const uvria_CXGSVector32 v = este->velocidade;
    const uvria_CXGSVector32 ar = {este->arrasto_passo * (v.x * uvria_modulo(v.x)), este->arrasto_passo * (v.y * uvria_modulo(v.y)), este->arrasto_passo * (v.z * uvria_modulo(v.z))};
    const uvria_CXGSVector32 dv = uvria_v3_vezes(uvria_v3_menos(este->gravidade_passo, ar), este->inverso_massa);
    este->velocidade = uvria_v3_mais(dv, v);
    if (este->colide_cenario) bate_no_cenario(este, fisica, arvore);
    este->impulso = uvria_v3_mais(dv, este->impulso);
    mede_tranco(este);
    este->posicao = uvria_v3_mais(uvria_v3_vezes(este->velocidade, este->passo), este->posicao);
    roda(este);
    uvria_CXGSHull_SetPosition(&este->casco, &este->posicao);
    uvria_CXGSHull_SetOrientation(&este->casco, este->orientacao);
    dorme_ou_segue(este);
}
