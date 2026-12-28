/* Relógio da partida: placar do tempo, acréscimos e a hora de apitar. */
#include "uvria_CBall.h"
#include "uvria_CMatchSetup.h"
typedef struct { uint8_t desconhecido_00[0x74]; } uvria_JogadorTempo_3;
typedef struct { uint8_t desconhecido_00[0x10ec]; uvria_JogadorTempo_3 *jogadores; uint8_t desconhecido_10f0[8 + UVRIA_PONTEIROS(2)]; } uvria_EquipeTempo_3;
typedef struct {
    int32_t quadro;                                              /* 0x0 */
    uint8_t desconhecido_4[0x283c + UVRIA_PONTEIROS(35)];
    uvria_EquipeTempo_3 equipes[2];
    uint8_t desconhecido_4a30[0x3fd0 + UVRIA_PONTEIROS(52)];
    int32_t fase, situacao;                                      /* 0x8a00 */
    uint8_t desconhecido_8a08[0x30];
    int32_t quadros_fase;                                        /* 0x8a38 */
    uint8_t desconhecido_8a3c[0x4];
    int32_t equipe_com_bola;                                     /* 0x8a40 */
    uint8_t desconhecido_8a44[0x46];
    uint8_t pausado;                                             /* 0x8a8a */
    uint8_t desconhecido_8a8b[0x1a];
    uint8_t cena;                                                /* 0x8aa5 */
    uint8_t desconhecido_8aa6[0x6];
    uint8_t suspenso;                                            /* 0x8aac */
    uint8_t desconhecido_8aad[0xf];
    uint8_t relogio_ligado;                                      /* 0x8abc */
    uint8_t desconhecido_8abd[0x177 + UVRIA_PONTEIROS(2)];
    int32_t distancia_da_bola[2];                                /* 0x8c34 */
    uint8_t desconhecido_8c3c[0x2c + UVRIA_PONTEIROS(6)];
    int32_t distancia_do_gol[2];                                 /* 0x8c68 */
    uint8_t desconhecido_8c70[0x60];
    int32_t mais_perto[2];                                       /* 0x8cd0 */
    uint8_t desconhecido_8cd8[0x49c + UVRIA_PONTEIROS(4)];
    int32_t bola_parada;                                         /* 0x9174 */
    uint8_t desconhecido_9178[0x28];
    int32_t dominio[2];                                          /* 0x91a0 */
    uint8_t desconhecido_91a8[0xc];
    int32_t sem_perigo;                                          /* 0x91b4 */
    uint8_t desconhecido_91b8[0x24];
    int32_t faltam, minuto, ritmo, sobra, acrescimo, minutos_acrescimo; /* 0x91dc */
    char relogio[7];                                             /* 0x91f4 */
    uint8_t desconhecido_91fb[0x9];
    uint8_t tempo, aviso_acrescimo;                              /* 0x9204 */
    uint16_t quadros_mensagem;                                   /* 0x9206 */
    uint8_t desconhecido_9208[0x2];
    uint8_t pode_acabar, prorrogacao;                            /* 0x920a */
    uint8_t desconhecido_920c[0x2ea + UVRIA_PONTEIROS(3)];
    uint8_t acrescimo_cheio;                                     /* 0x94f6 */
} uvria_JogoTempo_3;
UVRIA_LAYOUT32(uvria_JogoTempo_3, fase, 0x8a00);
UVRIA_LAYOUT32(uvria_JogoTempo_3, faltam, 0x91dc);
UVRIA_LAYOUT32(uvria_JogoTempo_3, acrescimo_cheio, 0x94f6);
typedef struct { uint8_t desconhecido_00[0x44]; int32_t com_a_bola; uint8_t desconhecido_48[0x14]; int32_t minutos; } uvria_NumerosJogador_3;
typedef struct { int32_t posse, campo, desconhecido_08[23]; } uvria_NumerosEquipe_3;
typedef struct { uvria_NumerosEquipe_3 equipes[2]; int32_t bola_no_terco[3]; } uvria_NumerosPartida_3;
UVRIA_TAMANHO_FIXO(uvria_NumerosEquipe_3, 100);
UVRIA_JOGO(tGame) extern uvria_JogoTempo_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_NumerosPartida_3 uvria_STAT_tTeamStats;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CGameLoop16GameMessageClearEv) extern void uvria_CGameLoop_GameMessageClear(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern uvria_NumerosJogador_3 *uvria_STAT_GetPlayerStatPointer(int32_t equipe, uvria_JogadorTempo_3 *jogador);
UVRIA_JOGO(_Z19STAT_PlayerValidateP7TPStats) extern void uvria_STAT_PlayerValidate(uvria_NumerosJogador_3 *);
UVRIA_JOGO(_Z17GL_StaminaProcessv) extern void uvria_GL_StaminaProcess(void);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int equipe, bool extra);
enum { UVRIA_PASSOS_SEGUNDO = 120, UVRIA_ACRESCIMO_MAXIMO = 0x348, UVRIA_TERCO_CAMPO = 0x92aab };

