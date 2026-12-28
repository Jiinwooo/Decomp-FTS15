/* O goleiro com a bola: pega ou espalma, com a narração e os números da defesa. */
#include "uvria_Partida_12.h"

typedef struct { int32_t desconhecido_0, b, a, rot; uvria_TPoint3D destino, velocidade; } uvria_AjusteAcao_12;
typedef struct { uint8_t desconhecido_0[0x11ec + UVRIA_PONTEIROS(3)]; uint8_t feitos[0x20 + UVRIA_PONTEIROS(1)], desconhecido_120c[0x8a8c - 0x120c + UVRIA_PONTEIROS(2)], goleiro_facil; } uvria_PerfilFeitos_12;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilFeitos_12 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern uint8_t uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_Anim_12 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *p);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo, int prioridade, int variante, bool fila);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z25COMM_PlayCommentaryKeeperii) extern bool uvria_COMM_PlayCommentaryKeeper(int jogador, int fala);
UVRIA_JOGO(_Z24GL_ShootoutCheckFinishedv) extern bool uvria_GL_ShootoutCheckFinished(void);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uint8_t *feitos, int feito, bool completo, bool avisa);
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern uvria_EstatAtleta_12 *uvria_STAT_GetPlayerStatPointer(int lado, uvria_Ficha_12 *jogador);
UVRIA_JOGO(_Z19STAT_PlayerValidateP7TPStats) extern void uvria_STAT_PlayerValidate(uvria_EstatAtleta_12 *stats);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z23COMM_PlayCommentaryNameiii) extern bool uvria_COMM_PlayCommentaryName(int atleta, int situacao, int prioridade);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito, bool prolonga);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int i);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_Atleta_12 *j, int a, int b, int c);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Anim_12 *uvria_CPlayer_GetAnimData(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int lado, bool novo);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time, int numero, bool ativo, int tipo, const char *acao);
UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_Bola_12 *bola);
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_ZN12CAnimManager20GetBoneWorldPositionEiP8TPoint3Di) extern void uvria_CAnimManager_GetBoneWorldPosition(int osso, uvria_TPoint3D *p, int escala);
UVRIA_JOGO(_ZN7CPlayer15GetRootBoneMoveEP6TPoint) extern void uvria_CPlayer_GetRootBoneMove(uvria_Atleta_12 *este, uvria_TPoint *saida);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *v);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_Atleta_12 *j, uvria_TPoint3D p);
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a, int b, int peso);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot, int dist);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *p, int tamanho);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_Bola_12 *este, int x, int y, int z);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z21GAI_GKGetSafePositioniiP6TPoint) extern uvria_TPoint uvria_GAI_GKGetSafePosition(int time, int distancia, uvria_TPoint *referencia);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z17XMATH_ClipVectorXP6TPointS0_i) extern void uvria_XMATH_ClipVectorX(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii) extern void uvria_CPlayer_GetAnimActionPoint(uvria_Atleta_12 *este, uvria_TPoint *destino, uvria_Anim_12 *anim, int rot, int indice);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_Atleta_12 *j, int direcao);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_Atleta_12 *este, int id);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_Atleta_12 *j, int ritmo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_Atleta_12 *j, int estado, int rot, int c);
UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a, const uvria_TPoint *b, const uvria_TPoint *c, uvria_TPoint *encontro, int *fracao);
UVRIA_JOGO(_Z20GAI_GKSetupClearancei) extern void uvria_GAI_GKSetupClearance(int time);
UVRIA_JOGO(_ZN9CBallProj14GetBallPosTimeE6TPoint) extern int uvria_CBallProj_GetBallPosTime(uvria_Trajetoria_12 *este, uvria_TPoint alvo);
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj13GetTimeHeightEi) extern int uvria_CBallProj_GetTimeHeight(uvria_Trajetoria_12 *este, int tempo);
UVRIA_JOGO(_ZN14CPlayerManager14IsPlayerActionEi) extern bool uvria_CPlayerManager_IsPlayerAction(int tempo);
UVRIA_JOGO(_Z19XSYS_RandomFromSeedii) extern int uvria_XSYS_RandomFromSeed(int semente, int limite);
UVRIA_JOGO(_Z16XMATH_Distance3DPK8TPoint3DS1_) extern int uvria_XMATH_Distance3D(const uvria_TPoint3D *a, const uvria_TPoint3D *b);
UVRIA_JOGO(_Z15XMATH_Normalize6TPointi) extern uvria_TPoint uvria_XMATH_Normalize_ponto2(uvria_TPoint de, int dist);
UVRIA_JOGO(_Z22GA_SetAnimGKSaveDirectP7CPlayer8TPoint3DiiP12TActionSetupi) extern bool uvria_GA_SetAnimGKSaveDirect(uvria_Atleta_12 *este, uvria_TPoint3D alvo, int tipo, int tempo, uvria_AjusteAcao_12 *saida, int flags);
UVRIA_JOGO(_Z14GAI_GKSetStateP7CPlayer14TPlayerAIState) extern void uvria_GAI_GKSetState(uvria_Atleta_12 *j, int estado);
UVRIA_JOGO(_Z16GA_SetAnimGKSaveP7CPlayer6TPointibbbP12TActionSetupi) extern bool uvria_GA_SetAnimGKSave(uvria_Atleta_12 *este, uvria_TPoint alvo, int rot, bool pega, bool estica, bool perto, uvria_AjusteAcao_12 *saida, int quadros);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_Atleta_12 *j, uvria_AjusteAcao_12 *ajuste, int tipo);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;

