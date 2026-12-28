/* Radar da partida: o campo visto de cima, com os 22 atletas e a bola. */
#include "uvria_CHudComponent.h"
#include "uvria_CPlayer.h"
#include "uvria_CTeam.h"
#include "uvria_CBall.h"
#include "uvria_CMyProfile.h"
#include "uvria_FTS2D.h"

enum { UVRIA_ATLETAS = 22, UVRIA_CAMERA_REPLAY = 8, UVRIA_LIMITE_X = 0x150000, UVRIA_LIMITE_Y = 0x1e0000 };
#define UVRIA_ESCALA_RADAR 2.47439821e-05f     /* do campo para a tela */
typedef struct { uvria_CHudComponent peca; uint32_t cores[2]; } uvria_CHudCompRadar_14;
UVRIA_LAYOUT32(uvria_CHudCompRadar_14, cores, 0x14);
typedef struct { uint8_t desconhecido_0[0xc]; uvria_CPlayer *atleta; uint8_t desconhecido_10[2]; int8_t destino_passe; } uvria_Controle_radar_14;
UVRIA_LAYOUT32(uvria_Controle_radar_14, destino_passe, 0x12);
typedef struct {
    int32_t quadros;
    uint8_t desconhecido_4[0x2840 - 4 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uvria_CPlayer atletas[UVRIA_ATLETAS];       /* 0x4a30 */
    uint8_t desconhecido_6a28[0x863c - 0x6a28 + UVRIA_PONTEIROS(11)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[3];
    uvria_Controle_radar_14 *controle;  /* 0x8640 */
    uint8_t desconhecido_8644[0x8a3c - 0x8644 + UVRIA_PONTEIROS(18)];
    int32_t cobrador, time_cobrador;    /* 0x8a3c */
    uint8_t desconhecido_8a44[0x8aab - 0x8a44];
    uint8_t lado;                       /* 0x8aab */
    bool penaltis;                      /* 0x8aac */
    uint8_t desconhecido_8aad[0x9430 - 0x8aad + UVRIA_PONTEIROS(12)];
    bool especial;                      /* 0x9430 */
} uvria_TGame_radar_14;
UVRIA_LAYOUT32(uvria_TGame_radar_14, atletas, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_radar_14, lado_local, 0x863c);
UVRIA_LAYOUT32(uvria_TGame_radar_14, cobrador, 0x8a3c);
UVRIA_LAYOUT32(uvria_TGame_radar_14, penaltis, 0x8aac);
UVRIA_LAYOUT32(uvria_TGame_radar_14, especial, 0x9430);
UVRIA_JOGO(tGame) extern uvria_TGame_radar_14 uvria_tGame;
typedef struct {
    float x, y;                         /* o meio do radar */
    bool deitado;                       /* o campo de lado, embaixo; senão em pé, no canto direito */
    bool invertido;                     /* em pé, com o nosso ataque para cima */
} uvria_LugarRadar_14;

UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
static void quadrado(float x, float y, float lado, uint32_t cor)
{
    float meio = lado == 5.0f ? 2.0f : 1.0f;
    uvria_FTS2D_DrawRectCol(x - meio, y - meio, lado, lado, cor);
}

static void no_radar(const uvria_LugarRadar_14 *l, int32_t x, int32_t y, float *px, float *py)
{
    if (l->deitado) {
        *px = l->x - (float)y * UVRIA_ESCALA_RADAR;
        *py = l->y + (float)x * UVRIA_ESCALA_RADAR;
        return;
    }
    float escala = l->invertido ? -UVRIA_ESCALA_RADAR : UVRIA_ESCALA_RADAR;
    *px = l->x + -escala * (float)x;
    *py = l->y - escala * (float)y;
}

static bool cabe_no_radar(int32_t x, int32_t y)
{
    return x <= UVRIA_LIMITE_X && y <= UVRIA_LIMITE_Y;
}

/* Fica de fora quem saiu ou foi expulso. Nos pênaltis, só aparecem quem bate e o goleiro. */
static bool aparece_no_radar(const uvria_CPlayer *atleta)
{
    int32_t time = atleta->desconhecido_2c, indice = atleta->desconhecido_2d;
    if (atleta->trava_estado || uvria_tGame.times[time].jogadores[indice].desconhecido_6c[2] > 1) return false;
    if (!cabe_no_radar(atleta->posicao.x, atleta->posicao.y)) return false;
    return !uvria_tGame.penaltis || indice == (uvria_tGame.time_cobrador == time ? uvria_tGame.cobrador : 0);
}

UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
/* defeito da original: copia o time inteiro a cada atleta, só para olhar a cor, e destrói a cópia. */
static void marca_atleta(const uvria_CHudCompRadar_14 *este, const uvria_LugarRadar_14 *l, const uvria_CPlayer *atleta)
{
    float x, y;
    if (!aparece_no_radar(atleta)) return;
    no_radar(l, atleta->posicao.x, atleta->posicao.y, &x, &y);
    if (uvria_tGame.controle->atleta == atleta) quadrado(x, y, 5.0f, 0xff000000);
    int32_t lado = atleta->desconhecido_2c;
    uvria_CTeam time = uvria_tGame.times[lado];
    quadrado(x, y, 3.0f, este->cores[(lado != 0) ^ (uvria_tGame.lado != 0)]);
    uvria_CTeam_destroi(&time);
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
static void marca_bola(const uvria_LugarRadar_14 *l)
{
    float x, y;
    if (!cabe_no_radar(uvria_cBall.posicao.x, uvria_cBall.posicao.y)) return;
    no_radar(l, uvria_cBall.posicao.x, uvria_cBall.posicao.y, &x, &y);
    quadrado(x, y, 3.0f, uvria_tGame.quadros / 4 & 1 ? 0xffffffff : 0xff000000);
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
/* A câmera decide: as de trás do gol pedem o campo em pé, e as de lado, deitado.
 * Com a bola a caminho de alguém, a original sempre desenha em pé. */
static uvria_LugarRadar_14 escolhe_lugar(int32_t camera, float largura)
{
    uvria_LugarRadar_14 l;
    bool atras_do_gol = camera == 1 || camera == 3, com_destino = false;
    if (camera != 3) com_destino = uvria_tGame.controle->destino_passe >= 0;
    l.deitado = !atras_do_gol && !com_destino;
    l.invertido = uvria_tGame.lado_local != 0 && (camera == 3 || com_destino);
    if (l.deitado) {
        l.x = uvria_CContext_s_fViewportWidth * 0.5f;
        l.y = uvria_CContext_s_fViewportHeight - 30.0f - 22.0f;
    } else {
        l.x = uvria_CContext_s_fViewportWidth - 30.0f - 2.0f;
        l.y = largura * 0.5f;
    }
    return l;
}

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_Z11CAM_GetModei) extern int uvria_CAM_GetMode(int indice);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
/* _ZN13CHudCompRadar6RenderEv @00284448
 * guarda: o controle do jogador existe durante a partida.

 *        uvria_tGame.controle=! uvria_tGame.controle.destino_passe=-1,-1,-1,4 uvria_tGame.controle.atleta=&uvria_tGame.atletas uvria_tGame.lado_local=0,1 uvria_tGame.lado=0,1 uvria_tGame.times.jogadores=[11]
 *        uvria_tGame.atletas.trava_estado=0,0,0,1 uvria_tGame.atletas.desconhecido_2c=0,1 uvria_tGame.atletas.desconhecido_2d=0..10 uvria_tGame.times.jogadores.desconhecido_6c=0,0,1,2 uvria_tGame.penaltis=0,1
 *        uvria_tGame.time_cobrador=0,1 uvria_tGame.cobrador=0..10 uvria_tGame.atletas.posicao.x=-1300000,0,900000,1376256,1376257,1966080,1966081 uvria_tGame.atletas.posicao.y=-1300000,0,900000,1376256,1376257,1966080,1966081
 *        uvria_cBall.posicao.x=-1300000,0,900000,1376256,1376257,1966080,1966081 uvria_cBall.posicao.y=-1300000,0,900000,1376256,1376257,1966080,1966081 uvria_tGame.quadros=-9..9 */
void uvria_CHudCompRadar_Render(uvria_CHudCompRadar_14 *este)
{
    uvria_Imagem_2d campo;
    if (este->peca.estado != UVRIA_HUD_VISIVEL || uvria_tGame.especial) return;
    int32_t camera = (int32_t)uvria_MP_cMyProfile.opcoes.desconhecido_38;
    if (uvria_CAM_GetMode(uvria_XNET_iLinkNumber) == UVRIA_CAMERA_REPLAY) return;
    uvria_FETU_GetImage(&campo, "data/hud/HUD_Radar.png", false, -1, false, false);
    float largura = 60.0f / (float)campo.meia_altura * (float)campo.meia_largura;
    uvria_LugarRadar_14 lugar = escolhe_lugar(camera, largura);
    if (lugar.deitado) uvria_FTS2D_DrawTexScaleCol_imagem(&campo, lugar.x - largura * 0.5f, lugar.y - 30.0f, largura, 60.0f, 0x60ffffff);
    else uvria_FTS2D_DrawTexScaleColRot_imagem(&campo, lugar.x - largura * 0.5f, lugar.y - 30.0f, largura, 60.0f, 0x70ffffff, 1.57079637f, -999999.0f, -999999.0f);
    for (int32_t i = 0; i < UVRIA_ATLETAS; ++i) marca_atleta(este, &lugar, &uvria_tGame.atletas[i]);
    marca_bola(&lugar);
}