static bool relogio_anda(void)
{
    const uint32_t PARADAS = 0x81b4;                /* fases em que a bola está fora de jogo */
    int32_t modo = uvria_CMatchSetup_ms_tInfo.modo, fase = uvria_tGame.fase;
    if (modo == UVRIA_MODO_TREINO || modo == 12 || !uvria_tGame.relogio_ligado || uvria_tGame.pausado || uvria_tGame.suspenso) return false;
    if (uvria_tGame.situacao ? (uint32_t)fase < 16 && PARADAS >> fase & 1 : fase == 5 || fase == 15) return false;
    return !uvria_tGame.cena && !uvria_NIS_Active(false);
}
static uvria_JogadorTempo_3 *jogador_da_lista(int32_t equipe, int32_t qual)
{                                   /* conta de endereço pura: com a lista nula, só o primeiro sai nulo, como na original */
    return (uvria_JogadorTempo_3 *)((uintptr_t)uvria_tGame.equipes[equipe].jogadores + (uintptr_t)(intptr_t)qual * sizeof(uvria_JogadorTempo_3));
}
static void conta_posse(void)
{
    int32_t equipe = uvria_tGame.equipe_com_bola;
    if (uvria_tGame.distancia_da_bola[equipe] < 0x18000) {
        uvria_JogadorTempo_3 *jogador = jogador_da_lista(equipe, uvria_tGame.mais_perto[equipe]);
        uvria_STAT_tTeamStats.equipes[equipe].posse++;
        uvria_NumerosJogador_3 *n = jogador ? uvria_STAT_GetPlayerStatPointer(equipe, jogador) : 0;
        if (n) {
            n->com_a_bola++;
            uvria_STAT_PlayerValidate(n);
        }
    }
    int32_t y = uvria_cBall.posicao.y;
    uvria_STAT_tTeamStats.equipes[y < 1].campo++;
    uvria_STAT_tTeamStats.bola_no_terco[y >= UVRIA_TERCO_CAMPO ? 0 : y > -UVRIA_TERCO_CAMPO ? 1 : 2]++;
}
static void conta_minuto_em_campo(int32_t equipe)
{
    for (int32_t i = 0; i < 11; i++) {
        uvria_JogadorTempo_3 *jogador = jogador_da_lista(equipe, i);
        uvria_NumerosJogador_3 *n = jogador ? uvria_STAT_GetPlayerStatPointer(equipe, jogador) : 0;
        if (!n) continue;
        n->minutos++;
        uvria_STAT_PlayerValidate(n);
    }
}
static bool vira(char *algarismo, char maior)       /* soma um; passou do maior, volta a zero e leva o vai-um */
{
    uint8_t novo = (uint8_t)*algarismo + 1;
    *algarismo = (char)novo;
    if (novo <= (uint8_t)maior) return false;
    *algarismo = '0';
    return true;
}
static void anda_relogio(int32_t faltavam)
{
    int32_t cem = 0;                                /* de 100 minutos em diante o relógio ganha um algarismo */
    char *r = uvria_tGame.relogio;
    int32_t faltam = uvria_tGame.faltam;
    if (uvria_tGame.prorrogacao) {
        int32_t minuto = 15 - faltam / 60 + (uvria_tGame.tempo == 2 ? 90 : 105);
        uvria_tGame.minuto = minuto;
        if (minuto == 100 && faltam == 300) {
            memcpy(r, "100:00", 7);
            cem = 1;
        }
        if (minuto > 100) cem = 1;
    } else uvria_tGame.minuto = 45 - faltam / 60 + (uvria_tGame.tempo ? 45 : 0);
    if (faltavam < 1) r[cem + 3] = r[cem + 4] = '0';
    else if (vira(&r[cem + 4], '9') && vira(&r[cem + 3], '5') && vira(&r[cem + 1], '9')) r[cem]++;
    r[cem + 5] = 0;
}
static void passa_segundo(void)
{
    if (uvria_tGame.faltam > 0 && uvria_tGame.faltam % 60 == 0) {
        conta_minuto_em_campo(0);
        conta_minuto_em_campo(1);
    }
    int32_t faltavam = uvria_tGame.faltam--;
    if (uvria_tGame.fase != 1 && uvria_CMatchSetup_ms_tInfo.modo != 11 && ++uvria_tGame.acrescimo > UVRIA_ACRESCIMO_MAXIMO) uvria_tGame.acrescimo = UVRIA_ACRESCIMO_MAXIMO;
    if (uvria_tGame.acrescimo_cheio) uvria_tGame.acrescimo = UVRIA_ACRESCIMO_MAXIMO;
    anda_relogio(faltavam);
    if (uvria_tGame.faltam == 0) {
        uvria_tGame.minutos_acrescimo = uvria_tGame.acrescimo / 120;
        uvria_tGame.aviso_acrescimo = 3;
    }
}
static void escolhe_apito(int32_t passou)           /* só acaba quando ninguém está atacando, ou quando já passou demais */
{
    if (uvria_tGame.fase != 1 || uvria_tGame.situacao != 1 || uvria_tGame.quadros_fase <= 60) return;
    int32_t quadros = passou * UVRIA_PASSOS_SEGUNDO / uvria_tGame.ritmo, y = uvria_cBall.posicao.y;
    int32_t lado = y > 0;
    if (uvria_cBall.rapidez_plana == 0 && uvria_tGame.bola_parada > 240) uvria_tGame.pode_acabar = 1;
    if ((y < 0 ? -y : y) < 0x50000) uvria_tGame.pode_acabar = 1;
    if (uvria_tGame.dominio[lado] > 120) uvria_tGame.pode_acabar = 1;
    if (quadros < -600 && uvria_tGame.sem_perigo > 600 && uvria_tGame.distancia_do_gol[lado] > 0xc8000) uvria_tGame.pode_acabar = 1;
    if (quadros <= -3601) uvria_tGame.pode_acabar = 1;
}

