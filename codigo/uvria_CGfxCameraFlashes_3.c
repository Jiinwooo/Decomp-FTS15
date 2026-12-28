/* Flashes das câmeras da torcida: sorteio dos lugares e desenho de cada clarão. */
#include "uvria_GFXAID.h"
#include "uvria_CMatchSetup.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_MAX_FLASHES 128
typedef struct {
    uvria_CXGSVector32 lugar;
    float tamanho;
    bool aceso;
    int32_t desconhecido_14, desconhecido_18;
    int32_t secao;                              /* parte da arquibancada */
} uvria_Flash_3;
UVRIA_TAMANHO_FIXO(uvria_Flash_3, 0x20);
typedef struct { uvria_CXGSVector32 posicao; uint32_t cor; float u, v; } uvria_VerticeFlash_3;
UVRIA_TAMANHO_FIXO(uvria_VerticeFlash_3, 0x18);
typedef struct { float v[4]; } uvria_Constante4_3;
typedef struct { uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)]; int32_t fase; } uvria_TGameFlash_3;
typedef struct uvria_ConfigCapacidade uvria_ConfigCapacidade;

UVRIA_JOGO(tGame) extern uvria_TGameFlash_3 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_lista_flashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_pCamFlashesE) extern uvria_Flash_3 *uvria_CGfxCameraFlashes_ms_pCamFlashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_iNumFlashesE) extern int32_t uvria_CGfxCameraFlashes_ms_iNumFlashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes15ms_iFlashStartsE) extern int32_t uvria_CGfxCameraFlashes_ms_iFlashStarts[UVRIA_MAX_FLASHES];
UVRIA_JOGO(_ZN17CGfxCameraFlashes9ms_vVertsE) extern uvria_CXGSVector32 uvria_CGfxCameraFlashes_ms_vVerts[4];
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN9CGfxCrowd24GetNumTotalCrowdSectionsEv) extern int uvria_CGfxCrowd_GetNumTotalCrowdSections(void);
UVRIA_JOGO(_ZN9CGfxCrowd19GetNumCrowdSectionsE15EStadiumSection) extern int uvria_CGfxCrowd_GetNumCrowdSections(int setor);
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigCapacidade *config);
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t, int32_t);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_Z39GFXSTADIUMEFFECT_GetRandomFlashPositioniiR12CXGSVector32) extern int32_t uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition(int32_t qual, int32_t secao, uvria_CXGSVector32 *lugar);
UVRIA_JOGO(_ZN17CGfxCameraFlashes12PrepareFrameEv) extern void uvria_CGfxCameraFlashes_PrepareFrame(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern bool uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_Z16GFXFADE_IsFadingv) extern bool uvria_GFXFADE_IsFading(void);
UVRIA_JOGO(_Z11CAM_GetModei) extern int uvria_CAM_GetMode(int indice);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Constante4_3 *valor, uint32_t quantos);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);

static void cria_lista(void)
{
    uvria_MaterialIndicador material;
    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .cor = 4, .modo_uv = 2, .modo_buffer = 3, .escala = 1.0f, .capacidade = 6 * UVRIA_MAX_FLASHES, .material = &material};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    memset(&material, 0, sizeof material);
    material.total_texturas = 1;
    strcpy(material.shader, "basic_additive");
    strcpy(material.caminho, "PKG:/Data/models/SpecialFX/glare.bmp");
    uvria_lista_flashes = uvria_CXGSVertexList_cria(uvria_novo(sizeof *uvria_lista_flashes, 0, 0), &config);
}

/* _ZN17CGfxCameraFlashes4InitEv @0015be4c

 *        ret(uvria_CGfxCrowd_GetNumTotalCrowdSections)=0,1,2,10,63,64,65 ret(uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition)=0,1,1,1 */
