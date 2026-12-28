/* Tela do replay: envio do vídeo, desenho e controles por toque. */
#include "uvria_CFEScreen.h"
#include "uvria_CFEKeyboard.h"
#include "uvria_FTS2D.h"

typedef struct {
    uvria_CFEScreen tela;
    uvria_TPoint dedos[2];              /* 0x2c: a pinça anterior, -1 = sem toque */
    bool iniciou;                       /* 0x3c */
    uint8_t desconhecido_3d[3];
    int32_t zoom_teclado;               /* 0x40 */
    uint8_t botao_ativo;                /* 0x44: 9 = nenhum */
    bool pausado;                       /* 0x45 */
    bool saindo;                        /* 0x46 */
    uint8_t desconhecido_47;
    int32_t jogador_guardado;           /* 0x48 */
} uvria_CFESReplay_14;
UVRIA_LAYOUT32(uvria_CFESReplay_14, dedos, 0x2c);
UVRIA_LAYOUT32(uvria_CFESReplay_14, iniciou, 0x3c);
UVRIA_LAYOUT32(uvria_CFESReplay_14, zoom_teclado, 0x40);
UVRIA_LAYOUT32(uvria_CFESReplay_14, jogador_guardado, 0x48);
typedef struct {
    uint8_t desconhecido_0[0x8c50 + UVRIA_PONTEIROS(6)];
    bool envio;                         /* conta de vídeo já informada */
    uint8_t desconhecido_8c51[0x8e70 - 0x8c51];
    uvria_letra usuario[256], senha[256];   /* 0x8e70, 0x9070 */
} uvria_Perfil_replay_14;
UVRIA_LAYOUT32(uvria_Perfil_replay_14, senha, 0x9070);
typedef struct {
    uvria_letra usuario[128], senha[128];
    uint8_t desconhecido_200[0x300];
    int32_t percentual;                 /* 0x500 */
} uvria_Envio_replay_14;
UVRIA_LAYOUT_FIXO(uvria_Envio_replay_14, percentual, 0x500);
enum {                                  /* MR_eReplayUploadMode */
    UVRIA_ENVIO_NENHUM = 0, UVRIA_ENVIO_PERGUNTA = 1, UVRIA_ENVIO_PERGUNTA_CONTA = 2, UVRIA_ENVIO_USUARIO = 3,
    UVRIA_ENVIO_SENHA = 4, UVRIA_ENVIO_TITULO = 5, UVRIA_ENVIO_DESCRICAO = 6, UVRIA_ENVIO_ENVIANDO = 8
};

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_replay_14 uvria_MP_cMyProfile;
UVRIA_JOGO(MR_tYouTubeInfo) extern uvria_Envio_replay_14 uvria_MR_tYouTubeInfo;

UVRIA_JOGO(MR_eReplayUploadMode) extern int32_t uvria_MR_eReplayUploadMode;
UVRIA_JOGO(_ZN7CReplay16s_bUploadProcessE) extern bool uvria_CReplay_s_bUploadProcess;
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN10CFESReplay12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESReplay_teclado;
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
/* _ZN10CFESReplay18ReplaySaveCallbackEiPv @0023a9dc
*/
bool uvria_CFESReplay_ReplaySaveCallback(int32_t opcao, void *dados)
{
    (void)dados;
    if (opcao != 0) {
        uvria_MR_eReplayUploadMode = UVRIA_ENVIO_NENHUM;
        uvria_CReplay_s_bUploadProcess = false;
    } else if (uvria_MP_cMyProfile.envio) {
        uvria_xstrlcpy(uvria_MR_tYouTubeInfo.usuario, uvria_MP_cMyProfile.usuario, 128);
        uvria_xstrlcpy(uvria_MR_tYouTubeInfo.senha, uvria_MP_cMyProfile.senha, 128);
        uvria_MR_eReplayUploadMode = UVRIA_ENVIO_TITULO;
        uvria_CFEKeyboard *teclado = uvria_novo(sizeof *teclado, 0, 0);
        teclado = uvria_CFEKeyboard_cria(teclado, true, uvria_FTSstring(0x4c7), 0, -1.0f, false);
        uvria_CFESReplay_teclado = teclado;
        uvria_CFEComponent_SetPosition(&teclado->peca, uvria_CContext_s_fViewportWidth * 0.5f, 32.0f, 0, NULL);
    } else {
        uvria_MR_eReplayUploadMode = UVRIA_ENVIO_PERGUNTA_CONTA;
    }
    return false;
}

enum { BOTAO_BARRA, BOTAO_LENTO, BOTAO_PAUSA, BOTAO_TOCAR, BOTAO_VOLTAR, BOTAO_JOGADOR, BOTAO_BOLA, BOTAO_SALVAR, AREA_CAMERA, UVRIA_TOTAL_BOTOES_REPLAY };
typedef struct { int32_t x, y; const char *imagem, *outra; } uvria_BotaoReplay_14;
typedef struct { uint32_t quadros[0x2ea48 / 4]; int32_t quadro_atual, total; } uvria_DadosReplay_14;
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_DadosReplay_14 *uvria_CReplay_s_pReplayPlay;

