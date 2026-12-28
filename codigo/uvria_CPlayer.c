/* Jogador em campo: rumo, corpo, cabeça, queda, velocidade e troca de estado. */
#include "uvria_CPlayer.h"
#include "uvria_CDataBase.h"

typedef struct {
    uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)];
    int32_t desconhecido_8a00, desconhecido_8a04;
    uint8_t desconhecido_8a08[0xa4];
    bool desconhecido_8aac;
    uint8_t desconhecido_8aad[0xa7f + UVRIA_PONTEIROS(15)];
} uvria_TGame_jogador;
UVRIA_LAYOUT32(uvria_TGame_jogador, desconhecido_8aac, 0x8aac);
typedef struct { uvria_TPoint3D posicao; } uvria_CBall_jogador;

UVRIA_JOGO(tGame) extern uvria_TGame_jogador uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_jogador uvria_cBall;
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_TAnimData *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN7CPlayer16s_iTargetVelMultE) extern int32_t uvria_CPlayer_s_iTargetVelMult[321];
UVRIA_JOGO(_ZN7CPlayer16s_iPlayerVelMultE) extern int32_t uvria_CPlayer_s_iPlayerVelMult[321];
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int32_t uvria_XMATH_ArcTan(int32_t y, int32_t x);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int32_t uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t x, int32_t x0, int32_t x1, int32_t y0, int32_t y1);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer *jogador);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int32_t som, bool b);
UVRIA_JOGO(_ZN9CDataBase18GetPlayerDataStatsE15EPlayerStatType) extern uvria_TPlayerDataStats *uvria_CDataBase_GetPlayerDataStats(int32_t atributo);
UVRIA_JOGO(_ZN12CAnimManager8GetStateEi) extern int32_t uvria_CAnimManager_GetState(int32_t animacao);
UVRIA_JOGO(_ZN7CPlayer15UpdateAnimationEv) extern void uvria_CPlayer_UpdateAnimation(uvria_CPlayer *este);
UVRIA_JOGO(_ZN7CPlayer17UpdateJostlePointEv) extern void uvria_CPlayer_UpdateJostlePoint(uvria_CPlayer *este);
UVRIA_JOGO(_ZN7CPlayer10UpdateIdleEv) extern void uvria_CPlayer_UpdateIdle(uvria_CPlayer *este);
UVRIA_JOGO(_ZN7CPlayer19UpdateBallReactionsEv) extern void uvria_CPlayer_UpdateBallReactions(uvria_CPlayer *este);
UVRIA_JOGO(_ZN7CPlayer19ActionTendSetupDestE8TPoint3D) extern void uvria_CPlayer_ActionTendSetupDest(uvria_CPlayer *este, uvria_TPoint3D destino);
UVRIA_JOGO(_ZN7CPlayer21NewPlayerStateDataNISEiiii) extern void uvria_CPlayer_NewPlayerStateDataNIS(uvria_CPlayer *este, int32_t a, int32_t b, int32_t c, int32_t d);
UVRIA_JOGO(_ZN7CPlayer4FellEib) extern bool uvria_CPlayer_Fell(uvria_CPlayer *este, int32_t rot, bool b);
UVRIA_JOGO(_ZN7CPlayer12SetNextStateEP9TAnimData) extern void uvria_CPlayer_SetNextState(uvria_CPlayer *este, uvria_TAnimData *animacao);
UVRIA_JOGO(_ZN7CPlayer20SetAnimFromStateLocoEiii) extern void uvria_CPlayer_SetAnimFromStateLoco(uvria_CPlayer *este, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_ZN7CPlayer19SetAnimFromStateGenEiii) extern void uvria_CPlayer_SetAnimFromStateGen(uvria_CPlayer *este, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int32_t uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer *este, int32_t atributo, int32_t de, int32_t ate, int32_t minimo, int32_t maximo, int32_t valor);

