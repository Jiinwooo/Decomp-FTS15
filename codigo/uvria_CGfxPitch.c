/* Texturas do gramado e recursos que compõem as linhas e o padrão do campo. */
#include "uvria_CXGSTextureManager.h"
typedef struct {
    uint8_t desconhecido_00[12 + UVRIA_PONTEIROS(1)]; uint32_t detalhe;
    uint8_t desconhecido_10[2], opcao8, opcao4, marcas, opcao2, reservado[2];
    int32_t minimo, maximo;
} uvria_OpcoesTextura_campo;
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTextura_campo padrao; } uvria_OpcoesGlobais_campo;
typedef struct { uint8_t desconhecido_0[0x24], detalhe_gramado; } uvria_Especificacao_campo;
typedef struct uvria_Malha_campo uvria_Malha_campo;
typedef struct { void *destrutor; void (*destroi_e_apaga)(uvria_Malha_campo *); } uvria_VtMalha_campo;
struct uvria_Malha_campo { const uvria_VtMalha_campo *vt; };
UVRIA_TAMANHO32(uvria_OpcoesTextura_campo, 32);
UVRIA_LAYOUT32(uvria_OpcoesTextura_campo, minimo, 0x18);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_campo uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_campo *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(GFXPITCH_iGrassIndex) extern int32_t uvria_GFXPITCH_iGrassIndex;
UVRIA_JOGO(GFXPITCH_iLineIndex) extern int32_t uvria_GFXPITCH_iLineIndex;
UVRIA_JOGO(GFXPITCH_iMudIndex) extern int32_t uvria_GFXPITCH_iMudIndex;
UVRIA_JOGO(GFXPITCH_iCloudIndex) extern int32_t uvria_GFXPITCH_iCloudIndex;
UVRIA_JOGO(GFXPITCH_pPitchLinesVertexList) extern uvria_Malha_campo *uvria_GFXPITCH_pPitchLinesVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesIndexList) extern uint16_t *uvria_GFXPITCH_pPitchLinesIndexList;
UVRIA_JOGO(GFXPITCH_pPitchVertexList) extern uvria_Malha_campo *uvria_GFXPITCH_pPitchVertexList;
UVRIA_JOGO(GFXPITCH_pPitchIndexList) extern uint16_t *uvria_GFXPITCH_pPitchIndexList;
UVRIA_JOGO(GFXPITCH_pDetailVertexList) extern uvria_Malha_campo *uvria_GFXPITCH_pDetailVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesOLVertexList) extern uvria_Malha_campo *uvria_GFXPITCH_pPitchLinesOLVertexList;
UVRIA_JOGO(GFXPITCH_pPatternRTT) extern void *uvria_GFXPITCH_pPatternRTT;
UVRIA_JOGO(GFXPITCH_pPatternTex) extern uvria_CXGSTexture *uvria_GFXPITCH_pPatternTex;
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *gerente, const char *caminho, const uvria_OpcoesTextura_campo *opcoes);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *gerente, int32_t indice, bool imediato);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *alvo);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

/* _ZN9CGfxPitch8InitBaseEv @0016fc44 */
void uvria_CGfxPitch_InitBase(void)
{
    const uvria_OpcoesTextura_campo *padrao = &uvria_g_tGlobalTexLoadOptions.padrao;
    uvria_OpcoesTextura_campo op = *padrao;
    op.detalhe = uvria_GFXSPEC_pSpecification->detalhe_gramado;
    op.minimo = 6;
    uvria_GFXPITCH_iGrassIndex = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, "data/models/pitch/grass_00.png", &op);
    uvria_GFXPITCH_iLineIndex = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, "data/models/pitch/line.png", &op);
    uvria_GFXPITCH_iMudIndex = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, "data/models/pitch/mud.png", padrao);
    uvria_GFXPITCH_iCloudIndex = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, "data/models/pitch/alpha_cloud.png", padrao);
}
static void libera_malha(uvria_Malha_campo **malha)
{
    if (*malha) { (*malha)->vt->destroi_e_apaga(*malha); *malha = NULL; }
}
static void libera_indices(uint16_t **indices)
{
    if (*indices) { uvria_apaga_vetor(*indices); *indices = NULL; }
}

/* _ZN9CGfxPitch8ShutdownEv @00174b58 */
void uvria_CGfxPitch_Shutdown(void)
{
    libera_malha(&uvria_GFXPITCH_pPitchLinesVertexList);
    libera_indices(&uvria_GFXPITCH_pPitchLinesIndexList);
    libera_malha(&uvria_GFXPITCH_pPitchVertexList);
    libera_indices(&uvria_GFXPITCH_pPitchIndexList);
    libera_malha(&uvria_GFXPITCH_pDetailVertexList);
    libera_malha(&uvria_GFXPITCH_pPitchLinesOLVertexList);
    if (uvria_GFXPITCH_pPatternRTT) {
        uvria_CResourceManager_DeleteRenderToTexture(uvria_GFXPITCH_pPatternRTT);
        uvria_GFXPITCH_pPatternRTT = NULL;
        uvria_GFXPITCH_pPatternTex = NULL;
    }
}
static void solta_textura(int32_t *indice)
{
    if (*indice >= 0) uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex, *indice, false);
    *indice = -1;
}

/* _ZN9CGfxPitch12ShutdownBaseEv @00174d50 */
void uvria_CGfxPitch_ShutdownBase(void)
{
    if (uvria_XGS_pTex) {
        solta_textura(&uvria_GFXPITCH_iGrassIndex);
        solta_textura(&uvria_GFXPITCH_iMudIndex);
        solta_textura(&uvria_GFXPITCH_iCloudIndex);
        solta_textura(&uvria_GFXPITCH_iLineIndex);
    } else {
        uvria_GFXPITCH_iGrassIndex = -1;
        uvria_GFXPITCH_iMudIndex = -1;
        uvria_GFXPITCH_iCloudIndex = -1;
        uvria_GFXPITCH_iLineIndex = -1;
    }
}
