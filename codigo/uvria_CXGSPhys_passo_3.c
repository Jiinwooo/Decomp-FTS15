/* Mundo da física: anda em passos iguais, procura quem encosta em quem e move todo mundo. */
#include "uvria_CXGSRigidBody_3.h"
#include "uvria_CXGSCloth_3.h"
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern uvria_ItemCelula_3 *uvria_CXGSMem_Reallocate_Internal(uvria_ItemCelula_3 *memoria, int32_t heap, uint32_t bytes);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
UVRIA_JOGO(_ZN13CXGSRigidBody11DoCollisionEP8CXGSPhysPS_) extern void uvria_CXGSRigidBody_DoCollision_corpo(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, uvria_Corpo_3 *outro);
UVRIA_JOGO(_ZN16CXGSPhysParticle11DoCollisionEP8CXGSPhysP13CXGSRigidBody) extern void uvria_CXGSPhysParticle_DoCollision(uvria_Particula_3 *este, uvria_MundoFisico_3 *fisica, uvria_Corpo_3 *corpo);
UVRIA_JOGO(_ZN9CXGSCloth11DoCollisionEP8CXGSPhysP13CXGSRigidBody) extern void uvria_CXGSCloth_DoCollision(uvria_Tecido_3 *este, uvria_MundoFisico_3 *mundo, uvria_Corpo_3 *corpo);
UVRIA_JOGO(_ZN10CXGSSpring9IntegrateEv) extern void uvria_CXGSSpring_Integrate(void *este);
UVRIA_JOGO(_ZN13CXGSRigidBody9IntegrateEP8CXGSPhysP10CXGSKDTree) extern void uvria_CXGSRigidBody_Integrate(uvria_Corpo_3 *este, uvria_MundoFisico_3 *fisica, void *arvore);
UVRIA_JOGO(_ZN16CXGSPhysParticle9IntegrateEP8CXGSPhysP10CXGSKDTree) extern void uvria_CXGSPhysParticle_Integrate(uvria_Particula_3 *este, uvria_MundoFisico_3 *fisica, void *arvore);
UVRIA_JOGO(_ZN9CXGSCloth9IntegrateEv) extern void uvria_CXGSCloth_Integrate(uvria_Tecido_3 *este);

static inline int32_t chao(float x)
{
    const int32_t n = (int32_t)x;
    return x < 0.0f ? n - 1 : n;
}

/* A casa em que a posição está, já puxada para a casa ao lado mais perto. */
typedef struct { int32_t casa; bool perto_do_comeco; } uvria_Casa_3;
static inline uvria_Casa_3 acha_casa(float posicao, float casas_por_metro)
{
    const float x = posicao * casas_por_metro;
    const int32_t casa = chao(x);
    return (uvria_Casa_3){casa, x - (float)casa < 0.5f};
}

static inline void tira_da_celula(uvria_CelulaFisica_3 *c, int32_t qual)
{
    for (int32_t i = 0; i < c->total; i++) {
        if (c->itens[i].corpo != qual) continue;
        if (c->total - i > 1) memmove(&c->itens[i], &c->itens[i + 1], (size_t)(c->total - i - 1) * sizeof *c->itens);
        c->total--;
        const uint32_t cabem = (uint32_t)c->total * 4;
        if (c->capacidade <= cabem) return;
        if (cabem) c->itens = uvria_CXGSMem_Reallocate_Internal(c->itens, 0, cabem * (uint32_t)sizeof *c->itens);
        else {
            uvria_CXGSMem_Free_Internal(c->itens, 0);
            c->itens = NULL;
        }
        c->capacidade = cabem;
        return;
    }
}

static inline void poe_na_celula(uvria_CelulaFisica_3 *c, int32_t qual)
{
    if ((uint32_t)c->total >= c->capacidade) {
        c->capacidade = c->capacidade < 4 ? 4 : c->capacidade * 4;
        c->itens = uvria_CXGSMem_Reallocate_Internal(c->itens, 0, c->capacidade * (uint32_t)sizeof *c->itens);
    }
    c->itens[c->total].corpo = qual;
    c->total++;
}

/* Só testa contra corpos de número menor: cada par passa uma vez. Dois que dormem não se testam. */
static inline void bate_na_celula(uvria_MundoFisico_3 *f, const uvria_CelulaFisica_3 *c, uvria_Corpo_3 *corpo, int32_t qual, bool dorme)
{
    const uvria_ItemCelula_3 *itens = c->itens;
    for (int32_t i = 0, n = c->total; i < n; i++) {
        const int32_t j = itens[i].corpo;
        if (j >= qual) continue;
        uvria_Corpo_3 *outro = f->corpos_ativos[j];
        if (dorme && outro->dorme) continue;
        uvria_CXGSRigidBody_DoCollision_corpo(corpo, f, outro);
    }
}

