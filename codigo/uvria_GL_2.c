/* Regras e atualização da partida fora das classes. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c - 0x10];
    uint8_t equipe, numero;
    bool trava_estado;
    uint8_t desconhecido_2f;
    int32_t estado;
    int16_t queda;
    uint8_t desconhecido_36[0x60 - 0x36];
    int16_t urgencia;
    uint8_t desconhecido_62[6];
    bool cabeca_presa;
    uint8_t desconhecido_69[0xd0 - 0x69];
    uint32_t bola_distancia;
    uint8_t desconhecido_d4[4];
    int32_t marca_barreira;
    uint8_t desconhecido_dc[0xe8 - 0xdc];
    uvria_TPoint pos_formacao;
    uint8_t desconhecido_f0[0xfc - 0xf0 + UVRIA_PONTEIROS(1)];
    int32_t energia;
    uint8_t desconhecido_100[5], desconhecido_105;
    uint8_t desconhecido_106[0x174 - 0x106];
} uvria_CPlayer_GL_2;
UVRIA_LAYOUT32(uvria_CPlayer_GL_2, marca_barreira, 0xd8);
UVRIA_LAYOUT32(uvria_CPlayer_GL_2, pos_formacao, 0xe8);
UVRIA_LAYOUT32(uvria_CPlayer_GL_2, energia, 0xfc);
UVRIA_TAMANHO32(uvria_CPlayer_GL_2, 0x174);

typedef struct {
    uint8_t desconhecido_0[0xc];
    uvria_CPlayer_GL_2 *jogador;
    int8_t atleta_reserva;
    uint8_t desconhecido_11;
    int8_t atleta_fixo;
} uvria_ControleGL_2;
typedef struct {
    uint8_t desconhecido_0, total, desconhecido_2[2];
    uvria_ControleGL_2 *lista[6];
    int32_t individual;
} uvria_ControlesTime_GL_2;

typedef struct {
    uint8_t desconhecido_0[0x120 + UVRIA_PONTEIROS(1)];
    int32_t nivel;
} uvria_TNivelTime_GL_2;

typedef struct {
    uint8_t desconhecido_0[0xc];
    int32_t modo;
    uint8_t desconhecido_10[8];
    int32_t desconhecido_18, desconhecido_1c;
    bool desconhecido_20;
    uint8_t desconhecido_21[0x2c-0x21];
    int32_t duracao_tempo;
    uint8_t desconhecido_30[0x10f2 - 0x30 + UVRIA_PONTEIROS(4)];
    bool multijogador;
    uint8_t desconhecido_10f3[0x10fc - 0x10f3];
    void *feitos;
} uvria_TMatchSetupInfo_GL_2;
UVRIA_LAYOUT32(uvria_TMatchSetupInfo_GL_2, feitos, 0x10fc);

typedef struct {
    uint32_t quadro;
    int32_t total_jogadores;
    uvria_CPlayer_GL_2 *oficiais[3], *escalacao[2][11];
    uvria_CPlayer_GL_2 *goleiro[2];
    uvria_CPlayer_GL_2 *extras[2][4];
    uint8_t desconhecido_94[0x2840 - 0x94];
    uvria_CTeam times[2];
    uvria_CPlayer_GL_2 jogadores[33];
    uint8_t desconhecido_7a24[0x863c - 0x7a24];
    uint8_t time_controle;
    uint8_t desconhecido_863d[3];
    uvria_ControleGL_2 *controle;
    uint8_t desconhecido_8644[0x89bc - 0x8644 + UVRIA_PONTEIROS(6)];
    uvria_ControlesTime_GL_2 controles_time[2];
    uint8_t desconhecido_89fc;
    bool mudou_fase;
    uint8_t desconhecido_89fe[2];
    int32_t fase, subfase;
    int32_t fase_anterior;
    uvria_TPoint reinicio;
    uint8_t desconhecido_8a14[4];
    int32_t lado_falta, registro_8a1c, tempo_anterior;
    uint8_t desconhecido_8a24[0x8a30 - 0x8a24];
    uvria_TPoint reinicio_anterior;
    int32_t tempo, cobrador, time_reinicio;
    uint8_t desconhecido_8a44[0x8a59 - 0x8a44];
    int8_t registro_8a59, registro_8a5a;
    uint8_t desconhecido_8a5b;
    int32_t registro_8a5c;
    uint8_t desconhecido_8a60[0x8a78 - 0x8a60];
    int8_t registro_8a78;
    uint8_t desconhecido_8a79[3];
    int32_t registro_8a7c;
    int8_t posse_anterior, registro_8a81;
    int8_t registro_8a82;
    uint8_t desconhecido_8a83[0x8a90 - 0x8a83];
    bool estatistica_a, derrota_ausencia;
    uint8_t desconhecido_8a92[0x8a9e - 0x8a92];
    bool estatistica_b;
    uint8_t desconhecido_8a9f;
    bool estatistica_c;
    uint8_t area_saida;
    uint8_t desconhecido_8aa2;
    bool falta_a, falta_b;
    uint8_t desconhecido_8aa5[0x8aab - 0x8aa5];
    bool lados_invertidos, cena;
    uint8_t desconhecido_8aad[0x8ab4 - 0x8aad];
    uint8_t gols[2];
    uint8_t desconhecido_8ab6[8];
    bool narracao;
    uint8_t desconhecido_8abf;
    bool fade;
    uint8_t desconhecido_8ac1[0x8ad0 - 0x8ac1];
    uint16_t bloqueio_narracao;
    uint8_t falta_time, falta_jogador, falta_adversario;
    uint8_t desconhecido_8ad5[3];
    uvria_TPoint pos_falta;
    uint8_t desconhecido_8ae0[8 + UVRIA_PONTEIROS(2)];
    bool falta_c;
    uint8_t desconhecido_8ae9[0x8afc - 0x8ae9];
    bool registro_8afc;
    uint8_t desconhecido_8afd[3];
    int32_t direcao_reinicio;
    uint8_t desconhecido_8b04[0x8c4c - 0x8b04 + UVRIA_PONTEIROS(4)];
    uvria_TNivelTime_GL_2 *nivel_time[2];
    uint8_t desconhecido_8c54[0x8cd0 - 0x8c54];
    int32_t adversario_falta[2];
    uint8_t desconhecido_8cd8[0x9158 - 0x8cd8 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer_GL_2 *jogador_bola;
    uint8_t desconhecido_915c[0x9180 - 0x915c];
    int32_t tempo_defesa[2];
    uint8_t desconhecido_9188[0x91a0 - 0x9188];
    int32_t tempo_ataque[2], registro_91a8;
    uint8_t desconhecido_91ac[0x91b4 - 0x91ac];
    int32_t tempo_posse;
    uint8_t desconhecido_91b8[0x91dc - 0x91b8];
    int32_t minutos_restantes;
    int32_t minuto_atual;
    uint8_t desconhecido_91e4[0x9204 - 0x91e4];
    uint8_t periodo, desconhecido_9205;
    int16_t tempo_mensagem;
    uint8_t desconhecido_9208[3];
    bool prorrogacao;
    uint8_t desconhecido_920c[4];
    uint8_t impedimento_time, impedimento_jogador;
    uint16_t espera_impedimento;
    uint8_t desconhecido_9214[0x9224 - 0x9214];
    int32_t dist_impedimento[2][11];
    uvria_TPoint pos_impedimento[2][11];
    uint8_t desconhecido_932c[0x9350 - 0x932c];
    uint8_t gols_penaltis[2];
    uint8_t resultado_penaltis[16];
    int8_t fase_penaltis, chutes_penaltis;
    uint8_t desconhecido_9364[0x9430 - 0x9364];
    bool estatistica_d;
    uint8_t desconhecido_9431[3];
    int32_t time_penaltis;
    uint8_t desconhecido_9438[0x9440 - 0x9438];
    int8_t ultimo_cobrador, antes_cobradores, cobradores[2][11];
    uint8_t cobradores_definidos[2];
    uint8_t desconhecido_945a[0x946c - 0x945a];
    int32_t deslocamento_goleiro;
    uint8_t desconhecido_9470[0x94b8 - 0x9470 + UVRIA_PONTEIROS(2)];
    void (*mudanca_playmode)(int modo);
} uvria_TGame_GL_2;
UVRIA_LAYOUT32(uvria_TGame_GL_2, escalacao, 0x14);
UVRIA_LAYOUT32(uvria_TGame_GL_2, jogadores, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_GL_2, times[0].jogadores, 0x392c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, controle, 0x8640);
UVRIA_LAYOUT32(uvria_TGame_GL_2, controles_time[0].lista, 0x89c0);
UVRIA_LAYOUT32(uvria_TGame_GL_2, controles_time[1].lista, 0x89e0);
UVRIA_LAYOUT32(uvria_ControleGL_2, atleta_reserva, 0x10);
UVRIA_LAYOUT32(uvria_TGame_GL_2, registro_8a7c, 0x8a7c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, prorrogacao, 0x920b);
UVRIA_LAYOUT32(uvria_TGame_GL_2, reinicio, 0x8a0c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, tempo, 0x8a38);
UVRIA_LAYOUT32(uvria_TGame_GL_2, lados_invertidos, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_GL_2, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_GL_2, direcao_reinicio, 0x8b00);
UVRIA_LAYOUT32(uvria_TGame_GL_2, fase, 0x8a00);
UVRIA_LAYOUT32(uvria_TGame_GL_2, cena, 0x8aac);
UVRIA_LAYOUT32(uvria_TGame_GL_2, dist_impedimento, 0x9224);
UVRIA_LAYOUT32(uvria_TGame_GL_2, pos_impedimento, 0x927c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, gols_penaltis, 0x9350);
UVRIA_LAYOUT32(uvria_TGame_GL_2, chutes_penaltis, 0x9363);
UVRIA_LAYOUT32(uvria_TGame_GL_2, time_penaltis, 0x9434);
UVRIA_LAYOUT32(uvria_TGame_GL_2, cobradores, 0x9442);
UVRIA_LAYOUT32(uvria_TGame_GL_2, deslocamento_goleiro, 0x946c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, minutos_restantes, 0x91dc);
UVRIA_LAYOUT32(uvria_TGame_GL_2, periodo, 0x9204);
UVRIA_LAYOUT32(uvria_TGame_GL_2, nivel_time, 0x8c4c);
UVRIA_LAYOUT32(uvria_TGame_GL_2, jogador_bola, 0x9158);
UVRIA_LAYOUT32(uvria_TGame_GL_2, mudanca_playmode, 0x94b8);
UVRIA_LAYOUT32(uvria_TGame_GL_2, posse_anterior, 0x8a80);
UVRIA_LAYOUT32(uvria_TGame_GL_2, pos_falta, 0x8ad8);

UVRIA_JOGO(tGame) extern uvria_TGame_GL_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo_GL_2 uvria_CMatchSetup_ms_tInfo;

/* _Z15GL_OffsideResetv @002c512c */
void uvria_GL_OffsideReset(void)
{
    for (int i = 0; i < 11; ++i) {
        uvria_tGame.dist_impedimento[0][i] = -0x8000;
        uvria_tGame.dist_impedimento[1][i] = 0x8000;
    }
    uvria_tGame.pos_impedimento[0][0] = (uvria_TPoint){0, 0};
    uvria_tGame.pos_impedimento[1][1] = (uvria_TPoint){0, 0};
    uvria_tGame.espera_impedimento = 0;
}

