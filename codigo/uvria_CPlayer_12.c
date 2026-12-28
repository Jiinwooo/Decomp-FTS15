/* Atleta: começo do chute e desarme que segue em pé. */
#include "uvria_Partida_12.h"

typedef struct { int32_t desconhecido_0, b, a, rot; uvria_TPoint3D destino, velocidade; } uvria_AjusteAcao_12;
extern float sinf(float), cosf(float);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_Trajetoria_12 *este, uvria_TPoint *ponto, int tempo);
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Anim_12 *uvria_CPlayer_GetAnimData(uvria_Atleta_12 *j);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer15CheckBlockedOffEPS_6TPoint) extern bool uvria_CPlayer_CheckBlockedOff(uvria_Atleta_12 *este, uvria_Atleta_12 *outro, uvria_TPoint ponto);
UVRIA_JOGO(_Z24GM_GetRotPowerTrajectory8TPoint3DPiS0_S0_) extern void uvria_GM_GetRotPowerTrajectory(uvria_TPoint3D v, int *rotacao, int *potencia, int *trajetoria);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_Z27GPA_KickSetupSelectionFlagsP7CPlayeriii) extern unsigned uvria_GPA_KickSetupSelectionFlags(uvria_Atleta_12 *este, int t, int reservado, int tipo);
UVRIA_JOGO(_ZN7CPlayer22SetAnimFromStateActionEiiiiiiP12TActionSetupii) extern int uvria_CPlayer_SetAnimFromStateAction(uvria_Atleta_12 *este, int rot, int velocidade, int modo, int inicio, int flags, int passo, uvria_AjusteAcao_12 *setup, int janelas, int limite);
UVRIA_JOGO(_Z27ACT_KickApplyErrorWrongFootP7CPlayer) extern void uvria_ACT_KickApplyErrorWrongFoot(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_Bola_12 *este, int x, int y, int z);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_ZN5CBall9SetVelRelEiii) extern void uvria_CBall_SetVelRel(uvria_Bola_12 *este, int x, int y, int z);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time, int numero, bool ativo, int tipo, const char *acao);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z16LOG_FoulEvaluateRbP7CPlayerS1_) extern void uvria_LOG_FoulEvaluate(bool *resultado, uvria_Atleta_12 *j, uvria_Atleta_12 *v);
UVRIA_JOGO(_ZN7CPlayer4FellE8TPoint3DS0_b) extern bool uvria_CPlayer_Fell_pontos(uvria_Atleta_12 *jogador, uvria_TPoint3D ate, uvria_TPoint3D de, bool grave);
UVRIA_JOGO(_ZN7CPlayer4TripEii) extern int uvria_CPlayer_Trip(uvria_Atleta_12 *este, int tipo, int rot);
UVRIA_JOGO(_Z16ACT_GetImpactRotP7CPlayerS0_) extern int uvria_ACT_GetImpactRot(uvria_Atleta_12 *a, uvria_Atleta_12 *b);
UVRIA_JOGO(_ZN7CPlayer28ActionCheckIsStillValidRangeEiii) extern int uvria_CPlayer_ActionCheckIsStillValidRange(uvria_Atleta_12 *este, int limite, int altura, int distancia);
UVRIA_JOGO(_Z31COL_DetectPlayerOnPlayerContactP7CPlayerS0_iiib) extern int uvria_COL_DetectPlayerOnPlayerContact(uvria_Atleta_12 *jogador, uvria_Atleta_12 *adversario, int indice, int oponente, int lado, bool opcao);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito, bool prolonga);
UVRIA_JOGO(_Z17GL_ClearDribblersv) extern void uvria_GL_ClearDribblers(void);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_Trajetoria_12 *este, uvria_TPoint3D *saida, int tempo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);

enum { UVRIA_CHUTANDO_12 = 0xd, UVRIA_SOM_QUEDA_12 = 0x22 };

static int uvria_quadrado_entre(uvria_TPoint a, uvria_TPoint3D b)
{
    const int dx = (a.x - b.x) / 1024, dy = (a.y - b.y) / 1024;
    return dx * dx + dy * dy;
}

