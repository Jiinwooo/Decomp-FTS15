/* Controlador das cenas: qual roteiro e quais jogadores para cada situação da partida. */
#include "uvria_CNISInterface.h"
#include "uvria_CMatchSetup.h"
#include "uvria_fts15_libc.h"
typedef struct { uint8_t desconhecido_0[0x2b8]; int32_t jogador, time; } uvria_Destaque_cenas;
UVRIA_LAYOUT_FIXO(uvria_Destaque_cenas, jogador, 0x2b8);
UVRIA_JOGO(tGame) extern uvria_TGame_cenas uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(STAT_tPlayerHUDStats) extern uvria_Destaque_cenas uvria_STAT_tPlayerHUDStats;
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
extern int uvria_CMatchSetup_GetTieWinner(void);
UVRIA_JOGO(_ZN11CMatchSetup23GetPlayerControlOptionsEiR16TControlSettings) extern void uvria_CMatchSetup_GetPlayerControlOptions(int indice, uvria_TControlSettings *sai);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_Z20GL_CalculateAggScorePh) extern int uvria_GL_CalculateAggScore(uint8_t *gols);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z26SUB_GetFirstPendingSubTeamv) extern int uvria_SUB_GetFirstPendingSubTeam(void);
UVRIA_JOGO(_Z20SUB_PendingSubsCounti) extern int uvria_SUB_PendingSubsCount(int time);
UVRIA_JOGO(_Z24SUB_GetSubPlayersByIndexiiRiS_) extern bool uvria_SUB_GetSubPlayersByIndex(int time, int troca, int *a, int *b);
UVRIA_JOGO(_Z18STAT_ManOfTheMatchRiS_) extern void uvria_STAT_ManOfTheMatch(int32_t *time, int32_t *jogador);
UVRIA_JOGO(_ZN5CTeam14GetPlayerIndexEi) extern int uvria_CTeam_GetPlayerIndex(const uvria_CTeam *este, int32_t jogador);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *);
UVRIA_JOGO(_ZN7CNISAct4InitERNS_11TInitParamsE) extern int uvria_CNISAct_Init(uvria_CNISAct_carga *este, const uvria_CNISInitParams *parametros);
UVRIA_JOGO(_ZN7CNISAct15GetCurrentSceneEv) extern uvria_CNISScene_carga *uvria_CNISAct_GetCurrentScene(uvria_CNISAct_carga *ato);
/* ENISAct: a pasta do roteiro. Os nomes seguem a situação que leva a cada uma. */
enum { UVRIA_ATO_TREINO = 0x2e, UVRIA_ATO_GOL_TREINO = 0x2f, UVRIA_ATO_NENHUM = 0x34, UVRIA_ATO_GOL_CONTRA = 0x17 };
enum { UVRIA_JOGO_TIPO_1 = 1, UVRIA_JOGO_COPA = 3, UVRIA_JOGO_TIPO_4 = 4, UVRIA_JOGO_TIPO_5 = 5 };
enum { UVRIA_FASE_PENALTI = 2, UVRIA_FASE_DESTAQUE = 10, UVRIA_FASE_EXPULSAO = 15 };        /* nomes prováveis */
typedef struct { bool torneio, copa, eliminatoria, multijogador; uint8_t lado, gols[2]; } uvria_QuadroNIS;

