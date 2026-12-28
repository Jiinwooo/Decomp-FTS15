/* Substituições que a IA faz durante a partida: lesão, cansaço e placar perdido. */
#include "uvria_Partida_12.h"

typedef struct uvria_CTeamManagement_12 uvria_CTeamManagement_12;
typedef struct { uint8_t gols[2]; } uvria_AgregadoPlacar_12;
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z20GL_CalculateAggScorePh) extern void uvria_GL_CalculateAggScore(uvria_AgregadoPlacar_12 *placar);
UVRIA_JOGO(_ZN5CTeam14GetNumSubsLeftEiib) extern int uvria_CTeam_GetNumSubsLeft(const uvria_Time_12 *este, int32_t a, int32_t b, bool todas);
UVRIA_JOGO(_ZN5CTeam13GetSubPendingEi) extern bool uvria_CTeam_GetSubPending(const uvria_Time_12 *este, int32_t lugar);
UVRIA_JOGO(_ZN5CTeam9IsInjuredEi) extern bool uvria_CTeam_IsInjured(const uvria_Time_12 *este, int32_t lugar);
UVRIA_JOGO(_Z25XMATH_SinInterpolateClampiiiii) extern int32_t uvria_XMATH_SinInterpolateClamp(int32_t v, int32_t a, int32_t b, int32_t inicio, int32_t fim);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_Ficha_12 *uvria_CTeam_GetPlayerInfo(const uvria_Time_12 *este, int32_t lugar);
UVRIA_JOGO(_ZN5CTeam14CanSwapPlayersEii) extern int uvria_CTeam_CanSwapPlayers(const uvria_Time_12 *este, int primeiro, int segundo);
UVRIA_JOGO(_ZN5CTeam11GetPlayerIDEi) extern int uvria_CTeam_GetPlayerID(const uvria_Time_12 *este, int numero);
UVRIA_JOGO(_ZN15CTeamManagement15SwapPlayersByIDEiibii) extern void uvria_CTeamManagement_SwapPlayersByID(uvria_CTeamManagement_12 *este, int a, int b, bool troca, int c, int d);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z17AIGAME_InOpenPlayv) extern bool uvria_AIGAME_InOpenPlay(void);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement_12 *uvria_CTeam_GetTeamMan(const uvria_Time_12 *este);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement_12 *este);

enum { UVRIA_TITULARES_12 = 11, UVRIA_RELACIONADOS_12 = 18, UVRIA_CONDICAO_BAIXA_12 = 0x7f70 };

/* Quem o time que a IA comanda: -1 quando os dois lados são de gente (ou de um jogador só). */
static int uvria_lado_da_troca(void)
{
    if (uvria_tGame.grupos[1].manual && uvria_tGame.grupos[1].individual != 1)
        return 1;
    return uvria_tGame.grupos[0].manual && uvria_tGame.grupos[0].individual != 1 ? 0 : -1;
}

/* Quem está perdendo no agregado só mexe no time a partir do tempo certo. */
static bool uvria_perde_e_ainda_e_cedo(int lado)
{
    const int extra = uvria_tGame.tempo_extra;
    uvria_AgregadoPlacar_12 placar = {{0, 0}};
    uvria_GL_CalculateAggScore(&placar);
    if (placar.gols[lado] >= placar.gols[1 - lado])
        return false;
    if (uvria_tGame.periodo == 1)
        return extra < 1;
    return extra <= 0 && uvria_tGame.periodo == 3;
}

static bool uvria_pode_trocar(const uvria_Time_12 *time)
{
    if (uvria_CTeam_GetNumSubsLeft(time, -1, -1, false) < 1)
        return false;
    for (int i = 0; i < UVRIA_TITULARES_12; i++)
        if (uvria_CTeam_GetSubPending(time, i))
            return false;
    return true;
}