/* As posições acompanham a largura da tela. */
static void monta_botoes(uvria_BotaoReplay_14 b[UVRIA_TOTAL_BOTOES_REPLAY])
{
    static const uvria_BotaoReplay_14 modelo[UVRIA_TOTAL_BOTOES_REPLAY] = {
        { 229, 5, "HUD_Replay_Bar.png", "HUD_Replay_Bar.png" },
        { 67, 3, "HUD_Replay_SlowMotion.png", "HUD_Replay_SlowMotion.png" },
        { 109, 3, "HUD_Replay_Pause.png", "HUD_Replay_Play.png" },
        { 109, 3, "HUD_Replay_Play.png", "HUD_Replay_Pause.png" },
        { 25, 3, "FE_UI_Back.png", "FE_UI_Back.png" },
        { 402, 3, "HUD_Replay_Player.png", "HUD_Replay_Player.png" },
        { 354, 3, "HUD_Replay_Ball.png", "HUD_Replay_Ball.png" },
        { 450, 3, "HUD_Replay_Save.png", "HUD_Replay_Save.png" },
        { 37, 6, NULL, NULL }
    };
    static const float fracoes[UVRIA_TOTAL_BOTOES_REPLAY] = { 0.477083325f, 0.139583334f, 0.22708334f, 0.22708334f, 0.0520833321f, 0.837499976f, 0.737500012f, 0.9375f, 0.0770833343f };
    float largura = uvria_CContext_s_fViewportWidth;
    for (int32_t i = 0; i < UVRIA_TOTAL_BOTOES_REPLAY; ++i) {
        b[i] = modelo[i];
        b[i].x = (int32_t)(largura * fracoes[i]);
    }
}

UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
/* A barra sobe e desce junto com a transparência geral. */
static float altura_da_barra(void)
{
    float tela = uvria_CContext_s_fViewportHeight;
    return uvria_XMATH_InterpolateClampFloat(uvria_CFEComponent_s_fAlpha_General, 1.0f, 0.0f, tela - 22.0f, tela + 15.0f);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
static void pega_imagem(uvria_Imagem_2d *imagem, const char *nome)
{
    uvria_FETU_GetImage(imagem, nome, false, -1, false, false);
}

UVRIA_JOGO(_ZN7CReplay16s_iReplayPlayLenE) extern int32_t uvria_CReplay_s_iReplayPlayLen;
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
static void desenha_progresso(const uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *barra, float y)
{
    uvria_Imagem_2d fundo, bola;
    pega_imagem(&fundo, barra->imagem);
    int32_t largura = fundo.meia_largura, x = barra->x - largura / 2;
    int32_t quadro = uvria_CReplay_s_pReplayPlay->quadro_atual, fim = uvria_CReplay_s_iReplayPlayLen * 32;
    bool ativo = este->botao_ativo == BOTAO_BARRA;
    y += 5.0f;
    uvria_FTS2D_DrawRectCol((float)x, y + 5.0f, (float)largura, 3.0f, ativo ? 0xff1c619f : 0xff808080);
    pega_imagem(&bola, "fe_circle.png");
    int32_t andou = quadro * largura / (fim > 1 ? fim : 1) + x;
    uvria_FTS2D_DrawTexScaleCol_imagem(&bola, (float)andou - 2.0f, (float)(int32_t)(y + 1.0f) - 1.0f, 12.0f, 12.0f, ativo ? 0xff2171bb : 0xff303030);
}

UVRIA_JOGO(g_bReplayButtonsVisible) extern uint8_t uvria_g_bReplayButtonsVisible[9];
UVRIA_JOGO(_ZN7CReplay13s_eReplayTypeE) extern int uvria_CReplay_s_eReplayType;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
static void desenha_botao(const uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *b, int32_t i, float y, uint32_t cinza)
{
    if (!b->imagem || !uvria_g_bReplayButtonsVisible[i]) return;
    uvria_Imagem_2d imagem;
    pega_imagem(&imagem, b->imagem);
    if (i == BOTAO_PAUSA && !este->pausado) return;
    if (i == BOTAO_TOCAR && este->pausado) return;
    if (i == BOTAO_BARRA && uvria_CReplay_s_eReplayType == 1) {
        desenha_progresso(este, b, y);
        return;
    }
    float x = (float)(b->x - 8);
    y += (float)b->y;
    uint32_t cor = i == este->botao_ativo ? uvria_XGSColour_AddPercentileAlpha(0xff2171bb, uvria_CFEComponent_s_fAlpha_General) : cinza;
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x, y, 16.0f, 16.0f, cor);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* O texto com os pontinhos é montado, mas a original não chega a desenhá-lo. */
static void monta_texto_de_envio(int32_t quadro)
{
    uvria_letra texto[128];
    quadro %= 30;
    const uvria_letra *aviso = uvria_FTSstring(0x4ca);
    uvria_xsnprintf(texto, 128, quadro <= 10 ? u"%s." : quadro <= 20 ? u"%s.." : u"%s...", aviso);
}

UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z13FEBU_PanelBox5TRectjbjb) extern void uvria_FEBU_PanelBox(uvria_TRect caixa,uint32_t cor,bool gradiente,uint32_t borda,bool extra);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
static void desenha_teclado(uvria_CFESReplay_14 *este)
{
    uvria_CFEComponent *teclado = &uvria_CFESReplay_teclado->peca;
    teclado->vt->Render(teclado);
    uvria_CFEHelpTextManager_Render(este->tela.ajuda);
    int32_t modo = uvria_MR_eReplayUploadMode;
    uvria_TRect caixa;
    uvria_XMATH_SetupRect(&caixa, 64.0f, 34.0f, uvria_CContext_s_fViewportWidth - 128.0f, 20.0f);
    uvria_FEBU_PanelBox(caixa, 0xff808080, false, 15, true);
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    int32_t id = modo >= UVRIA_ENVIO_USUARIO && modo <= UVRIA_ENVIO_DESCRICAO ? modo + 0x4c2 : -1;
    uvria_XGSFont_PrintUnicode(uvria_CContext_s_fViewportWidth * 0.5f, caixa.y + 2.0f, uvria_FTSstring(id));
}