enum { UVRIA_FALA_DEFESA_12 = 0x47, UVRIA_FALA_GOLEIRO_12 = 0x4b, UVRIA_FEITO_PENALTI_12 = 0xe, UVRIA_ESTADO_MERGULHO_12 = 0x10, UVRIA_NUMERO_DEFESAS_12 = 17, UVRIA_OSSO_MAO_12 = 0x12 };

static void uvria_narra(int tipo, int prioridade)
{
    uvria_COMM_PlayCommentary(tipo, prioridade, -1, false);
}

/* Fala com o nome do goleiro; devolve falso quando não há ficha ou gravação. */
static bool uvria_narra_goleiro(int time)
{
    const uvria_Ficha_12 *ficha = uvria_tGame.times[time].elenco;
    return ficha && uvria_COMM_PlayCommentaryKeeper(ficha->id, UVRIA_FALA_GOLEIRO_12);
}

/* Defesa em cobrança de pênalti: na disputa só narra se ela continua; no jogo local vale um feito. */
static void uvria_defendeu_penalti(int time)
{
    if (uvria_tGame.disputa) {
        if (uvria_GL_ShootoutCheckFinished())
            return;
    } else if (!uvria_XNET_bAreLinked && uvria_tGame.lado_local == time)
        uvria_CProfileFeats_SetFeatComplete(uvria_MP_cMyProfile.feitos, UVRIA_FEITO_PENALTI_12, true, true);
    uvria_narra(0x81, UVRIA_FALA_DEFESA_12);
}

static void uvria_conta_defesa(int time)
{
    uvria_Ficha_12 *ficha = uvria_tGame.times[time].elenco;
    uvria_EstatAtleta_12 *numeros = ficha ? uvria_STAT_GetPlayerStatPointer(time, ficha) : NULL;
    if (numeros) {
        numeros->numeros[UVRIA_NUMERO_DEFESAS_12]++;
        uvria_STAT_PlayerValidate(numeros);
    }
}

static void uvria_narra_pegada(int time, bool mergulho)
{
    if (mergulho && uvria_cBall.rapidez_plana >= 0x14dd) {
        if (!uvria_narra_goleiro(time))
            uvria_narra(0x63, UVRIA_FALA_GOLEIRO_12);
        return;
    }
    if (uvria_cBall.posicao.z > 0x8000) {
        uvria_narra(0x60, UVRIA_FALA_DEFESA_12);
        return;
    }
    const uvria_Ficha_12 *ficha = uvria_tGame.times[time].elenco;
    if (!ficha || !uvria_COMM_PlayCommentaryName(ficha->id, 7, UVRIA_FALA_DEFESA_12))
        uvria_narra(0x61, UVRIA_FALA_DEFESA_12);
}

