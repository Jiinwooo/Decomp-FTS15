/* Ações do atleta: chute, passe de bola parada e carrinho. */
#include "uvria_Partida_12.h"
#include "uvria_CPlayer.h"
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z29GM_GetPlayerFutureNearestLineiP7CPlayer6TPointS1_PiS2_) extern int uvria_GM_GetPlayerFutureNearestLine(int time, uvria_Atleta_12 *este, uvria_TPoint inicio, uvria_TPoint fim, int *distancia, int *fracao);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot, int dist);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z30GU_GetFutureNearestPlayerInRoti6TPointiiPP7CPlayeri) extern int uvria_GU_GetFutureNearestPlayerInRot(int time, uvria_TPoint origem, int rot, int abertura, uvria_Atleta_12 **achado, int exclui);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_Atleta_12 *este, int atributo, int de, int ate, int minimo, int maximo, int valor);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_Z20GM_GetPlayerSpaceRotP7CPlayeriiii) extern int uvria_GM_GetPlayerSpaceRot(uvria_Atleta_12 *jogador, int rot, int margem, int raio, int piso);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_Z24GM_GetPlayerNearestPointi6TPointiPi) extern int uvria_GM_GetPlayerNearestPoint(int time, uvria_TPoint p, int excluido, int *distancia);
UVRIA_JOGO(_Z30ACT_PassGetTargetPlayerFromRotii6TPointiib) extern int uvria_ACT_PassGetTargetPlayerFromRot(int time, int jogador, uvria_TPoint origem, int rot, int alcance, bool tolera);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_ZN12CAnimManager13GetActionTimeEii) extern int uvria_CAnimManager_GetActionTime(int animacao, int evento);
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_Anim_12 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii) extern void uvria_CPlayer_GetAnimActionPoint(uvria_Atleta_12 *este, uvria_TPoint *destino, const uvria_Anim_12 *anim, int rot, int indice);
UVRIA_JOGO(_ZN12CAnimManager14GetRootBoneOfsEP6TPointiiii) extern void uvria_CAnimManager_GetRootBoneOfs(uvria_TPoint *saida, int id, int quadro, int escala, int rot);
UVRIA_JOGO(_ZN12CAnimManager21StateInfoGetAnimCountEi) extern int uvria_CAnimManager_StateInfoGetAnimCount(int estado);
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_EstadoAnim_12 *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_Atleta_12 *j, uvria_TPoint3D p);
UVRIA_JOGO(_ZN7CPlayer15GetRootBoneMoveEP6TPoint) extern void uvria_CPlayer_GetRootBoneMove(uvria_Atleta_12 *este, uvria_TPoint *saida);
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_Trajetoria_12 *este, int tempo);
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_Trajetoria_12 *este, uvria_TPoint3D *saida, int tempo);
UVRIA_JOGO(_ZN12CAnimManager12s_tStateListE) extern uvria_EstadoAnim_12 uvria_CAnimManager_s_tStateList[21];
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_Atleta_12 *este, int id);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Anim_12 *uvria_CPlayer_GetAnimData(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_Atleta_12 *j, uvria_TActionSetup *preparo, int tipo);

extern float sinf(float);
extern float cosf(float);

static int uvria_absoluto(int v)
{
    return v < 0 ? -v : v;
}

/* Diferença entre dois rumos, sem sinal: de 0 a 0x2000 (meia volta). */
static int uvria_giro_entre(int a, int b)
{
    return uvria_absoluto(((a + 0x2000 - b) & 0x3fff) - 0x2000);
}

static float uvria_radianos(int rot)
{
    return (float)(rot * 2) * 3.14159274f * 6.10351562e-05f;
}

static int uvria_seno(int rot)
{
    return (int)((double)sinf(uvria_radianos(rot)) * 16384.0);
}

static int uvria_cosseno(int rot)
{
    return (int)((double)cosf(uvria_radianos(rot)) * 16384.0);
}

/* _Z24ACT_KickCheckInitialPathP7CPlayer6TPointS1_ @00298de8 : guarda: distância zero vale rumo zero, sem dividir
*/
bool uvria_ACT_KickCheckInitialPath(uvria_Atleta_12 *j, uvria_TPoint de, uvria_TPoint para)
{
    int distancia = uvria_XMATH_Distance(&de, &para), fator = distancia != 0 ? 0x2000000 / distancia : 0;
    int dx = (para.x - de.x) * fator / 1024, dy = (para.y - de.y) * fator / 1024, perto, fracao;
    de.x += dx;
    de.y += dy;
    para.x = de.x + dx * 3;
    para.y = de.y + dy * 3;
    uvria_GM_GetPlayerFutureNearestLine(-1, j, de, para, &perto, &fracao);
    return perto > 0x8000;
}

