/* Peças da tela da partida: criação, marcador do jogador e avisos durante as cenas. */
#include "uvria_CHudComponent.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CPlayer.h"
#include "uvria_CBall.h"
#include "uvria_CTeam.h"

enum {
    UVRIA_HUD_BOTOES, UVRIA_HUD_PLACAR, UVRIA_HUD_NOME, UVRIA_HUD_MARCADOR, UVRIA_HUD_FORCA, UVRIA_HUD_RADAR,
    UVRIA_HUD_PAUSA, UVRIA_HUD_REPLAY, UVRIA_HUD_MENSAGEM, UVRIA_HUD_TUTORIAL, UVRIA_HUD_PENALTIS, UVRIA_HUD_AJUDA_PENALTI,
    UVRIA_HUD_ESTATISTICA, UVRIA_HUD_TROCA, UVRIA_HUD_ABERTURA, UVRIA_HUD_PREVIA, UVRIA_HUD_MENUS, UVRIA_HUD_COBRADOR,
    UVRIA_HUD_AJUDA_COBRANCA, UVRIA_HUD_AJUDA_TROCA, UVRIA_HUD_TESTE, UVRIA_HUD_MENSAGEM_ALTA, UVRIA_HUD_JOGADOR,
    UVRIA_HUD_TOTAL_14
};
enum { UVRIA_CONTROLE_VAGO = 4 };
typedef struct {
    uint8_t desconhecido_0[6];
    uint8_t aparelho;                   /* 6: 4 = ninguém */
    uint8_t desconhecido_7[5];
    uvria_CPlayer *atleta;              /* 0xc */
    uint8_t desconhecido_10[0x94 - 0x10];
} uvria_Controle_hud_14;
UVRIA_LAYOUT32(uvria_Controle_hud_14, atleta, 0xc);
UVRIA_TAMANHO32(uvria_Controle_hud_14, 0x94);
typedef struct { uint8_t desconhecido_0[0xc]; uvria_CPlayer *atleta; } uvria_Escolha_hud_14;
typedef struct { uint8_t inicio_do_item[0x4]; uvria_Escolha_hud_14 *escolha; uint8_t desconhecido_4[0x18 + UVRIA_PONTEIROS(5)]; } uvria_TimeHud_14;
UVRIA_TAMANHO32(uvria_TimeHud_14, 0x20);
typedef struct { int32_t tipo; uint8_t desconhecido_4[0x80 - 4]; } uvria_CameraHud_14;
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *atletas[2][11];      /* 0x14 */
    uint8_t desconhecido_6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[7 + UVRIA_PONTEIROS(1)];
    uvria_Controle_hud_14 controles[4]; /* 0x8644 */
    uint8_t desconhecido_8894[0x89bc - 0x8894 + UVRIA_PONTEIROS(2)];
    uvria_TimeHud_14 lados[2];          /* 0x89c0 */
    uint8_t fim_dos_lados[4];
    int32_t fase, etapa;                /* 0x8a00 */
    uint8_t desconhecido_8a08[0x8a3c - 0x8a08];
    int32_t cobrador, time_cobrador;    /* 0x8a3c */
    uint8_t desconhecido_8a44[0x8a8d - 0x8a44];
    uint8_t lado_gol;                   /* 0x8a8d */
    uint16_t autor_gol;
    bool gol_contra;                    /* 0x8a90 */
    uint8_t desconhecido_8a91[0x8aa1 - 0x8a91];
    int8_t motivo_cartao;               /* 0x8aa1 */
    uint8_t desconhecido_8aa2[0x8aac - 0x8aa2];
    bool penaltis;                      /* 0x8aac */
    uint8_t desconhecido_8aad[0x8ad2 - 0x8aad];
    uint8_t lado_falta, autor_falta, vitima_falta;  /* 0x8ad2 */
    uint8_t desconhecido_8ad5[0x8f24 - 0x8ad5 + UVRIA_PONTEIROS(11)];
    uvria_CameraHud_14 cameras[4];      /* 0x8f24 */
    uint8_t desconhecido_9124[0x9208 - 0x9124 + UVRIA_PONTEIROS(1)];
    uint16_t lance;                     /* 0x9208 */
} uvria_TGame_hud_14;
UVRIA_LAYOUT32(uvria_TGame_hud_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_hud_14, controles, 0x8644);
UVRIA_LAYOUT32(uvria_TGame_hud_14, lados, 0x89bc);
UVRIA_LAYOUT32(uvria_TGame_hud_14, fase, 0x8a00);
UVRIA_LAYOUT32(uvria_TGame_hud_14, cobrador, 0x8a3c);
UVRIA_LAYOUT32(uvria_TGame_hud_14, cobrador, 0x8a3c);
UVRIA_LAYOUT32(uvria_TGame_hud_14, autor_gol, 0x8a8e);
UVRIA_LAYOUT32(uvria_TGame_hud_14, motivo_cartao, 0x8aa1);
UVRIA_LAYOUT32(uvria_TGame_hud_14, penaltis, 0x8aac);
UVRIA_LAYOUT32(uvria_TGame_hud_14, lado_falta, 0x8ad2);
UVRIA_LAYOUT32(uvria_TGame_hud_14, cameras, 0x8f24);
UVRIA_LAYOUT32(uvria_TGame_hud_14, lance, 0x9208);
enum { UVRIA_CENA_CARTAO = 2, UVRIA_CENA_FALTA = 4, UVRIA_CENA_GOL = 5, UVRIA_CENA_ATLETA = 12 };
typedef struct { uint8_t desconhecido_0[6]; uint8_t atleta; } uvria_Ato_hud_14;
typedef struct {
    uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)];
    uvria_Ato_hud_14 *ato;              /* 8 */
    int32_t desconhecido_c;
    int32_t cena;                       /* 0x10 */
} uvria_Cena_hud_14;
UVRIA_LAYOUT32(uvria_Cena_hud_14, cena, 0x10);
/* As peças só interessam aqui pelo tamanho. */
typedef struct { uvria_CHudComponent peca; uint32_t resto[1]; } uvria_PecaHud_18_14;
UVRIA_TAMANHO32(uvria_PecaHud_18_14, 0x18);
typedef struct { uvria_CHudComponent peca; uint32_t resto[2]; } uvria_PecaHud_1c_14;
UVRIA_TAMANHO32(uvria_PecaHud_1c_14, 0x1c);
typedef struct { uvria_CHudComponent peca; uint32_t resto[3]; } uvria_PecaHud_20_14;
UVRIA_TAMANHO32(uvria_PecaHud_20_14, 0x20);
typedef struct { uvria_CHudComponent peca; uint32_t resto[4]; } uvria_PecaHud_24_14;
UVRIA_TAMANHO32(uvria_PecaHud_24_14, 0x24);
typedef struct { uvria_CHudComponent peca; uint32_t resto[5]; } uvria_PecaHud_28_14;
UVRIA_TAMANHO32(uvria_PecaHud_28_14, 0x28);
typedef struct { uvria_CHudComponent peca; uint32_t resto[6]; } uvria_PecaHud_2c_14;
UVRIA_TAMANHO32(uvria_PecaHud_2c_14, 0x2c);
typedef struct { uvria_CHudComponent peca; uint32_t resto[49]; } uvria_PecaHud_d8_14;
UVRIA_TAMANHO32(uvria_PecaHud_d8_14, 0xd8);
typedef struct { uvria_CHudComponent peca; uint32_t resto[103]; } uvria_PecaHud_1b0_14;
UVRIA_TAMANHO32(uvria_PecaHud_1b0_14, 0x1b0);

