/* Chuva e neve: andamento a cada quadro e desenho das gotas e flocos. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CReplay.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_PARTICULAS 1000
typedef struct { uvria_CXGSVector32 posicao, velocidade; float tamanho; } uvria_WeatherParticle_3;
UVRIA_TAMANHO_FIXO(uvria_WeatherParticle_3, 0x1c);
typedef struct { uint8_t desconhecido_00[0x14]; int32_t zoom; uint8_t desconhecido_18[0x68]; } uvria_CameraClima_3;
typedef struct {
    uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)];
    int32_t fase;
    uint8_t desconhecido_8a04[0x8f24 - 0x8a04 + UVRIA_PONTEIROS(11)];
    uvria_CameraClima_3 cameras[4];
} uvria_TGameClima_3;
UVRIA_LAYOUT32(uvria_TGameClima_3, fase, 0x8a00);
UVRIA_LAYOUT32(uvria_TGameClima_3, cameras[0].zoom, 0x8f38);

UVRIA_JOGO(tGame) extern uvria_TGameClima_3 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(_ZN17CGFXPrecipitation15s_eTypeForLevelE) extern int uvria_CGFXPrecipitation_s_eTypeForLevel;
UVRIA_JOGO(_ZN17CGFXPrecipitation9s_bInitedE) extern bool uvria_CGFXPrecipitation_s_bInited;
UVRIA_JOGO(_ZN17CGFXPrecipitation20s_iLastReplayCounterE) extern int32_t uvria_ultimo_quadro_clima;
UVRIA_JOGO(_ZN17CGFXPrecipitation14s_iLastCamZoomE) extern int32_t uvria_ultimo_zoom_clima;
UVRIA_JOGO(_ZN17CGFXPrecipitation12s_pParticlesE) extern uvria_WeatherParticle_3 *uvria_CGFXPrecipitation_s_pParticles;
UVRIA_JOGO(_ZN17CGFXPrecipitation11s_pVertListE) extern uvria_CXGSVertexList *uvria_CGFXPrecipitation_s_pVertList;
UVRIA_JOGO(_ZN17CGFXPrecipitation22s_precipitationDensityE) extern uint32_t uvria_CGFXPrecipitation_s_precipitationDensity;
UVRIA_JOGO(dado_006c3364) extern uint32_t uvria_densidade_precip;
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_DadosReplay *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay16s_iReplayPlayLenE) extern int32_t uvria_CReplay_s_iReplayPlayLen;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN12CXGSVector3214s_vUnitVectorYE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vUnitVectorY;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN7CReplay10GetControlEv) extern int uvria_CReplay_GetControl(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation27Particle_InitialiseParticleEPNS_16TWeatherParticleEb22EFTS_PrecipitationZoom) extern void uvria_CGFXPrecipitation_Particle_InitialiseParticle(uvria_WeatherParticle_3 *este, bool inicial, int zoom);
UVRIA_JOGO(_ZN17CGFXPrecipitation15Particle_UpdateEv) extern void uvria_CGFXPrecipitation_Particle_Update(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation10UpdateWindEb) extern void uvria_CGFXPrecipitation_UpdateWind(bool forca);
UVRIA_JOGO(_ZN17CGFXPrecipitation26UpdatePrecipitationDensityEb) extern void uvria_CGFXPrecipitation_UpdatePrecipitationDensity(bool forca);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN10CXGSCamera19GetForwardDirectionER12CXGSVector32) extern void uvria_CXGSCamera_GetForwardDirection(uvria_CXGSVector32 *direcao);
UVRIA_JOGO(_Z23MakeOrientationMatrix32RK12CXGSVector32PS0_) extern uvria_CXGSMatrix32 uvria_MakeOrientationMatrix32(const uvria_CXGSVector32 *, const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN14CXGSVertexList5AddUVEff) extern void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList *este, float u, float v);
UVRIA_JOGO(_ZN14CXGSVertexList11AddPositionERK12CXGSVector32) extern void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList *este, const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN14CXGSVertexList18AddColourARGB_8888Ej) extern void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList *este, uint32_t argb);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t);

/* _ZN17CGFXPrecipitation6UpdateEv @00176214

 *        uvria_ultimo_zoom_clima=0..99 uvria_ultimo_quadro_clima=0,49,50,51,100,101,150,151 quadro_atual=0,1,100 uvria_CReplay_s_iReplayPlayLen=0..8 ret(uvria_CReplay_GetControl)=0..3 tamanho=0.0..1.0 */