static int ato_da_intro(const uvria_QuadroNIS *q)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) return UVRIA_ATO_TREINO;
    if (q->copa) return 2;
    if (q->torneio && uvria_CMatchSetup_ms_tInfo.tipo_jogo == UVRIA_JOGO_TIPO_1) return 3;
    return q->torneio && uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament()) != 9;
}
static int ato_do_fim(const uvria_QuadroNIS *q)
{
    int periodo = uvria_tGame.periodo;
    bool unico = uvria_CMatchSetup_ms_tInfo.desconhecido_24 == 1;       /* provável: um tempo só */
    int diferenca = abs(q->gols[q->lado] - q->gols[1 - q->lado]);
    bool acabou = periodo == 3 || (periodo == 1 && (!unico || diferenca));
    if (acabou) {
        if (!diferenca && periodo == 3) return 7;
        if (q->copa || q->eliminatoria) return diferenca ? 0xb : 0xc;
        return diferenca ? 8 : 10;
    }
    if (unico && periodo == 2) return 7;
    if (q->multijogador || !diferenca || !uvria_XSYS_Random(4)) return 6;
    return uvria_XSYS_Random(2) ? 4 : 5;
}
static int ato_da_falta(void)
{
    if (uvria_tGame.marcas_falta & 0x10) return uvria_XSYS_Random(8) ? 0xf : 0x10;
    if (uvria_tGame.times[uvria_tGame.time_faltoso].jogadores[uvria_tGame.jogador_faltoso].desconhecido_6c[2] == 1) return 0x11;
    return uvria_XSYS_Random(10) ? 0xd : 0xe;
}
static int ato_do_gol(const uvria_QuadroNIS *q)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) return UVRIA_ATO_GOL_TREINO;
    if (uvria_tGame.gol_contra) return UVRIA_ATO_GOL_CONTRA;
    int lado = (uvria_tGame.lados_trocados & 1) ^ uvria_tGame.time_lance, vantagem = q->gols[lado] - q->gols[1 - lado];
    int faltam = (uvria_tGame.minuto < 91 ? 90 : 120) - uvria_tGame.minuto;
    if (vantagem < (q->copa ? 4 : q->eliminatoria ? 3 : 2)) return faltam < 6 ? 0x18 : 0x15;
    return uvria_XSYS_Random(4) ? 0x14 : 0x15;
}
static int ato_da_substituicao(void)
{
    int time = uvria_SUB_GetFirstPendingSubTeam(), trocas = uvria_SUB_PendingSubsCount(time), sai, entra;
    bool fim_de_jogo = uvria_tGame.minuto > 80;
    if (trocas == 1) {
        if (!uvria_SUB_GetSubPlayersByIndex(time, 0, &sai, &entra)) return UVRIA_ATO_NENHUM;
        if (uvria_tGame.times[time].jogadores[sai].condicao < 0x47c8) return fim_de_jogo ? 0x20 : 0x1c;      /* cansado */
    }
    return trocas + (fim_de_jogo ? 0x1d : 0x19) - 1;
}
static int ato_do_destaque(void)
{
    int32_t time, jogador;
    if (uvria_tGame.fase == UVRIA_FASE_EXPULSAO) return 0x2a;
    if (uvria_tGame.fase != UVRIA_FASE_DESTAQUE) return 0x2b;
    uvria_STAT_ManOfTheMatch(&time, &jogador);
    return time == (uvria_tGame.gols[0] <= uvria_tGame.gols[1]) ? 0x2c : 0x2d;
}
/* _ZN13CNISInterface14GetActFromTypeE8ENISType @002edde4

 *        ret(uvria_CTournament_GetID)=8,9 uvria_GL_CalculateAggScore.gols=0..4 ret(uvria_GL_CalculateAggScore)=-1,0,1 ret(uvria_XSYS_Random)=0,1,2 uvria_tGame.time_faltoso=0,1 uvria_tGame.jogador_faltoso=0..3 uvria_tGame.gol_contra=0,0,1 uvria_tGame.time_lance=0,1 uvria_tGame.minuto=1,44,79,80,81,86,89,90,91,112,115,119 ret(uvria_SUB_GetFirstPendingSubTeam)=0,1 ret(uvria_SUB_PendingSubsCount)=1,1,2,3 ret(uvria_SUB_GetSubPlayersByIndex)=0,1,1 uvria_SUB_GetSubPlayersByIndex.a=0..3
 *        uvria_tGame.times.jogadores.condicao=0,18375,18376,30000 uvria_tGame.cobranca=-5..5 uvria_tGame.marcou_penalti=0,1 uvria_tGame.penaltis=0..5 ret(uvria_CMatchSetup_GetTieWinner)=0,1 uvria_tGame.titulo=0,1 uvria_tGame.fase=2,10,15 uvria_STAT_ManOfTheMatch.time=0,1 uvria_tGame.gols=0..3 uvria_tGame.marcas_falta=0,16,17 uvria_tGame.times.jogadores.desconhecido_6c=0,1 */
