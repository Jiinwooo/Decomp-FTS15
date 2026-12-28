/* Nome de quem cada lado está controlando, em cima do atleta ou nos dois cantos de baixo. */
#include "uvria_CHudComponent.h"
#include "uvria_CPlayer.h"
#include "uvria_CTeam.h"
#include "uvria_CBall.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"
#include "uvria_FTS2D.h"

enum { UVRIA_CONTROLE_VAGO = 4, UVRIA_NOMES_DESLIGADOS = 0, UVRIA_NOMES_NO_CANTO = 1, UVRIA_NOMES_EM_CIMA = 2, UVRIA_CAMERA_FIM = 0xa8c, UVRIA_ENERGIA_CHEIA = 37500 };
typedef struct {
    uvria_CHudComponent peca;
    uint8_t desconhecido_14[0xac - 0x14];
    uint32_t fundos[2], textos[2];      /* 0xac */
    int32_t quadros_adversario, adversario;     /* 0xbc: desde a última troca, e quem era */
    int32_t quadros, atual;             /* 0xc4: o mesmo do nosso lado */
    uvria_TPoint *ponto;                /* 0xcc: onde fica o nome do nosso atleta */
    uvria_TPoint ponto_adversario;      /* 0xd0 */
} uvria_CHudCompPlayerName_14;
UVRIA_LAYOUT32(uvria_CHudCompPlayerName_14, fundos, 0xac);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName_14, quadros, 0xc4);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName_14, ponto_adversario, 0xd0);
typedef struct {
    uint8_t desconhecido_0[6];
    uint8_t aparelho;                   /* 6: 4 = ninguém, o computador joga */
    uint8_t lado;
    uint8_t desconhecido_8[4];
    uvria_CPlayer *atleta;              /* 0xc */
    int8_t indice;                      /* 0x10 */
    uint8_t desconhecido_11;
    int8_t destino_passe;               /* 0x12: -1 = nenhum; nome provável */
} uvria_Controle_nome_14;
UVRIA_LAYOUT32(uvria_Controle_nome_14, atleta, 0xc);
typedef struct {
    uint8_t desconhecido_0, total;
    uint8_t desconhecido_2[2];
    uvria_Controle_nome_14 *controles[6]; int32_t individual;       /* 4 */
} uvria_GrupoControles_nome_14;
UVRIA_TAMANHO32(uvria_GrupoControles_nome_14, 0x20);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *atletas[2][11];      /* 0x14 */
    uint8_t desconhecido_6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[3];
    uvria_Controle_nome_14 *controle;   /* 0x8640 */
    uint8_t desconhecido_8644[0x89bc - 0x8644 + UVRIA_PONTEIROS(6)];
    uvria_GrupoControles_nome_14 grupos[2];     /* 0x89bc */
    uint8_t desconhecido_89fc[4];
    int32_t fase, etapa;                /* 0x8a00 */
    uint8_t desconhecido_8a08[0x8a3c - 0x8a08];
    int32_t cobrador, time_cobrador;    /* 0x8a3c */
    uint8_t desconhecido_8a44[0x8a5a - 0x8a44];
    int8_t autor_passe;                 /* 0x8a5a */
    uint8_t desconhecido_8a5b[0x8aab - 0x8a5b];
    uint8_t lado;                       /* 0x8aab */
    bool penaltis;                      /* 0x8aac */
    uint8_t desconhecido_8aad[0x91dc - 0x8aad + UVRIA_PONTEIROS(12)];
    int32_t camera;                     /* 0x91dc; nome provável */
    uint8_t desconhecido_91e0[0x9430 - 0x91e0];
    bool especial;                      /* 0x9430 */
} uvria_TGame_nome_14;
UVRIA_LAYOUT32(uvria_TGame_nome_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_nome_14, controle, 0x8640);
UVRIA_LAYOUT32(uvria_TGame_nome_14, grupos, 0x89bc);
UVRIA_LAYOUT32(uvria_TGame_nome_14, cobrador, 0x8a3c);
UVRIA_LAYOUT32(uvria_TGame_nome_14, autor_passe, 0x8a5a);
UVRIA_LAYOUT32(uvria_TGame_nome_14, penaltis, 0x8aac);
UVRIA_LAYOUT32(uvria_TGame_nome_14, camera, 0x91dc);
UVRIA_LAYOUT32(uvria_TGame_nome_14, especial, 0x9430);
UVRIA_JOGO(tGame) extern uvria_TGame_nome_14 uvria_tGame;

UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);
static bool partida_correndo(void)
{
    bool parada = uvria_CGameLoop_IsPaused();
    if (uvria_MR_bReplayViewer || parada || uvria_CReplay_Playing() || uvria_NIS_Active(true) || uvria_NIS_QueueCount() >= 1) return false;
    return !uvria_CMatchSetup_InTrainingMessageBoxFlow() && !uvria_tGame.penaltis;
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
/* As opções dizem se os nomes aparecem; no treino, basta não estarem desligados. */
static bool nomes_ligados(void)
{
    int32_t modo = uvria_CMatchSetup_ms_tInfo.modo, nomes = uvria_MP_cMyProfile.opcoes.desconhecido_28;
    if (uvria_tGame.especial && uvria_tGame.fase == 5 && modo == 10) return false;
    if (modo != UVRIA_MODO_TREINO && (nomes == UVRIA_NOMES_EM_CIMA || uvria_MP_cMyProfile.opcoes.desconhecido_2c != 0) && uvria_tGame.camera == UVRIA_CAMERA_FIM) return false;
    return nomes != UVRIA_NOMES_DESLIGADOS;
}

static const uvria_CPlayer *atleta_adversario(void)
{
    const uvria_Controle_nome_14 *controle = uvria_tGame.grupos[1 - uvria_tGame.lado_local].controles[0];
    return controle ? controle->atleta : NULL;
}

/* Trocou de atleta: o tempo do nome recomeça. No lance em que a bola vai para outro, o nome também muda. */
static void conta_quadros(uvria_CHudCompPlayerName_14 *este)
{
    ++este->quadros;
    ++este->quadros_adversario;
    const uvria_CPlayer *adversario = atleta_adversario();
    if (adversario && adversario->desconhecido_2d != este->adversario) {
        este->quadros_adversario = 0;
        este->adversario = adversario->desconhecido_2d;
    }
    const uvria_Controle_nome_14 *controle = uvria_tGame.controle;
    int32_t destino = controle->destino_passe, cobrador = uvria_tGame.cobrador;
    bool trocou = destino == -1 ? controle->indice != este->atual
                                : uvria_tGame.autor_passe != cobrador && cobrador == destino && uvria_tGame.time_cobrador == controle->lado;
    if (!trocou) return;
    este->quadros = 0;
    este->atual = controle->indice;
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D) extern void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *ponto,uvria_TPoint3D *posicao);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
/* O adversário não tem ponto pronto: sai da posição dele, ou da bola se ele estiver batendo o lateral. */
static void marca_adversario(uvria_CHudCompPlayerName_14 *este)
{
    const uvria_CPlayer *atleta = atleta_adversario();
    if (!atleta) return;
    uvria_TPoint ponto;
    uvria_TPoint3D onde = atleta->posicao;
    if (uvria_tGame.fase == 8 && uvria_tGame.etapa == 2 && uvria_tGame.atletas[uvria_tGame.time_cobrador][uvria_tGame.cobrador] == atleta) {
        onde.x = uvria_cBall.posicao.x;
        onde.y = uvria_cBall.posicao.y;
    }
    onde.z = atleta->posicao.z + (uint16_t)atleta->desconhecido_102 * 64;
    uvria_GFXCAMERA_GameToScreen(&ponto, &onde);
    este->ponto_adversario.x = ponto.x;
    este->ponto_adversario.y = ponto.y - 9;
    este->ponto_adversario.x = uvria_XMATH_Clamp(este->ponto_adversario.x, 0, (int32_t)uvria_CContext_s_fViewportWidth);
    este->ponto_adversario.y = uvria_XMATH_Clamp(este->ponto_adversario.y, 0, (int32_t)uvria_CContext_s_fViewportHeight);
}