UVRIA_JOGO(tGame) extern uvria_TGame_hud_14 uvria_tGame;
UVRIA_JOGO(_ZN12CGraphicsHUD16s_pHUDComponentsE) extern uvria_CHudComponent *uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_TOTAL_14];
UVRIA_JOGO(_ZN12CGraphicsHUD18s_vPlayerMarkerPosE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPlayerMarkerPos[4];
UVRIA_JOGO(_ZN12CGraphicsHUD21s_vPlayerMarkerPosCpuE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu;
UVRIA_JOGO(_ZN12CGraphicsHUD20s_bSetMessageFromNISE) extern bool uvria_CGraphicsHUD_s_bSetMessageFromNIS;
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_Cena_hud_14 *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZNK13CNISInterface7GetTimeEv) extern int32_t uvria_CNISInterface_GetTime(const uvria_Cena_hud_14 *cena);
UVRIA_JOGO(_ZNK7CNISAct14GetTriggerTeamEi) extern int32_t uvria_CNISAct_GetTriggerTeam(const uvria_Ato_hud_14 *ato, int32_t adversario);
UVRIA_JOGO(_ZN19CHudCompPlayerStats16SetupPlayerStatsEii) extern void uvria_CHudCompPlayerStats_SetupPlayerStats(uvria_CHudComponent *este, int32_t time, int32_t jogador);
UVRIA_JOGO(_ZN15CHudCompButtonsC2Ev) extern uvria_CHudComponent *uvria_CHudCompButtons_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompScoreC2Ev) extern uvria_CHudComponent *uvria_CHudCompScore_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompScore10SetColoursEv) extern void uvria_CHudCompScore_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN18CHudCompPlayerNameC2Ev) extern uvria_CHudComponent *uvria_CHudCompPlayerName_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN18CHudCompPlayerName10SetColoursEv) extern void uvria_CHudCompPlayerName_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompPlayerMarkerC2Ev) extern uvria_CHudComponent *uvria_CHudCompPlayerMarker_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN16CHudCompPowerBarC2Ev) extern uvria_CHudComponent *uvria_CHudCompPowerBar_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompRadarC2Ev) extern uvria_CHudComponent *uvria_CHudCompRadar_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompRadar10SetColoursEv) extern void uvria_CHudCompRadar_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompPauseC2Ev) extern uvria_CHudComponent *uvria_CHudCompPause_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN14CHudCompReplayC2Ev) extern uvria_CHudComponent *uvria_CHudCompReplay_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN15CHudCompMessageC2Ev) extern uvria_CHudComponent *uvria_CHudCompMessage_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN15CHudCompMessage10SetColoursEv) extern void uvria_CHudCompMessage_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN21CHudCompTutorialPopupC2Ev) extern uvria_CHudComponent *uvria_CHudCompTutorialPopup_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompPenaltyScoreC2Ev) extern uvria_CHudComponent *uvria_CHudCompPenaltyScore_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompPenaltyScore10SetColoursEv) extern void uvria_CHudCompPenaltyScore_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN19CHudCompPenaltyHelpC2Ev) extern uvria_CHudComponent *uvria_CHudCompPenaltyHelp_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN19CHudCompPlayerStatsC2Ev) extern uvria_CHudComponent *uvria_CHudCompPlayerStats_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN19CHudCompPlayerStats10SetColoursEv) extern void uvria_CHudCompPlayerStats_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompSubstitutionC2Ev) extern uvria_CHudComponent *uvria_CHudCompSubstitution_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompIntroOverlayC2Ev) extern uvria_CHudComponent *uvria_CHudCompIntroOverlay_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompIntroPreviewC2Ev) extern uvria_CHudComponent *uvria_CHudCompIntroPreview_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN19CHudCompInGameMenusC2Ev) extern uvria_CHudComponent *uvria_CHudCompInGameMenus_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN21CHudCompSetPieceTakerC2Ev) extern uvria_CHudComponent *uvria_CHudCompSetPieceTaker_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN20CHudCompSetPieceHelpC2Ev) extern uvria_CHudComponent *uvria_CHudCompSetPieceHelp_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN24CHudCompSubstitutionHelpC2Ev) extern uvria_CHudComponent *uvria_CHudCompSubstitutionHelp_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudCompDebugC2Ev) extern uvria_CHudComponent *uvria_CHudCompDebug_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN18CHudCompTopMessageC2Ev) extern uvria_CHudComponent *uvria_CHudCompTopMessage_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN18CHudCompTopMessage10SetColoursEv) extern void uvria_CHudCompTopMessage_SetColours(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN14CHudCompPlayerC2Ev) extern uvria_CHudComponent *uvria_CHudCompPlayer_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN14CHudCompPlayer10SetColoursEv) extern void uvria_CHudCompPlayer_SetColours(uvria_CHudComponent *este);

