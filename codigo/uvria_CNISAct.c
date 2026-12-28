/* Ato de uma sequência: cenas, duração e jogadores que disparam a ação. */
#include "uvria_CNISAct.h"

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    void *escalacao[22];
} uvria_TGame_ato;
UVRIA_LAYOUT32(uvria_TGame_ato, escalacao, 0x14);
UVRIA_JOGO(tGame) extern uvria_TGame_ato uvria_tGame;
UVRIA_JOGO(_ZN9CNISScene3EndEv) extern void uvria_CNISScene_End(uvria_CNISScene_ato *cena);
UVRIA_JOGO(_ZN7CNISAct18RestoreGameObjectsEv) extern void uvria_CNISAct_RestoreGameObjects(uvria_CNISAct *este);

/* _ZN7CNISActD1Ev @002de090
*/
uvria_CNISAct *uvria_CNISAct_destroi(uvria_CNISAct *este)
{
    for (int i = 0; i < este->total; ++i)
        if (este->cenas[i]) este->cenas[i] = NULL;
    if (este->dados) este->dados = NULL;
    return este;
}
/* _ZN7CNISAct3EndEv @002de450
*/
void uvria_CNISAct_End(uvria_CNISAct *este)
{
    int ultima = este->total - 1;
    int i = este->atual < ultima ? este->atual : ultima;
    if (este->cenas[i]) uvria_CNISScene_End(este->cenas[i]);
    uvria_CNISAct_RestoreGameObjects(este);
}
static unsigned time_do_gatilho(const uvria_CNISAct *este, int adversario)
{
    return adversario ? 1u - este->grupos[2].primeiro : este->grupos[2].primeiro;
}
/* _ZNK7CNISAct14GetTriggerTeamEi @002de698 */
unsigned uvria_CNISAct_GetTriggerTeam(const uvria_CNISAct *este, int adversario)
{
    return time_do_gatilho(este, adversario);
}
/* _ZNK7CNISAct16GetTriggerPlayerEii @002de6a8
*/
void *uvria_CNISAct_GetTriggerPlayer(const uvria_CNISAct *este, int indice, int grupo)
{
    if ((unsigned)grupo > 2) return NULL;
    const uvria_GrupoGatilho *gatilho = &este->grupos[grupo];
    unsigned numero = indice ? gatilho->demais[indice-1] : gatilho->primeiro;
    if (numero > 10) return NULL;
    return uvria_tGame.escalacao[time_do_gatilho(este, grupo) * 11 + numero];
}
/* _ZN7CNISAct14GetTotalLengthEv @002de754
*/
int uvria_CNISAct_GetTotalLength(const uvria_CNISAct *este)
{
    int duracao = 0;
    for (int i = 0; i < este->total; ++i) duracao += este->cenas[i]->duracao;
    return duracao;
}
/* _ZN7CNISAct15GetCurrentSceneEv @002dea38
*/
uvria_CNISScene_ato *uvria_CNISAct_GetCurrentScene(uvria_CNISAct *este)
{
    return este->cenas[este->atual];
}