/* Um adversário mais perto da bola que o próprio atleta fecha o caminho do pé. */
static bool uvria_chute_fechado(uvria_Atleta_12 *j)
{
    const int tempo = uvria_CPlayer_GetActionTime(j) - 2;
    uvria_TPoint contato;
    uvria_CBallProj_GetTimePos(&uvria_cBallProj, &contato, tempo < 0 ? 0 : tempo);
    if (uvria_CPlayer_GetAnimData(j)->altura * j->escala >= 0x10000)
        return false;
    const int minha = uvria_quadrado_entre(contato, j->posicao);
    for (int i = 0; i < 11; i++) {
        uvria_Atleta_12 *outro = uvria_tGame.jogadores[1 - j->time][i];
        if (uvria_quadrado_entre(contato, outro->posicao) <= minha && uvria_CPlayer_CheckBlockedOff(j, outro, contato))
            return true;
    }
    return false;
}

/* _ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii @002ffcd8
 * Começa um chute ou passe: escolhe a animação pela direção e força pedidas e desiste, voltando ao que era, se alguém fechar o pé.
 * O trecho morto copia o atleta sobre ele mesmo.
*/
int uvria_CPlayer_NewPlayerStateXFKick(uvria_Atleta_12 *este, uvria_TPoint3D ponto, int angulo, int tipo, uvria_AjusteAcao_12 *ajuste, int lado, int outro)
{
    (void)ponto;
    const uvria_Atleta_12 antes = *este;
    if (este->expulso)
        return 0;
    int rot, forca, trajetoria;
    uvria_GM_GetRotPowerTrajectory(este->acao.vel, &rot, &forca, &trajetoria);
    este->acao.rot_controle = (int16_t)rot;
    forca = uvria_XMATH_InterpolateClamp(forca, 0xfa5, 0x547b, 0, 0x10);
    if (lado == -1)
        lado = (int)uvria_GPA_KickSetupSelectionFlags(este, angulo, tipo, forca);
    este->estado = UVRIA_CHUTANDO_12;
    const int comecou = uvria_CPlayer_SetAnimFromStateAction(este, rot, trajetoria, forca, angulo, lado, 0x400, ajuste, 0xf, outro);
    if (comecou == -1 || !comecou) {
        este->estado = antes.estado;
        if (comecou)
            este->novo_quadro = 1;
        return 0;
    }
    if (uvria_chute_fechado(este)) {
        *este = antes;
        return 0;
    }
    uvria_ACT_KickApplyErrorWrongFoot(este);
    return 1;
}

/* É dele a bola agora, ou foi ele o último a cair disputando. */
static bool uvria_esta_no_lance(const uvria_Atleta_12 *j)
{
    if (uvria_tGame.lado == j->time && uvria_tGame.numero == j->numero)
        return true;
    return uvria_tGame.caido_lado == j->time && uvria_tGame.caido_numero == j->numero;
}

static void uvria_leva_a_bola(uvria_Atleta_12 *j)
{
    if ((int8_t)j->acao.bloqueada <= 2) {
        uvria_CBall_SetVel(&uvria_cBall, j->acao.vel.x, j->acao.vel.y, j->acao.vel.z);
        return;
    }
    const int rapidez = uvria_XMATH_Clamp(uvria_cBall.rapidez_plana, 0x537, 0x14dc);
    const float raio = (float)(j->acao.rot_controle * 2) * 3.14159274f * 6.10351562e-05f;
    const int seno = (int)((double)sinf(raio) * 16384.0), cosseno = (int)((double)cosf(raio) * 16384.0);
    uvria_CBall_SetVelRel(&uvria_cBall, seno / 16 * rapidez / 1024, -(cosseno / 16) * rapidez / 1024, 0);
}

/* O pé chegou: a bola e a posse passam para quem desarmou. */
static void uvria_toma_a_bola(uvria_Atleta_12 *j, uvria_Atleta_12 *vitima)
{
    uvria_leva_a_bola(j);
    uvria_GL_SetTouch(j->time, j->numero, true, 0xb, "Con tackle");
    uvria_tGame.comentario = 0;
    if (uvria_tGame.tempo_toque >= 31)
        uvria_tGame.tempo_toque = 0;
    uvria_tGame.caido_lado = (int8_t)j->time;
    uvria_tGame.caido_numero = (int8_t)j->numero;
    uvria_tGame.lado = j->time;
    uvria_tGame.numero = j->numero;
    if (vitima->posse)
        vitima->posse = 0;
    j->posse = 1;
    j->acao.tipo = 0;
    j->acao.bloqueada = 0;
}