static uvria_TPoint3D acima_da_cabeca(const uvria_CPlayer *atleta, uvria_TPoint lugar)
{
    return (uvria_TPoint3D){ lugar.x, lugar.y, atleta->posicao.z + (uint16_t)atleta->desconhecido_102 * 64 };
}

UVRIA_JOGO(_ZN10CGfxPlayer16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CGfxPlayer_GetHandsPosition(uvria_CPlayer *este, int mao);
UVRIA_JOGO(_Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D) extern void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *ponto,uvria_TPoint3D *posicao);
UVRIA_JOGO(_ZN12CGraphicsHUD11SetOnScreenEP6TPointi) extern void uvria_CGraphicsHUD_SetOnScreen(uvria_TPoint *pos,int32_t margem);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN12CGraphicsHUD14s_vPowerBarPosE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPowerBarPos;
/* O marcador de cada controle ligado. O do aparelho local serve também à barra de força. */
static void marca_controle(int32_t i)
{
    const uvria_Controle_hud_14 *controle = &uvria_tGame.controles[i];
    if (controle->aparelho == UVRIA_CONTROLE_VAGO || !controle->atleta) return;
    uvria_CPlayer *atleta = controle->atleta;
    uvria_TPoint lugar = { atleta->posicao.x, atleta->posicao.y }, ponto;
    if (atleta->estado == 8) {
        uvria_TPoint3D maos = uvria_CGfxPlayer_GetHandsPosition(atleta, 3);
        lugar = (uvria_TPoint){ maos.x, maos.y };
    }
    uvria_TPoint3D alto = acima_da_cabeca(atleta, lugar);
    uvria_GFXCAMERA_GameToScreen(&ponto, &alto);
    uvria_CGraphicsHUD_SetOnScreen(&ponto, 12);
    ponto.y = (int32_t)((float)ponto.y + -6.0f);
    uvria_CGraphicsHUD_s_vPlayerMarkerPos[i] = ponto;
    if (uvria_XNET_iLinkNumber == controle->aparelho) uvria_CGraphicsHUD_s_vPowerBarPos = ponto;
}