/* _Z17GL_ClearDribblersv @002dcd28
*/
void uvria_GL_ClearDribblers(void)
{
    for (int i = 0; i < 11; ++i) {
        uvria_tGame.escalacao[0][i]->cabeca_presa = false;
        uvria_tGame.escalacao[1][i]->cabeca_presa = false;
    }
}

/* _Z19GL_OffsideCheckKickii @002c5038
*/
void uvria_GL_OffsideCheckKick(int time, int jogador)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == 7 || uvria_CMatchSetup_ms_tInfo.modo == 12) return;
    if (uvria_tGame.fase != 1 || uvria_tGame.subfase != 1 || uvria_tGame.cena || uvria_tGame.espera_impedimento) return;
    int32_t d = (int32_t)((uint32_t)uvria_tGame.dist_impedimento[time][jogador] * (1u - 2u * time));
    if (d > 0x4000) {
        uvria_tGame.impedimento_time = time;
        uvria_tGame.impedimento_jogador = jogador;
        uvria_tGame.espera_impedimento = 30;
    }
}

/* _Z20GL_ShootoutSetTakersiPi @002cda88
 * Defeito da original: se não encontra o jogador, troca com o byte imediatamente anterior à lista.
*/
void uvria_GL_ShootoutSetTakers(int time, const int *ordem)
{
    int8_t *fila = uvria_tGame.cobradores[time];
    for (int i = 0; i < 11; ++i) {
        if (ordem[i] == -1) continue;
        int j = -1;
        for (int n = 0; n < 11; ++n)
            if (fila[n] == ordem[i]) j = n;
        int8_t *escolhido = j >= 0 ? &fila[j] : time == 0 ? &uvria_tGame.antes_cobradores : &uvria_tGame.cobradores[0][10];
        int8_t anterior = fila[i];
        fila[i] = *escolhido;
        *escolhido = anterior;
    }
}