/* O quanto a posição do reserva foge da de quem sai: 0 é a mesma. */
static int uvria_diferenca_de_posicao(const uvria_Ficha_12 *sai, const uvria_Ficha_12 *entra)
{
    if (sai->posicao_natural == entra->posicao_natural)
        return 0;
    if (sai->posicao_natural == entra->posicao)
        return 10;
    if (sai->setor == entra->setor)
        return 20;
    if (!sai->pe == !entra->pe)
        return 30;
    return !sai->setor != !entra->setor ? 200 : 100;
}

static int uvria_fim_do_banco(const uvria_Time_12 *time)
{
    return time->total_jogadores < UVRIA_RELACIONADOS_12 ? time->total_jogadores : UVRIA_RELACIONADOS_12;
}

/* Lesionados primeiro; sem nenhum, de tempos em tempos entram os cansados. */
static int uvria_quem_sai(const uvria_Time_12 *time, int lista[UVRIA_TITULARES_12])
{
    int total = 0;
    for (int i = 0; i < UVRIA_TITULARES_12; i++)
        if (uvria_CTeam_IsInjured(time, i))
            lista[total++] = i;
    if (total || uvria_tGame.minuto - uvria_tGame.minuto_troca < 6)
        return total;
    uvria_tGame.minuto_troca = uvria_tGame.minuto;
    const int chance = uvria_tGame.prorrogacao ? uvria_XMATH_SinInterpolateClamp(uvria_tGame.minuto, 90, 120, 40, 90)
                                              : uvria_XMATH_SinInterpolateClamp(uvria_tGame.minuto, 45, 85, 5, 60);
    if (uvria_XSYS_Random(100) >= chance)
        return 0;
    for (int i = 0; i < UVRIA_TITULARES_12; i++)
        if (uvria_CTeam_GetPlayerInfo(time, i)->condicao <= UVRIA_CONDICAO_BAIXA_12)
            lista[total++] = i;
    return total;
}

static int uvria_quantas_trocas(const uvria_Time_12 *time, int total)
{
    const int restam = uvria_CTeam_GetNumSubsLeft(time, -1, -1, false);
    int trocas = 1;
    if (total >= 2 && restam >= 2 && uvria_XSYS_Random(80) < 10)
        trocas = 2;
    if (trocas > uvria_CTeam_GetNumSubsLeft(time, -1, -1, false))
        trocas = uvria_CTeam_GetNumSubsLeft(time, -1, -1, false);
    return trocas;
}

/* Reserva da linha com a posição mais próxima; no empate, vale o maior sorteio. */
static int uvria_melhor_reserva(const uvria_Time_12 *time, int sai, const uvria_Ficha_12 *ficha)
{
    int escolhido = -1, sorteio = -1, nota = 100;
    for (int i = UVRIA_TITULARES_12; i < uvria_fim_do_banco(time); i++) {
        const uvria_Ficha_12 *reserva = uvria_CTeam_GetPlayerInfo(time, i);
        if (!reserva->setor || !reserva->posicao || uvria_CTeam_CanSwapPlayers(time, sai, i))
            continue;
        const int diferenca = uvria_diferenca_de_posicao(ficha, reserva);
        if (diferenca > nota)
            continue;
        const int agora = uvria_XSYS_Random(100);
        if (agora > sorteio) {
            sorteio = agora;
            nota = diferenca;
            escolhido = i;
        }
    }
    return escolhido;
}

static void uvria_troca_da_lista(uvria_CTeamManagement_12 *gestao, const uvria_Time_12 *time, const int lista[UVRIA_TITULARES_12], int total)
{
    int sai = -1;
    const int trocas = uvria_quantas_trocas(time, total);
    for (int n = 0; n < trocas; n++) {
        int novo;
        do
            novo = lista[uvria_XSYS_Random(total)];
        while (novo == sai);
        sai = novo;
        const uvria_Ficha_12 *ficha = uvria_CTeam_GetPlayerInfo(time, sai);
        if (ficha->id != time->elenco[sai].id)
            continue;
        const int entra = uvria_melhor_reserva(time, sai, ficha);
        if (entra < 0)
            continue;
        const int id_sai = uvria_CTeam_GetPlayerID(time, sai), id_entra = uvria_CTeam_GetPlayerID(time, entra);
        uvria_CTeam_GetPlayerInfo(time, entra);
        uvria_CTeamManagement_SwapPlayersByID(gestao, id_sai, id_entra, false, -1, -1);
    }
}