static bool e_o_cobrador(const uvria_CPlayer *atleta)
{
    if (uvria_tGame.fase != 8 || uvria_tGame.etapa != 2) return false;
    int32_t time = uvria_tGame.time_cobrador, i = uvria_tGame.cobrador;
    if (time < 0 || time > 1 || i < 0 || i > 10) return false;
    return uvria_tGame.atletas[time][i] == atleta;
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
static void marca_adversario(void)
{
    const uvria_Escolha_hud_14 *escolha = uvria_tGame.lados[(1 - uvria_tGame.lado_local) & 1].escolha;
    const uvria_CPlayer *atleta = escolha ? escolha->atleta : NULL;
    if (!atleta) return;
    uvria_TPoint lugar = { atleta->posicao.x, atleta->posicao.y }, ponto;
    if (e_o_cobrador(atleta)) lugar = (uvria_TPoint){ uvria_cBall.posicao.x, uvria_cBall.posicao.y };
    uvria_TPoint3D alto = acima_da_cabeca(atleta, lugar);
    uvria_GFXCAMERA_GameToScreen(&ponto, &alto);
    float margem = (float)ponto.y >= uvria_CContext_s_fViewportHeight + -12.0f ? 24.0f : 0.0f;
    uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu.x = ponto.x;
    uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu.y = ponto.y - 24;
    uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu.x = uvria_XMATH_Clamp(ponto.x, 0, (int32_t)(uvria_CContext_s_fViewportWidth - margem));
    uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu.y = uvria_XMATH_Clamp(uvria_CGraphicsHUD_s_vPlayerMarkerPosCpu.y, 0, (int32_t)(uvria_CContext_s_fViewportHeight - margem));
}

UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iNumConnected) extern int32_t uvria_XNET_iNumConnected;
/* _ZN12CGraphicsHUD19PlayerMarkerProcessEv @0036ba08
 * guarda: no máximo quatro controles; lado, cobrador e time fora da tabela; escolha vazia.

 *        uvria_tGame.etapa=2,2,1 uvria_tGame.time_cobrador=0,1 uvria_tGame.cobrador=0..10 uvria_tGame.controles.atleta.estado=8,8,1 uvria_tGame.cameras.tipo=1,2,3,4,5 uvria_CContext_s_fViewportWidth=300.0..600.0
 *        uvria_CContext_s_fViewportHeight=200.0..400.0 uvria_GFXCAMERA_GameToScreen.ponto.x=-20..620 uvria_GFXCAMERA_GameToScreen.ponto.y=-20..420 */