/* _Z27GL_ShootoutSetTakersDefaultv @002cdb84 */
void uvria_GL_ShootoutSetTakersDefault(void)
{
    for (int i = 0; i < 11; ++i) {
        uvria_tGame.cobradores[0][i] = 10 - i;
        uvria_tGame.cobradores[1][i] = 10 - i;
    }
}

/* _Z24GL_ShootoutCheckFinishedv @002cc450
*/
bool uvria_GL_ShootoutCheckFinished(void)
{
    int chutes = uvria_tGame.chutes_penaltis;
    int fase = uvria_tGame.fase_penaltis;
    if (chutes < 11) {
        if (fase < 0) {
            return (int)uvria_tGame.gols_penaltis[1] - uvria_tGame.gols_penaltis[0] > fase + 6 ||
                   (int)uvria_tGame.gols_penaltis[0] - uvria_tGame.gols_penaltis[1] > fase + 5;
        }
        if (fase <= 0) return false;
        int diff = abs((int)uvria_tGame.gols_penaltis[0] - uvria_tGame.gols_penaltis[1]);
        return diff > (10 - chutes) / 2 && !(chutes & 1);
    }
    int time = uvria_tGame.time_penaltis;
    int diff = abs((int)uvria_tGame.gols_penaltis[time] - uvria_tGame.gols_penaltis[time ^ 1]);
    return diff > (chutes & 1);
}

static unsigned expulsos(int time)
{
    unsigned total = 0;
    const uvria_TPlayerInfo *jogadores = uvria_tGame.times[time].jogadores;
    for (int i = 0; i < 11; ++i) total += jogadores[i].desconhecido_6c[2] > 1;
    return total;
}

/* _Z14GL_ForfeitGamei @002c043c
*/
bool uvria_GL_ForfeitGame(int time)
{
    if (expulsos(time) > 4) return true;
    if (uvria_CMatchSetup_ms_tInfo.multijogador || uvria_tGame.controle->atleta_fixo == -1) return false;
    return uvria_tGame.times[uvria_tGame.time_controle].jogadores[uvria_tGame.controle->atleta_reserva].desconhecido_6c[2] > 1;
}

/* _Z25GL_ShootTakersHaveBeenSetv @002cc5a4 : a original só compara o primeiro cobrador de cada equipe com os demais.
*/
bool uvria_GL_ShootTakersHaveBeenSet(void)
{
    if (uvria_tGame.cobradores[0][0] == uvria_tGame.cobradores[0][1]) return false;
    bool diferentes = true;
    for (int i = 1; i < 11; ++i) {
        diferentes &= uvria_tGame.cobradores[0][i] != uvria_tGame.cobradores[0][0];
        diferentes &= uvria_tGame.cobradores[1][i] != uvria_tGame.cobradores[1][0];
    }
    return diferentes;
}

/* _Z20GL_CalculateAggScorePh @002c21b8
 * Defeito da original: o índice da equipe avança até 11 caso a soma de expulsos não atinja quatro; no jogo só existem duas equipes. O salto final 0x2c2350 exige percorrer 11 estruturas inexistentes e não é um caso válido.
*/
int uvria_GL_CalculateAggScore(uint8_t *placar)
{
    unsigned lado = uvria_tGame.lados_invertidos;
    if (!uvria_CMatchSetup_ms_tInfo.desconhecido_20) {
        placar[0] = uvria_tGame.gols[lado];
        placar[1] = uvria_tGame.gols[lado ^ 1];
    } else {
        int casa_ant = uvria_CMatchSetup_ms_tInfo.desconhecido_18;
        int fora_ant = uvria_CMatchSetup_ms_tInfo.desconhecido_1c;
        placar[0] = uvria_tGame.gols[lado] + (uint32_t)fora_ant;
        placar[1] = uvria_tGame.gols[lado ^ 1] + (uint32_t)casa_ant;
        if (placar[0] == placar[1]) {
            int fora = uvria_tGame.gols[lado ^ 1];
            if (fora != fora_ant) return fora > fora_ant;
            if (uvria_tGame.derrota_ausencia) {
                unsigned total = 0;
                for (int time = 0; time < 2; ++time) {
                    total += expulsos(time);
                    if (total > 3) {
                        ++placar[time ^ 1];
                        break;
                    }
                }
            }
        }
    }
    if (uvria_tGame.cena && !uvria_CMatchSetup_ms_tInfo.desconhecido_20) {
        /* A original repete os dois stores; trocar somente este primeiro índice é equivalente sem alias com os gols. */
        placar[0] = uvria_tGame.gols[lado];
        placar[1] = uvria_tGame.gols[lado ^ 1];
    }
    return -1;
}

UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor, int minimo, int maximo);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao, int distancia);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_GL_2 *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer_GL_2 *jogador, int urgencia);
typedef struct { uvria_TPoint posicao; int32_t z; uvria_TPoint3D passo; } uvria_CBall_GL_2;
UVRIA_JOGO(cBall) extern uvria_CBall_GL_2 uvria_cBall;