/* _Z18ACT_ProcessKickRotP7CPlayerP8TPoint3DPi @00296ad8 : guarda: rumo sem avanço no eixo do campo não corrige
 * Cruzamento da ponta: se o chute sai para fora do gol, corrige o rumo para a área.
*/
bool uvria_ACT_ProcessKickRot(uvria_Atleta_12 *j, const uvria_TPoint3D *bola, int *rot)
{
    int time = j->time, sentido = 1 - 2 * time, rumo = time ? 0 : 0x2000, fracao, largura, sorte, erro, x, y;
    uvria_TPoint passo;
    if (uvria_tGame.modo != 1 || j->posicao.y * sentido <= 0xd8000 || uvria_absoluto(j->posicao.x) <= 0x30000) return false;
    if (uvria_giro_entre(*rot, rumo) > 0x800) return false;
    passo = uvria_XMATH_Project(*rot, 0x8000);
    if (passo.y == 0) return false;
    fracao = (int)((uint32_t)(sentido * 0x1b8000 - bola->y) * 1024u) / passo.y;
    if (fracao < 0) return false;
    largura = uvria_absoluto(bola->x + (int)((uint32_t)passo.x * (uint32_t)fracao) / 1024);
    if (largura - uvria_absoluto(uvria_cBall.posicao.x) > 0x20000) {
        uvria_Atleta_12 *perto = NULL;
        int livre = uvria_GU_GetFutureNearestPlayerInRot(time, (uvria_TPoint){ bola->x, bola->y }, *rot, 0x1000, &perto, j->numero);
        if (livre < 0x78000 && perto != NULL) return false;
    }
    if (largura <= 0x50000) return false;
    if (*rot == -1) *rot = rumo;
    sorte = uvria_XSYS_Random(0x20000);
    erro = uvria_CPlayer_AttributeInterpolate_Internal(j, 6, 0x28000, 0, -1, -1, -1);
    x = uvria_XSYS_Random(erro) - erro / 2;
    y = (sorte + 0x170000) * sentido - erro / 2;
    y += uvria_XSYS_Random(erro);
    *rot = uvria_XMATH_ArcTan(bola->y - y, x - bola->x);
    return true;
}

/* Em quantos quadros a bola cai à altura de 0x15555, no mínimo 120. */
static int uvria_quadros_ate_cair(void)
{
    int vz = uvria_cBall.velocidade.z, resto = vz * vz * 4 + (0x15555 - uvria_cBall.posicao.z) * -0x310, quadros;
    if (resto < 1) return 0x78;
    quadros = ((int)__builtin_sqrt((float)resto) + vz * 2) / 196;
    return quadros > 0x78 ? quadros : 0x78;
}

/* _Z18ACT_DetectKickTypeP7CPlayer @00296d5c : trecho_morto=0x296e24..0x296e2c
 * Tipo do chute pela velocidade da bola: 1 a gol, 2 passe, 3 lançamento, 5 afastamento, 6 cruzamento.
 * O trecho morto é a raiz de um número negativo: o resto já é pelo menos 1.
*/
int uvria_ACT_DetectKickType(const uvria_Atleta_12 *j)
{
    int time = j->time, sentido = 1 - 2 * time, quadros, rapidez, x = INT32_MAX;
    const uvria_TPoint3D *vel = &uvria_cBall.velocidade;
    uvria_TPoint fim;
    rapidez = (int)__builtin_sqrt((float)(vel->x * vel->x + vel->y * vel->y + vel->z * vel->z));
    quadros = uvria_quadros_ate_cair();
    fim.x = uvria_cBall.posicao.x + vel->x * quadros;
    fim.y = uvria_cBall.posicao.y + vel->y * quadros;
    if (vel->y * sentido >= 1 && fim.y * sentido > 0x1b8000) {
        uvria_XMATH_ClipVectorY((const uvria_TPoint *)&uvria_cBall.posicao, &fim, sentido * 0x1b8000);
        x = fim.x;
    }
    if (uvria_cBall.posicao.y * sentido > 0xf8000 && vel->z >= 0xa6f && rapidez >= 0x3427 && uvria_absoluto(uvria_cBall.posicao.x) > 0xac000
        && uvria_absoluto(vel->x) > uvria_absoluto(vel->y) * 2 && uvria_cBall.posicao.x / 1024 * vel->x < 0) return 6;
    if (rapidez >= 0x1a14 && uvria_tGame.distancia_gol[1 - time] < 0x1b8000 && uvria_tGame.distancia_gol[1 - time] / rapidez <= 0x3b
        && uvria_absoluto(x) < 0x50000) return 1;
    if (rapidez >= 0x3e95 && uvria_tGame.distancia_gol[time] < 0xf0000 && uvria_absoluto(vel->y) > uvria_absoluto(vel->x)) return 5;
    if (rapidez < 0x29b9) return 2;
    if (rapidez >= 0x3427 && vel->y * sentido >= 1 && vel->z > 0xc00 && uvria_absoluto(vel->y) > uvria_absoluto(vel->x) * 2) return 3;
    return vel->z > rapidez / 3 ? 3 : 2;
}