static int32_t uvria_rumo(const uvria_CPlayer *j, int32_t x, int32_t y)
{
    return uvria_XMATH_ArcTan(j->posicao.y - y, x - j->posicao.x) & (UVRIA_VOLTA - 1);
}

/* distância ao quadrado até o destino, em unidades de 1024 */
static int32_t uvria_distancia2(const uvria_CPlayer *j)
{
    int32_t x = (j->destino.x - j->posicao.x) / 1024, y = (j->destino.y - j->posicao.y) / 1024;
    return x * x + y * y;
}

/* ---- corpo e cabeça ---- */

/* _ZN7CPlayer15AnimBlendNeededEv @002f9704
*/
bool uvria_CPlayer_AnimBlendNeeded(const uvria_CPlayer *este)
{
    return este->quadros > 1;
}

/* _ZN7CPlayer9UpdateRotEv @002f4f68 : vira no máximo 0x80 por quadro, pelo lado mais curto
*/
void uvria_CPlayer_UpdateRot(uvria_CPlayer *este)
{
    int32_t destino = este->rot_destino == -1 ? este->face : este->rot_destino;
    if (destino < 0) return;
    if (uvria_CPlayer_AnimBlendNeeded(este)) {
        int32_t rot = este->rot & (UVRIA_VOLTA - 1), falta = destino - rot;
        if (falta < 0) falta = -falta;
        if (falta > UVRIA_MEIA_VOLTA) {
            falta = UVRIA_VOLTA - falta;
            destino += rot < UVRIA_MEIA_VOLTA ? -UVRIA_VOLTA : UVRIA_VOLTA;
        }
        if (falta >= 0x80) destino = rot < destino ? rot + 0x80 : rot - 0x80;
        destino &= UVRIA_VOLTA - 1;
    }
    este->rot = (uint16_t)destino;
}

/* _ZN7CPlayer13UpdateHeadRotEv @002f4ff0
*/
void uvria_CPlayer_UpdateHeadRot(uvria_CPlayer *este)
{
    if (!este->cabeca_presa && este->bola_distancia > 0x10000 && uvria_tGame.desconhecido_8a00 == 1 && uvria_tGame.desconhecido_8a04 == 1
        && (este->estado == UVRIA_JOGADOR_PARADO || este->estado == 3 || este->estado == UVRIA_JOGADOR_CORRENDO)) {
        int32_t vira = uvria_XMATH_Clamp(((este->face + UVRIA_MEIA_VOLTA - este->rot) & (UVRIA_VOLTA - 1)) - UVRIA_MEIA_VOLTA, -0x800, 0x800);
        if (vira > 0x200 || vira < -0x200) {
            este->cabeca_destino = (int16_t)vira;
            este->cabeca_vira = true;
        }
    }
    if (!este->cabeca_vira) {
        if (este->cabeca_quadros) este->cabeca_quadros--;
        return;
    }
    if (este->cabeca_quadros < 8) este->cabeca_quadros++;
    int32_t destino = uvria_XMATH_Clamp(este->cabeca_destino, -0x800, 0x800);
    if (uvria_CPlayer_AnimBlendNeeded(este)) {
        int32_t rot = este->cabeca_rot, falta = ((destino + UVRIA_MEIA_VOLTA - rot) & (UVRIA_VOLTA - 1)) - UVRIA_MEIA_VOLTA;
        if (falta > -0x40 && falta < 0x40) rot += falta;
        else rot += falta > 0 ? 0x40 : -0x40;
        destino = rot & (UVRIA_VOLTA - 1);
    }
    este->cabeca_rot = (int16_t)destino;
    este->cabeca_vira = false;
}

/* _ZN7CPlayer8UpdateFEEv @002f4f24 */
void uvria_CPlayer_UpdateFE(uvria_CPlayer *este)
{
    uvria_CPlayer_UpdateAnimation(este);
    uvria_CPlayer_UpdateRot(este);
    uvria_CPlayer_UpdateHeadRot(este);
    este->face = -1;
    este->rot_destino = -1;
    este->quadros++;
    este->desconhecido_129 = false;
}