/* Bola forte: som da luva, reação da torcida e de quem chutou. */
static void uvria_reage_a_defesa(int time)
{
    if (uvria_cBall.rapidez_plana < 0xa6f)
        return;
    uvria_SNDGAME_PlaySFX(0x1a, false);
    const int rapidez = uvria_cBall.rapidez_plana;
    if (rapidez >= 0x3427)
        uvria_SNDGAME_Crowd_PlayReaction(1);
    else if (rapidez > 0xfa5 || uvria_tGame.marcador[1 - time]->espera_giro <= 0x3b)
        uvria_SNDGAME_Crowd_PlayReaction(8);
    if (uvria_tGame.lado_toque != time && uvria_tGame.lado_toque >= 0)
        uvria_CPlayer_SetReaction(uvria_tGame.jogadores[uvria_tGame.lado_toque][uvria_tGame.numero_toque], 3, 4, 0);
}

/* _Z15GAI_GKCatchBalli @002a1e70 : guarda: sem a ficha do goleiro a original lê o número dela para a narração; aqui vale a fala sem nome.
 * O goleiro segurou a bola: conta a defesa, narra, faz a torcida reagir e passa a posse para ele.
*/
void uvria_GAI_GKCatchBall(int time)
{
    if (uvria_tGame.modo != 1 || uvria_tGame.fase == 2)
        return;
    uvria_conta_defesa(time);
    uvria_Atleta_12 *goleiro = uvria_tGame.goleiros[time];
    const uvria_Anim_12 *anim = uvria_CPlayer_GetAnimData(goleiro);
    if (uvria_tGame.selecao)
        uvria_defendeu_penalti(time);
    else
        uvria_narra_pegada(time, goleiro->estado == UVRIA_ESTADO_MERGULHO_12 && !(anim->marcas & 2));
    uvria_reage_a_defesa(time);
    if (uvria_GL_NewPlayMode(3, time, false) == 1) {
        uvria_GL_SetTouch(time, 0, true, 9, "keeper catch");
        uvria_CBall_Stop(&uvria_cBall);
    }
}

/* Para onde a bola sai da mão: abre para o lado de fora do goleiro, puxada pelo rumo em que ela vinha. */
static uvria_TPoint3D uvria_saida_da_espalmada(uvria_Atleta_12 *goleiro)
{
    uvria_TPoint3D mao = {0, 0, 0};
    uvria_TPoint raiz = {0, 0};
    uvria_CAnimManager_ApplyBoneAnimation(goleiro);
    uvria_CAnimManager_GetBoneWorldPosition(UVRIA_OSSO_MAO_12, &mao, goleiro->escala);
    uvria_CPlayer_GetRootBoneMove(goleiro, &raiz);
    const uvria_TPoint da_mao = {uvria_cBall.posicao.x - mao.x, uvria_cBall.posicao.y - mao.y};
    const int distancia = uvria_XMATH_Mag(&da_mao);
    uvria_XMATH_ArcTan(-da_mao.y, da_mao.x);
    const int rot_bola = uvria_CPlayer_GetRotPoint_3d(goleiro, uvria_cBall.posicao);
    const int rot_chute = uvria_XMATH_ArcTan(-uvria_cBall.velocidade.y, uvria_cBall.velocidade.x);
    const int lado = (rot_bola + 0x2000 - goleiro->rot) & 0x2000 ? goleiro->rot + 0x1000 : goleiro->rot - 0x1000;
    int rot = uvria_GM_BlendAngle(uvria_GM_BlendAngle(rot_bola, lado, 0x80), rot_chute, 0x40);
    int sobe = 0;
    if (uvria_cBall.posicao.z > 0x11000) {      /* alta: manda por cima do travessão */
        rot = uvria_GM_BlendAngle(goleiro->rot + 0x2000, rot, 0x80);
        sobe = (0x17555 - uvria_cBall.posicao.z) * 2;
        if (sobe < 0x1000)
            sobe = 0x1000;
    }
    const uvria_TPoint plano = uvria_XMATH_Project(rot, distancia);
    return (uvria_TPoint3D){plano.x, plano.y, sobe};
}