static void uvria_julga_falta(uvria_Atleta_12 *j, uvria_Atleta_12 *vitima, int sentido)
{
    const int sorte = uvria_XSYS_Random(100);
    const bool na_area = vitima->posicao.y * sentido > 0x128000 && !uvria_XSYS_Random(5);
    bool marcada;
    if (sorte < 30 || na_area)
        uvria_LOG_FoulEvaluate(&marcada, j, vitima);
}

/* Quem vinha correndo muito, ou perto do gol por azar, cai; os outros só tropeçam. */
static bool uvria_derruba(uvria_Atleta_12 *j, uvria_Atleta_12 *vitima, int sentido, bool na_bola)
{
    const uvria_TPoint3D v = vitima->velocidade;
    const bool correndo = (vitima->estado & ~1) == 4 && (int)__builtin_sqrt((float)(v.x * v.x + v.y * v.y + v.z * v.z)) >= 0xfa6;
    if (correndo || (!uvria_XSYS_Random(3) && vitima->posicao.y * sentido > 0x118000))
        return uvria_CPlayer_Fell_pontos(vitima, uvria_tGame.ponto_anterior, uvria_tGame.ponto_atual, false) == 1;
    const int forca = na_bola || vitima->atributos[2] < j->atributos[2] ? 10 : 0;
    return uvria_CPlayer_Trip(vitima, forca, uvria_ACT_GetImpactRot(vitima, j)) == 1;
}

/* _ZN7CPlayer30UpdateActionConservativeTackleEi @002f7530
 * Desarme em pé, quadro a quadro: toma a bola, resolve o choque com o dono dela e acompanha o ponto de contato.
*/
void uvria_CPlayer_UpdateActionConservativeTackle(uvria_Atleta_12 *este, int tempo)
{
    (void)tempo;
    if (uvria_tGame.modo != 1)
        return;
    const bool no_lance = uvria_esta_no_lance(este);
    const int sentido = 1 - 2 * este->time;
    uvria_Atleta_12 *vitima = uvria_tGame.grupos[1 - este->time].lista[0]->jogador;
    const int numero_da_vitima = vitima->numero;
    if (!este->acao.bloqueada && uvria_CPlayer_ActionCheckIsStillValidRange(este, 0x100, 0x2000, 0x10) == 1) {
        este->proxima_acao = 10;
        este->muda_acao = 1;
    }
    if (este->proxima_acao != -1 || (uvria_tGame.posse <= 1 && no_lance))
        uvria_toma_a_bola(este, vitima);
    const bool na_bola = uvria_esta_no_lance(este);
    if (uvria_tGame.modo == 1 && vitima->estado != 7 && vitima->estado != 0xb &&
        uvria_COL_DetectPlayerOnPlayerContact(este, vitima, este->numero, numero_da_vitima, este->time, na_bola) != -1) {
        if (!na_bola)
            uvria_julga_falta(este, vitima, sentido);
        if (uvria_derruba(este, vitima, sentido, na_bola))
            uvria_SNDGAME_PlaySFX(UVRIA_SOM_QUEDA_12, false);
        uvria_GL_ClearDribblers();
    }
    uvria_TPoint3D bola;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj, &bola, (int8_t)este->acao.bloqueada);
    if (uvria_XMATH_Distance((const uvria_TPoint *)&bola, (const uvria_TPoint *)&este->acao.ponto_defesa) > 0x8000)
        return;
    este->acao.alvo.x += bola.x - este->acao.ponto_defesa.x;
    este->acao.alvo.y += bola.y - este->acao.ponto_defesa.y;
    este->acao.ponto_defesa.x = bola.x;
    este->acao.ponto_defesa.y = bola.y;
}

/* ---- Movimento do quadro: gira, anda de lado, corre ou para ---- */
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem, int rot, int distancia);
UVRIA_JOGO(_ZN12CAnimManager8GetStateEi) extern int uvria_CAnimManager_GetState(int animacao);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer19SetAnimFromStateGenEiii) extern void uvria_CPlayer_SetAnimFromStateGen(uvria_Atleta_12 *este, int rot, int tipo, int mascara);
UVRIA_JOGO(_ZN7CPlayer20SetAnimFromStateLocoEiii) extern void uvria_CPlayer_SetAnimFromStateLoco(uvria_Atleta_12 *este, int tipo, int rot, int mascara);
UVRIA_JOGO(_ZN7CPlayer4TurnEib) extern bool uvria_CPlayer_Turn(uvria_Atleta_12 *este, int angulo, bool forca);