UVRIA_JOGO(_ZN10CFESReplay21ms_bHideReplayButtonsE) extern bool uvria_CFESReplay_oculta_botoes;
UVRIA_JOGO(_ZN18CFEHelpTextManager6EnableEb) extern void uvria_CFEHelpTextManager_Enable(uvria_CFEHelpTextManager *este, bool liga);
UVRIA_JOGO(_Z14FEBU_ButtonBoxffffj) extern void uvria_FEBU_ButtonBox(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_ZN16CFELoadingDialog10SetPercentEf) extern void uvria_CFELoadingDialog_SetPercent(float percentual);
/* _ZN10CFESReplay6RenderEv @0023c740

 *        este.botao_ativo=0..9 uvria_CReplay_s_eReplayType=0,1 uvria_CReplay_s_pReplayPlay=! uvria_CReplay_s_pReplayPlay.quadro_atual=0..2000 uvria_CReplay_s_iReplayPlayLen=0..200
 *        uvria_FETU_GetImage.imagem.meia_largura=1..300 uvria_MR_eReplayUploadMode=0,3,4,5,6,7,8,8,9 uvria_CFESReplay_teclado=! vt=! Render=! este.tela.desconhecido_c=0..100 */
void uvria_CFESReplay_Render(uvria_CFESReplay_14 *este)
{
    if (uvria_CFESReplay_oculta_botoes) return;
    uvria_CFEHelpTextManager_Enable(este->tela.ajuda, true);
    uvria_CFEHelpTextManager_Render(este->tela.ajuda);
    uvria_CFEHelpTextManager_Enable(este->tela.ajuda, false);
    float barra_y = uvria_CContext_s_fViewportHeight - 22.0f + 2.0f;
    uvria_FTS2D_DrawRectCol(2.0f, barra_y, uvria_CContext_s_fViewportWidth - 4.0f, 18.0f, 0xffefefef);
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_SetAlign(0);
    uint32_t cinza = uvria_XGSColour_AddPercentileAlpha(0xff303030, uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSColour_AddPercentileAlpha(0xffc0c0c0, uvria_CFEComponent_s_fAlpha_General);
    uvria_BotaoReplay_14 botoes[UVRIA_TOTAL_BOTOES_REPLAY];
    monta_botoes(botoes);
    uvria_FEBU_ButtonBox(2.0f, uvria_CContext_s_fViewportHeight - 22.0f + 2.0f, uvria_CContext_s_fViewportWidth - 4.0f, 18.0f, 0xff000000);
    for (int32_t i = 0; i < UVRIA_TOTAL_BOTOES_REPLAY; ++i) desenha_botao(este, &botoes[i], i, altura_da_barra(), cinza);
    int32_t modo = uvria_MR_eReplayUploadMode;
    if (modo == UVRIA_ENVIO_ENVIANDO) {
        uvria_CFELoadingDialog_SetPercent((float)uvria_MR_tYouTubeInfo.percentual / 100.0f);
        monta_texto_de_envio(este->tela.desconhecido_c);
    } else if (modo >= UVRIA_ENVIO_USUARIO && modo <= UVRIA_ENVIO_DESCRICAO) {
        desenha_teclado(este);
    }
}

typedef struct {                        /* a câmera de cada jogador na rede */
    int32_t tipo;                       /* 0x8f24: 15 = livre */
    uint8_t desconhecido_4[8];
    int32_t giro, altura, zoom;         /* 0x8f30 */
    int32_t distancia;                  /* 0x8f3c */
    int32_t jogador, desconhecido_20;   /* 0x8f40 */
    uint8_t desconhecido_24[0x80 - 0x24];
} uvria_Camera_replay_14;
UVRIA_TAMANHO_FIXO(uvria_Camera_replay_14, 0x80);
typedef struct { uint8_t desconhecido_0[0x2e]; bool fora; } uvria_Atleta_replay_14;
typedef struct {
    uint8_t desconhecido_0[8];
    uvria_Atleta_replay_14 *arbitros[3];
    uvria_Atleta_replay_14 *atletas[2][11]; /* 0x14 */
    uint8_t desconhecido_6c[0x8a78 - 0x6c + UVRIA_PONTEIROS(68)];
    int8_t controlado;                  /* 0x8a78 */
    uint8_t desconhecido_8a79[0x8f24 - 0x8a79 + UVRIA_PONTEIROS(11)];
    uvria_Camera_replay_14 cameras[4];
    uint8_t desconhecido_9124[0x20];
    int32_t seguido[2];                 /* 0x9144: atleta que a câmera segue, -1 = a bola */
} uvria_TGame_replay_14;
UVRIA_LAYOUT32(uvria_TGame_replay_14, atletas, 0x14);
UVRIA_LAYOUT32(uvria_TGame_replay_14, cameras, 0x8f24);
UVRIA_LAYOUT32(uvria_TGame_replay_14, seguido, 0x9144);
typedef struct {
    uint32_t guarda;
    int32_t altura, giro;
    uvria_TPoint inicio;                /* onde o dedo encostou, -1 = não vale */
} uvria_ToqueReplay_14;
typedef struct { uint8_t desconhecido_0[0x2dc]; float placas; int32_t torcida; } uvria_QuadroAtual_14;
UVRIA_LAYOUT32(uvria_QuadroAtual_14, torcida, 0x2e0);

UVRIA_JOGO(tGame) extern uvria_TGame_replay_14 uvria_tGame;
UVRIA_JOGO(dado_007345d0) extern uvria_ToqueReplay_14 uvria_CFESReplay_toque;
UVRIA_JOGO(_ZN7CReplay15s_pCurrentFrameE) extern uvria_QuadroAtual_14 *uvria_CReplay_s_pCurrentFrame;
UVRIA_JOGO(_ZN9CGfxCrowd7ProcessEP14TCrowdAnimInfo) extern void uvria_CGfxCrowd_Process(int32_t *info);
UVRIA_JOGO(__cxa_guard_acquire) extern int32_t uvria_guard_acquire(uint32_t *guarda);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *guarda);
UVRIA_JOGO(iTouchExpandX) extern int32_t uvria_iTouchExpandX;
UVRIA_JOGO(iTouchExpandY) extern int32_t uvria_iTouchExpandY;
UVRIA_JOGO(_Z13MR_SaveReplayP7TReplay) extern bool uvria_MR_SaveReplay(uvria_DadosReplay_14 *replay);
UVRIA_JOGO(_ZN7CReplay14s_iLastControlE) extern int32_t uvria_CReplay_s_iLastControl;

