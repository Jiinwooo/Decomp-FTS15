/* Estádio: pinta as faixas dos dois times, com o nome do estádio, os escudos e os melhores jogadores. */
#include "uvria_CGfxEnv_3.h"
#include "uvria_TPlayerInfo.h"
enum { UVRIA_FAIXA = 256, UVRIA_FAIXA_PONTOS = 255, UVRIA_FAIXA_565 = 0x8363, UVRIA_BYTES_TEXTURA = 0x44, UVRIA_LETRAS_NOME = 17 };
/* Um time da partida, com o que as faixas usam. */
typedef struct {
    int32_t id; uint8_t desconhecido_0004[0x18 - 4];
    uint32_t cor_1, cor_2; uint8_t desconhecido_0020[0x2c - 0x20];
    uint32_t cor_reserva; uint8_t desconhecido_0030[0x10ec - 0x30];
    const uvria_TPlayerInfo *destaques;                                 /* 0x10ec: o craque e o capitão, quando já vieram prontos */
    uint8_t desconhecido_10f0[8 + UVRIA_PONTEIROS(2)];
} uvria_TimeFaixa_3;
UVRIA_TAMANHO32(uvria_TimeFaixa_3, 0x10f8);
typedef struct { uint8_t desconhecido_0000[0x2840 + UVRIA_PONTEIROS(35)]; uvria_TimeFaixa_3 times[2]; uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)], lados_invertidos; } uvria_TGameFaixas_3;
UVRIA_LAYOUT32(uvria_TGameFaixas_3, lados_invertidos, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGameFaixas_3 uvria_tGame;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisEnv_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uint8_t uvria_CContext_s_tRenderMutex[36];
UVRIA_JOGO(_ZN7CGfxEnv15ms_sStadiumNameE) extern uvria_letra uvria_CGfxEnv_nome[24];
UVRIA_JOGO(_ZN7CGfxEnv26ms_pStadiumDressingTextureE) extern uvria_CXGSTexture *uvria_CGfxEnv_ms_pStadiumDressingTexture[4];
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *nome, const uvria_OpcoesTexEnv_3 *opcoes, bool a, bool b);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *mutex);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern void *uvria_CTeam_GetTeamMan(const uvria_TimeFaixa_3 *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern void *uvria_CTeamManagement_GetLineup(void *este);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern void *uvria_CTeamManagement_GetRoles(void *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const void *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetBestPlayerER11TPlayerInfoiib) extern void uvria_CTeamLineup_GetBestPlayer(void *este, uvria_TPlayerInfo *sai, int32_t a, int32_t b, bool c);
UVRIA_JOGO(_ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole) extern int32_t uvria_CTeamRoles_GetPlayerRole(const void *este, int32_t papel);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai, int32_t jogador, int32_t time, bool completo, void *rom, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool traduz, int32_t indice);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **saida, int formato, int largura, int altura, unsigned fundo, int extra, int profundidade);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *alvo);
UVRIA_JOGO(_Z16FETU_GetTeamLogoPP11CXGSTextureiiiPK18CXGSTexLoadOptions) extern void uvria_FETU_GetTeamLogo_textura(uvria_CXGSTexture **saida, int time, int indice, int tamanho, const uvria_OpcoesTexEnv_3 *opcoes);
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern unsigned uvria_XMATH_RGBDiff(unsigned a, unsigned b);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *este, bool a);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *este, bool a, bool b, bool c);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool cor, unsigned qual, bool profundidade, bool estencil, int valor);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN7CGfxEnv31CreateStadiumDressingBackgroundEiiiiiRjS0_bP11CXGSTexture) extern void uvria_CGfxEnv_CreateStadiumDressingBackground(int32_t tipo, int32_t x, int32_t y, int32_t largura, int32_t altura, uint32_t *fundo, uint32_t *detalhe, bool troca, uvria_CXGSTexture *textura);
UVRIA_JOGO(_ZN7CGfxEnv24PrintStadiumDressingTextEPwiijji) extern void uvria_CGfxEnv_PrintStadiumDressingText(const uvria_letra *texto, int x, int y, uint32_t cor, uint32_t fundo, int largura);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP11CXGSTextureffff) extern void uvria_FTS2D_DrawTexScale(uvria_CXGSTexture *textura, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *textura, uint16_t unidade);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x, float y, float largura, float altura, uint32_t cor, float angulo, float cx, float cy);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_CXGSTexture *uvria_CXGSTexture_cria_dimensoes(uvria_CXGSTexture *este, int largura, int altura, int mips, int formato, int heap, bool local);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uint8_t *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *este, int x, int y);
UVRIA_JOGO(_ZN11CXGSTexture9LoadPixelEPhib) extern uint32_t uvria_CXGSTexture_LoadPixel(uvria_CXGSTexture *este, uint8_t *pixel, int indice, bool paleta);
UVRIA_JOGO(_ZN11CXGSTexture10StorePixelEPhjib) extern void uvria_CXGSTexture_StorePixel(uvria_CXGSTexture *este, uint8_t *pixel, uint32_t cor, int indice, bool paleta);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_CXGSTexture *este, int filtro);
UVRIA_JOGO(_ZN11CXGSTexture20FreeLocalTextureDataEv) extern void uvria_CXGSTexture_FreeLocalTextureData(uvria_CXGSTexture *este);

