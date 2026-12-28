/* Leva para os registradores de sombra as constantes de shader que o programa atual usa. */
#include "uvria_ShaderUsuario.h"
typedef struct { uint32_t valor[4]; } uvria_Constante_3;
typedef struct { uint8_t linhas, linha, componentes, reservado; } uvria_DescConstante_3;
typedef struct { uint32_t vertice[2], pixel[2]; } uvria_UsoConstantes_3;
typedef struct { uint32_t palavra[2]; } uvria_MascaraVertice_3;
typedef struct { uint32_t palavra[3]; } uvria_MascaraPonto_3;
enum { UVRIA_TIPOS_CONSTANTE = 39, UVRIA_PROGRAMAS_FIXOS = 32 };
UVRIA_JOGO(_ZN10CXGSMatLib20s_bApplyingMatLibMatE) extern bool uvria_CXGSMatLib_aplicando;
UVRIA_JOGO(g_iCurrentVertexShader) extern int uvria_g_iCurrentVertexShader;
UVRIA_JOGO(g_iCurrentPixelShader) extern int uvria_g_iCurrentPixelShader;
UVRIA_JOGO(g_tUserShaders) extern uvria_ShaderUsuario uvria_g_tUserShaders[384];
UVRIA_JOGO(g_tShaderConstantFlags) extern uvria_UsoConstantes_3 uvria_g_tShaderConstantFlags[416];
UVRIA_JOGO(g_uVertexShaderRegister) extern const uint32_t uvria_g_uVertexShaderRegister[UVRIA_TIPOS_CONSTANTE];
UVRIA_JOGO(g_uPixelShaderRegister) extern const uint32_t uvria_g_uPixelShaderRegister[UVRIA_TIPOS_CONSTANTE];
UVRIA_JOGO(g_uRegisterSize) extern const uint32_t uvria_g_uRegisterSize[UVRIA_TIPOS_CONSTANTE];
UVRIA_JOGO(g_uShaderCacheOffset) extern uint32_t uvria_g_uShaderCacheOffset[UVRIA_TIPOS_CONSTANTE];
UVRIA_JOGO(g_fConstUserCache) extern uint32_t uvria_g_fConstUserCache[384];
UVRIA_JOGO(g_tConstShadowVSCache) extern uvria_Constante_3 uvria_g_tConstShadowVSCache[64];
UVRIA_JOGO(g_tConstShadowPSCache) extern uvria_Constante_3 uvria_g_tConstShadowPSCache[80];
UVRIA_JOGO(g_tConstShadowVSDesc) extern uvria_DescConstante_3 uvria_g_tConstShadowVSDesc[64];
UVRIA_JOGO(g_tConstShadowPSDesc) extern uvria_DescConstante_3 uvria_g_tConstShadowPSDesc[80];
UVRIA_JOGO(dado_0084e100) extern uint32_t uvria_sombraVSAlterada[2];
UVRIA_JOGO(g_uDirtyPSShadowConsts) extern uint32_t uvria_g_uDirtyPSShadowConsts[3];
UVRIA_JOGO(_Z26UpdateMatrixConstRegistersv) extern void uvria_UpdateMatrixConstRegisters(void);
UVRIA_JOGO(_Z19XGSApplyVSConstantsPKj) extern void uvria_XGSApplyVSConstants(const uvria_MascaraVertice_3 *mascara);
UVRIA_JOGO(_Z19XGSApplyPSConstantsPKj) extern void uvria_XGSApplyPSConstants(const uvria_MascaraPonto_3 *mascara);