/* _ZN7CPlayer22CancelHeadInputControlEv @002f6348 */
void uvria_CPlayer_CancelHeadInputControl(uvria_CPlayer *este)
{
    este->cabeca_vira = false;
}

/* _ZN7CPlayer13SetHeadRotRelEib @002f6354 */
void uvria_CPlayer_SetHeadRotRel(uvria_CPlayer *este, int32_t rot, bool ja)
{
    este->cabeca_destino = (int16_t)rot;
    este->cabeca_vira = true;
    if (ja) este->cabeca_rot = (int16_t)rot;
}

/* ---- rumo ---- */

/* _ZN7CPlayer10SetPosDestEv @002f5be8 : leva o jogador direto ao destino
*/
void uvria_CPlayer_SetPosDest(uvria_CPlayer *este)
{
    if ((int32_t)sqrt((double)(float)uvria_distancia2(este)) > 256) {
        este->quadros = 0;
        este->mistura = 0;
    }
    este->posicao.x = este->destino.x;
    este->posicao.y = este->destino.y;
}

/* _ZN7CPlayer11SetMoveDestEii @002f5c80 */
void uvria_CPlayer_SetMoveDest(uvria_CPlayer *este, int32_t x, int32_t y)
{
    este->rot_destino = -2;
    este->destino.x = x;
    este->destino.y = y;
}

/* _ZN7CPlayer11SetMoveDestE6TPoint @002f5c94 */
void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *este, uvria_TPoint ponto)
{
    este->rot_destino = -2;
    este->destino = ponto;
}

/* _ZN7CPlayer14SetRotExplicitEi @002f5cc4 */
void uvria_CPlayer_SetRotExplicit(uvria_CPlayer *este, int32_t rot)
{
    este->rot = (uint16_t)rot;
}

/* _ZN7CPlayer6SetRotEib @002f5ccc */
void uvria_CPlayer_SetRot(uvria_CPlayer *este, int32_t rot, bool ja)
{
    este->rot_destino = (int16_t)rot;
    if (ja) este->rot = (uint16_t)rot;
}

/* _ZN7CPlayer6SetRotE6TPointb @002f5cdc */
void uvria_CPlayer_SetRot_ponto(uvria_CPlayer *este, uvria_TPoint ponto, bool ja)
{
    int32_t rot = uvria_rumo(este, ponto.x, ponto.y);
    este->rot_destino = (int16_t)rot;
    if (ja) este->rot = (uint16_t)rot;
}

/* _ZN7CPlayer11GetRotPointE6TPoint @002f5d10 */
int uvria_CPlayer_GetRotPoint(const uvria_CPlayer *este, uvria_TPoint ponto)
{
    return uvria_rumo(este, ponto.x, ponto.y);
}

/* _ZN7CPlayer11GetRotPointE8TPoint3D @002f5e44 */
int uvria_CPlayer_GetRotPoint_3d(const uvria_CPlayer *este, uvria_TPoint3D ponto)
{
    return uvria_rumo(este, ponto.x, ponto.y);
}

/* _ZN7CPlayer10GetRotBallEv @002f5e64 */
int uvria_CPlayer_GetRotBall(const uvria_CPlayer *este)
{
    return uvria_rumo(este, uvria_cBall.posicao.x, uvria_cBall.posicao.y);
}

/* _ZN7CPlayer10GetRotDestEv @002f5e04
*/
int uvria_CPlayer_GetRotDest(const uvria_CPlayer *este)
{
    return este->rot_destino < 0 ? uvria_rumo(este, este->destino.x, este->destino.y) : -1;
}

/* _ZN7CPlayer7SetFaceEi @002f5d30 */
void uvria_CPlayer_SetFace(uvria_CPlayer *este, int32_t rot)
{
    este->face = rot;
}