/* Cor em quatro partes de 0 a 1. */
typedef struct { float a, r, g, b; } uvria_CorFaixa_3;
static inline uvria_CorFaixa_3 separa(uint32_t cor)
{
    return (uvria_CorFaixa_3){(float)(cor >> 24) / 255.0f, (float)(cor >> 16 & 255) / 255.0f, (float)(cor >> 8 & 255) / 255.0f, (float)(cor & 255) / 255.0f};
}
static inline uint32_t parte(float x)
{
    const int32_t n = (int32_t)(x * 255.0f);
    return n < 0 ? 0 : n > 255 ? 255 : (uint32_t)n;
}
/* A ida e a volta perdem 1 em algumas cores, porque a conta corta em vez de arredondar. */
static inline uint32_t junta(uvria_CorFaixa_3 c) { return parte(c.a) << 24 | parte(c.r) << 16 | parte(c.g) << 8 | parte(c.b); }

static inline void solta(uvria_CXGSTexture *t) { if (t) uvria_apaga(uvria_CXGSTexture_destroi(t)); }

/* O melhor do time e o dono do papel 0. Sem escalação, usa os que já vieram na partida ou o nome do time. */
static inline void escolhe_destaques(int32_t i, int32_t lado, uvria_TPlayerInfo *melhor, uvria_TPlayerInfo *capitao)
{
    const uvria_TimeFaixa_3 *times = uvria_tGame.times, *time = &times[lado];
    if (uvria_CTeam_GetTeamMan(&times[i])) {
        void *escalacao = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(time));
        const void *papeis = uvria_CTeamManagement_GetRoles(uvria_CTeam_GetTeamMan(time));
        if (escalacao && !uvria_MR_bReplayViewer) {
            const int32_t n = uvria_CTeamLineup_GetNumPlayers(escalacao);
            if (papeis && n) {
                uvria_CTeamLineup_GetBestPlayer(escalacao, melhor, 4, 0, true);
                if (uvria_CDataBase_GetPlayerInfo(capitao, uvria_CTeamRoles_GetPlayerRole(papeis, 0), -2, true, NULL, -1)) return;
            }
        }
    }
    if (times[0].destaques) {                                /* a original só confere o do primeiro time */
        *melhor = time->destaques[0];
        *capitao = time->destaques[1];
        return;
    }
    uvria_xstrlcpy(melhor->nomes[1], uvria_CDataBase_GetTeamName(time->id, 2, true, -1), UVRIA_LETRAS_NOME);
    uvria_xstrlcpy(capitao->nomes[1], uvria_CDataBase_GetTeamName(time->id, 2, true, -1), UVRIA_LETRAS_NOME);
}

static inline void escreve(const uvria_letra *texto, int32_t x, int32_t y, uint32_t cor, uint32_t fundo, int32_t largura)
{
    uvria_letra maiusculas[256];
    uvria_FESU_Capitalize(maiusculas, texto, 256);
    uvria_CGfxEnv_PrintStadiumDressingText(maiusculas, x, y, cor, fundo, largura);
}