enum { UVRIA_PARADO_12 = 0, UVRIA_DE_LADO_12 = 3, UVRIA_CORRENDO_12 = 4 };
enum { UVRIA_ROT_NENHUM_12 = -1, UVRIA_ROT_AO_PONTO_12 = -2 };       /* valores especiais de rot_destino (-3 também vai ao ponto) */

static int volta(int angulo) { return ((angulo + 0x2000) & 0x3fff) - 0x2000; }        /* -0x2000..0x1fff */
static int abertura(int angulo) { const int v = volta(angulo); return v < 0 ? -v : v; }

/* Meio ciclo adiante quando a animação começa com o pé trocado. */
static int quadro_no_pe(const uvria_Anim_12 *anim, int quadro) { return anim->marcas & 0x800 ? (uint16_t)(quadro + 0x8000) : quadro; }

/* As marcas que a animação nova precisa ter para continuar o passo desta. */
static int mascara_do_passo(const uvria_Anim_12 *anim)
{
    return (anim->marcas & 0x100 ? 0x1000000 : 0x100) | (anim->marcas & 8 ? 0x80000 : 8) | (anim->marcas & 0x80 ? 0x800000 : 0x80);
}

static void para_e_encara(uvria_Atleta_12 *este)
{
    if (este->estado == 3 || este->estado == 4) {
        este->estado = UVRIA_PARADO_12;
        uvria_CPlayer_SetAnimFromStateLoco(este, -1, -1, 0);
    }
    const int giro = volta(este->face - (uint16_t)este->rot);
    if (abertura(giro) > 0x400) uvria_CPlayer_Turn(este, giro, false);
}

static void corre_com_a_bola(uvria_Atleta_12 *este)
{
    if ((unsigned)este->estado > 3 || este->estado == 1 || este->expulso) return;
    if ((este->estado | 2) == 2 && este->mistura >= 0x1000 && uvria_CAnimManager_GetState(este->mistura_animacao) == UVRIA_CORRENDO_12) {
        uvria_CPlayer_ClearBlend(este);
        este->animacao = este->mistura_animacao;
        este->quadro = este->mistura_quadro;
    }
    este->estado = UVRIA_CORRENDO_12;
    uvria_CPlayer_SetAnimFromStateLoco(este, 0x28, -1, 0);
}

/* Chegou perto do destino: encosta nele e para, ou só freia se ainda vem rápido. */
static void chega_ao_destino(uvria_Atleta_12 *este, int olhar)
{
    const uvria_TPoint3D v = este->velocidade;
    if ((int)__builtin_sqrt((float)(v.x * v.x + v.y * v.y + v.z * v.z)) >= 0x600) {
        este->rot_destino = (int16_t)este->rot;
        return;
    }
    este->posicao.x = (este->posicao.x * 15 + este->destino.x) / 16;
    este->posicao.y = (este->posicao.y * 15 + este->destino.y) / 16;
    este->rot_destino = UVRIA_ROT_NENHUM_12;
    if (este->estado == UVRIA_CORRENDO_12) {
        este->estado = UVRIA_PARADO_12;
        uvria_CPlayer_SetAnimFromStateLoco(este, -1, -1, 0);
    } else if (este->estado == UVRIA_DE_LADO_12) {
        const int mascara = mascara_do_passo(uvria_CPlayer_GetAnimData(este));
        este->estado = UVRIA_PARADO_12;
        uvria_CPlayer_SetAnimFromStateLoco(este, -1, -1, mascara);
    }
    const int giro = volta(olhar - este->rot);
    if (abertura(giro) >= 0xd56) uvria_CPlayer_Turn(este, giro, false);
}

static bool estado_de_corrida(int estado) { return estado == 1 || estado == 4 || estado == 5; }