static void uvria_solta_a_bola(uvria_Atleta_12 *goleiro)
{
    const uvria_TPoint3D saida = uvria_saida_da_espalmada(goleiro);
    const int rapidez = uvria_XMATH_Clamp(uvria_XMATH_Mag3D(&uvria_cBall.velocidade) * 7 / 8, 0x16f2, 0x2481);
    uvria_TPoint3D vel = {saida.x, saida.y, uvria_cBall.velocidade.z * 3 / 4 + saida.z / 4 + 0x537};
    uvria_XMATH_Normalize3D(&vel, rapidez);
    uvria_CBall_SetVel(&uvria_cBall, vel.x, vel.y, vel.z);
}

/* _Z15GAI_GKParryBalli @002a1a0c : guarda: sem a ficha do goleiro a original lê o número dela para a narração; aqui vale a fala sem nome.
 * O goleiro espalmou: solta a bola para o lado ou por cima e narra a defesa conforme a situação.
*/
void uvria_GAI_GKParryBall(int time)
{
    uvria_Atleta_12 *goleiro = uvria_tGame.goleiros[time];
    uvria_CPlayer_GetAnimData(goleiro);
    uvria_solta_a_bola(goleiro);
    if (uvria_tGame.transicao == 4 && uvria_tGame.idade >= uvria_tGame.tempo && uvria_XSYS_Random(100) >= 0x33) {
        uvria_narra(0x33, UVRIA_FALA_GOLEIRO_12);
        return;
    }
    const int de_lado = uvria_cBall.velocidade.x < 0 ? -uvria_cBall.velocidade.x : uvria_cBall.velocidade.x;
    const bool por_cima = uvria_cBall.posicao.z > 0x10000 && uvria_cBall.velocidade.z > de_lado;
    const bool ja_falou = uvria_tGame.comentario != 0;
    if (uvria_narra_goleiro(time))
        return;
    if (por_cima)
        uvria_narra(0x63, UVRIA_FALA_GOLEIRO_12);
    else if (uvria_tGame.selecao)
        uvria_defendeu_penalti(time);
    else
        uvria_narra(0x63, ja_falou ? UVRIA_FALA_DEFESA_12 : UVRIA_FALA_GOLEIRO_12);
}

/* Ponto de espera: perto da tomada que vem, no caminho seguro ou adiantado quando a bola está longe. */
static uvria_TPoint uvria_espera_do_goleiro(int time, const uvria_Atleta_12 *g)
{
    const int sentido = 2 * time - 1;
    if (g->espera_giro <= 0x3b && g->dist_tomada < 0x10000 && g->espera_giro < uvria_tGame.marcador[1 - time]->espera_giro - 10 && uvria_cBall.rapidez_plana >= 0x14dd)
        return g->ponto_tomada;
    const uint32_t alcance = g->tempo_bola / 10;
    uvria_TPoint p = uvria_GAI_GKGetSafePosition(time, alcance < 0x18000 ? (int)alcance : 0x18000, NULL);
    p.x = uvria_XMATH_Clamp(p.x, -0x1d556, 0x1d556);
    if (uvria_tGame.distancia_gol[time] > 0xf0000) {
        const int y = (uvria_tGame.lado_no_ataque == time ? (uvria_cBall.posicao.y + sentido * 0x528000) / 4 : (uvria_cBall.posicao.y + sentido * 0xc08000) / 8) * sentido;
        p.y = (y > 0x128000 ? y : 0x128000) * sentido;
    } else if (g->posicao.y * sentido < 0)
        p = uvria_G_vGoalPos[time];
    return p;
}