typedef struct { float x, y, largura, altura; } uvria_AreaToque_14;

static bool na_faixa(int32_t valor, float inicio, float fim)
{
    float v = (float)valor;
    return v >= inicio && v <= fim;
}

/* O dedo está na área e encostou primeiro nela. */
static bool tocada(const uvria_AreaToque_14 *a, uvria_TPoint dedo)
{
    float x2 = a->largura + a->x, y2 = a->altura + a->y;
    return na_faixa(dedo.x, a->x, x2) && na_faixa(dedo.y, a->y, y2)
        && na_faixa(uvria_CFESReplay_toque.inicio.x, a->x, x2) && na_faixa(uvria_CFESReplay_toque.inicio.y, a->y, y2);
}

static uvria_AreaToque_14 com_folga(float x, float y, float largura, float altura)
{
    int32_t fx = uvria_iTouchExpandX, fy = uvria_iTouchExpandY;
    return (uvria_AreaToque_14){ x - (float)fx, y - (float)fy, largura + (float)(fx * 2), altura + (float)(fy * 2) };
}

static uvria_AreaToque_14 area_da_camera(const uvria_BotaoReplay_14 *b)
{
    return (uvria_AreaToque_14){ (float)b->x, (float)b->y, 386.0f, 249.0f };
}

UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
static void toca_som(void)
{
    uvria_SNDFE_PlaySFX(1, 1.0f);
}

static const uvria_Atleta_replay_14 *atleta(int32_t indice)
{
    if (indice < 22) return uvria_tGame.atletas[indice / 11][indice % 11];
    return uvria_tGame.arbitros[indice % 11];
}

UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z15XMATH_WrapLimitiii) extern int32_t uvria_XMATH_WrapLimit(int32_t valor,int32_t minimo,int32_t maximo);
static void segue_proximo_atleta(uvria_CFESReplay_14 *este)
{
    int32_t quem = uvria_XNET_iLinkNumber;
    int32_t indice = uvria_tGame.seguido[quem];
    if (indice == -1) {
        indice = este->jogador_guardado;
        if (indice < 0) indice = uvria_tGame.controlado;
        uvria_tGame.cameras[quem].jogador = indice;
        indice += uvria_tGame.cameras[quem].desconhecido_20 == 0 ? -1 : 9;
        uvria_tGame.seguido[quem] = indice;
    }
    do {
        indice = uvria_XMATH_WrapLimit(indice + 1, 0, 22);
        quem = uvria_XNET_iLinkNumber;
        uvria_tGame.seguido[quem] = indice;
    } while (atleta(indice)->fora);
    if (indice != -1 && uvria_tGame.cameras[quem].zoom < 0x20000) uvria_tGame.cameras[quem].zoom = 0x20000;
}

UVRIA_JOGO(_ZN7CReplay13s_bReplaySlowE) extern bool uvria_CReplay_s_bReplaySlow;
/* Botões que agem quando o dedo solta: câmera lenta, voltar, seguir atleta ou bola, salvar. */
static void solta_botoes(uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *botoes, uvria_TPoint dedo)
{
    float barra = altura_da_barra();
    for (int32_t i = 0; i < UVRIA_TOTAL_BOTOES_REPLAY; ++i) {
        const uvria_BotaoReplay_14 *b = &botoes[i];
        uvria_AreaToque_14 area;
        if (i == AREA_CAMERA) {
            area = area_da_camera(b);
        } else {
            uvria_Imagem_2d imagem;
            if (!b->imagem || !b->outra) continue;
            pega_imagem(&imagem, b->imagem);
            float largura = (float)imagem.meia_largura;
            pega_imagem(&imagem, b->outra);
            area = com_folga((float)b->x + largura * -0.5f, barra + (float)b->y, largura, (float)imagem.meia_altura);
        }
        if (!uvria_g_bReplayButtonsVisible[i] || !tocada(&area, dedo)) continue;
        switch (i) {
        case BOTAO_LENTO: uvria_CReplay_s_bReplaySlow = !uvria_CReplay_s_bReplaySlow; toca_som(); break;
        case BOTAO_TOCAR: case BOTAO_SALVAR: toca_som(); break;
        case BOTAO_VOLTAR: este->saindo = true; uvria_SNDFE_PlaySFX(2, 1.0f); break;
        case BOTAO_JOGADOR: segue_proximo_atleta(este); toca_som(); break;
        case BOTAO_BOLA:
            este->jogador_guardado = uvria_tGame.seguido[uvria_XNET_iLinkNumber];
            uvria_tGame.seguido[uvria_XNET_iLinkNumber] = -1;
            toca_som();
            break;
        }
    }
}

