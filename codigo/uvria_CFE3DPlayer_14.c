/* Modelo do atleta mostrado nas telas: montagem e retrato. */
#include "uvria_CFE3DPlayer_2.h"
#include "uvria_CXGSRenderToTexture.h"
#include "uvria_CPlayer.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"

enum { UVRIA_RETRATO = 128, UVRIA_FORMATO_RGBA = 0x1401, UVRIA_ANIMACAO_RETRATO = 0x29, UVRIA_QUADROS_RETRATO = 140 };
enum { UVRIA_KIT_GOLEIRO = 2, UVRIA_PAPEL_SEM_TIME = 14, UVRIA_MARCA_GOLEIRO = 0x80, UVRIA_KITS = 7 };
#define UVRIA_DE_FRENTE 1.57079637f
typedef struct {
    void *modelo;
    uint8_t desconhecido_4[0xa4 - 4 + UVRIA_PONTEIROS(31)];
    uint32_t marcas;                    /* 0xa4 */
    uint8_t desconhecido_a8[4];
    float escala;                       /* 0xac */
    uint8_t desconhecido_b0[0xa1c - 0xb0];
    int32_t cabelo;                     /* 0xa1c: nome provável */
    uint8_t desconhecido_a20[0xa90 - 0xa20];
} uvria_Personagem_14;
UVRIA_LAYOUT32(uvria_Personagem_14, marcas, 0xa4);
UVRIA_LAYOUT32(uvria_Personagem_14, escala, 0xac);
UVRIA_LAYOUT32(uvria_Personagem_14, cabelo, 0xa1c);
UVRIA_TAMANHO32(uvria_Personagem_14, 0xa90);
typedef struct {
    uvria_Personagem_14 *personagem;
    void *texturas;
    uvria_AlvoTextura *retrato;
    uvria_CPlayer *jogador;
    uvria_TPlayerInfo *ficha;           /* 0x10 */
    uvria_CXGSMatrix32 matriz;
    int32_t time;                       /* 0x54 */
    bool goleiro;
    uint8_t desconhecido_59[3];
    float angulo, escala, angulo_alvo;
    bool visivel;                       /* 0x68 */
    uint8_t desconhecido_69[3];
    uvria_TRect area;                   /* 0x6c */
    float deslocamento[3];              /* 0x7c */
    int32_t animacao, quadros, limite;  /* 0x88 */
    uint8_t desconhecido_94[0xac - 0x94];
} uvria_CFE3DPlayer_14;
UVRIA_LAYOUT32(uvria_CFE3DPlayer_14, matriz, 0x14);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_14, time, 0x54);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_14, area, 0x6c);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_14, animacao, 0x88);
UVRIA_TAMANHO32(uvria_CFE3DPlayer_14, 0xac);
typedef struct { int32_t desconhecido_0; uint8_t opcoes[64 + UVRIA_PONTEIROS(1)]; } uvria_OpcoesTextura_14;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesTextura_14 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN13CGfxCharacterC1EiiiP11TPlayerInfoP7CPlayeri) extern uvria_Personagem_14 *uvria_CGfxCharacter_cria(uvria_Personagem_14 *este, int32_t time, int32_t numero, int32_t papel, uvria_TPlayerInfo *ficha, uvria_CPlayer *jogador, int32_t extra);
UVRIA_JOGO(_ZN13CGfxCharacter9SetTeamIDEi) extern void uvria_CGfxCharacter_SetTeamID(uvria_Personagem_14 *este, int32_t time);
UVRIA_JOGO(_ZN13CGfxCharacter17SetPlayerIsKeeperEb) extern void uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_Personagem_14 *este, bool goleiro);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_Personagem_14 *este, uvria_TPlayerInfo *ficha, bool substituto, int32_t time);
UVRIA_JOGO(_ZN13CGfxCharacter6SetLODEii) extern void uvria_CGfxCharacter_SetLOD(uvria_Personagem_14 *este, int32_t detalhe, int32_t nivel);
UVRIA_JOGO(_ZN13CGfxCharacter6SetKitEi) extern void uvria_CGfxCharacter_SetKit(uvria_Personagem_14 *este, int32_t textura);
UVRIA_JOGO(_ZN13CGfxCharacter15UpdateAnimationEb) extern void uvria_CGfxCharacter_UpdateAnimation(uvria_Personagem_14 *este, bool atualiza);
UVRIA_JOGO(_ZN13CGfxCharacter14UpdateMatricesEP12CXGSMatrix32) extern void uvria_CGfxCharacter_UpdateMatrices(uvria_Personagem_14 *este, uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN11CFE3DPlayer15LoadKitTexturesERK18CXGSTexLoadOptions) extern void uvria_CFE3DPlayer_LoadKitTextures(uvria_CFE3DPlayer_14 *este, const void *opcoes);
UVRIA_JOGO(_ZN11CFE3DPlayer7ProcessEv) extern void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_14 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer6RenderEb) extern void uvria_CFE3DPlayer_Render(uvria_CFE3DPlayer_14 *este, bool retrato);
UVRIA_JOGO(_ZN9CGameLoop9ObjectAddEii) extern uvria_CPlayer *uvria_CGameLoop_ObjectAdd(int32_t x, int32_t y);