void uvria_CGfxCameraFlashes_Init(void)
{
    cria_lista();
    int32_t secoes = uvria_CGfxCrowd_GetNumTotalCrowdSections();
    if (!secoes || !uvria_CGfxEnv_GetStadiumCapacity(NULL)) return;
    int32_t maximo = secoes * 2, publico = uvria_CMatchSetup_ms_tInfo.publico * 100;
    int32_t lotacao = uvria_divisao_inteira(publico, uvria_CGfxEnv_GetStadiumCapacity(NULL));
    if (maximo > UVRIA_MAX_FLASHES) maximo = UVRIA_MAX_FLASHES;
    int32_t quantos = lotacao * maximo / 100;
    uint64_t bytes = (uint64_t)(uint32_t)quantos * sizeof(uvria_Flash_3);
    uvria_CGfxCameraFlashes_ms_pCamFlashes = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    memset(uvria_CGfxCameraFlashes_ms_pCamFlashes, 0, (uint32_t)bytes);
    uvria_CGfxCameraFlashes_ms_iNumFlashes = 0;
    for (int32_t i = 0; i < quantos; i++) {
        uvria_CXGSVector32 lugar;
        int32_t setor, secao;
        do {
            setor = uvria_XSYS_RandomNoSync(8);
            secao = uvria_XSYS_RandomNoSync(uvria_CGfxCrowd_GetNumCrowdSections(setor));
        } while (uvria_GFXSTADIUMEFFECT_GetRandomFlashPosition(setor, secao, &lugar) != 1);
        uvria_CGfxCameraFlashes_ms_pCamFlashes[i] = (uvria_Flash_3){.lugar = lugar, .secao = secao};
        uvria_CGfxCameraFlashes_ms_iFlashStarts[i] = uvria_XSYS_RandomNoSync(100);
        if (uvria_CGfxCameraFlashes_ms_iNumFlashes++ >= UVRIA_MAX_FLASHES - 1) break;
    }
}

static uvria_VerticeFlash_3 canto(const uvria_Flash_3 *flash, float tamanho, int qual, float u, float v)
{
    uvria_CXGSVector32 c = uvria_CGfxCameraFlashes_ms_vVerts[qual], p = flash->lugar;
    return (uvria_VerticeFlash_3){{p.x + tamanho * c.x, p.y + tamanho * c.y, p.z + tamanho * c.z}, 0xffffffffu, u, v};
}

/* _ZN17CGfxCameraFlashes6RenderEv @0015c498
*/
void uvria_CGfxCameraFlashes_Render(void)
{
    if (uvria_CReplay_Playing() || uvria_GFXFADE_IsFadingOut()) return;
    bool jogando = uvria_CAM_GetMode(uvria_XNET_iLinkNumber) >= 2 && uvria_tGame.fase != 1 && !uvria_GFXFADE_IsFading();
    if (!jogando && !uvria_NIS_Active(false)) return;
    if (!uvria_CGfxCameraFlashes_ms_pCamFlashes) return;
    uvria_CGfxCameraFlashes_PrepareFrame();
    uvria_lista_flashes->vt->Empty(uvria_lista_flashes);
    uvria_glDisable(0xb71);                     /* GL_DEPTH_TEST */
    for (int32_t i = 0; i < uvria_CGfxCameraFlashes_ms_iNumFlashes; i++) {
        const uvria_Flash_3 *flash = &uvria_CGfxCameraFlashes_ms_pCamFlashes[i];
        if (!flash->aceso) continue;
        float tamanho = flash->tamanho * 3.5f;
        tamanho += tamanho;
        uvria_VerticeFlash_3 *v = uvria_lista_flashes->vt->ReserveVertex(uvria_lista_flashes, 6);
        v[0] = canto(flash, tamanho, 2, 1.0f, 0.0f);
        v[1] = canto(flash, tamanho, 1, 1.0f, 1.0f);
        v[2] = canto(flash, tamanho, 0, 0.0f, 1.0f);
        v[3] = v[0];
        v[4] = v[2];
        v[5] = canto(flash, tamanho, 3, 0.0f, 0.0f);
    }
    uvria_glDisable(0xb71);
    uvria_XGSSetShaderConstant(0x1c, &(uvria_Constante4_3){{1.0f, 1.0f, 1.0f, 1.0f}}, 1);
    uvria_lista_flashes->vt->InsertIntoDisplayList(uvria_lista_flashes, NULL, 0, NULL);
    uvria_glEnable(0xb71);
    uvria_glDepthFunc(0x203);
    uvria_glDepthMask(1);
    uvria_glDisable(0xbe2);                     /* GL_BLEND */
}