/* _Z17GL_StaminaProcessv @002cdc7c
*/
void uvria_GL_StaminaProcess(void)
{
    int duracao = uvria_CMatchSetup_ms_tInfo.duracao_tempo;
    unsigned time = (unsigned)(uvria_tGame.tempo / duracao) & 1u;
    int i = uvria_XSYS_Random(11);
    uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
    if (j->energia < 0x47c7 || j->estado != UVRIA_JOGADOR_CORRENDO) return;
    int fator = (int)(((float)j->desconhecido_105 * -2.5f + 280.0f) / (float)duracao);
    int perda = j->urgencia * fator;
    int reducao = perda / 4096;
    if (i == uvria_tGame.controle->atleta_fixo && time == uvria_tGame.time_controle)
        reducao = perda / 0x5000;
    j->energia = (int32_t)((uint32_t)j->energia - reducao);
    j->energia = uvria_XMATH_Clamp(j->energia, 0x47c7, 0x927c);
    uvria_tGame.times[time].jogadores[i].condicao = j->energia;
}

/* _Z26GL_StaminaReplenishPlayersi @002cddb0
*/
void uvria_GL_StaminaReplenishPlayers(int periodo)
{
    if (periodo >= 5) return;
    int ganho = periodo < 2 ? 0x9c4 : 0x53b;
    for (int time = 0; time < 2; ++time) {
        for (int i = 0; i < 11; ++i) {
            if (uvria_tGame.escalacao[time][i]->energia <= 0x47c6) continue;
            uvria_TPlayerInfo *j = &uvria_tGame.times[time].jogadores[i];
            j->condicao = (int32_t)((uint32_t)j->condicao + ganho);
            j->condicao = uvria_XMATH_Clamp(j->condicao, 0x47c7, 0x927c);
        }
    }
}

/* _Z28GL_CornerBringTeamMateToBallbb @002af754
*/
void uvria_GL_CornerBringTeamMateToBall(bool mira_configurada, bool mira_atual)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == 12) return;
    int time = uvria_tGame.time_reinicio, melhor = -1;
    int32_t menor = INT32_MAX;
    for (int i = 1; i <= 10; ++i) {
        uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
        int32_t dx = (int32_t)((uint32_t)uvria_tGame.reinicio.x - j->posicao.x) / 1024;
        int32_t dy = (int32_t)((uint32_t)uvria_tGame.reinicio.y - j->posicao.y) / 1024;
        int32_t d = (int32_t)((uint32_t)dx * dx + (uint32_t)dy * dy);
        if (i != uvria_tGame.cobrador && d < menor) {
            menor = d;
            melhor = i;
        }
    }
    int rotacao = mira_configurada ? uvria_tGame.direcao_reinicio : uvria_tGame.escalacao[time][uvria_tGame.cobrador]->rot;
    if (!mira_atual) rotacao = ((uint32_t)uvria_XMATH_ArcTan((int32_t)(0u - (uint32_t)uvria_cBall.posicao.y), uvria_cBall.posicao.x) + 0x2000) & 0x3fff;
    uvria_TPoint d = uvria_XMATH_Project(rotacao, 0x28000);
    uvria_TPoint destino;
    destino.x = uvria_XMATH_Clamp((int32_t)((uint32_t)uvria_cBall.posicao.x + d.x), -0x120000, 0x120000);
    destino.y = uvria_XMATH_Clamp((int32_t)((uint32_t)uvria_cBall.posicao.y + d.y), -0x1bc000, 0x1bc000);
    uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][melhor];
    uvria_CPlayer_SetMoveDest_ponto(j, destino);
    uvria_CPlayer_SetUrgency(j, 0x800);
}

UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);

/* _Z25GL_GoallyAssistWithPlayerP6TPoint @002b0830
*/
int uvria_GL_GoallyAssistWithPlayer(uvria_TPoint *posicao)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == 12 || !uvria_tGame.subfase || (uvria_tGame.subfase == 1 && uvria_tGame.tempo < 60))
        return -1;
    int time = uvria_tGame.time_reinicio, melhor = -1, menor = INT32_MAX;
    for (int i = 1; i <= 10; ++i) {
        uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
        if (j->trava_estado) continue;
        int d;
        if (uvria_tGame.fase == 2) {
            uvria_TPoint p = uvria_XMATH_Project(uvria_tGame.direcao_reinicio, 0xa0000);
            p.x = (int32_t)((uint32_t)p.x + uvria_cBall.posicao.x);
            p.y = (int32_t)((uint32_t)p.y + uvria_cBall.posicao.y);
            d = uvria_XMATH_DistanceSq(&p, &j->pos_formacao);
        } else {
            d = uvria_XMATH_DistanceSq(&uvria_cBall.posicao, &j->pos_formacao);
        }
        if (d < menor) {
            menor = d;
            melhor = i;
        }
    }
    if (melhor == -1) return -1;
    uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][melhor];
    uvria_TPoint destino;
    if (uvria_tGame.subfase == 2) {
        destino = (uvria_TPoint){j->posicao.x, j->posicao.y};
    } else {
        destino = j->pos_formacao;
        if (destino.y <= 0x118000) destino.y = 0x118000;
        destino.y = (int32_t)((uint32_t)destino.y * (2u * time - 1u));
        if (abs(destino.x) < 0x80000) destino.x = destino.x > 0 ? 0x80000 : -0x80000;
    }
    uvria_CPlayer_SetMoveDest_ponto(j, destino);
    if (posicao) *posicao = destino;
    return melhor;
}

UVRIA_JOGO(_ZN7CReplay15s_bRecordReplayE) extern bool uvria_CReplay_s_bRecordReplay;
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo, int atraso, int jogador, bool urgente);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern void uvria_GFXFADE_FadeOut(int tipo);