void uvria_CGraphicsHUD_PlayerMarkerProcess(void)
{
    if (uvria_tGame.cameras[uvria_XNET_iLinkNumber & 3].tipo == 5) return;
    for (int32_t i = 0; i < (uvria_XNET_bAreLinked ? uvria_XNET_iNumConnected : 1) && i < 4; ++i) marca_controle(i);
    marca_adversario();
}

static const uvria_TPlayerInfo *ficha(int32_t lado, int32_t indice)
{
    return &uvria_tGame.times[lado & 1].jogadores[indice];
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN9CGameLoop14GameMessageSetEiPKwS1_iib) extern void uvria_CGameLoop_GameMessageSet(int tipo,const uvria_letra *a,const uvria_letra *b,int x,int y,bool ja);
static void avisa(int32_t tipo, int32_t texto, const uvria_TPlayerInfo *jogador, const uint8_t *lado, bool outro)
{
    const uvria_letra *titulo = uvria_FTSstring(texto);
    uvria_CGameLoop_GameMessageSet(tipo, titulo, jogador->nomes[1], outro ? 1 - *lado : *lado, (uint8_t)jogador->desconhecido_54[1], false);
}

static void avisa_cartao(void)
{
    const uvria_TPlayerInfo *jogador = ficha(uvria_tGame.lado_falta, uvria_tGame.autor_falta);
    if (uvria_tGame.motivo_cartao <= 15 && jogador->desconhecido_6c[2] == 0) avisa(9, 9, jogador, &uvria_tGame.lado_falta, false);
    else avisa(10, 11, jogador, &uvria_tGame.lado_falta, false);
}

static void avisa_gol(void)
{
    if (uvria_tGame.gol_contra) {
        avisa(11, 15, ficha(1 - uvria_tGame.lado_gol, uvria_tGame.autor_gol), &uvria_tGame.lado_gol, true);
        return;
    }
    const uvria_TPlayerInfo *jogador = ficha(uvria_tGame.lado_gol, uvria_tGame.autor_gol);
    bool terceiro = jogador->desconhecido_6c[0] == 3 && !uvria_tGame.penaltis;
    avisa(11, terceiro ? 12 : 16, jogador, &uvria_tGame.lado_gol, false);
}

UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
/* _ZN12CGraphicsHUD18ProcessNISMessagesEv @0036bf18 : cada cena mostra o seu aviso uma vez só, depois de alguns quadros.

 *        ret(uvria_CNISInterface_GetInstance.desconhecido_c)=44,45,1,2 ret(uvria_CNISInterface_GetInstance.ato)=! ret(uvria_CNISInterface_GetTime)=0,2,3,20,21,40,41,100,160,161,200 uvria_tGame.lance=8,9,10,11,15,20 uvria_tGame.motivo_cartao=0..20
 *        uvria_CGraphicsHUD_s_bSetMessageFromNIS=0,0,0,1 uvria_tGame.times.jogadores=[24] uvria_tGame.times.jogadores.desconhecido_6c=0,3,1 uvria_tGame.lado_falta=0,1 uvria_tGame.autor_falta=0..23 uvria_tGame.vitima_falta=0..23
 *        uvria_tGame.lado_gol=0,1 uvria_tGame.autor_gol=0..23 uvria_CGraphicsHUD_s_pHUDComponents=! */