static void uvria_mantem_em_campo(uvria_TPoint *p)
{
    const uvria_TPoint *bola = (const uvria_TPoint *)&uvria_cBall.posicao;
    if (p->x > 0x128000)
        uvria_XMATH_ClipVectorX(bola, p, 0x128000);
    else if (p->x < -0x128000)
        uvria_XMATH_ClipVectorX(bola, p, -0x128000);
    if (p->y > 0x1b8000)
        uvria_XMATH_ClipVectorY(bola, p, 0x1b8000);
    else if (p->y < -0x1b8000)
        uvria_XMATH_ClipVectorY(bola, p, -0x1b8000);
}

static int uvria_passos_quadrados(uvria_TPoint a, uvria_TPoint3D b)
{
    const int dx = (a.x - b.x) / 1024, dy = (a.y - b.y) / 1024;
    return dx * dx + dy * dy;
}

static int uvria_distancia_ate(uvria_TPoint a, uvria_TPoint3D b)
{
    const int dx = (a.x - b.x) / 256, dy = (a.y - b.y) / 256;
    return (int)__builtin_sqrt((float)(dx * dx + dy * dy)) * 256;
}

static int uvria_quanto_gira(int rot)
{
    const int giro = (rot & 0x3fff) - 0x2000;
    return giro < 0 ? -giro : giro;
}

/* Se o lugar é junto da trave, encosta nela com a pose certa. Devolve verdadeiro quando encostou. */
static bool uvria_encosta_na_trave(int time, uvria_Atleta_12 *g, uvria_TPoint *lugar)
{
    const int frente = 0x2000 - time * 0x2000;
    const int longe = g->tempo_bola >= 0xa0000;
    const int face = uvria_GM_BlendAngle(frente, uvria_CPlayer_GetRotPoint_3d(g, uvria_cBall.posicao), 0xc0);
    const int pose = (longe ? 0x202 : 0x5d1) + (lugar->x < 0 ? time : 1 - time);
    uvria_TPoint apoio;
    uvria_CPlayer_GetAnimActionPoint(g, &apoio, &uvria_CAnimManager_s_tAnimData[pose], face, 0);
    const uvria_TPoint trave = {(lugar->x < 0 ? -0x20000 : 0x20000) - apoio.x, (2 * time - 1) * 0x1b8000 - apoio.y};
    if (uvria_XMATH_DistanceSq(&trave, lugar) >= 0x240) {
        int rot = uvria_CPlayer_GetRotPoint_3d(g, uvria_cBall.posicao);
        if (uvria_quanto_gira(time * 0x2000 + rot) <= 0x1000)
            rot = uvria_GM_BlendAngle(frente, rot, 0xc0);
        uvria_CPlayer_SetFace(g, rot);
        return false;
    }
    *lugar = trave;
    if (!g->estado && g->animacao != pose && uvria_passos_quadrados(trave, g->posicao) <= 15) {
        g->estado = 0;
        uvria_CPlayer_SetAnim(g, pose);
    }
    uvria_CPlayer_SetFace(g, face);
    return true;
}

/* _Z18GAI_GKMoveCautiousi @0029e2bc
 * Goleiro sem a bola: escolhe onde esperar, encosta na trave, vira para a bola e fica alerta quando ela chega perto.
 * O trecho morto copia um ponto sobre ele mesmo.
*/
void uvria_GAI_GKMoveCautious(int time)
{
    uvria_Atleta_12 *g = uvria_tGame.goleiros[time];
    uvria_TPoint lugar = uvria_espera_do_goleiro(time, g);
    uvria_mantem_em_campo(&lugar);
    const bool encostado = uvria_encosta_na_trave(time, g, &lugar);
    uvria_CPlayer_SetMoveDest_ponto(g, lugar);
    const int sobra = uvria_tGame.distancia_gol[time] - uvria_distancia_ate(lugar, g->posicao);
    uvria_CPlayer_SetUrgency(g, uvria_XMATH_InterpolateClamp(sobra, 0xf0000, 0x190000, 0x800, 0));
    if (uvria_tGame.modo == 1 && !encostado && !g->estado && g->queda != 8 && (g->dist_bola >> 12) <= 0x78 && uvria_tGame.lado != g->time)
        uvria_CPlayer_NewPlayerStateX(g, 0, -1, 8);
}