enum { UVRIA_PASSE_LANCADO_12 = 3, UVRIA_PASSE_NO_PE_12 = 4 };

/* Ninguém no rumo: mira o ponto e fica com o atleta mais perto dele. */
static bool uvria_mira_no_vazio(uvria_Controle_12 *c, int rot, int alcance, int alvo)
{
    uvria_TPoint ponto;
    int menor = INT32_MAX, seno = uvria_seno(rot) / 16, cosseno = uvria_cosseno(rot) / 16;
    ponto.x = uvria_cBall.posicao.x + seno * alcance;
    ponto.y = uvria_cBall.posicao.y + -cosseno * alcance;
    for (int k = 0; k < 11; k++)
        if (k != c->numero) {
            const uvria_Atleta_12 *j = uvria_tGame.jogadores[c->lado][k];
            int dx = (j->posicao.x - ponto.x) / 1024, dy = (j->posicao.y - ponto.y) / 1024;
            if (dx * dx + dy * dy < menor) { menor = dx * dx + dy * dy; alvo = k; }
        }
    c->ponto_alvo = ponto;
    c->alvo = (uint8_t)alvo;
    return false;
}

/* Quanto à frente do alvo a bola deve cair: até o espaço livre dele e conforme a distância. */
static int uvria_avanco_do_passe(uvria_Atleta_12 *alvo, int rot, int tipo)
{
    int distancia, livre;
    if (tipo == UVRIA_PASSE_NO_PE_12) return 0;
    distancia = (int)__builtin_sqrt((float)alvo->dist_bola);
    livre = uvria_GM_GetPlayerSpaceRot(alvo, rot, 0x800, 0x8000, -1) * 3 / 8;
    distancia = tipo == UVRIA_PASSE_LANCADO_12 ? distancia * 256 : distancia * 1024 / 3;
    return uvria_XMATH_Clamp(livre < distancia ? livre : distancia, 0, tipo == UVRIA_PASSE_LANCADO_12 ? 0x50000 : 0x40000);
}