/* _ZN7CPlayer7SetFaceE6TPoint @002f5d60 */
void uvria_CPlayer_SetFace_ponto(uvria_CPlayer *este, uvria_TPoint ponto)
{
    este->face = uvria_rumo(este, ponto.x, ponto.y);
}

/* _ZN7CPlayer11SetFaceDestEv @002f5d88
*/
void uvria_CPlayer_SetFaceDest(uvria_CPlayer *este)
{
    if (uvria_distancia2(este) > 256) este->face = uvria_rumo(este, este->destino.x, este->destino.y);
}

/* _ZN7CPlayer4StopEi @002f5de0
*/
void uvria_CPlayer_Stop(uvria_CPlayer *este, int32_t face)
{
    este->destino.x = este->posicao.x;
    este->destino.y = este->posicao.y;
    este->rot_destino = -1;
    if (face != -1) este->face = face;
}

/* _ZN7CPlayer11SetSpaceRotEii @002f5f54 : quanto mais perto o obstáculo, mais direções ele ocupa
*/
void uvria_CPlayer_SetSpaceRot(uvria_CPlayer *este, int32_t rot, int32_t distancia)
{
    int32_t meio = (rot + 512) / 1024, lado = distancia > 0xc400 ? 2 : distancia > 0x4000 ? 3 : 4;
    for (int32_t i = meio - lado; i <= meio + lado; i++)
        if (este->espaco[i & 15] > distancia) este->espaco[i & 15] = distancia;
}

/* _ZN7CPlayer15GetMoveDistanceEv @002f5fc8 */
int uvria_CPlayer_GetMoveDistance(const uvria_CPlayer *este)
{
    return uvria_XMATH_Distance((const uvria_TPoint *)&este->posicao, &este->destino);
}

/* ---- preparo ---- */

/* _ZN7CPlayer4InitEv @002f5fd8 */
void uvria_CPlayer_Init(uvria_CPlayer *este)
{
    memset(este, 0, sizeof *este);
    este->animacao = 41;
}

/* _ZN7CPlayer10SetUrgencyEi @002ff160
*/
void uvria_CPlayer_SetUrgency(uvria_CPlayer *este, int32_t urgencia)
{
    este->urgencia_destino = (int16_t)((este->energia + 18750) * urgencia / 56250);
}

/* _ZN7CPlayer13SetupStandardEv @002f6238 */
void uvria_CPlayer_SetupStandard(uvria_CPlayer *este)
{
    este->desconhecido_2c = 0;
    este->desconhecido_2d = 7;
    este->desconhecido_54 = 0;
    este->desconhecido_104 = 1;
    este->desconhecido_105 = este->desconhecido_106 = este->desconhecido_107 = este->pique = 75;
    memset(este->desconhecido_108, 75, sizeof este->desconhecido_108);
    memset(este->desconhecido_10c, 75, sizeof este->desconhecido_10c);
    este->energia = 37500;
    este->desconhecido_102 = 1024;
    uvria_CPlayer_SetUrgency(este, 2048);
}

/* _ZN7CPlayer13SetupOfficialEv @002f6298 */
void uvria_CPlayer_SetupOfficial(uvria_CPlayer *este)
{
    este->desconhecido_54 = (int16_t)uvria_XSYS_Random(100);
    este->pique = este->desconhecido_107 = este->desconhecido_106 = 75;
    este->desconhecido_f8 = 540;
    este->energia = 37500;
    este->desconhecido_102 = 1024;
    este->desconhecido_2c = 2;
}

/* _ZN7CPlayer13SetStateStandEb @002fe6c4
*/
void uvria_CPlayer_SetStateStand(uvria_CPlayer *este, bool forca)
{
    if (este->estado == UVRIA_JOGADOR_PARADO && !forca) return;
    este->estado = UVRIA_JOGADOR_PARADO;
    uvria_CPlayer_SetAnimFromStateLoco(este, -1, -1, 0);
}