/* A folha de um time: estádio em cima, nome do time, faixa do craque e os dois quadros de baixo. */
static inline uvria_CXGSTexture *pinta(void *alvo, const uvria_TimeFaixa_3 *time, uint32_t cor_base, uint32_t cor_1, uint32_t cor_2, uvria_CXGSTexture *const *escudo, const uvria_TPlayerInfo *melhor, const uvria_TPlayerInfo *capitao, uvria_CXGSTexture *sombra)
{
    const float longe = -999999.0f;
    uint32_t a = cor_1, b = cor_2, fundo, detalhe;
    uvria_CXGSTexture *listras = uvria_CXGSTexture_LoadName("PKG:/data/env/stadium/flags_diag.png", &uvria_g_tGlobalTexLoadOptions.padrao, true, false);
    uvria_XMATH_RGBDiff(cor_1, 0xffffffff);
    uvria_CXGSRenderToTexture_BeginRenderToTexture(alvo, false);
    uvria_XGSClear(true, 0x00ffffff, true, true, 0);
    uvria_XGS2D_BeginScene();
    uvria_XGS2D_BeginBatch();
    uvria_FTS2D_SetBlendModulate();
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(3);
    fundo = cor_base;
    detalhe = cor_2;
    uvria_CGfxEnv_CreateStadiumDressingBackground(0, 0, 0, 256, 32, &fundo, &detalhe, false, listras);
    escreve(uvria_CGfxEnv_nome, 128, 16, fundo, fundo, 240);
    uvria_CGfxEnv_CreateStadiumDressingBackground(1, 0, 32, 256, 48, &b, &a, true, listras);
    escreve(uvria_CDataBase_GetTeamName(time->id, 2, true, -1), 128, 56, cor_1, cor_2, 240);
    fundo = a;
    detalhe = b;
    uvria_CGfxEnv_CreateStadiumDressingBackground(2, 0, 80, 256, 48, &fundo, &detalhe, true, listras);
    if (*escudo) {
        uvria_FTS2D_DrawTexScale(*escudo, 0.0f, 90.0f, 48.0f, 28.0f);
        uvria_FTS2D_DrawTexScale(*escudo, 208.0f, 90.0f, 48.0f, 28.0f);
    }
    escreve(melhor->nomes[1], 128, 104, fundo, detalhe, 176);
    fundo = a;
    detalhe = b;
    uvria_CGfxEnv_CreateStadiumDressingBackground(3, 0, 128, 128, 128, &fundo, &detalhe, true, listras);
    if (*escudo) uvria_FTS2D_DrawTexScale(*escudo, 12.0f, 134.0f, 104.0f, 104.0f);
    fundo = a;
    detalhe = b;
    uvria_CGfxEnv_CreateStadiumDressingBackground(4, 128, 128, 128, 128, &fundo, &detalhe, true, listras);
    escreve(capitao->nomes[1], 192, 154, fundo, detalhe, 120);
    if (*escudo) uvria_FTS2D_DrawTexScale(*escudo, 154.0f, 170.0f, 76.0f, 76.0f);
    uvria_XGS2D_SetTexture(sombra, 0);
    uvria_XGS2D_DrawTexturedRect(0.0f, 0.0f, 256.0f, 256.0f, 0xee808080, 0.0f, longe, longe);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
    solta(listras);
    return uvria_CXGSRenderToTexture_EndRenderToTexture(alvo, true, false, true);
}

static inline uint32_t le_ponto(uvria_CXGSTexture *t, int32_t x, int32_t y)
{
    return uvria_CXGSTexture_LoadPixel(t, uvria_CXGSTexture_GetPixel(t, x, y), 0, false);
}
static inline void poe_ponto(uvria_CXGSTexture *t, int32_t x, int32_t y, uint32_t cor)
{
    uvria_CXGSTexture_StorePixel(t, uvria_CXGSTexture_GetPixel(t, x, y), cor, 0, false);
}