/* _Z31ACT_PassSetPieceSetTargetPlayerP11TController6TPoint9EPassType @00298058 : trecho_morto=0x2982d0..0x2982d8 guarda: sem atleta no controle não escolhe alvo
 * O trecho morto é a raiz de um número negativo: dist_bola não tem sinal.
*/
bool uvria_ACT_PassSetPieceSetTargetPlayer(uvria_Controle_12 *c, uvria_TPoint origem, int tipo)
{
    int lado = c->lado, alvo = (int8_t)c->alvo, modo = uvria_tGame.modo;
    bool achou = true;
    if (c->origem != 4 || alvo < 0) {
        bool solto = (int16_t)c->eixo == -1 || modo == 2 || modo == 4;
        int rot = solto ? c->jogador->rot : (int16_t)c->eixo, alcance = 0xa0;
        if (modo != 1 && (modo == 4 || c->origem == 4)) {
            uvria_TPoint ponto;
            ponto.x = uvria_cBall.posicao.x + uvria_seno(uvria_tGame.angulo_chute) / 16 * 0x28000 / 1024;
            ponto.y = uvria_cBall.posicao.y + -(uvria_cosseno(uvria_tGame.angulo_chute) / 16) * 0x28000 / 1024;
            alvo = uvria_GM_GetPlayerNearestPoint(lado, ponto, c->numero, NULL);
        } else if (tipo == UVRIA_PASSE_LANCADO_12) {
            uint32_t forca = c->botoes[2].tipo * 0xaeeeu + 0x78000u;
            alvo = uvria_ACT_PassGetTargetPlayerFromRot(lado, c->numero, origem, rot, (int)forca, true);
            alcance = (int)(forca * 5 >> 12);
        } else alvo = uvria_ACT_PassGetTargetPlayerFromRot(lado, c->numero, origem, rot, 0x20000, true);
        if (alvo < 0) achou = uvria_mira_no_vazio(c, rot, alcance, alvo);
    }
    if (achou) {
        uvria_Atleta_12 *j = uvria_tGame.jogadores[lado][alvo];
        int rot, avanco;
        c->alvo = (uint8_t)alvo;
        rot = uvria_CPlayer_GetRotPoint(j, uvria_G_vGoalPos[1 - lado]);
        avanco = uvria_avanco_do_passe(j, rot, tipo) / 128;
        c->ponto_alvo.x = j->posicao.x + uvria_seno(rot) * avanco / 128;
        c->ponto_alvo.y = uvria_XMATH_Clamp(j->posicao.y - uvria_cosseno(rot) * avanco / 128, -0x1b0000, 0x1b0000);
    }
    c->jogador->acao.receptor = c->alvo;
    return achou;
}

enum { UVRIA_CARRINHO_9_12 = 9, UVRIA_CARRINHO_10_12 = 10 };

/* O que não muda enquanto se procura a melhor animação de carrinho. */
typedef struct {
    uvria_Atleta_12 *j;
    uvria_TPoint3D bola;
    uvria_TPoint passo;
    int rot_bola, rot_mira, corrida, estado;
    uint32_t proibidas;
} uvria_Carrinho_12;

static void uvria_prepara_carrinho(uvria_TActionSetup *setup, int anim, int rot, uvria_TPoint3D bola)
{
    setup->rot = rot;
    setup->desconhecido_0 = anim;
    setup->b = 0;
    setup->a = uvria_CAnimManager_GetActionTime(anim, 0);
    setup->destino = bola;
    setup->velocidade = uvria_g_vZero3;
}

/* Avalia uma animação. Devolve a nota (menor é melhor) ou o limite, se ela não serve. */
static int uvria_avalia_carrinho(const uvria_Carrinho_12 *c, int id, int limite, int *rot, uvria_TActionSetup *setup)
{
    uvria_Atleta_12 *j = c->j;
    const uvria_Anim_12 *anim = &uvria_CAnimManager_s_tAnimData[id];
    int quadros, ritmo, nota, giro = (c->rot_mira - anim->rot_acao) & 0x3fff;
    uvria_TPoint pe, ofs = { 0, 0 };
    quadros = uvria_CAnimManager_GetActionTime(id, 0);
    *rot = giro;
    if (uvria_giro_entre(giro, j->rot) > anim->giro_maximo) return limite;
    uvria_CPlayer_GetAnimActionPoint(j, &pe, anim, giro, 0);
    if (j->estado == UVRIA_CARRINHO_10_12) {
        uvria_CAnimManager_GetRootBoneOfs(&ofs, id, anim->quadro_acao, j->escala, giro - anim->rot_raiz);
        pe.x += c->passo.x * quadros - ofs.x;
        pe.y += c->passo.y * quadros - ofs.y;
    }
    pe.x += j->posicao.x;
    pe.y += j->posicao.y;
    nota = uvria_XMATH_Distance(&pe, (const uvria_TPoint *)&c->bola);
    ritmo = quadros != 0 ? nota / quadros : 0;
    if (ritmo > c->corrida * 2 || (c->estado == UVRIA_CARRINHO_10_12 && ritmo > c->corrida)) return limite;
    nota += uvria_giro_entre(giro, c->rot_bola) * 64;
    if (nota >= limite) return limite;
    uvria_prepara_carrinho(setup, id, giro, c->bola);
    if (j->estado == UVRIA_CARRINHO_10_12) {
        setup->velocidade.x = c->passo.x - (quadros != 0 ? ofs.x / quadros : 0);
        setup->velocidade.y = c->passo.y - (quadros != 0 ? ofs.y / quadros : 0);
        setup->velocidade.z = 0;
    }
    return nota;
}