void uvria_CGraphicsHUD_ProcessNISMessages(void)
{
    bool ativa = uvria_NIS_Active(false);
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO || !ativa) {
        uvria_CGraphicsHUD_s_bSetMessageFromNIS = false;
        return;
    }
    const uvria_Cena_hud_14 *cena = uvria_CNISInterface_GetInstance();
    int32_t tempo = uvria_CNISInterface_GetTime(cena), lance = uvria_tGame.lance;
    bool mostra = false;
    bool avisou = uvria_CGraphicsHUD_s_bSetMessageFromNIS;
    switch (cena->cena) {
    case UVRIA_CENA_CARTAO:
        if (lance == 9 || lance == 10) return;
        mostra = !avisou && tempo >= 41;
        if (mostra && tempo >= 161) avisa_cartao();
        break;
    case UVRIA_CENA_FALTA:
        if (lance == 15) return;
        mostra = tempo >= 3 && !avisou;
        if (mostra) avisa(15, 8, ficha(1 - uvria_tGame.lado_falta, uvria_tGame.vitima_falta), &uvria_tGame.lado_falta, true);
        break;
    case UVRIA_CENA_GOL:
        mostra = tempo > 20;
        if (!mostra) break;
        if (avisou) return;
        avisa_gol();
        break;
    case UVRIA_CENA_ATLETA:
        mostra = tempo > 20;
        if (!mostra) break;
        if (avisou || (cena->desconhecido_c & ~1) == 44) return;
        const uvria_Ato_hud_14 *ato = cena->ato;
        int32_t time = uvria_CNISAct_GetTriggerTeam(ato, 0);
        uvria_CHudCompPlayerStats_SetupPlayerStats(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_ESTATISTICA], time, ato->atleta);
        break;
    }
    uvria_CGraphicsHUD_s_bSetMessageFromNIS = mostra;
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
#define NOVA_PECA(tipo) (&((tipo *)uvria_novo(sizeof(tipo), 0, 0))->peca)

static void liga(int32_t qual, uvria_CHudComponent *peca)
{
    uvria_CGraphicsHUD_s_pHUDComponents[qual] = peca;
    peca->vt->Init(peca, 0);
}

UVRIA_JOGO(SNDGAME_bInitialised) extern bool uvria_SNDGAME_bInitialised;
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);
/* _ZN12CGraphicsHUD4InitEv @0036afd0 : cria as 23 peças; o treino e a demonstração (modo 10) dispensam algumas.

 *        novo=uvria_CHudComponent|uvria_PecaHud_18_14|uvria_PecaHud_1c_14|uvria_PecaHud_20_14|uvria_PecaHud_24_14|uvria_PecaHud_28_14|uvria_PecaHud_2c_14|uvria_PecaHud_d8_14|uvria_PecaHud_1b0_14 */