/* _ZN18CHudCompPlayerName7ProcessEiP6TPoint @002828c0
 * guarda: a original olha o adversário mesmo sem o controle dele, que na partida sempre existe.

 *        ret(uvria_CMatchSetup_InTrainingMessageBoxFlow)=0,0,0,0,0,1 uvria_tGame.penaltis=0,0,0,0,0,1 uvria_tGame.especial=0,1 uvria_tGame.fase=5,8,8,8,8 uvria_tGame.etapa=1,2,2,2,2 uvria_CMatchSetup_ms_tInfo.modo=1,7,10
 *        uvria_MP_cMyProfile.opcoes.desconhecido_28=0,1,1,2 uvria_MP_cMyProfile.opcoes.desconhecido_2c=0,1 uvria_tGame.camera=0,0,2700 uvria_tGame.lado_local=0,1 uvria_tGame.grupos.controles=! uvria_tGame.controle=!
 *        atleta=&uvria_tGame.atletas este.adversario=0..9 uvria_tGame.controle.destino_passe=-1,3,4 uvria_tGame.controle.indice=3,4 este.atual=3,4 uvria_tGame.cobrador=3,4 uvria_tGame.time_cobrador=0,1 uvria_tGame.controle.lado=0,1
 *        uvria_tGame.autor_passe=3,4,5 uvria_tGame.atletas=! */