/* _Z12TIME_Processv @002c2f20

 *        uvria_tGame.cena=0,0,0,0,0,1 uvria_tGame.relogio_ligado=1,1,1,1,0 ret(uvria_NIS_Active)=0,0,0,0,1 uvria_tGame.quadros_mensagem=0,1,2 uvria_CMatchSetup_ms_tInfo.modo=0,1,2,3,7,11,12
 *        uvria_tGame.ritmo=1,30,60,120,240 uvria_tGame.sobra=0,60,119,120,121 uvria_tGame.faltam=-900,-20,-1,0,1,1,1,1,2,60,120,301,300,2700 uvria_tGame.acrescimo=0,0,0,0,0,0,119,120,240,0x347,0x348 uvria_tGame.acrescimo_cheio=0,0,0,1
 *        uvria_tGame.tempo=0..3 uvria_tGame.prorrogacao=0,1 uvria_tGame.relogio=48,53,57 uvria_tGame.mais_perto=0..10 uvria_tGame.equipes.jogadores=[11] uvria_tGame.distancia_da_bola=0,0x17fff,0x18000
 *        uvria_cBall.posicao.y=0,1,-1,0x92aaa,0x92aab,-0x92aaa,-0x92aab,0x4ffff,0x50000,-0x50000 uvria_cBall.rapidez_plana=0,1 uvria_tGame.bola_parada=240,241 uvria_tGame.dominio=0,120,121
 *        uvria_tGame.sem_perigo=600,601 uvria_tGame.distancia_do_gol=0xc8000,0xc8001 uvria_tGame.pode_acabar=0,0,1 uvria_tGame.quadro=0..5 uvria_CMatchSetup_ms_tInfo.duracao_tempo=1..4 */
void uvria_TIME_Process(void)
{
    if (uvria_tGame.quadros_mensagem && --uvria_tGame.quadros_mensagem == 0) uvria_CGameLoop_GameMessageClear();
    if (!relogio_anda()) return;
    if (uvria_tGame.fase == 1) {
        if (uvria_tGame.quadro % uvria_CMatchSetup_ms_tInfo.duracao_tempo == 0) conta_posse();
        uvria_GL_StaminaProcess();
    }
    uvria_tGame.sobra += uvria_tGame.ritmo;
    while (uvria_tGame.sobra >= UVRIA_PASSOS_SEGUNDO) {
        uvria_tGame.sobra -= UVRIA_PASSOS_SEGUNDO;
        passa_segundo();
        int32_t passou = uvria_tGame.acrescimo + uvria_tGame.faltam;
        if (passou >= 0) continue;
        escolhe_apito(passou);
        if (uvria_tGame.pode_acabar) {
            uvria_GL_NewPlayMode(uvria_tGame.tempo & 1 ? 10 : 9, 0, false);
            uvria_tGame.pode_acabar = 0;
        }
    }
}