static inline void bate_entre_corpos(uvria_MundoFisico_3 *f, int32_t qual)
{
    uvria_Corpo_3 *corpo = f->corpos_ativos[qual];
    const uvria_Casa_3 x = acha_casa(corpo->posicao.x, f->casas_por_metro), y = acha_casa(corpo->posicao.y, f->casas_por_metro), z = acha_casa(corpo->posicao.z, f->casas_por_metro);
    if (corpo->andou) {
        uvria_CelulaFisica_3 *nova = &f->grade[x.casa & 1][y.casa & 1][z.casa & 1];
        if (nova != corpo->celula) {
            tira_da_celula(corpo->celula, qual);
            poe_na_celula(nova, qual);
            corpo->celula = nova;
        }
        corpo->andou = false;
    }
    const int32_t cx = (x.casa + x.perto_do_comeco) & 1, cy = (y.casa + y.perto_do_comeco) & 1, cz = (z.casa + z.perto_do_comeco) & 1;
    const bool dorme = corpo->dorme;
    for (int32_t i = 0; i < 8; i++) bate_na_celula(f, &f->grade[cx ^ (i >> 2)][cy ^ (i >> 1 & 1)][cz ^ (i & 1)], corpo, qual, dorme);
}

/* De que casa até que casa o tecido vai num eixo; duas já dão a volta na grade. */
typedef struct { int32_t primeira, quantas; } uvria_FaixaCasas_3;
static inline uvria_FaixaCasas_3 casas_do_tecido(float menor, float maior, float casas_por_metro)
{
    const float a = casas_por_metro * menor, b = casas_por_metro * maior;
    const int32_t casa_a = chao(a), casa_b = chao(b);
    const int32_t primeira = a - (float)casa_a < 0.5f ? casa_a - 1 : casa_a;
    int32_t quantas = casa_b + 1 - primeira;
    if (b - (float)casa_b > 0.5f) quantas++;
    return (uvria_FaixaCasas_3){primeira, quantas > 2 ? 2 : quantas};
}

static inline void bate_no_tecido(uvria_MundoFisico_3 *f, int32_t qual)
{
    const uvria_Tecido_3 *t = f->tecidos_ativos[qual];
    const float k = f->casas_por_metro;
    const uvria_FaixaCasas_3 x = casas_do_tecido(t->caixa_min.x, t->caixa_max.x, k), y = casas_do_tecido(t->caixa_min.y, t->caixa_max.y, k), z = casas_do_tecido(t->caixa_min.z, t->caixa_max.z, k);
    for (int32_t i = 0; i < x.quantas; i++)
        for (int32_t j = 0; j < y.quantas; j++)
            for (int32_t l = 0; l < z.quantas; l++) {
                const uvria_CelulaFisica_3 *c = &f->grade[(x.primeira + i) & 1][(y.primeira + j) & 1][(z.primeira + l) & 1];
                const uvria_ItemCelula_3 *itens = c->itens;
                for (int32_t m = 0, n = c->total; m < n; m++) uvria_CXGSCloth_DoCollision(f->tecidos_ativos[qual], f, f->corpos_ativos[itens[m].corpo]);
            }
}

static inline void bate_tudo(uvria_MundoFisico_3 *f)
{
    enum { UVRIA_POUCOS_CORPOS = 15 };
    for (int32_t i = 0; i < f->total_corpos_ativos; i++) bate_entre_corpos(f, i);
    for (int32_t i = 0; i < f->total_particulas_soltas; i++)
        for (int32_t j = 0; j < f->total_corpos_ativos; j++) uvria_CXGSPhysParticle_DoCollision(f->particulas_soltas[i], f, f->corpos_ativos[j]);
    const bool poucos = f->total_corpos_ativos < UVRIA_POUCOS_CORPOS;
    for (int32_t i = 0; i < f->total_tecidos_ativos; i++) {
        const uvria_Tecido_3 *t = f->tecidos_ativos[i];
        if (!t->colide) continue;
        if (!poucos) bate_no_tecido(f, i);
        else for (int32_t j = 0; j < f->total_corpos_ativos; j++) uvria_CXGSCloth_DoCollision(f->tecidos_ativos[i], f, f->corpos_ativos[j]);
    }
}

/* _ZN8CXGSPhys6UpdateEfPFvvE @00440708
*/
void uvria_CXGSPhys_Update(uvria_MundoFisico_3 *este, float dt, void (*depois)(void))
{
    este->tempo_pedido = (dt > 0.1f ? 0.1f : dt) + este->tempo_pedido;
    while (este->tempo_feito < este->tempo_pedido) {
        bate_tudo(este);
        for (int32_t i = 0; i < este->total_molas_ativas; i++) uvria_CXGSSpring_Integrate(este->molas_ativas[i]);
        for (int32_t i = 0; i < este->total_corpos_ativos; i++) uvria_CXGSRigidBody_Integrate(este->corpos_ativos[i], este, este->arvore);
        for (int32_t i = 0; i < este->total_particulas_ativas; i++) uvria_CXGSPhysParticle_Integrate(este->particulas_ativas[i], este, este->arvore);
        for (int32_t i = 0; i < este->total_tecidos_ativos; i++) uvria_CXGSCloth_Integrate(este->tecidos_ativos[i]);
        este->tempo_feito = este->passo + este->tempo_feito;
        if (depois) depois();
        este->passos_feitos++;
    }
}
