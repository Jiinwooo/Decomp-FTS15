/* Leitura do controle a cada quadro: botões, toque, alavanca e corrida automática. */
#include "uvria_Partida_12.h"

typedef struct uvria_Cenas_12 uvria_Cenas_12;
typedef struct { void (*comeca)(uvria_Cenas_12 *, int, void *, void *); void (*processa)(uvria_Cenas_12 *); void (*termina)(uvria_Cenas_12 *); void (*desenha)(uvria_Cenas_12 *); bool (*ativa)(uvria_Cenas_12 *); } uvria_CenasVt_12;
struct uvria_Cenas_12 { const uvria_CenasVt_12 *vt; };
UVRIA_JOGO(_Z20XCTRL_GetAnalogueRoti) extern int uvria_XCTRL_GetAnalogueRot(int controle);
UVRIA_JOGO(_Z22XCTRL_GetAnaloguePoweri) extern int uvria_XCTRL_GetAnaloguePower(int controle);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z13ACT_PassToLobP8TPoint3DS0_ii) extern void uvria_ACT_PassToLob(uvria_TPoint3D *passo, uvria_TPoint3D *origem, int rot, int intensidade);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_ZN5CBall11UpdateFrameEv) extern void uvria_CBall_UpdateFrame(uvria_Bola_12 *este);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_Z17XCTRL_GetDeekTypei) extern int uvria_XCTRL_GetDeekType(int controle);
UVRIA_JOGO(_Z21XCTRL_GetGameTouchPosi) extern uvria_TPoint uvria_XCTRL_GetGameTouchPos(int controle);
UVRIA_JOGO(_Z19XCTRL_GetButtonDowni7EButton) extern bool uvria_XCTRL_GetButtonDown(int entrada, int botao);
UVRIA_JOGO(_Z20XCTRL_GetButtonPressi7EButton) extern bool uvria_XCTRL_GetButtonPress(int entrada, int botao);
UVRIA_JOGO(_Z12CAM_GetAnglei) extern int32_t uvria_CAM_GetAngle(int32_t);
UVRIA_JOGO(_Z22XCTRL_GetButtonReleasei7EButton) extern bool uvria_XCTRL_GetButtonRelease(int entrada, int botao);
UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_Cenas_12 *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];

/* Os botões do jogo na leitura crua. */
enum { UVRIA_TECLA_PASSE_12 = 0, UVRIA_TECLA_CHUTE_12 = 1, UVRIA_TECLA_LANCA_12 = 2, UVRIA_TECLA_TOQUE_12 = 3, UVRIA_TECLA_DRIBLE_12 = 4, UVRIA_TECLA_PAUSA_12 = 5, UVRIA_TECLA_PULA_12 = 7 };
enum { UVRIA_VIDA_BOTAO_12 = 0x3c, UVRIA_MEMORIA_BOTAO_12 = 0x78, UVRIA_CARGA_MAXIMA_12 = 0x1e };

static int uvria_absoluto(int v)
{
    return v < 0 ? -v : v;
}

static int uvria_giro_entre(int a, int b)
{
    return uvria_absoluto(((a + 0x2000 - b) & 0x3fff) - 0x2000);
}

static int uvria_distancia_plana(uvria_TPoint a, uvria_TPoint3D b)
{
    int dx = (a.x - b.x) / 256, dy = (a.y - b.y) / 256;
    return (int)__builtin_sqrt((float)(dx * dx + dy * dy)) * 256;
}

static bool uvria_eixo_solto(const uvria_Controle_12 *c)
{
    return (int16_t)c->eixo == -1;
}

/* Guarda no botão o rumo e a força do toque que acabou de acontecer. */
static void uvria_toque_no_botao(uvria_BotaoControle_12 *b, int origem)
{
    b->ativo = UVRIA_VIDA_BOTAO_12;
    b->angulo = (int16_t)uvria_XCTRL_GetAnalogueRot(origem);
    b->tipo = (uint8_t)(uvria_XCTRL_GetAnaloguePower(origem) / 16);
}

