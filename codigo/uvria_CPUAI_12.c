/* Liga ou desliga a CPU de cada time conforme quem está com a bola. */
#include "uvria_Partida_12.h"
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_Controle_12 *controle, bool total);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_Controle_12 *uvria_GC_GetPlayerControllerFromPlayer(uvria_Atleta_12 *j);

/* Alguém controla o portador deste time: a CPU larga o controle e volta para o goleiro. */
static void cpu_larga(int time)
{
    uvria_GC_ControllerZero(uvria_tGame.grupos[time].cpu, true);
    uvria_tGame.grupos[time].cpu->numero = 0;
    uvria_tGame.grupos[time].cpu->jogador = uvria_tGame.jogadores[time][0];
    uvria_tGame.ia[time].habilita = 0;
}

static void confere_time(int time, const uvria_Atleta_12 *portador, const uvria_Controle_12 *dono)
{
    const uvria_Grupo_12 *grupo = &uvria_tGame.grupos[time];
    if (!grupo->cpu) {
        uvria_tGame.ia[time].habilita = 0;
        return;
    }
    const bool do_time = uvria_tGame.lado == time, outro_controla = dono != grupo->cpu;
    bool larga;
    if (uvria_tGame.modo == 1 && grupo->individual == 1) {
        larga = do_time && outro_controla && portador->posse;
    } else {
        if (grupo->total != 1 && !do_time) return;
        larga = grupo->total != 1 && outro_controla;
    }
    if (larga) cpu_larga(time);
    else uvria_tGame.ia[time].habilita = 1;
}

/* _Z23CPUAI_ValidateCPUActivev @002b2614
*/
void uvria_CPUAI_ValidateCPUActive(void)
{
    uvria_Atleta_12 *portador = uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    const uvria_Controle_12 *dono = uvria_GC_GetPlayerControllerFromPlayer(portador);
    confere_time(0, portador, dono);
    confere_time(1, portador, dono);
}