/* _ZN7CPlayer5ResetEv @002f62e4 */
void uvria_CPlayer_Reset(uvria_CPlayer *este)
{
    este->destino.x = este->posicao.x;
    este->destino.y = este->posicao.y;
    este->rot_destino = -1;
    uvria_CPlayer_SetStateStand(este, true);
    este->velocidade = uvria_g_vZero3;
    este->desconhecido_128 = este->desconhecido_129 = false;
}

/* ---- ações e animação ---- */

/* _ZN7CPlayer11ClearActionEv @002f8728 */
void uvria_CPlayer_ClearAction(uvria_CPlayer *este)
{
    este->acao = 0;
    este->acao_a = 0;
}

/* _ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION @002f8a90 */
void uvria_CPlayer_ActionTendSetup(uvria_CPlayer *este, uvria_TActionSetup *preparo, int32_t acao)
{
    este->acao = acao;
    este->acao_a = (uint8_t)preparo->a;
    este->acao_b = (uint8_t)preparo->b;
    este->acao_c = 0xff;
    preparo->rot &= UVRIA_VOLTA - 1;
    este->velocidade = preparo->velocidade;
    uvria_CPlayer_SetRot(este, preparo->rot, false);
    este->acao_rot = (int16_t)preparo->rot;
    uvria_CPlayer_ActionTendSetupDest(este, preparo->destino);
}

/* _ZN7CPlayer11GetAnimDataEv @002f913c
*/
uvria_TAnimData *uvria_CPlayer_GetAnimData(const uvria_CPlayer *este)
{
    return &uvria_CAnimManager_s_tAnimData[este->animacao];
}

/* _ZN7CPlayer10ClearBlendEv @002f9718 */
void uvria_CPlayer_ClearBlend(uvria_CPlayer *este)
{
    este->mistura = 0;
}

/* _ZN7CPlayer11SetReactionEiii @002f9a1c : se ainda não pode agir, tenta por mais 30 quadros
*/
bool uvria_CPlayer_SetReaction(uvria_CPlayer *este, int32_t a, int32_t b, int32_t c)
{
    if (uvria_tGame.desconhecido_8aac) return false;
    if (uvria_PLY_ACT_OK(este) == 1) {
        uvria_CPlayer_NewPlayerStateDataNIS(este, a, b, 0, c);
        este->reacao_quadros = 0;
        return true;
    }
    if (este->estado != UVRIA_JOGADOR_CENA) {
        este->reacao_quadros = 30;
        este->reacao[0] = (int16_t)a;
        este->reacao[1] = (int16_t)b;
        este->reacao[2] = (int16_t)c;
    }
    return false;
}

/* _ZN7CPlayer15EnableIdleAnimsEb @002f9d6c */
void uvria_CPlayer_EnableIdleAnims(uvria_CPlayer *este, bool liga)
{
    este->anima_parado = liga;
}

/* _ZN7CPlayer12GetActOKTimeEv @002fa110
*/
int uvria_CPlayer_GetActOKTime(const uvria_CPlayer *este)
{
    int32_t passo = este->passo > 1 ? este->passo : 1;
    int32_t fim = este->estado == UVRIA_JOGADOR_CENA ? 0x10000 : uvria_CAnimManager_s_tAnimData[este->animacao].quadro_livre;
    int32_t falta = (fim - este->quadro) / passo;
    return falta < 0 ? 0 : falta;
}

/* _ZN7CPlayer13GetActionTimeEv @002fa180
*/
int uvria_CPlayer_GetActionTime(const uvria_CPlayer *este)
{
    int32_t passo = este->passo;
    return (uvria_CAnimManager_s_tAnimData[este->animacao].quadro_acao - este->quadro + passo / 2) / (passo > 1 ? passo : 1);
}