/* Quem está pior do meio para a frente, ou -1 se todos têm nota cheia. */
static int uvria_pior_em_campo(const uvria_Time_12 *time)
{
    int pior = -1, menor = 100;
    for (int i = 6; i < UVRIA_TITULARES_12; i++) {
        const int nota = uvria_PU_GetPlayerRating_id(uvria_CTeam_GetPlayerInfo(time, i)->id);
        if (nota < menor) {
            menor = nota;
            pior = i;
        }
    }
    return pior;
}

static void uvria_troca_o_pior(uvria_CTeamManagement_12 *gestao, const uvria_Time_12 *time)
{
    const int sai = uvria_pior_em_campo(time);
    if (sai < 0)
        return;
    const uvria_Ficha_12 *ficha = uvria_CTeam_GetPlayerInfo(time, sai);
    if (ficha->id != time->elenco[sai].id)
        return;
    int entra = -1, menor = 100;
    for (int i = UVRIA_TITULARES_12; i < uvria_fim_do_banco(time); i++) {
        const uvria_Ficha_12 *reserva = uvria_CTeam_GetPlayerInfo(time, i);
        if (!reserva->setor || uvria_CTeam_CanSwapPlayers(time, sai, i))
            continue;
        const int diferenca = uvria_diferenca_de_posicao(ficha, reserva);
        const int nota = uvria_XSYS_Random(10) + diferenca;
        if (nota < menor) {
            menor = nota;
            entra = i;
        }
    }
    if (entra < 0)
        return;
    const int id_sai = uvria_CTeam_GetPlayerID(time, sai), id_entra = uvria_CTeam_GetPlayerID(time, entra);
    uvria_CTeamManagement_SwapPlayersByID(gestao, id_sai, id_entra, false, -1, -1);
}

/* _Z26SUB_SubstitutionCPUProcessb @002cebb8 : guarda: sem ninguém com nota abaixo de 100 a original pede a ficha do lugar -1; aqui só salva.
 * Com a bola parada, a IA troca lesionados ou cansados; se foi mandada e perde por três, tira o pior do ataque.
 * O trecho morto refaz o teste do período, que já barrou a função no começo.
*/
void uvria_SUB_SubstitutionCPUProcess(bool manda)
{
    if (uvria_CReplay_Playing() || uvria_NIS_Active(false) || !uvria_tGame.periodo || uvria_AIGAME_InOpenPlay() || uvria_tGame.fase)
        return;
    const int lado = uvria_lado_da_troca();
    if (lado < 0 || uvria_perde_e_ainda_e_cedo(lado))
        return;
    const uvria_Time_12 *time = &uvria_tGame.times[lado];
    uvria_CTeamManagement_12 *gestao = uvria_CTeam_GetTeamMan(time);
    if (!uvria_pode_trocar(time))
        return;
    int lista[UVRIA_TITULARES_12];
    const int total = uvria_quem_sai(time, lista);
    if (total <= 0 && !manda)
        return;
    if (total)
        uvria_troca_da_lista(gestao, time, lista, total);
    else {
        uvria_quantas_trocas(time, total);
        if (uvria_XSYS_Random(4) || uvria_tGame.placar[1 - lado] - uvria_tGame.placar[lado] < 3)
            return;
        uvria_troca_o_pior(gestao, time);
    }
    uvria_CTeamManagement_Save(gestao);
}