/* Deslizar para cima: transforma em lançamento o passe que já saiu, o que está para sair ou o chute pedido. */
static void uvria_pede_lancamento(uvria_Controle_12 *c)
{
    uvria_Atleta_12 *j = uvria_tGame.pressao[c->lado];
    uvria_BotaoControle_12 *lanca = &c->botoes[2];
    int forca = uvria_XCTRL_GetAnaloguePower(c->origem) / 16, rot = uvria_XCTRL_GetAnalogueRot(c->origem);
    if (uvria_tGame.lado == c->lado && uvria_tGame.tipo_toque <= 7 && uvria_tGame.tipo_toque != 0 && uvria_tGame.posse <= 4) {
        uvria_ACT_PassToLob(&uvria_cBall.velocidade, &uvria_cBall.giro, rot, forca);
        for (int n = uvria_tGame.posse; n != 0; n--) uvria_CBall_UpdateFrame(&uvria_cBall);
        uvria_tGame.modo_reinicio = 6;
        uvria_tGame.indice_reinicio = c->lado;
    } else if (j->acao.tipo == 2) {
        j->acao.tipo = 3;
        uvria_ACT_PassToLob(&j->acao.vel, &j->acao.giro, rot, forca);
        j->acao.receptor = 0xff;
        c->alvo = 0xff;
    } else if (c->botoes[1].ativo) {
        c->botoes[1].ativo = 0;
        lanca->ativo = UVRIA_VIDA_BOTAO_12;
        lanca->angulo = (int16_t)rot;
        lanca->tipo = (uint8_t)forca;
    } else if (c->direcoes[3] != 0) {
        lanca->ativo = UVRIA_VIDA_BOTAO_12;
        c->direcoes[3] = 0;
    }
}

/* Com o dedo na tela, o atleta corre para o ponto tocado até chegar. */
static void uvria_corre_ao_toque(uvria_Controle_12 *c)
{
    uvria_Atleta_12 *j = c->jogador;
    int longe = uvria_distancia_plana(c->toque, j->posicao);
    if (longe > 0x20000 || (!j->posse && longe > 0x8000)) c->eixo = (int16_t)uvria_CPlayer_GetRotPoint(j, c->toque);
    else c->espera_troca = 0;
}

static void uvria_le_drible(uvria_Controle_12 *c)
{
    c->acao = UVRIA_VIDA_BOTAO_12;
    c->tipo_drible = uvria_XCTRL_GetDeekType(c->origem);
}

/* Modo de toque: gestos na tela. */
static void uvria_le_toque(uvria_Controle_12 *c)
{
    int origem = c->origem;
    uvria_TPoint dedo;
    c->pedido = 0;
    for (int i = 0; i < 3; i++)
        if (c->botoes[i].ativo) c->botoes[i].ativo--;
    dedo = uvria_XCTRL_GetGameTouchPos(origem);
    if (uvria_XCTRL_GetButtonDown(origem, UVRIA_TECLA_TOQUE_12)) {
        c->espera_troca = 1;
        c->toque.x = dedo.x * 256;
        c->toque.y = dedo.y * 256;
    }
    if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_TOQUE_12)) c->pedido = 1;
    if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_LANCA_12)) uvria_pede_lancamento(c);
    else if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_CHUTE_12)) uvria_toque_no_botao(&c->botoes[1], origem);
    else if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_PASSE_12)) {
        uvria_toque_no_botao(&c->botoes[0], origem);
        c->bloqueio = 1;
    }
    if (c->espera_troca != 0) uvria_corre_ao_toque(c);
    c->largou = 0;
    if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_DRIBLE_12)) {
        uvria_le_drible(c);
        c->largou = 1;
    }
    if (c->botoes[0].ativo == UVRIA_VIDA_BOTAO_12) c->direcoes[1] = UVRIA_MEMORIA_BOTAO_12;
    if (c->botoes[1].ativo == UVRIA_VIDA_BOTAO_12) c->direcoes[3] = 0x16;
    if (c->botoes[2].ativo == UVRIA_VIDA_BOTAO_12) {
        c->direcoes[2] = UVRIA_MEMORIA_BOTAO_12;
        c->direcoes[0] = 0;
        c->direcoes[3] = 0;
    } else if (c->direcoes[3] != 0 && --c->direcoes[3] == 0) c->direcoes[0] = UVRIA_MEMORIA_BOTAO_12;
}

/* A alavanca, girada pela câmera para o rumo no campo. */
static void uvria_le_alavanca(uvria_Controle_12 *c)
{
    int camera;
    c->rot_na_tela = (int16_t)uvria_XCTRL_GetAnalogueRot(c->origem);
    c->rot_alavanca = c->rot_na_tela;
    c->eixo = c->rot_na_tela;
    c->forca_na_tela = uvria_XCTRL_GetAnaloguePower(c->origem);
    c->forca = c->forca_na_tela;
    camera = uvria_CAM_GetAngle(c->origem) + 0x1000;
    if (c->rot_na_tela != -1) c->rot_na_tela = (int16_t)((camera + c->rot_na_tela) & 0x3fff);
    if (!uvria_eixo_solto(c)) c->eixo = (camera + c->eixo) & 0x3fff;
}