/* _Z15GL_ShootoutInitv @002cd780 */
void uvria_GL_ShootoutInit(void)
{
    if (!uvria_tGame.cena) return;
    uvria_CReplay_s_bRecordReplay = true;
    uvria_tGame.fase_penaltis = uvria_tGame.chutes_penaltis = 0;
    uvria_tGame.ultimo_cobrador = uvria_tGame.antes_cobradores = -1;
    uvria_tGame.cobradores_definidos[0] = uvria_tGame.cobradores_definidos[1] = 0;
    uvria_tGame.gols_penaltis[0] = uvria_tGame.gols_penaltis[1] = 0;
    memset(uvria_tGame.resultado_penaltis, 0xff, sizeof uvria_tGame.resultado_penaltis);
    if (uvria_tGame.narracao) uvria_COMM_PlayCommentary(0x89, 0x40, -1, false);
    if (uvria_tGame.fade) uvria_GFXFADE_FadeOut(0);
}

UVRIA_JOGO(_Z41LOG_SetPieceGetKickTakerIndexFromPlayModeiii) extern int uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(int fase, int time, int numero);

/* _Z30GL_CornerAllowGoalkeeperChargei @002cf9c0
 * Se a fase já era 4 ou 7, o ramo 0x2cfb74 após a segunda comparação de fase só é alcançável por alteração externa concorrente.
*/
bool uvria_GL_CornerAllowGoalkeeperCharge(int time)
{
    if (uvria_tGame.time_reinicio != time || (uvria_tGame.fase != 4 && uvria_tGame.fase != 7) || uvria_tGame.subfase) return false;
    if (!uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(uvria_tGame.fase, time, -1)) return false;
    if (uvria_tGame.fase != 7 && (uvria_tGame.fase != 4 || (int32_t)((uint32_t)uvria_tGame.reinicio.y * (1u - 2u * time)) < 1)) return false;
    unsigned a = uvria_tGame.gols[time], b = uvria_tGame.gols[1 - time];
    if (uvria_CMatchSetup_ms_tInfo.modo == 6) {
        int lado = uvria_tGame.lados_invertidos ^ time;
        a += lado ? uvria_CMatchSetup_ms_tInfo.desconhecido_1c : uvria_CMatchSetup_ms_tInfo.desconhecido_18;
        b += lado ? uvria_CMatchSetup_ms_tInfo.desconhecido_18 : uvria_CMatchSetup_ms_tInfo.desconhecido_1c;
    }
    return a == b - 1 && (uvria_tGame.periodo == 1 || uvria_tGame.periodo == 3) && uvria_tGame.minutos_restantes < 300;
}

typedef struct { uint8_t desconhecido_0[0x32f0]; } uvria_CBallProj_GL_2;
typedef struct { uint8_t desconhecido_0[0x76 + UVRIA_PONTEIROS(4)]; int16_t salto; } uvria_TAnimData_GL_2;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj_GL_2 uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj13GetTimeHeightEi) extern int uvria_CBallProj_GetTimeHeight(uvria_CBallProj_GL_2 *este, int tempo);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_TAnimData_GL_2 *uvria_CPlayer_GetAnimData(const uvria_CPlayer_GL_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer18NewPlayerStateDataEiiii) extern void uvria_CPlayer_NewPlayerStateData(uvria_CPlayer_GL_2 *jogador, int a, int b, int c, int d);

/* _Z26GL_WallPlayersChargeOrJumpv @002b0040
*/
void uvria_GL_WallPlayersChargeOrJump(void)
{
    if (uvria_CBallProj_GetTimeHeight(&uvria_cBallProj, 20) <= 0xc000) return;
    int time = 1 - uvria_tGame.time_reinicio;
    for (int i = 0; i < 11; ++i) {
        uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
        if (j->marca_barreira == 4 && !j->trava_estado && j->queda == 2 && uvria_XSYS_Random(2))
            uvria_CPlayer_NewPlayerStateData(j, 0, 2, uvria_CPlayer_GetAnimData(j)->salto + 10, 0);
    }
}

UVRIA_JOGO(_ZN14CPlayerManager12AvoidPlayersEv) extern void uvria_CPlayerManager_AvoidPlayers(void);

/* _Z22GL_ShootoutMovePlayersb @002cd890
*/
void uvria_GL_ShootoutMovePlayers(bool desvia)
{
    int time_cobra = uvria_tGame.time_reinicio;
    for (int time = 0; time < 2; ++time) {
        int lado = uvria_tGame.lados_invertidos ^ time;
        for (int i = 1; i <= 10; ++i) {
            if (time == time_cobra && i == uvria_tGame.cobrador) continue;
            uvria_TPoint pos = {(lado ? i : -i) * 0x8000, 0};
            uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.escalacao[time][i], pos);
        }
    }
    uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.escalacao[time_cobra][0], (uvria_TPoint){-0xc0000, -0x1a8000});
    if (uvria_tGame.subfase > 0) {
        int sinal = uvria_tGame.escalacao[time_cobra][0]->posicao.y < 0 ? -1 : 1;
        int x = uvria_XMATH_Clamp((int32_t)((uint32_t)uvria_tGame.deslocamento_goleiro * sinal * 0xffffffc0u), -0x5555, 0x5555);
        uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.escalacao[1 - time_cobra][0], (uvria_TPoint){x, -0x1b7000});
    }
    if (desvia) uvria_CPlayerManager_AvoidPlayers();
}

UVRIA_JOGO(_Z20GL_CalculateBackLinev) extern void uvria_GL_CalculateBackLine(void);
UVRIA_JOGO(_Z19GL_OfficialsProcessb) extern void uvria_GL_OfficialsProcess(bool inicia);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_CPlayer_GL_2 *este);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer_GL_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_CPlayer_GL_2 *este, uvria_TPoint ponto);
UVRIA_JOGO(_ZN9CGameLoop13ExcludePlayerEP7CPlayerb) extern void uvria_CGameLoop_ExcludePlayer(uvria_CPlayer_GL_2 *jogador, bool exclui);