/* _ZN7CPlayer11GetAnimTimeEv @002fa1d0
*/
int uvria_CPlayer_GetAnimTime(const uvria_CPlayer *este)
{
    return este->passo ? (0x10000 - este->quadro) / este->passo : 0;
}

/* _ZN7CPlayer4FellE8TPoint3DS0_b @002fd0c8 */
bool uvria_CPlayer_Fell_pontos(uvria_CPlayer *este, uvria_TPoint3D ate, uvria_TPoint3D de, bool b)
{
    return uvria_CPlayer_Fell(este, uvria_XMATH_ArcTan(de.y - ate.y, ate.x - de.x), b);
}

/* _ZN7CPlayer10UpdateFallEv @002fd88c
*/
void uvria_CPlayer_UpdateFall(uvria_CPlayer *este)
{
    if (este->estado != UVRIA_JOGADOR_CAINDO) return;
    if (este->queda == 10) {
        if (--este->espera == 0) uvria_CPlayer_SetNextState(este, uvria_CPlayer_GetAnimData(este));
        return;
    }
    int32_t batida = uvria_CPlayer_GetAnimData(este)->quadro_acao;
    if (este->quadro >= batida && este->quadro < batida + este->passo) uvria_SNDGAME_PlaySFX(19, false);
}

/* _ZN7CPlayer11UpdateLogicEv @002fd3b0
*/
void uvria_CPlayer_UpdateLogic(uvria_CPlayer *este)
{
    if (uvria_NIS_Active(false)) return;
    uvria_CPlayer_UpdateJostlePoint(este);
    uvria_CPlayer_UpdateIdle(este);
    if (este->reacao_quadros) {
        if (uvria_PLY_ACT_OK(este) == 1) {
            uvria_CPlayer_NewPlayerStateDataNIS(este, este->reacao[0], este->reacao[1], 0, este->reacao[2]);
            este->reacao_quadros = 0;
        } else {
            este->reacao_quadros--;
        }
    }
    uvria_CPlayer_UpdateBallReactions(este);
    uvria_CPlayer_UpdateFall(este);
}

/* ---- velocidade ---- */

/* _ZN7CPlayer11IsSprintingEv @002fdbe0
*/
bool uvria_CPlayer_IsSprinting(const uvria_CPlayer *este)
{
    return (este->estado == 1 || este->estado == UVRIA_JOGADOR_CORRENDO || este->estado == 5) && este->urgencia > 2048;
}

/* _ZN7CPlayer10IsStandingEv @002fdc18
*/
bool uvria_CPlayer_IsStanding(const uvria_CPlayer *este)
{
    return este->estado == UVRIA_JOGADOR_PARADO;
}

/* _ZN7CPlayer16SetConstantSpeedEb @002fed44 */
void uvria_CPlayer_SetConstantSpeed(uvria_CPlayer *este, bool liga)
{
    este->velocidade_constante = liga;
}

/* o cansaço tira até 6 pontos do pique */
static int32_t uvria_corrida(uvria_CPlayer *j, int32_t constante, int32_t de, int32_t ate)
{
    if (j->velocidade_constante) return constante;
    int32_t pique = j->pique - j->cansaco / 8, minimo = j->pique - 6;
    return uvria_CPlayer_AttributeInterpolate_Internal(j, 2, de, ate, -1, -1, pique > minimo ? pique : minimo);
}

/* _ZN7CPlayer18GetAverageRunSpeedEv @002fed4c
*/
int uvria_CPlayer_GetAverageRunSpeed(uvria_CPlayer *este)
{
    return uvria_corrida(este, 3471, 3204, 3738);
}

/* _ZN7CPlayer20GetInterceptRunSpeedEv @002fede8
*/
int uvria_CPlayer_GetInterceptRunSpeed(uvria_CPlayer *este)
{
    return uvria_corrida(este, 3471, 3204, 3738);
}