/* Modo de botões: alavanca e três botões na tela, ou controle físico. */
static void uvria_le_botoes(uvria_Controle_12 *c)
{
    int origem = c->origem;
    bool soltou;
    uvria_le_alavanca(c);
    for (int i = 0; i < 3; i++) {
        c->botoes[i].apertou = uvria_XCTRL_GetButtonPress(origem, i);
        c->botoes[i].valor = uvria_XCTRL_GetButtonDown(origem, i);
    }
    soltou = uvria_XCTRL_GetButtonRelease(origem, UVRIA_TECLA_LANCA_12);
    c->apertados = (uint8_t)(c->botoes[0].valor | c->botoes[1].valor << 1 | c->botoes[2].valor << 2);
    if (c->botoes[2].valor) {
        if (c->sem_ataque <= 0x2c) c->sem_ataque++;
    } else if (c->sem_ataque) c->sem_ataque--;
    c->bloqueio = c->botoes[0].apertou;
    c->defesa = c->botoes[1].valor;
    c->pedido = soltou && c->botoes[2].tipo < 0xc && c->sem_ataque < 0xf;
    c->largou = 0;
    if (c->apertados == 0) {
        if (uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_DRIBLE_12)) uvria_le_drible(c);
        c->largou = uvria_XCTRL_GetButtonPress(origem, UVRIA_TECLA_DRIBLE_12);
    }
    if (c->botoes[0].apertou) c->direcoes[1] = UVRIA_MEMORIA_BOTAO_12;
    if (c->botoes[1].apertou) c->direcoes[0] = UVRIA_MEMORIA_BOTAO_12;
    if (c->botoes[2].apertou) c->direcoes[2] = UVRIA_MEMORIA_BOTAO_12;
}

static void uvria_solta_botao(uvria_BotaoControle_12 *b)
{
    b->valor = 0;
    b->tipo = 0;
    b->apertou = 0;
    b->ativo = 0;
}

/* Pular cena ou replay, ou avançar a mensagem do tutorial. */
static void uvria_le_pular(uvria_Controle_12 *c)
{
    c->avanca = 0;
    if (uvria_XCTRL_GetButtonRelease(c->origem, UVRIA_TECLA_PULA_12)) {
        if (!c->pode_pular && (uint32_t)uvria_G_iTutorialMessageMode - 1 > 0xf) return;
        c->avanca = 1;
        c->pode_pular = 0;
        for (int i = 0; i < 4; i++) uvria_solta_botao(&uvria_tGame.controles[uvria_XNET_iLinkNumber].botoes[i]);
    } else if (uvria_XCTRL_GetButtonPress(c->origem, UVRIA_TECLA_PULA_12)) {
        uvria_Cenas_12 *cenas = uvria_CNISInterface_GetInstance();
        c->pode_pular = cenas->vt->ativa(cenas) || uvria_CReplay_Playing();
    }
}

/* Enquanto o botão está apertado a força cresce; ao soltar, ou no máximo, o pedido fica valendo por 60 quadros. */
static void uvria_carrega_botao(uvria_BotaoControle_12 *b, int rot)
{
    int resto = 0;
    if (b->ativo) {
        resto = --b->ativo;
        b->angulo = (int16_t)rot;
        if (resto == 0) b->tipo = 0;
    }
    if (b->valor) {
        if (b->apertou) {
            b->tipo = 1;
            return;
        }
        if (b->tipo == 0 || ++b->tipo < UVRIA_CARGA_MAXIMA_12) return;
        b->tipo = UVRIA_CARGA_MAXIMA_12;
    } else if (resto != 0 || b->tipo == 0) return;
    b->ativo = UVRIA_VIDA_BOTAO_12;
    b->angulo = (int16_t)rot;
}

/* Só um botão por vez: o primeiro apertado apaga os outros. */
static void uvria_um_botao_por_vez(uvria_Controle_12 *c)
{
    for (int i = 0; i < 4; i++)
        if (c->botoes[i].valor) {
            for (int k = 0; k < 4; k++)
                if (k != i) uvria_solta_botao(&c->botoes[k]);
            return;
        }
}

/* A carga que a barra mostra: a do botão mais forte ou, sem nenhum, a que vai sumindo. */
static void uvria_calcula_carga(uvria_Controle_12 *c)
{
    static const uint8_t ordem[3] = { 0, 2, 1 };
    int carga = 0;
    for (int i = 0; i < 4; i++)
        if (c->botoes[i].tipo > carga) carga = c->botoes[i].tipo;
    if (carga == 0)
        for (int i = 0; i < 3; i++) {
            int resto = uvria_XMATH_InterpolateClamp(c->direcoes[ordem[i]], 0, UVRIA_MEMORIA_BOTAO_12, 0, UVRIA_CARGA_MAXIMA_12);
            if (resto >= (uint8_t)carga) carga = resto;
        }
    c->carga = (uint8_t)carga;
}