/* _Z17GL_OfficialsSetupv @002c47fc
*/
void uvria_GL_OfficialsSetup(void)
{
    uvria_GL_CalculateBackLine();
    uvria_GL_OfficialsProcess(true);
    for (int i = 0; i < 3; ++i) {
        uvria_CPlayer_GL_2 *j = uvria_tGame.oficiais[i];
        uvria_CPlayer_SetPosDest(j);
        uvria_CPlayer_Reset(j);
        uvria_CPlayer_SetFace_ponto(j, uvria_cBall.posicao);
    }
    if (uvria_CMatchSetup_ms_tInfo.modo == 7 || uvria_CMatchSetup_ms_tInfo.modo == 12) {
        for (int i = 0; i < 3; ++i) uvria_CGameLoop_ExcludePlayer(uvria_tGame.oficiais[i], false);
    }
}

UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer_GL_2 *jogador, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_GL_2 *jogador, int rotacao, bool ja);
UVRIA_JOGO(_Z13SUB_CancelSubiiPi) extern bool uvria_SUB_CancelSub(int time, int jogador, int *substituto);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement15SwapPlayersByIDEiibii) extern void uvria_CTeamManagement_SwapPlayersByID(uvria_CTeamManagement *este, int a, int b, bool troca, int c, int d);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int id);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement6VerifyEv) extern void uvria_CTeamManagement_Verify(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CPlayer19SetAnimFromStateGenEiii) extern void uvria_CPlayer_SetAnimFromStateGen(uvria_CPlayer_GL_2 *este, int a, int b, int c);

/* _Z23GL_BookingUpdateSentOffv @002bfd14
*/
void uvria_GL_BookingUpdateSentOff(void)
{
    if (uvria_CReplay_Playing()) return;
    for (int time = 0; time < 2; ++time) {
        uvria_CTeam *equipe = &uvria_tGame.times[time];
        for (int i = 0; i < 11; ++i) {
            uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
            if (equipe->jogadores[i].desconhecido_6c[2] >= 2) {
                int substituto = -1;
                uvria_CGameLoop_ExcludePlayer(j, true);
                int y = (uvria_tGame.area_saida & 15) * 0x10000 * (2 * uvria_tGame.time_reinicio - 1);
                uvria_CPlayer_SetPos(j, 0x3f0000, y, j->posicao.z);
                uvria_CPlayer_SetRot(j, 0x3000, false);
                if (uvria_SUB_CancelSub(time, equipe->jogadores[i].id, &substituto) == 1) {
                    uvria_CTeamManagement *man = uvria_CTeam_GetTeamMan(equipe);
                    uvria_CTeamManagement_SwapPlayersByID(man, equipe->jogadores[i].id, substituto, true, -1, -1);
                    uvria_TPlayerInfo *p = uvria_CTeam_GetPlayerInfoByID(equipe, substituto);
                    uvria_CTeamManagement_Save(uvria_CTeam_GetTeamMan(equipe));
                    equipe->jogadores[i].substituicao &= (uint8_t)~UVRIA_SUB_PENDENTE;
                    p->substituicao &= (uint8_t)~UVRIA_SUB_PENDENTE;
                }
            } else if (j->trava_estado) {
                j->trava_estado = false;
                if ((uint32_t)j->posicao.x + 0x150000 > 0x2a0000) {
                    j->estado = UVRIA_JOGADOR_CORRENDO;
                    j->posicao.x = -0x150000;
                    uvria_CPlayer_SetRot(j, 0x3000, false);
                    uvria_CPlayer_SetAnimFromStateGen(j, -1, -1, 0);
                }
            }
        }
    }
    uvria_CTeamManagement_Verify(uvria_CTeam_GetTeamMan(&uvria_tGame.times[0]));
    uvria_CTeamManagement_Verify(uvria_CTeam_GetTeamMan(&uvria_tGame.times[1]));
}

UVRIA_JOGO(_ZN14CPlayerManager15ResetSprintRateEv) extern void uvria_CPlayerManager_ResetSprintRate(void);
UVRIA_JOGO(_Z14GL_GoallyResetv) extern void uvria_GL_GoallyReset(void);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_CPlayer_GL_2 *jogador, bool liga);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer_GL_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer11ClearActionEv) extern void uvria_CPlayer_ClearAction(uvria_CPlayer_GL_2 *este);
UVRIA_JOGO(_Z18AITEAM_ResetTeamAIi) extern void uvria_AITEAM_ResetTeamAI(int time);
UVRIA_JOGO(_ZN14CPlayerManager13LookAtBallAllEb) extern void uvria_CPlayerManager_LookAtBallAll(bool liga);
UVRIA_JOGO(_Z20CAM_SetAllViewPointsb) extern void uvria_CAM_SetAllViewPoints(bool liga);
UVRIA_JOGO(_Z17GM_CalcPlayerDistv) extern void uvria_GM_CalcPlayerDist(void);
UVRIA_JOGO(_Z23GC_SelectPlayerNewScenev) extern void uvria_GC_SelectPlayerNewScene(void);
UVRIA_JOGO(_ZN9CGameLoop16GameMessageClearEv) extern void uvria_CGameLoop_GameMessageClear(void);
UVRIA_JOGO(_ZN7CReplay5ResetEb) extern void uvria_CReplay_Reset(bool liga);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool a);
UVRIA_JOGO(_Z10CPUAI_Initv) extern void uvria_CPUAI_Init(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z24CM_SaveCurrentMatchStatev) extern void uvria_CM_SaveCurrentMatchState(void);