static void encosta_dedo(uvria_TPoint dedo)
{
    const uvria_Camera_replay_14 *camera = &uvria_tGame.cameras[uvria_XNET_iLinkNumber];
    uvria_CFESReplay_toque.inicio = dedo;
    uvria_CFESReplay_toque.altura = camera->altura;
    uvria_CFESReplay_toque.giro = camera->giro;
    if (dedo.y <= 31 && dedo.x >= 225 && dedo.x <= 255) uvria_CFESReplay_oculta_botoes = !uvria_CFESReplay_oculta_botoes;
}

static bool dedo_valido(uvria_TPoint p)
{
    return p.x >= 0 && p.y >= 0;
}

UVRIA_JOGO(_Z27XCTRL_GetZoomTouchPositionsR6TPointS0_) extern void uvria_XCTRL_GetZoomTouchPositions(uvria_TPoint *primeiro,uvria_TPoint *segundo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z35XCTRL_GetDistanceBetweenZoomTouchesv) extern float uvria_XCTRL_GetDistanceBetweenZoomTouches(void);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
/* Pinça com dois dedos. Diz se não há pinça, isto é, se um dedo só pode girar a câmera. */
static bool processa_pinca(uvria_CFESReplay_14 *este)
{
    uvria_TPoint a, b;
    uvria_XCTRL_GetZoomTouchPositions(&a, &b);
    if (!dedo_valido(a) || !dedo_valido(b)) {
        este->dedos[0] = este->dedos[1] = (uvria_TPoint){ -1, -1 };
        return true;
    }
    float distancia = (float)uvria_XMATH_Distance(&a, &b);
    if (distancia >= uvria_XCTRL_GetDistanceBetweenZoomTouches()) {
        if (dedo_valido(este->dedos[0]) && dedo_valido(este->dedos[1])) {
            float abriu = (distancia - (float)uvria_XMATH_Distance(&este->dedos[0], &este->dedos[1])) * 0.4f;
            uvria_Camera_replay_14 *camera = &uvria_tGame.cameras[uvria_XNET_iLinkNumber];
            if (abriu != 0.0f && camera->tipo != 15) {
                int32_t zoom = uvria_XMATH_Clamp(camera->zoom - (int32_t)(abriu * 8000.0f), 0x18000, 0xc8000) + (int32_t)(abriu * 1000.0f);
                uvria_tGame.cameras[uvria_XNET_iLinkNumber].zoom = zoom;
            }
        }
        este->dedos[0] = a;
        este->dedos[1] = b;
    }
    uvria_CFESReplay_toque.inicio = (uvria_TPoint){ -1, -1 };
    return false;
}

/* Leva o replay ao ponto tocado na barra, sempre no começo de um quadro (32 passos). */
static void procura_quadro(const uvria_BotaoReplay_14 *barra, uvria_TPoint dedo)
{
    uvria_Imagem_2d fundo, trilho;
    pega_imagem(&fundo, barra->imagem);
    int32_t fim = uvria_CReplay_s_iReplayPlayLen * 32 - 64;
    pega_imagem(&trilho, barra->imagem);
    int32_t largura = trilho.meia_largura - 2;
    int32_t ponto = uvria_XMATH_Clamp(fundo.meia_largura / 2 - barra->x + dedo.x, 0, largura);
    int32_t passo = largura ? ponto * fim / largura : 0;
    uvria_CReplay_s_pReplayPlay->quadro_atual = passo / 32 * 32;
}

static void gira_camera(uvria_TPoint dedo)
{
    const uvria_ToqueReplay_14 *t = &uvria_CFESReplay_toque;
    uvria_Camera_replay_14 *camera = &uvria_tGame.cameras[uvria_XNET_iLinkNumber];
    camera->giro = (t->giro + (t->inicio.x - dedo.x) * 28) & 0x3fff;
    int32_t altura = t->altura + (t->inicio.y - dedo.y) * 28;
    altura = uvria_XMATH_Clamp(altura, 0x100, camera->tipo == 15 ? 0x1e00 : 0xf80);
    uvria_tGame.cameras[uvria_XNET_iLinkNumber].altura = altura;
}