void uvria_CGFXPrecipitation_Update(void)
{
    if (uvria_CGFXPrecipitation_s_eTypeForLevel == 0 || uvria_CGFXPrecipitation_s_eTypeForLevel == 3 || !uvria_CGFXPrecipitation_s_bInited) return;
    if (uvria_CGameLoop_IsPaused() && !uvria_CReplay_Playing()) return;
    if (!uvria_CReplay_s_pReplayPlay) return;

    if (abs(uvria_ultimo_quadro_clima - uvria_CReplay_s_pReplayPlay->quadro_atual) > 50)      /* o replay saltou: espalha tudo de novo */
        for (uint32_t i = 0; i < UVRIA_PARTICULAS; i++)
            if (i < uvria_densidade_precip) uvria_CGFXPrecipitation_Particle_InitialiseParticle(&uvria_CGFXPrecipitation_s_pParticles[i], true, 0);

    if (!uvria_CReplay_Playing()) uvria_CGFXPrecipitation_Particle_Update();
    else if (uvria_CReplay_s_pReplayPlay->quadro_atual < uvria_CReplay_s_iReplayPlayLen * 32 - 64 && uvria_CReplay_GetControl() != 2) uvria_CGFXPrecipitation_Particle_Update();
    if (!uvria_CReplay_Playing()) {
        uvria_CGFXPrecipitation_UpdateWind(false);
        uvria_CGFXPrecipitation_UpdatePrecipitationDensity(false);
    }

    int32_t zoom = uvria_tGame.cameras[uvria_XNET_iLinkNumber].zoom;
    if (uvria_ultimo_zoom_clima && uvria_ultimo_zoom_clima != zoom) {       /* as partículas crescem ou encolhem com a câmera */
        float cresce = 50.0f / (float)(uvria_ultimo_zoom_clima - zoom);
        for (uint32_t i = 0; i < UVRIA_PARTICULAS; i++) {
            if (i >= uvria_densidade_precip) continue;
            uvria_WeatherParticle_3 *p = &uvria_CGFXPrecipitation_s_pParticles[i];
            float tamanho = p->tamanho += cresce;
            if (tamanho < 0.15f) uvria_CGFXPrecipitation_Particle_InitialiseParticle(p, true, 1);
            else if (tamanho > 0.5f) uvria_CGFXPrecipitation_Particle_InitialiseParticle(p, true, 2);
        }
        zoom = uvria_tGame.cameras[uvria_XNET_iLinkNumber].zoom;
    }
    uvria_ultimo_quadro_clima = uvria_CReplay_s_pReplayPlay->quadro_atual;
    uvria_ultimo_zoom_clima = zoom;
}

static void ponto(float x, float y, float z, float u, float v, uint32_t cor)
{
    uvria_CXGSVertexList_AddUV(uvria_CGFXPrecipitation_s_pVertList, u, v);
    uvria_CXGSVertexList_AddPosition(uvria_CGFXPrecipitation_s_pVertList, &(uvria_CXGSVector32){x, y, z});
    uvria_CXGSVertexList_AddColourARGB_8888(uvria_CGFXPrecipitation_s_pVertList, cor);
}
static uvria_CXGSMatrix32 de_frente_para_a_camera(uvria_CXGSVector32 posicao)
{
    uvria_CXGSMatrix32 m = uvria_matriz_identidade;
    uvria_CXGSVector32 frente;
    uvria_CXGSCamera_GetForwardDirection(&frente);
    uvria_CXGSMatrix32 o = uvria_MakeOrientationMatrix32(&frente, &uvria_CXGSVector32_s_vUnitVectorY);
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) m.m[i][j] = o.m[j][i];
    m.m[3][0] = posicao.x;
    m.m[3][1] = posicao.y;
    m.m[3][2] = posicao.z;
    return m;
}

/* _ZN17CGFXPrecipitation15Particle_RenderEv @001767f4

 *        uvria_CGFXPrecipitation_s_precipitationDensity=0..7 uvria_tGame.fase=0..3 uvria_XGS_eGraphicsState=4,5 */
void uvria_CGFXPrecipitation_Particle_Render(void)
{
    static const float ALTURA_CHUVA[6] = {0.16f, 0.19f, 0.19f, 0.19f, 0.24f, 0.28f};      /* pela força, de 1 a 6 */
    uvria_CXGSVector32 camera;
    uvria_CXGSCamera_GetPosition(&camera);
    uvria_glDisable(0xb44);                     /* GL_CULL_FACE */
    bool chuva = uvria_CGFXPrecipitation_s_eTypeForLevel == 1;
    uint32_t forca = uvria_CGFXPrecipitation_s_precipitationDensity - 1, cor = chuva ? 0x50ffffffu : 0x80ffffffu;
    float altura = !chuva ? 0.015f : forca <= 5 ? ALTURA_CHUVA[forca] : 0.0f, largura = chuva ? 0.005f : 0.015f;
    float recuo = uvria_tGame.fase == 2 ? -2.0f : uvria_NIS_Active(false) ? 4.0f : 0.0f;

    for (uint32_t i = 0; i < uvria_densidade_precip; i++) {
        const uvria_WeatherParticle_3 *p = &uvria_CGFXPrecipitation_s_pParticles[i];
        if (!(p->posicao.y > -4.0f)) continue;
        float dx = largura * p->tamanho, dy = altura * p->tamanho, z = recuo + p->posicao.z + 0.0f;
        float x0 = p->posicao.x - dx, x1 = dx + p->posicao.x, y0 = p->posicao.y - dy, y1 = p->posicao.y + dy;
        ponto(x0, y0, z, 0.0f, 0.0f, cor);
        ponto(x1, y1, z, 1.0f, -1.0f, cor);
        ponto(x1, y0, z, 1.0f, 0.0f, cor);
        ponto(x1, y1, z, 1.0f, -1.0f, cor);
        ponto(x0, y0, z, 0.0f, 0.0f, cor);
        ponto(x0, y1, z, 0.0f, -1.0f, cor);
    }
    uvria_CXGSMatrix32 matriz = de_frente_para_a_camera(camera);
    uvria_CXGSVertexList *lista = uvria_CGFXPrecipitation_s_pVertList;
    lista->vt->InsertIntoDisplayList(lista, NULL, 0, &matriz);
    lista->vt->Empty(lista);
    uvria_glEnable(0xb44);
    uvria_glFrontFace(uvria_XGS_eGraphicsState == 5 ? 0x901 : 0x900);
}