/* _Z11GL_NewSceneb @002c8a54
*/
void uvria_GL_NewScene(bool ignora_controles)
{
    uvria_GFXFADE_FadeOut(0);
    uvria_CPlayerManager_ResetSprintRate();
    uvria_GL_OfficialsSetup();
    uvria_GL_BookingUpdateSentOff();
    uvria_GL_GoallyReset();
    for (int i = 0; i < uvria_tGame.total_jogadores; ++i) {
        uvria_CPlayer_GL_2 *j = &uvria_tGame.jogadores[i];
        if (!j->trava_estado) {
            uvria_CPlayer_SetStateStand(j, true);
            uvria_CPlayer_ClearBlend(j);
            uvria_CPlayer_ClearAction(j);
        }
    }
    uvria_GL_ClearDribblers();
    uvria_AITEAM_ResetTeamAI(0);
    uvria_AITEAM_ResetTeamAI(1);
    uvria_CPlayerManager_LookAtBallAll(true);
    uvria_CAM_SetAllViewPoints(true);
    if (!ignora_controles) {
        uvria_GM_CalcPlayerDist();
        uvria_GC_SelectPlayerNewScene();
    }
    if (uvria_tGame.tempo_mensagem < 30) uvria_CGameLoop_GameMessageClear();
    uvria_CReplay_Reset(false);
    uvria_GC_ControllerZeroAll(true);
    uvria_CPUAI_Init();
    uvria_tGame.registro_8a5c = 0;
    uvria_tGame.registro_8a5a = -1;
    uvria_tGame.registro_8a59 = -1;
    uvria_tGame.registro_8a78 = -1;
    uvria_tGame.registro_8a82 = -1;
    uvria_tGame.registro_8a7c = -1;
    uvria_tGame.posse_anterior = -1;
    uvria_tGame.registro_8a81 = -1;
    if (!uvria_NIS_Active(true)) uvria_CM_SaveCurrentMatchState();
}

UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool auto_selecao, uvria_ControleGL_2 *controle);

/* _Z18GL_ValidatePlayersv @002be22c
*/
void uvria_GL_ValidatePlayers(void)
{
    uvria_GL_BookingUpdateSentOff();
    for (int time = 0; time < 2; ++time) {
        uvria_ControlesTime_GL_2 *grupo = &uvria_tGame.controles_time[time];
        for (int i = 0; i < grupo->total; ++i) {
            uvria_ControleGL_2 *c = grupo->lista[i];
            c->jogador = uvria_tGame.escalacao[time][c->atleta_reserva];
            if (c->jogador->trava_estado) uvria_GC_SelectPlayerReSelect(false, c);
        }
    }
    int time = uvria_tGame.time_reinicio;
    if (uvria_tGame.escalacao[time][uvria_tGame.cobrador]->trava_estado)
        uvria_tGame.cobrador = uvria_tGame.controles_time[time].lista[0]->atleta_reserva;
}

UVRIA_JOGO(_Z12STAT_IncGoaliP11TPlayerInfobbbbi) extern void uvria_STAT_IncGoal(int time, uvria_TPlayerInfo *jogador, bool a, bool b, bool c, bool d, int minuto);

/* _Z22GL_ForfeitGameSetScorei @002c0594
*/
void uvria_GL_ForfeitGameSetScore(int time)
{
    int vencedor = 1 - time;
    if (uvria_tGame.cena) {
        while ((int)uvria_tGame.gols_penaltis[vencedor] - uvria_tGame.gols_penaltis[time] < 3)
            ++uvria_tGame.gols_penaltis[vencedor];
    } else {
        int limite = uvria_tGame.prorrogacao ? 119 : 89;
        while ((int)uvria_tGame.gols[vencedor] - uvria_tGame.gols[time] < 3) {
            ++uvria_tGame.gols[vencedor];
            int jogador = uvria_XSYS_Random(10) + 1;
            int minuto = uvria_tGame.minuto_atual + uvria_XSYS_Random(limite - uvria_tGame.minuto_atual) + 1;
            uvria_STAT_IncGoal(vencedor, &uvria_tGame.times[vencedor].jogadores[jogador], uvria_tGame.estatistica_a,
                              uvria_tGame.estatistica_d, uvria_tGame.estatistica_b, uvria_tGame.estatistica_c, minuto);
            ++uvria_tGame.times[vencedor].jogadores[jogador].desconhecido_6c[0];
        }
    }
}

UVRIA_JOGO(_Z17STAT_PassCheckEndv) extern void uvria_STAT_PassCheckEnd(void);
UVRIA_JOGO(_Z12STAT_ShotEndb) extern void uvria_STAT_ShotEnd(bool gol);
UVRIA_JOGO(_ZN7CReplay17s_bAutoReplayDoneE) extern bool uvria_CReplay_s_bAutoReplayDone;
UVRIA_JOGO(_Z20AITEAM_ResetPlayerAIb) extern void uvria_AITEAM_ResetPlayerAI(bool liga);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
UVRIA_JOGO(_ZN10CGameFeats18ProcessResultFeatsEv) extern void uvria_CGameFeats_ProcessResultFeats(void *este);

/* _Z19GL_SetupNewPlayMode9EPlayMode @002c86d4
*/
void uvria_GL_SetupNewPlayMode(int fase)
{
    if (uvria_tGame.fase == fase) return;
    uvria_tGame.registro_91a8 = 0;
    if (uvria_tGame.mudanca_playmode) uvria_tGame.mudanca_playmode(fase);
    if (fase != 3 && fase != 8) uvria_tGame.jogador_bola = NULL;
    uvria_tGame.fase_anterior = uvria_tGame.fase;
    uvria_tGame.tempo_anterior = uvria_tGame.tempo;
    uvria_tGame.subfase = fase == 1;
    uvria_tGame.tempo = uvria_tGame.registro_8a1c = 0;
    uvria_tGame.mudou_fase = true;
    uvria_tGame.registro_8afc = false;
    uvria_tGame.fase = fase;
    uvria_STAT_PassCheckEnd();
    if ((uvria_tGame.fase_anterior & ~1) != 4) uvria_STAT_ShotEnd(false);
    uvria_CReplay_s_bAutoReplayDone = false;
    if (fase == 1) return;
    if (uvria_CMatchSetup_ms_tInfo.modo != 12 && (fase != 6 || uvria_CMatchSetup_ms_tInfo.modo == 7)) {
        uvria_AITEAM_ResetTeamAI(0);
        uvria_AITEAM_ResetTeamAI(1);
        uvria_AITEAM_ResetPlayerAI(true);
    }
    uvria_ACT_PassCancel();
    uvria_GL_ClearDribblers();
    if (uvria_CMatchSetup_ms_tInfo.modo != 10) uvria_GC_ControllerZeroAll(false);
    if (fase == 10) uvria_CGameFeats_ProcessResultFeats(uvria_CMatchSetup_ms_tInfo.feitos);
}

UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_GL_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer_GL_2 *jogador, int face);
UVRIA_JOGO(_ZN12CAnimManager16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_CPlayer_GL_2 *jogador, int modo);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_CPlayer_GL_2 *este, int a, int b, int c);

static void espera_goleiro(uvria_CPlayer_GL_2 *j)
{
    bool segurava = uvria_tGame.fase_anterior == 3;
    if (segurava) {
        if (j->bola_distancia >= 0x8000) return;
        uvria_TPoint3D p = uvria_CAnimManager_GetHandsPosition(j, 3);
        uvria_cBall.posicao = (uvria_TPoint){p.x,p.y};
        uvria_cBall.z = p.z;
        uvria_cBall.passo = (uvria_TPoint3D){0,0,0};
        if (j->estado == 0 && j->queda != 3) uvria_CPlayer_NewPlayerStateX(j, 0, -2, 3);
    } else if (j->estado == 0 && j->queda == 3) {
        uvria_CPlayer_NewPlayerStateX(j, 0, -2, 0);
    }
}

/* _Z14GL_IdleProcessv @002c7df0
*/
void uvria_GL_IdleProcess(void)
{
    for (int time = 0; time < 2; ++time) {
        for (int i = 0; i < 11; ++i) {
            uvria_CPlayer_GL_2 *j = uvria_tGame.escalacao[time][i];
            if (uvria_PLY_RUN_OK(j) == 1) {
                if (j->estado) uvria_CPlayer_SetStateStand(j, false);
                uvria_CPlayer_Stop(j,j->rot);
            }
        }
        espera_goleiro(uvria_tGame.goleiro[time]);
    }
}

UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);

/* _Z18GL_PossessionCheckv @002d733c
*/
void uvria_GL_PossessionCheck(void)
{
    int time = uvria_tGame.time_reinicio;
    if (!uvria_tGame.bloqueio_narracao) {
        if (uvria_tGame.tempo_ataque[time] == 120 &&
            uvria_XMATH_DistanceSq(&uvria_cBall.posicao, &uvria_G_vGoalPos[1 - time]) < 0x31000 &&
            abs(uvria_cBall.posicao.x) < 0x50000)
            uvria_COMM_PlayCommentary(0x84, 0x44, -1, false);
        if (uvria_tGame.tempo_defesa[1 - time] == 900 &&
            (int32_t)((uint32_t)uvria_cBall.posicao.y * (1u - 2u * time)) > 0x78000)
            uvria_COMM_PlayCommentary(0x85, 0x44, -1, false);
    }
    if (uvria_tGame.posse_anterior != -1 && uvria_tGame.posse_anterior != time && uvria_tGame.fase == 1 && uvria_tGame.tempo >= 61) {
        uvria_tGame.tempo_posse = 0;
    } else if (uvria_tGame.tempo_posse == 15 && uvria_tGame.nivel_time[time]->nivel < uvria_tGame.nivel_time[1 - time]->nivel) {
        if (uvria_XSYS_Random(100) < 50) uvria_SNDGAME_Crowd_PlayReaction(8);
        else if ((int32_t)((uint32_t)uvria_cBall.posicao.y * (2u * time - 1u)) > 0x128000 && abs(uvria_cBall.posicao.x) < 0xb0000) {
            uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2) + 4);
        }
    }
    uvria_tGame.posse_anterior = time;
}

UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int time, bool extra);
UVRIA_JOGO(_Z19GL_FreeKickIsDirect6TPoint) extern void uvria_GL_FreeKickIsDirect(uvria_TPoint ponto);
UVRIA_JOGO(_Z17GL_BookingIsValidii) extern bool uvria_GL_BookingIsValid(int time, int jogador);
typedef struct uvria_CNISScene uvria_CNISScene;
UVRIA_JOGO(_Z20FOUL_BookingCallbacki) extern void uvria_FOUL_BookingCallback(int modo);
UVRIA_JOGO(_Z26NISCallback_BookingProcessP9CNISScenei) extern void uvria_NISCallback_BookingProcess(uvria_CNISScene *cena, int modo);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo, void (*inicio)(int), void (*processa)(uvria_CNISScene *, int), int indice, bool a, bool b);

/* _Z24GL_GoalkeeperCheckInAreav @002d4340
 * O bloco 0x2d4418-0x2d4430 só ocorre se a variável da pilha for o próprio campo de um global; endereços distintos na execução válida.
*/
bool uvria_GL_GoalkeeperCheckInArea(void)
{
    int anterior = uvria_tGame.time_reinicio;
    if (abs(uvria_cBall.posicao.x) <= 0xb0000 && abs(uvria_cBall.posicao.y) >= 0x128000) return false;
    if (uvria_GL_NewPlayMode(4, anterior ^ 1, false) != 1) return false;
    uvria_tGame.time_reinicio ^= 1;
    uvria_tGame.reinicio = uvria_cBall.posicao;
    uvria_tGame.reinicio_anterior = uvria_tGame.reinicio;
    (void)uvria_GL_FreeKickIsDirect(uvria_tGame.reinicio);
    uvria_tGame.pos_falta = uvria_tGame.reinicio;
    uvria_tGame.falta_time = 1 - uvria_tGame.time_reinicio;
    uvria_tGame.falta_adversario = uvria_tGame.adversario_falta[uvria_tGame.time_reinicio];
    uvria_tGame.falta_jogador = 0;
    uvria_tGame.falta_c = uvria_tGame.falta_a = uvria_tGame.falta_b = false;
    if (uvria_GL_BookingIsValid(anterior, 0)) {
        uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2) + 6);
        uvria_tGame.area_saida = 0;
        uvria_NIS_Start(2, uvria_FOUL_BookingCallback, uvria_NISCallback_BookingProcess, -1, false, false);
        uvria_tGame.lado_falta = uvria_tGame.reinicio.y > 0;
        uvria_tGame.reinicio.y = (int32_t)((uint32_t)uvria_tGame.reinicio.y + (uvria_tGame.lado_falta ? -0x28000 : 0x28000));
        uvria_tGame.falta_b = true;
    }
    return true;
}