/* Goleiro usa o uniforme de goleiro do mesmo lado; os outros ficam com o pedido. */
static int32_t uniforme_do_atleta(int32_t uniforme, bool no_gol)
{
    return no_gol && (uniforme == 0 || uniforme == 1) ? uniforme + UVRIA_KIT_GOLEIRO : uniforme;
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
static void prepara_personagem(uvria_CFE3DPlayer_14 *este, int32_t time, int32_t numero, int32_t uniforme, bool goleiro)
{
    if (este->personagem) {
        if (time == -1) este->personagem->cabelo = -1;
        uvria_CGfxCharacter_SetTeamID(este->personagem, time);
        uvria_CGfxCharacter_SetPlayerIsKeeper(este->personagem, goleiro);
        uvria_CGfxCharacter_SetupPlayer(este->personagem, este->ficha, false, -1);
    } else {
        int32_t papel = uniforme == UVRIA_KIT_GOLEIRO || uniforme == UVRIA_KIT_GOLEIRO + 1 ? 0 : 1;
        if (time == -1) papel = UVRIA_PAPEL_SEM_TIME;
        uvria_Personagem_14 *novo = uvria_novo(sizeof *novo, 0, 0);
        este->personagem = uvria_CGfxCharacter_cria(novo, time, numero, papel, este->ficha, este->jogador, -1);
    }
    uvria_CGfxCharacter_SetLOD(este->personagem, 0, 0);
}

UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern bool uvria_CGfxKits_BeginBuildKit(int32_t time);
UVRIA_JOGO(GFXPLAYER_iKitTextureID) extern int32_t uvria_GFXPLAYER_iKitTextureID[7];
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);
/* Só carrega as texturas do time quando ele ou o papel do atleta mudou. */
static void veste(uvria_CFE3DPlayer_14 *este, int32_t time, int32_t uniforme, bool goleiro, bool carrega)
{
    int32_t montando = uvria_CGfxKits_BeginBuildKit(0);
    bool mudou = este->time != time || este->goleiro != goleiro;
    este->time = time;
    este->goleiro = goleiro;
    este->personagem->marcas = 0;
    if (este->goleiro) este->personagem->marcas |= UVRIA_MARCA_GOLEIRO;
    if (time != -1 && carrega && mudou) uvria_CFE3DPlayer_LoadKitTextures(este, uvria_g_tGlobalTexLoadOptions.opcoes);
    uvria_CGfxCharacter_SetKit(este->personagem, uvria_GFXPLAYER_iKitTextureID[uniforme]);
    if (!montando) uvria_CGfxKits_EndBuildKit();
}

UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z23MakeTranslationMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32(float x,float y,float z);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
static void posiciona(uvria_CFE3DPlayer_14 *este)
{
    este->matriz = uvria_MakeYRotationMatrix32(este->angulo);
    float escala = este->personagem->escala * este->escala;
    uvria_CXGSMatrix32 parte = uvria_MakeTranslationMatrix32(este->deslocamento[0], este->deslocamento[1] + este->deslocamento[2], 50.0f);
    uvria_MatrixMultiply32(&este->matriz, &parte, &este->matriz);
    parte = uvria_MakeScaleMatrix32_eixos(escala, -escala, escala);
    uvria_MatrixMultiply32(&este->matriz, &este->matriz, &parte);
    uvria_CGfxCharacter_UpdateAnimation(este->personagem, true);
    uvria_CGfxCharacter_UpdateMatrices(este->personagem, &este->matriz);
}

UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN11CMatchSetup12SetMatchKitsEii) extern void uvria_CMatchSetup_SetMatchKits(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN11CMatchSetup9SetGKKitsEii) extern void uvria_CMatchSetup_SetGKKits(int32_t casa, int32_t fora);
/* _ZN11CFE3DPlayer4InitEiiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesb @001d7dc8
*/
void uvria_CFE3DPlayer_Init(uvria_CFE3DPlayer_14 *este, int32_t time, int32_t numero, uvria_TPlayerInfo *ficha, int32_t uniforme, void *texturas, bool carrega)
{
    este->ficha = ficha;
    este->angulo = UVRIA_DE_FRENTE;
    este->angulo_alvo = UVRIA_DE_FRENTE;
    este->texturas = texturas;
    este->visivel = true;
    (void)uvria_CDataBase_GetTeamByID(time);
    este->deslocamento[2] = 0.0f;
    bool no_gol = ficha->setor == 0, goleiro = no_gol && time != -1;
    if (!este->jogador) este->jogador = uvria_CGameLoop_ObjectAdd(0, 0);
    uniforme = uniforme_do_atleta(uniforme, no_gol);
    uvria_CMatchSetup_SetMatchKits(0, 1);
    uvria_CMatchSetup_SetGKKits(0, 1);
    prepara_personagem(este, time, numero, uniforme, goleiro);
    veste(este, time, uniforme, goleiro, carrega);
    posiciona(este);
    este->animacao = -1;
    este->quadros = 0;
    este->limite = 0;
    uvria_CFE3DPlayer_Process(este);
}

UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool gradiente,uint32_t borda,bool extra);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
static void desenha_fundo(void)
{
    uvria_Imagem_2d fundo;
    uvria_XGS2D_BeginScene();
    uvria_XGS2D_BeginBatch();
    uvria_FEBU_PanelBox_coordenadas(0.0f, 0.0f, UVRIA_RETRATO, UVRIA_RETRATO, 0xffdddddd, false, 15, true);
    uvria_FETU_GetImage(&fundo, "fe_portrait_back.png", false, -1, false, false);
    uvria_FTS2D_DrawTexScale_imagem(&fundo, 0.0f, 0.0f, UVRIA_RETRATO, UVRIA_RETRATO);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
}

UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
/* A pose sai do número do atleta, para o retrato ser sempre o mesmo. O sorteio do jogo volta a ficar como estava. */
static void escolhe_pose(uvria_CFE3DPlayer_14 *este)
{
    uvria_CPlayer_SetAnim(este->jogador, UVRIA_ANIMACAO_RETRATO);
    int32_t semente = uvria_XSYS_RandomGetSeed();
    uvria_XSYS_RandomSetSeed(este->ficha->id);
    este->jogador->quadro = uvria_XSYS_Random(UVRIA_QUADROS_RETRATO);
    este->jogador->passo = 0;
    uvria_XSYS_RandomSetSeed(semente);
    uvria_CPlayer_ClearBlend(este->jogador);
}

UVRIA_JOGO(_ZN19CXGSRenderToTextureD1Ev) extern uvria_AlvoTextura *uvria_CXGSRenderToTexture_destroi(uvria_AlvoTextura *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN19CXGSRenderToTextureC2Eiiiji15EXGSRTTZBufMode) extern uvria_AlvoTextura *uvria_CXGSRenderToTexture_cria(uvria_AlvoTextura *este,int32_t largura,int32_t altura,int32_t cor,uint32_t opcoes,int32_t amostras,int32_t profundidade);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,unsigned,bool,bool,int);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int,int,float);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffb) extern void uvria_CXGSCamera_SetOrthographic(float perto,float longe,bool virar);
UVRIA_JOGO(_ZN10CXGSCamera12SetDirectionERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_SetDirection(const uvria_CXGSVector32 *frente, const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este,int32_t grupo,bool final);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
/* _ZN11CFE3DPlayer18GetHeadshotTextureEv @001d89a0
 * guarda: a ficha e o jogador existem depois de Init.
*/
uvria_CXGSTexture *uvria_CFE3DPlayer_GetHeadshotTexture(uvria_CFE3DPlayer_14 *este)
{
    const uvria_CXGSVector32 frente = { 0.0f, 0.0f, -1.0f }, cima = { 0.0f, 1.0f, 0.0f };
    if (este->retrato) {
        uvria_CXGSRenderToTexture_destroi(este->retrato);
        uvria_apaga(este->retrato);
    }
    uvria_AlvoTextura *novo = uvria_novo(sizeof *novo, 0, 0);
    este->retrato = uvria_CXGSRenderToTexture_cria(novo, UVRIA_FORMATO_RGBA, UVRIA_RETRATO, UVRIA_RETRATO, 1, 16, 1);
    uvria_CXGSRenderToTexture_BeginRenderToTexture(este->retrato, false);
    uvria_XGSClear(false, 0xff00ff00, true, false, 0);
    desenha_fundo();
    uvria_CXGSCamera_SetViewport(UVRIA_RETRATO, UVRIA_RETRATO, 0.0f);
    uvria_CXGSCamera_SetOrthographic(-100.0f, 500.0f, true);
    uvria_CXGSCamera_SetDirection(&frente, &cima);
    uvria_CXGSCamera_ApplyCameraSettings();
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    este->escala = 2.0f;
    este->deslocamento[0] = -64.0f;
    este->deslocamento[1] = 360.0f;
    este->area = (uvria_TRect){ 39.0f, 360.0f - uvria_CContext_s_fViewportHeight, 50.0f, uvria_CContext_s_fViewportHeight };
    escolhe_pose(este);
    uvria_CFE3DPlayer_Process(este);
    uvria_CFE3DPlayer_Render(este, true);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    return uvria_CXGSRenderToTexture_EndRenderToTexture(este->retrato, false, false, false);
}
