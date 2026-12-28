/* Lugar sorteado na arquibancada para o clarão de uma câmera. */
#include "uvria_CGfxCrowd.h"
#include "uvria_CXGSRandomNumberGenerator.h"
#pragma STDC FP_CONTRACT OFF
typedef struct uvria_SecaoTorcida_3 {
    uvria_CXGSVector32 fundo, fundo_fim, frente, frente_fim;
    uint8_t desconhecido_30[0x28]; void *sombra; uint8_t desconhecido_5c[0x24]; void *fileira; uint8_t desconhecido_84[16];
} uvria_SecaoTorcida_3;
UVRIA_TAMANHO32(uvria_SecaoTorcida_3, 0x94);
UVRIA_JOGO(_ZN9CGfxCrowd8m_pStandE) extern uvria_Arquibancadas uvria_CGfxCrowd_m_pStand;
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_SorteioJogo *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_Z10XMATH_MaxFff) extern float uvria_XMATH_MaxF(float a, float b);
UVRIA_JOGO(_Z10XMATH_MinFff) extern float uvria_XMATH_MinF(float a, float b);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(uvria_SorteioJogo *este, float minimo, float maximo);

static uvria_CXGSVector32 ate(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b) { return (uvria_CXGSVector32){b->x - a->x, b->y - a->y, b->z - a->z}; }
static uvria_CXGSVector32 na_reta(const uvria_CXGSVector32 *de, uvria_CXGSVector32 d, float comprimento, float passo)
{                                       /* o sorteio de 0 a 127 vira de 0 a 1 metro a partir da ponta */
    float inverso = 1.0f / comprimento;
    return (uvria_CXGSVector32){passo * (d.x * inverso) / 127.0f + de->x, passo * (d.y * inverso) / 127.0f + de->y, passo * (d.z * inverso) / 127.0f + de->z};
}

/* _Z39GFXSTADIUMEFFECT_GetRandomFlashPositioniiR12CXGSVector32 @00162a00
 * : defeito da original: mede as duas bordas da seção, mas anda no máximo um metro nelas; o ponto sai sempre perto do canto.
 * : a original também calcula o tamanho da normal da seção e joga fora; os blocos de sqrtf só entram com raiz inválida.
*/
int32_t uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition(int32_t qual, int32_t secao, uvria_CXGSVector32 *lugar)
{
    const uvria_Arquibancada *a = uvria_CGfxCrowd_m_pStand.itens[qual];
    if (!a->secoes) return 0;
    const uvria_SecaoTorcida_3 *s = a->bloco_secoes + secao;
    if (!s) return 0;
    if (uvria_XMATH_MaxF(s->frente.z, s->fundo_fim.z) - uvria_XMATH_MinF(s->frente.z, s->fundo_fim.z) < 10.0f) return 0;
    float na_frente = (float)uvria_XSYS_RandomNoSync(128), no_fundo = (float)uvria_XSYS_RandomNoSync(128);
    uvria_CXGSVector32 f = ate(&s->frente, &s->frente_fim), g = ate(&s->fundo, &s->fundo_fim);
    uvria_CXGSVector32 p = na_reta(&s->frente, f, sqrtf(f.x * f.x + f.y * f.y + f.z * f.z), na_frente);
    uvria_CXGSVector32 q = na_reta(&s->fundo, g, sqrtf(g.x * g.x + g.y * g.y + g.z * g.z), no_fundo);
    uvria_CXGSVector32 d = ate(&p, &q);
    float comprimento = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z), inverso = 1.0f / comprimento;
    float quanto = uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG, 0.0f, comprimento);
    *lugar = (uvria_CXGSVector32){p.x + d.x * inverso * quanto, p.y + d.y * inverso * quanto, p.z + d.z * inverso * quanto};
    return 1;
}