/* Onde e quando a bola cruza a frente do goleiro. */
typedef struct { uvria_TPoint3D ponto; int distancia, tempo; bool chute; } uvria_Cruzamento_12;
/* O salto escolhido: ir na bola, só esticar, ou nenhum dos dois. */
typedef struct { bool pega, estica; } uvria_Salto_12;
typedef struct { int raiz, rapidez, distancia; } uvria_Lance_12;

static bool uvria_pode_defender(int time)
{
    if (uvria_tGame.selecao)
        return uvria_tGame.posse >= 0x3c;
    return !(uvria_tGame.excluido && uvria_tGame.posse < 0x12) && uvria_tGame.lado_posse != time;
}

static int uvria_modulo_de(int v)
{
    return v < 0 ? -v : v;
}

/* Cruza o caminho da bola com a linha do goleiro. Falso quando ela não vem para o gol ou passa longe. */
static bool uvria_acha_cruzamento(int time, const uvria_Atleta_12 *g, uvria_Cruzamento_12 *c)
{
    c->ponto = uvria_g_vZero3;
    int quadros = 1, fracao = 0;
    if (uvria_cBall.rapidez_plana) {
        quadros = uvria_tGame.distancia_gol[time] / uvria_cBall.rapidez_plana;
        if (quadros < 1)
            quadros = 1;
    }
    uvria_TPoint *cruza = (uvria_TPoint *)&c->ponto;
    const uvria_TPoint *bola = (const uvria_TPoint *)&uvria_cBall.posicao;
    const uvria_TPoint fim = {uvria_cBall.posicao.x + uvria_cBall.velocidade.x * quadros, uvria_cBall.posicao.y + uvria_cBall.velocidade.y * quadros};
    const uvria_TPoint meu = {g->posicao.x, g->posicao.y};
    uvria_XMATH_LineIntersect(bola, &fim, &meu, cruza, &fracao);
    if (fracao < 0 && uvria_XMATH_DistanceSq(&meu, cruza) > 0x2400)
        return false;
    c->distancia = uvria_distancia_ate(*cruza, g->posicao);
    if (c->distancia > 0x50000)
        return false;
    if (uvria_modulo_de(cruza->y) > 0x1b4000)
        uvria_XMATH_ClipVectorY(bola, cruza, cruza->y < 0 ? -0x1b4000 : 0x1b4000);
    if (cruza->y * (2 * time - 1) < 0x128000 || uvria_modulo_de(cruza->x) > 0xb0000) {
        uvria_GAI_GKSetupClearance(time);
        return false;
    }
    return true;
}

/* Chute recente que saiu de perto da direção do gol. */
static bool uvria_e_chute(void)
{
    const int tempo = uvria_cBall.tempo_chute;
    return tempo && tempo <= 0xb3 && uvria_modulo_de(uvria_cBall.ponto_chute.x) < uvria_cBall.rapidez_plana * 2 + 0x28000;
}

/* Ainda não é hora: bola longe no tempo, alta demais, fora da frente ou lance sem perigo. */
static bool uvria_da_tempo(uvria_Atleta_12 *g, uvria_Cruzamento_12 *c)
{
    c->tempo = uvria_CBallProj_GetBallPosTime(&uvria_cBallProj, (uvria_TPoint){c->ponto.x, c->ponto.y});
    if (c->tempo >= 20 && g->espera_giro >= 20 && g->tempo_bola > 0xc000)
        return false;
    c->ponto.z = uvria_CBallProj_GetTimeHeight(&uvria_cBallProj, c->tempo);
    if (g->espera_giro >= 20) {
        if (c->ponto.z > 0x19555)
            return false;
        const int rot = g->rot;
        if (uvria_quanto_gira(rot + 0x2000 - uvria_CPlayer_GetRotPoint_3d(g, uvria_cBall.posicao)) > 0x1400)
            return false;
    }
    c->chute = uvria_e_chute();
    if (c->distancia >= 0xc000 && !c->chute && (c->distancia >= 0x18000 || g->estado_ia == 0x64))
        return false;
    return !uvria_CPlayerManager_IsPlayerAction(4);
}