/* Escolhe a animação do estado atual. No estado 9, sem nenhuma boa, serve a que menos vira. */
static int uvria_escolhe_carrinho(uvria_Atleta_12 *j, uvria_TPoint3D bola, int marcas, uvria_TActionSetup *setup)
{
    uvria_Carrinho_12 c;
    const uvria_EstadoAnim_12 *info;
    int total = uvria_CAnimManager_StateInfoGetAnimCount(j->estado), melhor = -1, reserva = -1, menor = INT32_MAX, menor_giro = INT32_MAX, rot = 0;
    info = uvria_CAnimManager_StateInfoGet(j->estado);
    c.j = j;
    c.bola = bola;
    c.rot_bola = uvria_CPlayer_GetRotPoint_3d(j, bola);
    c.estado = j->estado;
    c.corrida = uvria_CPlayer_AttributeInterpolate_Internal(j, 9, 0x666, 0x800, -1, -1, -1);
    c.rot_mira = uvria_CPlayer_GetRotPoint_3d(j, bola);
    c.proibidas = (uint32_t)marcas >> 2 & 2;
    uvria_CPlayer_GetRootBoneMove(j, &c.passo);
    for (int i = 0; i < total; i++) {
        int id = info->animacoes[i], nota;
        const uvria_Anim_12 *anim = &uvria_CAnimManager_s_tAnimData[id];
        if (melhor == -1 && j->estado == UVRIA_CARRINHO_9_12 && uvria_giro_entre(anim->rot_corrida, 0) < menor_giro) {
            menor_giro = uvria_giro_entre(anim->rot_corrida, 0);
            reserva = id;
        }
        if (c.proibidas & anim->marcas) continue;
        nota = uvria_avalia_carrinho(&c, id, menor, &rot, setup);
        if (nota < menor) { menor = nota; melhor = id; }
    }
    if (melhor == -1 && reserva != -1) {
        uvria_prepara_carrinho(setup, reserva, rot, bola);
        melhor = reserva;
    }
    return melhor;
}

/* _Z24ACT_TackleSetPlayerStateP7CPlayeriii7EACTIONP12TActionSetup @0029ba08 : guarda: estado sem animação nenhuma falha, em vez de pedir o tempo da animação -1; tempo zero não divide
*/
bool uvria_ACT_TackleSetPlayerState(uvria_Atleta_12 *j, int estado, int adversario, int marcas, int acao, uvria_TActionSetup *setup)
{
    int estado_antes = j->estado, alvo_antes = j->acao.alvo.x, anim, rot;
    uvria_TPoint3D bola;
    (void)adversario;
    if (j->expulso) return true;
    j->estado = estado;
    uvria_CBallProj_EnsureProj(&uvria_cBallProj, 0x1e);
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj, &bola, uvria_CAnimManager_s_tStateList[estado].quadro_acao);
    anim = bola.z > 0x4000 ? -1 : uvria_escolhe_carrinho(j, bola, marcas, setup);
    if (anim == -1) {
        j->estado = estado_antes;
        j->acao.alvo.x = alvo_antes;
        return false;
    }
    uvria_CPlayer_SetAnim(j, anim);
    j->velocidade.x = 0;
    j->velocidade.y = 0;
    rot = setup->rot + uvria_CPlayer_GetAnimData(j)->rot_corrida;
    if (estado == UVRIA_CARRINHO_9_12 || estado == UVRIA_CARRINHO_10_12) {
        int base = estado == UVRIA_CARRINHO_9_12 ? 0x1000 : 0xc00, seno = uvria_seno(rot) / 16, cosseno;
        j->acao.vel.x = (uvria_XSYS_Random(0xc00) + base) * seno / 1024;
        cosseno = -(uvria_cosseno(rot) / 16);
        j->acao.vel.y = (uvria_XSYS_Random(0xc00) + base) * cosseno / 1024;
        j->acao.vel.z = uvria_XSYS_Random(estado == UVRIA_CARRINHO_9_12 ? 0x800 : 0x400);
    }
    j->acao.peso = 0;
    j->acao.receptor = 0;
    uvria_CPlayer_ActionTendSetup(j, setup, acao);
    return true;
}