int uvria_CNISInterface_GetActFromType(uvria_CNISInterface *este, uint32_t tipo)
{
    (void)este;
    const uvria_TMatchSetupInfo *info = &uvria_CMatchSetup_ms_tInfo;
    uvria_QuadroNIS q = {.torneio = uvria_CMatchSetup_IsAnyTournMode(), .multijogador = info->multijogador};
    int jogo = info->tipo_jogo;
    q.copa = q.torneio && jogo == UVRIA_JOGO_COPA;
    q.eliminatoria = q.torneio && (jogo == UVRIA_JOGO_TIPO_1 || jogo == UVRIA_JOGO_TIPO_4 || jogo == UVRIA_JOGO_TIPO_5);
    q.lado = q.multijogador ? uvria_tGame.lados_trocados & 1 : uvria_tGame.lado_local;
    int vantagem = uvria_GL_CalculateAggScore(q.gols);
    if (vantagem >= 0) q.gols[vantagem]++;
    switch (tipo) {
        case UVRIA_NIS_INTRO: return ato_da_intro(&q);
        case UVRIA_NIS_FIM: return ato_do_fim(&q);
        case UVRIA_NIS_FALTA: return ato_da_falta();
        case UVRIA_NIS_TIPO_3: return 0x12;
        case UVRIA_NIS_NENHUM: return 0x13;
        case UVRIA_NIS_GOL: return ato_do_gol(&q);
        case UVRIA_NIS_SUBSTITUICAO: return ato_da_substituicao();
        case UVRIA_NIS_TIPO_7: return 0x21;
        case UVRIA_NIS_TIPO_8: return 0x22;
        case UVRIA_NIS_PENALTI: return uvria_tGame.marcou_penalti[uvria_tGame.lados_trocados ^ 1][abs(uvria_tGame.cobranca) - 1] ? 0x23 : 0x24;
        case UVRIA_NIS_TIPO_10: return uvria_tGame.penaltis[1] > uvria_tGame.penaltis[0] ? 0x25 : 0x26;
        case UVRIA_NIS_TITULO: {
            bool nosso = uvria_CMatchSetup_GetTieWinner() == q.lado || q.multijogador;
            return uvria_tGame.titulo ? 0x29 : nosso ? 0x27 : 0x28;
        }
        case UVRIA_NIS_DESTAQUE: return ato_do_destaque();
        case UVRIA_NIS_TIPO_13: return 0x30;
        case UVRIA_NIS_TIPO_14: return 0x31;
        case UVRIA_NIS_TIPO_15: return 0x32;
        case UVRIA_NIS_TIPO_16: return 0x33;
        default: return UVRIA_ATO_NENHUM;
    }
}
static uint8_t capitao(int time)
{
    const uvria_CTeam *t = &uvria_tGame.times[time];
    return (uint8_t)uvria_CTeam_GetPlayerIndex(t, t->papeis[0]);
}
static void um_jogador(uvria_CNISInitParams *p, int equipe, int jogador)
{
    p->quantos_a = 1;
    p->equipe = (uint8_t)equipe;
    p->jogadores[0][0] = (uint8_t)jogador;
}
static void dois_jogadores(uvria_CNISInitParams *p, int equipe, int jogador, int adversario)
{
    um_jogador(p, equipe, jogador);
    p->quantos_b = 1;
    p->jogadores[1][0] = (uint8_t)adversario;
}
enum { UVRIA_TROCAS = 3 };
/* O primeiro do banco da cena que não sai nem está fora do jogo; 0 se não há. */
static int acompanhante(int time, int depois_de, const int *saem, int trocas)
{
    for (int k = depois_de + 1 < 1 ? 1 : depois_de + 1; k < 11; k++) {
        bool sai = false;
        for (int i = 0; i < trocas; i++) sai |= saem[i] == k;
        if (!sai && !uvria_tGame.escalacao[time][k]->trava_estado) return k;
    }
    return 0;
}
static void jogadores_da_troca(uvria_CNISInitParams *p)
{
    int saem[UVRIA_TROCAS] = {0}, entram[UVRIA_TROCAS] = {0}, juntos[UVRIA_TROCAS] = {0};
    int time = uvria_SUB_GetFirstPendingSubTeam(), trocas = uvria_SUB_PendingSubsCount(time);
    uvria_CTeam_GetTeamMan(&uvria_tGame.times[time]);
    p->equipe = (uint8_t)time;
    p->quantos_a = (uint8_t)(trocas * 2);
    if (trocas > UVRIA_TROCAS) trocas = UVRIA_TROCAS;
    for (int i = 0; i < trocas; i++) uvria_SUB_GetSubPlayersByIndex(time, i, &saem[i], &entram[i]);
    for (int i = 0; i < trocas; i++) juntos[i] = acompanhante(time, juntos[i ? i - 1 : 0], saem, trocas);
    for (int i = 0; i < trocas; i++) {
        p->jogadores[0][i * 2] = (uint8_t)saem[i];
        p->jogadores[0][i * 2 + 1] = (uint8_t)juntos[i];
    }
}
static void jogadores_da_intro(uvria_CNISInitParams *p)
{
    uvria_TControlSettings opcoes;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) return;
    int lado = 0;
    if (!uvria_CMatchSetup_ms_tInfo.multijogador) {
        uvria_CMatchSetup_GetPlayerControlOptions(0, &opcoes);
        lado = opcoes.lado != 0;
    }
    int meu = capitao(lado);
    dois_jogadores(p, lado, meu, capitao(lado ^ 1));
}
static void escolhe_jogadores(int tipo, int ato, uvria_CNISInitParams *p)
{
    const uvria_TGame_cenas *g = &uvria_tGame;
    int time;
    switch (tipo) {
        case UVRIA_NIS_INTRO: jogadores_da_intro(p); break;
        case UVRIA_NIS_FIM: p->equipe = (uint8_t)uvria_CMatchSetup_GetTieWinner(); break;
        case UVRIA_NIS_FALTA: case UVRIA_NIS_TIPO_7: dois_jogadores(p, 1 - g->time_lance, g->jogador_faltoso, g->jogador_sofreu); break;
        case UVRIA_NIS_TIPO_3: um_jogador(p, 1 - g->time_lance, g->jogador_faltoso); break;
        case UVRIA_NIS_NENHUM: dois_jogadores(p, 1 - g->time_faltoso, g->jogador_sofreu, g->jogador_faltoso); break;
        case UVRIA_NIS_GOL: um_jogador(p, ato == UVRIA_ATO_GOL_CONTRA ? 1 - g->time_gol : g->time_gol, g->jogador_gol); break;
        case UVRIA_NIS_SUBSTITUICAO: jogadores_da_troca(p); break;
        case UVRIA_NIS_TIPO_8: dois_jogadores(p, 1, g->ordem_cobradores[g->cobrador[g->lados_trocados]], 0); break;
        case UVRIA_NIS_PENALTI: case UVRIA_NIS_TIPO_10: dois_jogadores(p, 1, g->jogador_bola, 0); break;
        case UVRIA_NIS_TITULO:
            time = uvria_CMatchSetup_GetTieWinner() & 0xff;
            p->equipe = (uint8_t)time;
            p->quantos_a = p->quantos_b = 1;
            p->jogadores[0][0] = capitao(time);
            p->jogadores[0][1] = capitao(1 - time);
            break;
        case UVRIA_NIS_DESTAQUE:
            p->quantos_a = 1;
            if (g->fase == UVRIA_FASE_PENALTI) um_jogador(p, g->time_bola, g->jogador_bola);
            else if (g->fase == UVRIA_FASE_EXPULSAO) um_jogador(p, g->time_bola, g->jogador_gol);
            else if (g->fase == UVRIA_FASE_DESTAQUE) um_jogador(p, uvria_STAT_tPlayerHUDStats.time, uvria_STAT_tPlayerHUDStats.jogador);
            break;
        case UVRIA_NIS_TIPO_13: case UVRIA_NIS_TIPO_14: um_jogador(p, g->time_lance, g->jogador_lance); break;
        default: break;
    }
}
/* _ZN13CNISInterface13InitActiveActE7ENISAct @002eea54

 *        uvria_tGame.escalacao.trava_estado=0,0,1 uvria_tGame.fase=2,10,15,3 uvria_tGame.lados_trocados=0,1 uvria_tGame.cobrador=0..10 ret(uvria_CNISAct_Init)=0,1 ret(uvria_CNISAct_GetCurrentScene)=! ret(uvria_CNISAct_GetCurrentScene.avisos)=-1,2,3 */