/* Conta há quantos quadros o atleta corre firme no mesmo rumo. */
static void uvria_conta_rumo_firme(uvria_Controle_12 *c)
{
    const uvria_Atleta_12 *j = c->jogador;
    bool correndo = j != NULL && !uvria_eixo_solto(c) && (uint32_t)j->estado <= 5 && (0x32 >> j->estado & 1)
        && j->urgencia_destino >= j->energia * 2048 / 37500;
    if (!correndo) {
        c->quadros_firme = 0;
        return;
    }
    if (c->quadros_firme == 0) c->rot_firme = j->rot;
    c->quadros_firme++;
    if (uvria_giro_entre(c->rot_firme, j->rot) <= 0x400) c->rot_firme = j->rot;
    else c->quadros_firme = 0;
}

/* Com a bola: corre se ninguém fecha o caminho ou se já está de frente para o gol. */
static bool uvria_quer_correr_com_bola(const uvria_Controle_12 *c, const uvria_Atleta_12 *rival, int sentido)
{
    bool corre = false;
    if (rival->espera_giro <= 0x3b)
        corre = uvria_giro_entre(c->eixo, uvria_CPlayer_GetRotPoint(c->jogador, (uvria_TPoint){ rival->posicao.x, rival->posicao.y })) > 0x800;
    if (uvria_cBall.posicao.y * sentido > 0x6e000 && uvria_giro_entre(c->eixo, (1 - c->lado) * 0x2000) < 0x800) corre = true;
    return corre;
}

/* O adversário tem a bola: corre se ficou para trás na volta ao próprio gol. */
static bool uvria_quer_voltar(const uvria_Controle_12 *c, const uvria_Atleta_12 *rival, int sentido)
{
    const uvria_Atleta_12 *j = c->jogador;
    uvria_TPoint gol = uvria_G_vGoalPos[c->lado];
    if (uvria_distancia_plana(gol, j->posicao) > uvria_distancia_plana(gol, rival->posicao) - 0x10000) return true;
    if (uvria_absoluto(gol.y - j->posicao.y) > uvria_absoluto(gol.y - rival->posicao.y) - 0x10000) return true;
    return uvria_cBall.posicao.y * sentido < 0 && j->tempo_bola > 0x50000;
}

/* Corrida automática: segue no mesmo rumo há meio segundo e vale a pena correr. */
static void uvria_decide_corrida(uvria_Controle_12 *c)
{
    const uvria_Atleta_12 *j = c->jogador, *rival = uvria_tGame.marcador[1 - c->lado];
    bool corria = c->contato != 0, corre;
    int sentido = 1 - 2 * c->lado;
    c->contato = 0;
    if (uvria_tGame.modo != 1 || c->quadros_firme < 0x1e || rival == NULL) return;
    if (j->posse) corre = uvria_quer_correr_com_bola(c, rival, sentido);
    else if (rival->posse) corre = uvria_quer_voltar(c, rival, sentido);
    else corre = (j->espera_giro < 0x140 && j->espera_giro > rival->espera_giro - 0x2d)
        || uvria_cBall.posicao.y * sentido > uvria_tGame.linha_corrida[1 - c->lado] * sentido - 0x28000;
    if (!corre && !corria && (rival->posse || c->quadros_firme <= 0x5a)) return;
    if (j->reserva_sprint != 0 && (corria || j->reserva_sprint > 0x87)) c->contato = 1;
}

/* _Z23CTRL_ControllerGetInputP11TController @002be5ec : guarda: sem marcador do outro time não decide a corrida automática
*/
void uvria_CTRL_ControllerGetInput(uvria_Controle_12 *c)
{
    c->eixo = -1;
    c->rot_alavanca = -1;
    c->forca = 0;
    for (int i = 0; i < 3; i++)
        if (c->direcoes[i] != 0) c->direcoes[i]--;
    if (!uvria_CReplay_Playing() && !c->pausa) {
        c->pausa = uvria_XCTRL_GetButtonRelease(c->origem, UVRIA_TECLA_PAUSA_12);
        if (c->pausa) return;
    }
    if (c->opcoes[0] == 1) uvria_le_toque(c);
    else uvria_le_botoes(c);
    uvria_le_pular(c);
    if (uvria_CReplay_Playing()) return;
    if (c->acao) c->acao--;
    if (c->opcoes[0] == 0)
        for (int i = 0; i < 4; i++) uvria_carrega_botao(&c->botoes[i], (int16_t)c->eixo);
    uvria_um_botao_por_vez(c);
    uvria_calcula_carga(c);
    uvria_conta_rumo_firme(c);
    uvria_decide_corrida(c);
}