void uvria_CGraphicsHUD_Init(void)
{
    for (int32_t i = 0; i < UVRIA_HUD_TOTAL_14; ++i) uvria_CGraphicsHUD_s_pHUDComponents[i] = NULL;
    for (int32_t i = 0; i < UVRIA_HUD_TOTAL_14; ++i) {
        bool treino = uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO, demonstracao = uvria_CMatchSetup_ms_tInfo.modo == 10;
        switch (i) {
        case UVRIA_HUD_BOTOES: liga(UVRIA_HUD_BOTOES, uvria_CHudCompButtons_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_PLACAR:
            liga(UVRIA_HUD_PLACAR, uvria_CHudCompScore_cria(NOVA_PECA(uvria_PecaHud_2c_14)));
            uvria_CHudCompScore_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_PLACAR]);
            break;
        case UVRIA_HUD_NOME:
            liga(UVRIA_HUD_NOME, uvria_CHudCompPlayerName_cria(NOVA_PECA(uvria_PecaHud_d8_14)));
            uvria_CHudCompPlayerName_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_NOME]);
            break;
        case UVRIA_HUD_MARCADOR: liga(UVRIA_HUD_MARCADOR, uvria_CHudCompPlayerMarker_cria(NOVA_PECA(uvria_PecaHud_18_14))); break;
        case UVRIA_HUD_FORCA:
            if (!demonstracao) liga(UVRIA_HUD_FORCA, uvria_CHudCompPowerBar_cria(NOVA_PECA(uvria_PecaHud_1c_14)));
            break;
        case UVRIA_HUD_RADAR:
            liga(UVRIA_HUD_RADAR, uvria_CHudCompRadar_cria(NOVA_PECA(uvria_PecaHud_1c_14)));
            uvria_CHudCompRadar_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_RADAR]);
            break;
        case UVRIA_HUD_PAUSA: liga(UVRIA_HUD_PAUSA, uvria_CHudCompPause_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_REPLAY:
            if (!demonstracao) liga(UVRIA_HUD_REPLAY, uvria_CHudCompReplay_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0)));
            break;
        case UVRIA_HUD_MENSAGEM:
            if (demonstracao) break;
            liga(UVRIA_HUD_MENSAGEM, uvria_CHudCompMessage_cria(NOVA_PECA(uvria_PecaHud_1b0_14)));
            uvria_CHudCompMessage_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_MENSAGEM]);
            break;
        case UVRIA_HUD_TUTORIAL: if (treino || uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade) liga(UVRIA_HUD_TUTORIAL, uvria_CHudCompTutorialPopup_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_PENALTIS:
            liga(UVRIA_HUD_PENALTIS, uvria_CHudCompPenaltyScore_cria(NOVA_PECA(uvria_PecaHud_1c_14)));
            uvria_CHudCompPenaltyScore_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_PENALTIS]);
            break;
        case UVRIA_HUD_AJUDA_PENALTI: liga(UVRIA_HUD_AJUDA_PENALTI, uvria_CHudCompPenaltyHelp_cria(NOVA_PECA(uvria_PecaHud_24_14))); break;
        case UVRIA_HUD_ESTATISTICA:
            liga(UVRIA_HUD_ESTATISTICA, uvria_CHudCompPlayerStats_cria(NOVA_PECA(uvria_PecaHud_1c_14)));
            uvria_CHudCompPlayerStats_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_ESTATISTICA]);
            if (!treino && uvria_SNDGAME_bInitialised) uvria_SNDGAME_Crowd_PlayReaction(15);
            break;
        case UVRIA_HUD_TROCA: if (!treino && !demonstracao) liga(UVRIA_HUD_TROCA, uvria_CHudCompSubstitution_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_ABERTURA: if (!treino && !demonstracao) liga(UVRIA_HUD_ABERTURA, uvria_CHudCompIntroOverlay_cria(NOVA_PECA(uvria_PecaHud_20_14))); break;
        case UVRIA_HUD_PREVIA: if (!treino && !demonstracao) liga(UVRIA_HUD_PREVIA, uvria_CHudCompIntroPreview_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_MENUS: liga(UVRIA_HUD_MENUS, uvria_CHudCompInGameMenus_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_COBRADOR: liga(UVRIA_HUD_COBRADOR, uvria_CHudCompSetPieceTaker_cria(NOVA_PECA(uvria_PecaHud_24_14))); break;
        case UVRIA_HUD_AJUDA_COBRANCA: liga(UVRIA_HUD_AJUDA_COBRANCA, uvria_CHudCompSetPieceHelp_cria(NOVA_PECA(uvria_PecaHud_28_14))); break;
        case UVRIA_HUD_AJUDA_TROCA: liga(UVRIA_HUD_AJUDA_TROCA, uvria_CHudCompSubstitutionHelp_cria(NOVA_PECA(uvria_PecaHud_24_14))); break;
        case UVRIA_HUD_TESTE: liga(UVRIA_HUD_TESTE, uvria_CHudCompDebug_cria(uvria_novo(sizeof(uvria_CHudComponent), 0, 0))); break;
        case UVRIA_HUD_MENSAGEM_ALTA:
            if (demonstracao) break;
            liga(UVRIA_HUD_MENSAGEM_ALTA, uvria_CHudCompTopMessage_cria(NOVA_PECA(uvria_PecaHud_1b0_14)));
            uvria_CHudCompTopMessage_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_MENSAGEM_ALTA]);
            break;
        case UVRIA_HUD_JOGADOR:
            if (demonstracao) break;
            liga(UVRIA_HUD_JOGADOR, uvria_CHudCompPlayer_cria(NOVA_PECA(uvria_PecaHud_1b0_14)));
            uvria_CHudCompPlayer_SetColours(uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_JOGADOR]);
            break;
        }
        uvria_CHudComponent *peca = uvria_CGraphicsHUD_s_pHUDComponents[i];
        if (peca) peca->desconhecido_4 = i;
    }
}