void uvria_CNISInterface_InitActiveAct(uvria_CNISInterface *este, int ato)
{
    uvria_CNISInitParams p;
    memset(&p, 0, sizeof p);
    escolhe_jogadores(este->tipo, ato, &p);
    este->qual_ato = ato;
    este->inicio = uvria_tGame.lance;
    este->ultimo = uvria_tGame.lance - 1;
    if (uvria_CNISAct_Init(este->ato, &p) != 1) return;
    if (este->aviso_cena) {
        uvria_CNISScene_carga *cena = uvria_CNISAct_GetCurrentScene(este->ato);
        for (int i = 0; i < 2; i++) if (cena->avisos[i] != -1) este->aviso_cena(cena, cena->avisos[i]);
    }
    este->vt->End(este);
}
/* _ZN11CMatchSetup12GetTieWinnerEv @00308f54 : quem leva o confronto: 0 ou 1; no empate, os pênaltis
*/
int uvria_CMatchSetup_GetTieWinner(void)
{
    uint8_t gols[2] = {0, 0};
    uvria_GL_CalculateAggScore(gols);
    int saldo = uvria_tGame.lados_trocados ? gols[1] - gols[0] : gols[0] - gols[1];
    if (saldo) return saldo < 0;
    return uvria_tGame.penaltis[0] <= uvria_tGame.penaltis[1];
}