/* Lance difícil: a chance cai com a rapidez, a distância, o tempo de reação e o corpo; o resto é sorte. */
static uvria_Salto_12 uvria_sorteia_defesa(int time, uvria_Lance_12 l, int rapida, int longe, int lenta, int corpo)
{
    const uvria_Salto_12 nada = {false, false};
    if (l.raiz < corpo / 4 || l.rapidez > rapida + 0x3e94 || l.distancia > longe * 2 || uvria_tGame.idade < lenta / 4)
        return nada;
    const int por_rapidez = uvria_XMATH_InterpolateClamp(l.rapidez, rapida, rapida + 0x3e94, 0x800, 0);
    int chance = uvria_XMATH_InterpolateClamp(l.distancia, longe, longe * 2, 0x800, 0) * por_rapidez / 2048;
    chance = uvria_XMATH_InterpolateClamp(uvria_tGame.idade, lenta, lenta / 4, 0x800, 0) * chance / 2048;
    chance = uvria_XMATH_InterpolateClamp(l.raiz, corpo, corpo / 4, 0x800, 0) * chance / 2048;
    const uvria_Ficha_12 *ficha = uvria_tGame.times[time].elenco;
    if (!ficha)
        return nada;
    const int sorte = uvria_XSYS_RandomFromSeed(ficha->id + uvria_tGame.periodo * 10 + uvria_tGame.tempo_extra, 0x400);
    if (chance <= 0x400)
        return (uvria_Salto_12){false, sorte < chance};
    if (sorte >= chance - 0x400)
        return (uvria_Salto_12){false, true};
    const bool facil = l.distancia <= longe * 3 / 2 && l.rapidez <= rapida + 0xfa5 && uvria_tGame.idade >= lenta / 2 && l.raiz >= corpo / 2;
    return (uvria_Salto_12){facil, !facil};
}

static uvria_Salto_12 uvria_escolhe_salto(int time, const uvria_Atleta_12 *g, const uvria_Cruzamento_12 *c, int *rapidez)
{
    const int nivel = uvria_tGame.ia[time].nivel_goleiro;
    const int reflexo = g->atributos[12] * nivel / 4096, maos = g->atributos[13] * nivel / 4096;
    const uvria_TPoint3D peito = {g->posicao.x, g->posicao.y, g->posicao.z + 0x8000};
    uvria_Lance_12 l;
    l.raiz = (int)__builtin_sqrt((float)g->ajuste_disputa);
    l.rapidez = uvria_cBallProj.amostras[(uvria_cBallProj.primeiro + c->tempo) % 320].restante[3];
    l.distancia = uvria_XMATH_Distance3D(&peito, &c->ponto);
    const int rapida = uvria_XMATH_InterpolateClamp(maos, 25, 99, 0x14dc, 0x1f4a);
    const int longe = uvria_XMATH_InterpolateClamp(reflexo, 25, 99, 0xa000, 0x14000);
    const int lenta = uvria_XMATH_InterpolateClamp(reflexo, 25, 99, 30, 15);
    const int corpo = uvria_XMATH_InterpolateClamp(maos, 25, 99, 0x60, 0x20);
    *rapidez = l.rapidez;
    if (l.raiz > corpo && l.rapidez < rapida && l.distancia < longe && uvria_tGame.idade > lenta)
        return (uvria_Salto_12){true, false};
    return uvria_sorteia_defesa(time, l, rapida, longe, lenta, corpo);
}