void uvria_CHudCompPlayerName_Process(uvria_CHudCompPlayerName_14 *este, int32_t jogador, uvria_TPoint *ponto)
{
    (void)jogador;
    if (!partida_correndo() || !nomes_ligados()) {
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
        return;
    }
    conta_quadros(este);
    este->ponto = ponto;
    marca_adversario(este);
    este->peca.vt->SetState(&este->peca, UVRIA_HUD_VISIVEL, -1);
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
static void prepara_fonte(void)
{
    uvria_FESU_SetFont(0);
    uvria_FESU_SetFontScale(1.25f, -1.0f);
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void nome_em_cima(const uvria_CHudCompPlayerName_14 *este, const uvria_TPlayerInfo *jogador, const uvria_letra *nome, uvria_TPoint ponto, bool vago)
{
    float alfa = uvria_CHudTransitions_CubicOutAlpha(uvria_XMATH_InterpolateClampFloat((float)este->quadros, 90.0f, 100.0f, 1.0f, 0.0f));
    prepara_fonte();
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(jogador->desconhecido_6c[2] == 1 ? 0xffffff00 : 0xffffffff, alfa), 0);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode((float)ponto.x, (float)(int32_t)((float)ponto.y + (vago ? -3.0f : -24.0f)), u"%s", nome);
}

UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
/* Verde cheia, amarela no meio e vermelha no fim. */
static void barra_de_energia(int32_t condicao, float x, float y)
{
    float cheia = uvria_XMATH_InterpolateClampFloat((float)condicao, 18374.0f, UVRIA_ENERGIA_CHEIA, 0.0f, 1.0f);
    if (!(cheia > 0.1f)) cheia = 0.1f;
    uint32_t cor = cheia > 0.5f ? uvria_XMixCol(0xffffff00, 0xff10c864, (cheia - 0.5f) * 2.0f) : uvria_XMixCol(0xffff0000, 0xffffff00, cheia * 2.0f);
    uvria_FTS2D_DrawRectCol(x, y, cheia * 90.0f, 1.5f, uvria_XGSColour_AddPercentileAlpha(cor, 0.9f));
}

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
static void nome_curto(const uvria_letra *nome, float x, float y)
{
    uvria_letra curto[128];
    uvria_xsprintf_c(curto, "%s", nome);
    if (uvria_XGSFont_GetUnicodeTextDimensionsf(curto).x > 73.0f) {
        curto[10] = '.';
        curto[11] = 0;
    }
    uvria_XGSFont_SetAlign(1);
    uvria_FESU_SetFontScaleForWidth(curto, 71, -1.0f);
    uvria_XGSFont_PrintfUnicode((float)(int32_t)x + 90.0f - 16.0f - 3.0f, y, u"%s", curto);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
static void nome_no_canto(const uvria_CHudCompPlayerName_14 *este, const uvria_TPlayerInfo *jogador, const uvria_letra *nome)
{
    int32_t cor = uvria_tGame.lado ^ uvria_tGame.lado_local;
    float x = uvria_CContext_s_fViewportWidth * 0.5f - 45.0f, y = uvria_CContext_s_fViewportHeight - 19.0f;
    uint32_t fundo = este->fundos[cor], texto = este->textos[cor];
    uvria_FTS2D_DrawRectCol(x, y, 90.0f, 14.0f, uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.4f));
    uvria_FTS2D_DrawRectCol(x + 90.0f - 16.0f, y, 16.0f, 14.0f, fundo);
    prepara_fonte();
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(texto, 0);
    uvria_XGSFont_PrintfUnicode(x + 90.0f - 8.0f, y + 1.0f, u"%i", jogador->desconhecido_54[1]);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    nome_curto(nome, x, y + 1.0f);
    if (jogador->desconhecido_6c[2] == 1) {
        uvria_Imagem_2d cartao;
        uvria_FETU_GetImage(&cartao, "yellow_card.png", false, -1, false, false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&cartao, x - 7.0f, y - 3.0f, 16.0f, 16.0f, 0xffffffff);
    }
    barra_de_energia(jogador->condicao, x, y + 14.0f);
}

UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void mostra_nome(const uvria_CHudCompPlayerName_14 *este, int32_t lado, const uvria_Controle_nome_14 *controle)
{
    uvria_letra nome[128];
    bool vago = controle->aparelho == UVRIA_CONTROLE_VAGO;
    if (vago && uvria_MP_cMyProfile.opcoes.desconhecido_2c == 0) return;
    if (vago && uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO && uvria_TRAINING_GetMode() == 0) return;
    uvria_TPoint ponto = vago ? este->ponto_adversario : *este->ponto;
    const uvria_TPlayerInfo *jogador = &uvria_tGame.times[lado].jogadores[controle->indice];
    uvria_xsnprintf(nome, 128, u"%s", jogador->nomes[1]);
    if (jogador->nomes[1][0] == 0 || jogador->nomes[1][0] == ' ') uvria_xsnprintf(nome, 128, u"%s", jogador->nomes[0]);
    int32_t nomes = uvria_MP_cMyProfile.opcoes.desconhecido_28;
    if (vago || nomes == UVRIA_NOMES_EM_CIMA) nome_em_cima(este, jogador, nome, ponto, vago);
    else if (nomes == UVRIA_NOMES_NO_CANTO) nome_no_canto(este, jogador, nome);
}

/* _ZN18CHudCompPlayerName6RenderEv @00282cc8
 * versão segura: os nomes (até 16 letras) vão fora do formato.

 *        ret(uvria_TRAINING_GetMode)=0,1 este.ponto=! uvria_tGame.times.jogadores=[11] uvria_tGame.grupos.controles.indice=0..10 uvria_tGame.times.jogadores.nomes=0,32,65,66 desconhecido_6c=0,1,1 uvria_tGame.lado=0,1 uvria_tGame.lado_local=0,1
 *        ret(uvria_XGSFont_GetUnicodeTextDimensionsf)=10.0..140.0 ret(uvria_XMATH_InterpolateClampFloat)=0.0..1.0 uvria_xsprintf_c.destino=texto:Zico|Socrates~Bras~Neto */
void uvria_CHudCompPlayerName_Render(uvria_CHudCompPlayerName_14 *este)
{
    if (este->peca.estado != UVRIA_HUD_VISIVEL) return;
    for (int32_t lado = 0; lado < 2; ++lado) {
        for (int32_t i = 0; i < uvria_tGame.grupos[lado].total; ++i) mostra_nome(este, lado, uvria_tGame.grupos[lado].controles[i]);
    }
}