/* Enquanto o dedo está na tela. Devolve o controle pedido ao replay (0 = nenhum). */
static int32_t segura_botoes(uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *botoes, uvria_TPoint dedo, bool um_dedo)
{
    int32_t controle = 0;
    float barra = altura_da_barra();
    for (int32_t i = 0; i < UVRIA_TOTAL_BOTOES_REPLAY; ++i) {
        const uvria_BotaoReplay_14 *b = &botoes[i];
        float x = (float)b->x, y = (float)b->y;
        uvria_AreaToque_14 area;
        if (i == AREA_CAMERA) {
            area = (uvria_AreaToque_14){ x, y, uvria_CContext_s_fViewportWidth + x * -2.0f, uvria_CContext_s_fViewportHeight - 40.0f };
        } else if (i == BOTAO_BARRA) {
            uvria_Imagem_2d imagem;
            pega_imagem(&imagem, b->imagem);
            float largura = (float)imagem.meia_largura;
            area = com_folga(x + largura * -0.5f, barra + y, largura, (float)imagem.meia_altura);
        } else {
            area = com_folga(x - 8.0f, barra + y, 16.0f, 16.0f);
        }
        if (!uvria_g_bReplayButtonsVisible[i] || !tocada(&area, dedo)) continue;
        if (i == BOTAO_PAUSA && !este->pausado) continue;
        if (i == BOTAO_TOCAR && este->pausado) continue;
        if (i != AREA_CAMERA) este->botao_ativo = (uint8_t)i;
        switch (i) {
        case BOTAO_BARRA: procura_quadro(b, dedo); break;
        case BOTAO_PAUSA: controle = 2; break;
        case BOTAO_TOCAR: controle = 1; break;
        case BOTAO_VOLTAR: case BOTAO_SALVAR: controle = 0; break;
        case AREA_CAMERA:
            if (!um_dedo || uvria_CFESReplay_toque.inicio.x <= 0 || uvria_CFESReplay_toque.inicio.y < 1) return controle;
            gira_camera(dedo);
            break;
        }
    }
    return controle;
}

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
static void salva_replay(void)
{
    if (uvria_MR_SaveReplay(uvria_CReplay_s_pReplayPlay)) {
        uvria_SNDFE_PlaySFX(3, 1.0f);
    } else {
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(0x3c2), 0, NULL, 0, 128, false);
    }
    uvria_g_bReplayButtonsVisible[BOTAO_SALVAR] = false;
}

UVRIA_JOGO(_ZN7CReplay4StopEv) extern void uvria_CReplay_Stop(void);
UVRIA_JOGO(_ZN7CReplay8ShutdownEv) extern void uvria_CReplay_Shutdown(void);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool);
UVRIA_JOGO(_Z15SYSIGM_ShutDownv) extern void uvria_SYSIGM_ShutDown(void);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool ja);
static void fecha_replay(void)
{
    uvria_CReplay_Stop();
    uvria_CReplay_Shutdown();
    if (!uvria_MR_bReplayViewer) return;
    uvria_SNDGAME_Shutdown(true);
    uvria_SYSIGM_ShutDown();
    uvria_CGameLoop_SetToFinish(true);
}

static void confirma_botoes(uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *botoes, uvria_TPoint dedo)
{
    float barra = altura_da_barra();
    bool alternou = false;
    for (int32_t i = 0; i < UVRIA_TOTAL_BOTOES_REPLAY; ++i) {
        const uvria_BotaoReplay_14 *b = &botoes[i];
        uvria_AreaToque_14 area;
        if (i == AREA_CAMERA) {
            area = area_da_camera(b);
        } else {
            uvria_Imagem_2d imagem;
            pega_imagem(&imagem, b->imagem);
            area = com_folga((float)b->x - 8.0f, barra + (float)b->y, 16.0f, 16.0f);
        }
        if (!uvria_g_bReplayButtonsVisible[i] || !tocada(&area, dedo)) continue;
        if (i == BOTAO_PAUSA || i == BOTAO_TOCAR) {     /* os dois ficam no mesmo lugar */
            if (!alternou) este->pausado = !este->pausado;
            alternou = true;
        } else if (i == BOTAO_SALVAR) {
            salva_replay();
        } else if (i == BOTAO_VOLTAR) {
            fecha_replay();
        }
    }
}

UVRIA_JOGO(_ZN7CReplay10GetControlEv) extern int uvria_CReplay_GetControl(void);
UVRIA_JOGO(_ZN7CReplay10SetControlEi) extern void uvria_CReplay_SetControl(int controle);
static void aplica_controle(int32_t controle)
{
    int32_t atual = uvria_CReplay_GetControl();
    if (controle != 0) {
        if (controle == atual) return;
        uvria_CReplay_s_iLastControl = uvria_CReplay_GetControl();
        uvria_CReplay_SetControl(controle);
    } else if (uvria_CReplay_GetControl() == 3 || uvria_CReplay_GetControl() == 4) {
        uvria_CReplay_SetControl(uvria_CReplay_s_iLastControl);
    } else if (uvria_CReplay_GetControl() == 5 || uvria_CReplay_GetControl() == 6) {
        uvria_CReplay_SetControl(2);
    }
}

UVRIA_JOGO(_Z21XCTRL_TouchIsReleasedv) extern bool uvria_XCTRL_TouchIsReleased(void);
UVRIA_JOGO(_Z20XCTRL_TouchIsPressedv) extern bool uvria_XCTRL_TouchIsPressed(void);
UVRIA_JOGO(_Z29XCTRL_ResetZoomTouchPositionsv) extern void uvria_XCTRL_ResetZoomTouchPositions(void);
UVRIA_JOGO(_Z20XCTRL_GetAnalogueRoti) extern int uvria_XCTRL_GetAnalogueRot(int controle);
UVRIA_JOGO(_Z22XCTRL_GetAnaloguePoweri) extern int uvria_XCTRL_GetAnaloguePower(int controle);
UVRIA_JOGO(_Z21XCTRL_TouchIsTouchingv) extern bool uvria_XCTRL_TouchIsTouching(void);
static void controla_replay(uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *botoes, uvria_TPoint dedo)
{
    if (uvria_XCTRL_TouchIsReleased()) solta_botoes(este, botoes, dedo);
    if (uvria_XCTRL_TouchIsPressed()) encosta_dedo(dedo);
    if (este->iniciou) {
        uvria_XCTRL_ResetZoomTouchPositions();
        este->iniciou = false;
    }
    bool um_dedo = processa_pinca(este);
    uvria_XCTRL_GetAnalogueRot(0);
    uvria_XCTRL_GetAnaloguePower(0);
    int32_t controle = uvria_XCTRL_TouchIsTouching() ? segura_botoes(este, botoes, dedo, um_dedo) : 0;
    if (uvria_XCTRL_TouchIsReleased()) confirma_botoes(este, botoes, dedo);
    aplica_controle(controle);
}