/* Se um adversário livre está perto do lance e não há urgência, o goleiro segura a posição. */
static bool uvria_segura_posicao(int time, const uvria_Cruzamento_12 *c, bool pega)
{
    if ((unsigned)(c->tempo - 10) <= 20 && c->distancia <= 0x8000 && pega)
        return false;
    if (c->chute && uvria_modulo_de(uvria_cBall.ponto_chute.x) <= uvria_cBall.rapidez_plana * 2 + 0x28000)
        return false;
    const int outro = 1 - time;
    return uvria_tGame.jogadores[outro][uvria_tGame.candidato[outro]]->espera_giro > 0x78;
}

/* Defesa no susto: estica o braço na direção da bola, com erro na altura. */
static bool uvria_defesa_no_reflexo(uvria_Atleta_12 *g, uvria_TPoint3D ponto)
{
    uvria_AjusteAcao_12 ajuste;
    const uvria_TPoint recuo = uvria_XMATH_Normalize_ponto2((uvria_TPoint){ponto.x - g->posicao.x, ponto.y - g->posicao.y}, 0x2aaa);
    const int altura = uvria_XMATH_Clamp(ponto.z + uvria_XSYS_Random(0x5555) - 0x2aaa, 0x1000, 0x10000);
    if (!uvria_GA_SetAnimGKSaveDirect(g, (uvria_TPoint3D){ponto.x - recuo.x, ponto.y - recuo.y, altura}, 1, 0, &ajuste, 8))
        return false;
    uvria_GAI_GKSetState(g, 0x65);
    return true;
}

/* Defesa com salto: primeiro com o corpo meio virado, depois só no rumo da bola. */
static bool uvria_defesa_com_salto(uvria_Atleta_12 *g, uvria_TPoint ponto, uvria_Salto_12 salto)
{
    uvria_AjusteAcao_12 ajuste;
    const int rot = uvria_XMATH_ArcTan(uvria_cBall.posicao.y - ponto.y, ponto.x - uvria_cBall.posicao.x);
    const int giro = (rot - g->rot) & 0x3fff;
    int frente = (rot + 0x2000) & 0x3fff;
    if (uvria_quanto_gira(giro) > 0x800)
        frente = giro >= 0x2000 ? g->rot + 0x800 : g->rot - 0x800;
    const bool perto = g->ajuste_disputa < 0x19000;
    if (!uvria_GA_SetAnimGKSave(g, ponto, uvria_GM_BlendAngle(frente, g->rot, 0x80), salto.pega, salto.estica, perto, &ajuste, 3) &&
        !uvria_GA_SetAnimGKSave(g, ponto, frente, salto.pega, salto.estica, perto, &ajuste, 3))
        return false;
    uvria_GAI_GKSetState(g, 0x65);
    uvria_CPlayer_ActionTendSetup(g, &ajuste, 0xb);
    return true;
}

/* _Z15GAI_GKCheckSavei @002a0ab8 : guarda: sem a ficha do goleiro a original lê o número dela para o sorteio; aqui não há defesa difícil.
 * Decide se o goleiro salta agora: cruza a trajetória, mede o lance contra os atributos dele e começa a defesa.
*/
bool uvria_GAI_GKCheckSave(int time)
{
    if (!uvria_pode_defender(time))
        return false;
    uvria_Atleta_12 *g = uvria_tGame.goleiros[time];
    uvria_Cruzamento_12 c;
    if (!uvria_acha_cruzamento(time, g, &c) || !uvria_da_tempo(g, &c))
        return false;
    int rapidez;
    uvria_Salto_12 salto = uvria_escolhe_salto(time, g, &c, &rapidez);
    if (uvria_segura_posicao(time, &c, salto.pega))
        return false;
    if (uvria_tGame.lado_local != time && uvria_CMatchSetup_ms_tInfo.modo != 7 && rapidez >= 0x2ef0 && !uvria_MP_cMyProfile.goleiro_facil && uvria_tGame.idade <= 0x2c && !uvria_tGame.grupos[time].individual)
        salto = (uvria_Salto_12){false, false};
    if (salto.pega || salto.estica)
        return uvria_defesa_com_salto(g, (uvria_TPoint){c.ponto.x, c.ponto.y}, salto);
    return c.tempo < 0x16 && c.chute && uvria_defesa_no_reflexo(g, c.ponto);
}
