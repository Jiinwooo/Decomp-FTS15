/* Avanço da partida sem desenhar. */
#include "uvria_Partida_12.h"
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN9CGameLoop8RunLogicEv) extern void uvria_CGameLoop_RunLogic(void);

static bool uvria_ainda_preparando(void)
{
    if (uvria_tGame.modo && !uvria_tGame.fase)
        return true;
    return uvria_tGame.modo == 4 && uvria_tGame.fase == 1 && uvria_tGame.tempo <= 2;
}

/* _ZN9CGameLoop27RunLogicUntilNotInInitStateEv @0028bfe8
 * Roda a lógica até a partida sair da preparação, pulando as cenas do caminho.
*/
void uvria_CGameLoop_RunLogicUntilNotInInitState(void)
{
    uvria_tGame.adiantando = 1;
    while (uvria_ainda_preparando()) {
        if (uvria_NIS_Active(false))
            uvria_tGame.controles[0].avanca = 1;
        uvria_CGameLoop_RunLogic();
    }
    uvria_tGame.adiantando = 0;
}