static void pergunta(bool (*resposta)(int32_t, void *), int32_t tipo, int32_t texto)
{
    const uvria_letra *titulo = uvria_FTSstring(0x45d);
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, tipo, titulo, uvria_FTSstring(texto), 0, NULL, 0, 128, false);
}

UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard18SetPlaceHolderTextEPKw) extern void uvria_CFEKeyboard_SetPlaceHolderText(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard4ShowEv) extern void uvria_CFEKeyboard_Show(uvria_CFEKeyboard *este);
static void volta_ao_campo(int32_t modo, int32_t dica)
{
    uvria_MR_eReplayUploadMode = modo;
    uvria_CFEKeyboard_SetString(uvria_CFESReplay_teclado, u"");
    uvria_CFEKeyboard *teclado = uvria_CFESReplay_teclado;
    uvria_CFEKeyboard_SetPlaceHolderText(teclado, uvria_FTSstring(dica));
    uvria_CFEKeyboard_Show(uvria_CFESReplay_teclado);
}

UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard4HideEv) extern void uvria_CFEKeyboard_Hide(uvria_CFEKeyboard *este);
static void fecha_teclado(void)
{
    uvria_CFEKeyboard_SetString(uvria_CFESReplay_teclado, u"");
    uvria_CFEKeyboard_SetPlaceHolderText(uvria_CFESReplay_teclado, u"");
    uvria_CFEKeyboard_HideTextField(uvria_CFESReplay_teclado);
    uvria_CFEKeyboard_Hide(uvria_CFESReplay_teclado);
    uvria_MR_eReplayUploadMode = UVRIA_ENVIO_NENHUM;
}

/* Durante o envio só o botão de voltar responde: volta um campo do formulário. */
static void controla_envio(uvria_CFESReplay_14 *este, const uvria_BotaoReplay_14 *botoes, uvria_TPoint dedo)
{
    uvria_CFEHelpTextManager_Enable(este->tela.ajuda, true);
    if (!uvria_XCTRL_TouchIsReleased() || uvria_MR_eReplayUploadMode < UVRIA_ENVIO_USUARIO) return;
    altura_da_barra();
    const uvria_BotaoReplay_14 *voltar = &botoes[BOTAO_VOLTAR];
    if (!voltar->imagem || !voltar->outra) return;
    uvria_Imagem_2d imagem;
    pega_imagem(&imagem, voltar->imagem);
    pega_imagem(&imagem, voltar->outra);
    if (!uvria_g_bReplayButtonsVisible[BOTAO_VOLTAR]) return;
    float x = (float)(voltar->x - 4), y = uvria_CContext_s_fViewportHeight + -21.0f;
    if (!na_faixa(dedo.x, x, x + 64.0f) || !na_faixa(dedo.y, y, y + 20.0f)) return;
    switch (uvria_MR_eReplayUploadMode) {
    case UVRIA_ENVIO_USUARIO: fecha_teclado(); break;
    case UVRIA_ENVIO_SENHA: volta_ao_campo(UVRIA_ENVIO_USUARIO, 0x1ad); break;
    case UVRIA_ENVIO_TITULO:
        if (uvria_MP_cMyProfile.envio) fecha_teclado();
        else volta_ao_campo(UVRIA_ENVIO_SENHA, 0x54c);
        break;
    case UVRIA_ENVIO_DESCRICAO: volta_ao_campo(UVRIA_ENVIO_TITULO, 0x4c7); break;
    }
}

UVRIA_JOGO(s_fAxisValues) extern float uvria_s_fAxisValues[16];
UVRIA_JOGO(s_uKeyStates) extern uint8_t uvria_s_uKeyStates[343];
static void camera_de_teste(const uvria_CFESReplay_14 *este)
{
    uvria_Camera_replay_14 *camera = &uvria_tGame.cameras[uvria_XNET_iLinkNumber];
    camera->giro = (camera->giro + (int32_t)uvria_s_fAxisValues[3] * -91) & 0x3fff;
    camera->altura &= 0x3fff;
    camera->zoom = 0;
    if (uvria_s_uKeyStates[0x111] > 31 || este->zoom_teclado >= 1) camera->zoom = 1;
    if (uvria_s_uKeyStates[0x10f] > 31 || este->zoom_teclado < 0) camera->zoom = -1;
    if (uvria_s_uKeyStates[0x107] >= 32) camera->distancia += 300;
}

UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN7CReplay4PlayEv) extern void uvria_CReplay_Play(void);
UVRIA_JOGO(_ZN11CGfxAdboard7ProcessEf) extern void uvria_CGfxAdboard_Process(float deslocamento);
UVRIA_JOGO(_ZN7CGfxEnv7ProcessEf) extern void uvria_CGfxEnv_Process(float tempo);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z11SYSIGM_Backv) extern void uvria_SYSIGM_Back(void);
UVRIA_JOGO(_Z14SNDGAME_Resumev) extern void uvria_SNDGAME_Resume(void);
UVRIA_JOGO(_Z17XCTRL_TouchGetPosv) extern uvria_TPoint uvria_XCTRL_TouchGetPos(void);
UVRIA_JOGO(_ZN10CFESReplay28ReplaySaveFTSAccountCallbackEiPv) extern bool uvria_CFESReplay_ReplaySaveFTSAccountCallback(int32_t opcao,void *dados);
UVRIA_JOGO(g_bDebugCam) extern bool uvria_g_bDebugCam;
/* _ZN10CFESReplay7ProcessEv @0023acec : a segunda conferência do toque na barra repete a primeira, com os mesmos valores.
 * guarda: divisão pela largura da barra só quando ela não é zero.

 *        uvria_CContext_s_fViewportWidth=480.0..480.0 uvria_CContext_s_fViewportHeight=320.0..320.0 ret(uvria_XMATH_InterpolateClampFloat)=290.0..300.0 uvria_iTouchExpandX=0..6 uvria_iTouchExpandY=0..6
 *        ret(uvria_XCTRL_TouchGetPos.x)=25,67,109,230,354,402,450,30,100,480 ret(uvria_XCTRL_TouchGetPos.y)=300,302,304,300,20,100 uvria_CFESReplay_toque.inicio.x=25,67,109,230,354,402,450,30,100
 *        uvria_CFESReplay_toque.inicio.y=300,302,304,300,20,100 uvria_FETU_GetImage.imagem.meia_largura=16,20,200 uvria_FETU_GetImage.imagem.meia_altura=16,18
 *        uvria_XNET_iLinkNumber=0,1 uvria_tGame.seguido=-1,-1,0,5,21 ret(uvria_XMATH_WrapLimit)=0,5,11,21,22,22 uvria_tGame.atletas=! uvria_CReplay_s_pReplayPlay=! uvria_CReplay_s_iReplayPlayLen=0..200
 *        uvria_XCTRL_GetZoomTouchPositions.primeiro.x=-1,5,9 uvria_XCTRL_GetZoomTouchPositions.primeiro.y=-1,5,9,20 uvria_XCTRL_GetZoomTouchPositions.segundo.x=-1,5,9,20 uvria_XCTRL_GetZoomTouchPositions.segundo.y=-1,5,9,20
 *        este.dedos.x=-1,5,9,20 este.dedos.y=-1,5,9,20 ret(uvria_XMATH_Distance)=0..60 ret(uvria_XCTRL_GetDistanceBetweenZoomTouches)=0.0..60.0 uvria_tGame.cameras.tipo=1,15
 *        ret(uvria_CReplay_GetControl)=0..6 este.jogador_guardado=-1..21 uvria_s_fAxisValues=-3.0..3.0 uvria_s_uKeyStates=0,31,32,200 ret(uvria_XMATH_Clamp)=0..200 uvria_CFESReplay_toque.guarda=0,1
 *        trecho_morto=0x23c0a4..0x23c0a8,0x23c0b4..0x23c0b8,0x23c0c0..0x23c0c4,0x23c0c8..0x23c0cc,0x23c0d8..0x23c0dc,0x23c0e0..0x23c0e4,0x23c0e8..0x23c0ec,0x23c0f0 */
void uvria_CFESReplay_Process(uvria_CFESReplay_14 *este)
{
    if (uvria_XNET_bAreLinked) uvria_IGM_MPPauseUpdateLink();
    uvria_CReplay_Play();
    uvria_CReplay_Play();
    uvria_CGfxAdboard_Process(uvria_CReplay_s_pCurrentFrame->placas);
    uvria_CGfxEnv_Process(1.0f);
    uvria_CGfxCrowd_Process(&uvria_CReplay_s_pCurrentFrame->torcida);
    if (!uvria_CReplay_Playing()) {
        uvria_SYSIGM_Back();
        if (!uvria_MR_bReplayViewer) uvria_SNDGAME_Resume();
        return;
    }
    este->zoom_teclado = 0;
    if (!(uvria_CFESReplay_toque.guarda & 1) && uvria_guard_acquire(&uvria_CFESReplay_toque.guarda)) uvria_guard_release(&uvria_CFESReplay_toque.guarda);
    este->botao_ativo = UVRIA_TOTAL_BOTOES_REPLAY;
    uvria_TPoint dedo = uvria_XCTRL_TouchGetPos();
    if (uvria_MR_eReplayUploadMode >= UVRIA_ENVIO_USUARIO && uvria_MR_eReplayUploadMode <= UVRIA_ENVIO_DESCRICAO) {
        uvria_CFEComponent *teclado = &uvria_CFESReplay_teclado->peca;
        teclado->vt->Process(teclado);
    }
    uvria_BotaoReplay_14 botoes[UVRIA_TOTAL_BOTOES_REPLAY];
    monta_botoes(botoes);
    switch (uvria_MR_eReplayUploadMode) {
    case UVRIA_ENVIO_NENHUM: controla_replay(este, botoes, dedo); break;
    case UVRIA_ENVIO_PERGUNTA: pergunta(uvria_CFESReplay_ReplaySaveCallback, 1, 0x4c3); break;
    case UVRIA_ENVIO_PERGUNTA_CONTA: pergunta(uvria_CFESReplay_ReplaySaveFTSAccountCallback, 0, 0x50e); break;
    case 7: case UVRIA_ENVIO_ENVIANDO: break;
    default: controla_envio(este, botoes, dedo); break;
    }
    if (uvria_g_bDebugCam) camera_de_teste(este);
}