/* Pode andar de lado, sem tirar o olho do jogo? */
static bool pode_ir_de_lado(const uvria_Atleta_12 *este, int distancia, bool *goleiro)
{
    if (este->urgencia < 1 || este->estado > 4) return false;
    *goleiro = este->numero == 0;
    if (este->estado == 4 && (!*goleiro || este->tempo_bola <= 0x10000)) return false;
    if (*goleiro && este->estado == 0 && este->queda == 3) return false;
    if (distancia < 0x1000) return true;
    if (distancia >> 12 > 8) return false;
    if (este->estado_ia != 0x66 && este->estado_ia != 0x64 && !uvria_tGame.selecao) return false;
    return este->urgencia <= 0x800 && uvria_tGame.lado != este->time && uvria_tGame.modo == 1;
}

enum { UVRIA_LADO_CURTO_12 = 8, UVRIA_LADO_12 = 0x10, UVRIA_LADO_COBRANCA_12 = 0x18 };

static int tipo_de_lado(const uvria_Atleta_12 *este, bool goleiro)
{
    if (este->numero == uvria_tGame.numero && (uvria_tGame.modo == 2 || uvria_tGame.modo == 4 || uvria_tGame.modo == 7)) return UVRIA_LADO_COBRANCA_12;
    if ((este->estado == 0 && este->queda == 0) || este->time > 1 || uvria_tGame.modo != 1) return UVRIA_LADO_12;
    if (goleiro && (este->estado_ia == 0x66 || uvria_tGame.selecao)) return UVRIA_LADO_CURTO_12;
    return este->tempo_bola < (goleiro ? 0x60000u : 0x50000u) ? UVRIA_LADO_CURTO_12 : UVRIA_LADO_12;
}

static void anda_de_lado(uvria_Atleta_12 *este, int desvio, bool goleiro)
{
    const int face = este->face, tipo = tipo_de_lado(este, goleiro);
    if (este->estado == UVRIA_DE_LADO_12) {
        const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(este);
        if (abertura(desvio - anim->rot_corrida) > 0xc00 || este->queda != tipo) {
            const int quadro = quadro_no_pe(anim, este->quadro);
            uvria_CPlayer_SetAnimFromStateGen(este, (este->rot + desvio) & 0x3fff, tipo, 0);
            este->quadro = quadro_no_pe(uvria_CPlayer_GetAnimData(este), quadro);
        }
    } else if (este->estado == 0 || este->estado == UVRIA_CORRENDO_12) {
        este->estado = UVRIA_DE_LADO_12;
        este->rot_destino = (int16_t)face;
        const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(este);
        uvria_CPlayer_SetAnimFromStateGen(este, (este->rot + desvio) & 0x3fff, tipo, tipo == UVRIA_LADO_COBRANCA_12 ? mascara_do_passo(anim) : 0);
    }
    uvria_CPlayer_GetAnimData(este);
    este->rot_destino = (int16_t)face;
}

/* Troca a corrida pela do novo desvio, sem quebrar o passo quando a animação continua a mesma. */
static int troca_corrida(uvria_Atleta_12 *este, int desvio, int quadro, int animacao_antes, int quadro_antes)
{
    este->estado = UVRIA_CORRENDO_12;
    uvria_CPlayer_SetAnimFromStateLoco(este, 0x28, desvio, 0x180);
    const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(este);
    if (este->animacao == animacao_antes) este->quadro = quadro_antes;
    else if (este->animacao != este->mistura_animacao) este->quadro = quadro_no_pe(anim, quadro);
    if (este->animacao == este->mistura_animacao) {
        uvria_CPlayer_ClearBlend(este);
        este->quadro = este->mistura_quadro;
    }
    return anim->rot_corrida;
}

static bool dispara(const uvria_Atleta_12 *este)
{
    return estado_de_corrida(este->estado) && este->urgencia > 0x800 && este->urgencia_destino > 0x800;
}