static uint32_t retira(uint32_t *alterados, uint32_t usados)    /* tira da lista de alterados os que vão agora */
{
    uint32_t agora = *alterados & usados;
    *alterados &= ~usados;
    return agora;
}
static void copia(uint32_t tipo, uint32_t registro, uvria_Constante_3 *sombra, uvria_DescConstante_3 *descricao, uint32_t *alterados, uint32_t *mascara)
{
    uint32_t linhas = uvria_g_uRegisterSize[tipo];
    if (registro == UINT32_MAX || registro >= linhas + registro) return;
    const uint32_t *valor = &uvria_g_fConstUserCache[uvria_g_uShaderCacheOffset[tipo]];
    for (uint32_t i = 0; i != linhas; i++, valor += 4) {
        uint32_t r = registro + i, bit = 1u << (r & 31), *s = sombra[r].valor;
        if (valor[0] != s[0] || valor[1] != s[1] || valor[2] != s[2] || valor[3] != s[3]) {
            alterados[r >> 5] |= bit;
            memcpy(s, valor, 16);
        }
        descricao[r].linhas = (uint8_t)linhas;
        descricao[r].linha = (uint8_t)i;
        descricao[r].componentes = 4;
        mascara[r >> 5] |= retira(&alterados[r >> 5], bit);
    }
}
static void aplica_material(void)
{                                       /* os programas dos materiais vêm depois dos 32 fixos */
    uvria_MascaraVertice_3 vertice;
    uvria_MascaraPonto_3 ponto;
    const uvria_ShaderUsuario *s = &uvria_g_tUserShaders[uvria_g_iCurrentVertexShader - UVRIA_PROGRAMAS_FIXOS];
    for (int i = 0; i < 2; i++) vertice.palavra[i] = retira(&uvria_sombraVSAlterada[i], s->registros_vs[i]);
    uvria_XGSApplyVSConstants(&vertice);
    for (int i = 0; i < 3; i++) ponto.palavra[i] = retira(&uvria_g_uDirtyPSShadowConsts[i], s->registros_ps[i]);
    uvria_XGSApplyPSConstants(&ponto);
}

/* _Z23XGSApplyShaderConstantsb @003872f4

 *        uvria_g_uShaderCacheOffset=0..360 uvria_g_fConstUserCache=0,0,0,1 uvria_g_tConstShadowVSCache.valor=0,0,0,1 uvria_g_tConstShadowPSCache.valor=0,0,0,1 */
void uvria_XGSApplyShaderConstants(bool todas)
{
    if (uvria_CXGSMatLib_aplicando) {
        aplica_material();
        return;
    }
    uvria_MascaraVertice_3 mascara_vertice = {{0, 0}};
    uvria_MascaraPonto_3 mascara_ponto = {{0, 0, 0}};
    uvria_UpdateMatrixConstRegisters();
    for (uint32_t grupo = 0; grupo < 2; grupo++) {
        uint32_t vertice = UINT32_MAX, pixel = UINT32_MAX;
        if (!todas) {
            vertice = uvria_g_iCurrentVertexShader != -1 ? uvria_g_tShaderConstantFlags[uvria_g_iCurrentVertexShader].vertice[grupo] : 0;
            pixel = uvria_g_iCurrentPixelShader != -1 ? uvria_g_tShaderConstantFlags[uvria_g_iCurrentPixelShader].pixel[grupo] : 0;
        }
        for (uint32_t i = 0; i < 32 && grupo * 32 + i < UVRIA_TIPOS_CONSTANTE; i++) {
            uint32_t tipo = grupo * 32 + i;
            if (vertice >> i & 1) copia(tipo, uvria_g_uVertexShaderRegister[tipo], uvria_g_tConstShadowVSCache, uvria_g_tConstShadowVSDesc, uvria_sombraVSAlterada, mascara_vertice.palavra);
            if (pixel >> i & 1) copia(tipo, uvria_g_uPixelShaderRegister[tipo], uvria_g_tConstShadowPSCache, uvria_g_tConstShadowPSDesc, uvria_g_uDirtyPSShadowConsts, mascara_ponto.palavra);
        }
    }
    uvria_XGSApplyVSConstants(&mascara_vertice);
    uvria_XGSApplyPSConstants(&mascara_ponto);
}