/* _ZN7CPlayer14GetSprintSpeedEv @002feea0
*/
int uvria_CPlayer_GetSprintSpeed(uvria_CPlayer *este)
{
    return uvria_corrida(este, 4138, 3738, 4539);
}

/* _ZN7CPlayer18SetAverageRunSpeedEi @002feda8
*/
void uvria_CPlayer_SetAverageRunSpeed(uvria_CPlayer *este, int32_t velocidade)
{
    const uvria_TPlayerDataStats *s = uvria_CDataBase_GetPlayerDataStats(2);
    este->pique = (uint8_t)uvria_XMATH_InterpolateClamp(velocidade, 3204, 3738, s->minimo, s->maximo);
}

/* _ZN7CPlayer14PlayerMultInitEv @002ff640 : quanto o jogador (que freia) e o alvo andam em cada um dos próximos 321 quadros */
void uvria_CPlayer_PlayerMultInit(void)
{
    int32_t jogador = 1024, alvo = 0, soma_jogador = 0, soma_alvo = 0;
    for (int i = 0; i < 321; i++) {
        jogador = jogador * 96 / 128;
        alvo = (alvo * 96 + 0x8040) / 128;
        uvria_CPlayer_s_iPlayerVelMult[i] = soma_jogador += jogador;
        uvria_CPlayer_s_iTargetVelMult[i] = soma_alvo += alvo;
    }
}

/* ---- troca de estado ---- */

/* _ZN7CPlayer12SetStateLocoEv @002fe6f0
*/
void uvria_CPlayer_SetStateLoco(uvria_CPlayer *este)
{
    if (este->trava_estado) return;
    if ((este->estado == UVRIA_JOGADOR_PARADO || este->estado == 2) && este->mistura >= 4096
        && uvria_CAnimManager_GetState(este->mistura_animacao) == UVRIA_JOGADOR_CORRENDO) {
        uvria_CPlayer_ClearBlend(este);
        este->animacao = este->mistura_animacao;
        este->quadro = este->mistura_quadro;
    }
    este->estado = UVRIA_JOGADOR_CORRENDO;
    uvria_CPlayer_SetAnimFromStateLoco(este, 40, -1, 0);
}

/* _ZN7CPlayer16NewPlayerStateXFEiiii @002ff73c : o estado 6 não entra por aqui
*/
void uvria_CPlayer_NewPlayerStateXF(uvria_CPlayer *este, int32_t estado, int32_t a, int32_t b, int32_t c)
{
    if (este->trava_estado || estado == 6) return;
    este->estado = estado;
    if (estado == UVRIA_JOGADOR_CORRENDO && b != 30) uvria_CPlayer_SetStateLoco(este);
    else uvria_CPlayer_SetAnimFromStateGen(este, a, b, c);
}

/* _ZN7CPlayer15NewPlayerStateXEiii @002ff6d0
*/
void uvria_CPlayer_NewPlayerStateX(uvria_CPlayer *este, int32_t estado, int32_t a, int32_t b)
{
    if (este->trava_estado || estado == 6) return;
    este->estado = estado;
    if (estado == UVRIA_JOGADOR_CORRENDO && b != 30) uvria_CPlayer_SetStateLoco(este);
    else uvria_CPlayer_SetAnimFromStateGen(este, a, b, 0);
}

/* _ZN7CPlayer17NewPlayerStateGenEi @002ff7ac
*/
void uvria_CPlayer_NewPlayerStateGen(uvria_CPlayer *este, int32_t estado)
{
    if (este->estado == estado) return;
    if (estado == UVRIA_JOGADOR_PARADO) {
        uvria_CPlayer_SetStateStand(este, false);
    } else if (estado == UVRIA_JOGADOR_CORRENDO) {
        uvria_CPlayer_SetStateLoco(este);
    } else if (!este->trava_estado) {
        este->estado = estado;
        uvria_CPlayer_SetAnimFromStateGen(este, -1, -1, 0);
    }
}