static void corre(uvria_Atleta_12 *este, int direcao, int olhar, int animacao_antes, int quadro_antes)
{
    if (!dispara(este)) {
        const int giro = volta(olhar - este->rot);
        if (abertura(giro) > 0x800 && abertura(giro) < 0x1800) olhar = (este->rot + (giro <= 0 ? 0x3800 : 0x800)) & 0x3fff;
    }
    int quadro = 0, da_animacao = 0;
    bool troca = true, segue_reto = false;
    if (este->estado == UVRIA_CORRENDO_12) {
        const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(este);
        quadro = quadro_no_pe(anim, este->quadro);
        da_animacao = anim->rot_corrida;
        if (dispara(este)) {
            olhar = direcao;
            troca = da_animacao != 0;
            segue_reto = !troca;
        } else {
            troca = abertura(direcao - olhar - da_animacao) > 0x600;
        }
    }
    if (troca) da_animacao = troca_corrida(este, volta(direcao - olhar), quadro, animacao_antes, quadro_antes);
    if (!segue_reto) direcao = (direcao - da_animacao) & 0x3fff;
    este->rot_destino = (int16_t)direcao;
    const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(este);
    if (este->mistura != 0 && este->mistura != 0x2000) return;
    const int giro = volta(direcao - este->rot);
    if (abertura(giro) < 0xd56 || abertura(giro + anim->rot_corrida) < 0xd56) return;
    este->rot_destino = (int16_t)direcao;
    uvria_CPlayer_Turn(este, giro, false);
}

/* Quem corre para um lado e quer ir para outro perde pressa na curva. */
static void freia_na_curva(uvria_Atleta_12 *este, int direcao)
{
    if (este->estado != UVRIA_CORRENDO_12) return;
    const int curva = abertura(uvria_XMATH_ArcTan(-este->velocidade.y, este->velocidade.x) - direcao);
    if (este->velocidade.x * este->velocidade.x + este->velocidade.y * este->velocidade.y > 0x100000 && curva > 0x800)
        este->urgencia = (int16_t)(este->urgencia * (0x4000 - curva) / 0x4000);
}

/* Para onde olhar indo nessa direção: no máximo 30 graus longe da face, e de costas se ela fica atrás. */
static int olhar_do_movimento(int direcao, int face)
{
    if (abertura(face - direcao) >= 0x1556) direcao += 0x2000;
    const int diferenca = volta(direcao - face);
    if (diferenca >= 0x556) return face + 0x555;
    return diferenca < -0x555 ? face - 0x555 : direcao;
}

/* _ZN7CPlayer14UpdateMovementEv @002fdc8c
 * Trecho morto 0x2fdd14..0x2fdd18: o mesmo rot_destino teria de estar e não estar entre os dois valores que mandam ao ponto.
*/
void uvria_CPlayer_UpdateMovement(uvria_Atleta_12 *este)
{
    const int animacao_antes = este->animacao, quadro_antes = este->quadro;
    const bool ao_ponto = este->rot_destino == UVRIA_ROT_AO_PONTO_12 || este->rot_destino == -3;
    if (!uvria_PLY_ACT_OK(este)) {
        if (este->rot_destino == UVRIA_ROT_AO_PONTO_12 || este->rot_destino == -3) este->rot_destino = (int16_t)este->rot;
        este->face = este->rot;
        return;
    }
    if (este->posicao.z > 0x2000) {
        este->rot_destino = UVRIA_ROT_NENHUM_12;
        return;
    }
    if (!ao_ponto) {
        if (este->rot_destino == UVRIA_ROT_NENHUM_12) { para_e_encara(este); return; }
        if (este->posse) { corre_com_a_bola(este); return; }
        este->destino = uvria_XMATH_PointProject((uvria_TPoint){este->posicao.x, este->posicao.y}, este->rot_destino, 0x40000);
        este->rot_destino = UVRIA_ROT_AO_PONTO_12;
    }
    const int dx = (este->posicao.x - este->destino.x) / 1024, dy = (este->posicao.y - este->destino.y) / 1024, distancia = dx * dx + dy * dy;
    const int direcao = uvria_XMATH_ArcTan(este->posicao.y - este->destino.y, este->destino.x - este->posicao.x);
    const int olhar = olhar_do_movimento(direcao, este->face);
    bool goleiro = false;
    if ((unsigned)distancia <= 0xf) {
        chega_ao_destino(este, olhar);
    } else {
        if ((este->estado == 1 || este->estado == 5 || este->estado == 6) && abertura(este->rot - direcao) < 0x800) {
            este->rot_destino = (int16_t)este->rot;
            return;
        }
        if (!(estado_de_corrida(este->estado) && este->urgencia > 0x800) && pode_ir_de_lado(este, distancia, &goleiro))
            anda_de_lado(este, volta(direcao - olhar), goleiro);
        else
            corre(este, direcao, olhar, animacao_antes, quadro_antes);
    }
    freia_na_curva(este, direcao);
}