/* As versões espelhadas. Embaixo cada metade espelha em volta de si mesma. A última linha e a última coluna não são copiadas. */
static inline void espelha(uvria_CXGSTexture **t)
{
    t[2] = uvria_CXGSTexture_cria_dimensoes(uvria_novo(sizeof **t, 0, 0), UVRIA_FAIXA, UVRIA_FAIXA, 0, 0, 0, false);
    t[3] = uvria_CXGSTexture_cria_dimensoes(uvria_novo(sizeof **t, 0, 0), UVRIA_FAIXA, UVRIA_FAIXA, 0, 0, 0, false);
    for (int32_t x = 0; x < UVRIA_FAIXA_PONTOS; x++)
        for (int32_t y = 0; y < UVRIA_FAIXA_PONTOS; y++) {
            const int32_t de = (y < 0x81 ? 0xff : x < 0x81 ? 0x80 : 0x180) - x;
            const uint32_t primeira = le_ponto(t[0], de, y), segunda = le_ponto(t[1], de, y);
            poe_ponto(t[2], x, y, primeira);
            poe_ponto(t[3], x, y, segunda);
        }
    uvria_CXGSTexture_RebuildMipMaps(t[2], -1);
    uvria_CXGSTexture_RebuildMipMaps(t[3], -1);
    for (int32_t i = 0; i < 4; i++) uvria_CXGSTexture_FreeLocalTextureData(t[i]);
}

/* _ZN7CGfxEnv29CreateStadiumDressingTexturesEi @00163b7c

 * uvria_CResourceManager_CreateRenderToTexture.saida=0,1,1,1 uvria_FETU_GetTeamLogo_textura.saida=0,1,1 uvria_CDataBase_GetPlayerInfo.sai.nomes=65,66,0,0 uvria_CTeamLineup_GetBestPlayer.sai.nomes=67,68,0,0 uvria_tGame.times.destaques.nomes=69,70,0,0 compara=uvria_CGfxEnv_CreateStadiumDressingBackground.fundo,uvria_CGfxEnv_CreateStadiumDressingBackground.detalhe novo=uvria_CXGSTexture */
void uvria_CGfxEnv_CreateStadiumDressingTextures(int32_t time)
{
    uvria_CXGSTexture *sombra = uvria_CXGSTexture_LoadName("PKG:/data/env/stadium/flags_shading.png", &uvria_g_tGlobalTexLoadOptions.padrao, true, false);
    int32_t primeiro = uvria_tGame.lados_invertidos;
    if (time != -1 && uvria_tGame.times[primeiro].id != time) primeiro ^= 1;
    uvria_CorFaixa_3 base = {0};
    for (int32_t i = 0; i < 2; i++) {
        const int32_t lado = i ^ primeiro;
        const uvria_TimeFaixa_3 *t = &uvria_tGame.times[lado];
        uvria_TPlayerInfo melhor, capitao;
        uvria_XGSMutex_Lock(uvria_CContext_s_tRenderMutex);
        escolhe_destaques(i, lado, &melhor, &capitao);
        void *alvo;
        uvria_CResourceManager_CreateRenderToTexture(&alvo, UVRIA_FAIXA_565, UVRIA_FAIXA, UVRIA_FAIXA, 1, -1, 1);
        const uint32_t cor_1 = t->cor_1, cor_2 = t->cor_2 == cor_1 ? t->cor_reserva : t->cor_2;
        uvria_CXGSTexture *escudo = NULL;
        uvria_FETU_GetTeamLogo_textura(&escudo, t->id, -1, 3, NULL);
        const uvria_CorFaixa_3 c1 = separa(cor_1);
        if (i == 0) base = c1;
        if (alvo) uvria_CGfxEnv_ms_pStadiumDressingTexture[i] = pinta(alvo, t, junta(base), junta(c1), junta(separa(cor_2)), &escudo, &melhor, &capitao, sombra);
        uvria_XGSMutex_Unlock(uvria_CContext_s_tRenderMutex);
        uvria_CResourceManager_DeleteRenderToTexture(alvo);
        solta(escudo);
    }
    solta(sombra);
    espelha(uvria_CGfxEnv_ms_pStadiumDressingTexture);
}
