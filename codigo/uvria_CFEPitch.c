/* Campo tático com cores por posição e destaque dos onze jogadores. */
#include "uvria_CFEPitch.h"

UVRIA_JOGO(_ZTV8CFEPitch) extern const void *const uvria_vt_CFEPitch[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);

/* _ZN8CFEPitchC1Ev @001fb970 */
uvria_CFEPitch *uvria_CFEPitch_cria(uvria_CFEPitch *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEPitch + 2);
    este->mostrar_nome = true;
    este->mostrar_extra = false;
    este->mostrar_destaques = true;
    este->compacto = false;
    este->mostrar_nota = true;
    este->substituicoes = false;
    este->mostrar_estatisticas = false;
    este->lado = 0;
    este->estatistica = 10;
    este->estatistica_secundaria = 23;
    return este;
}

/* _ZN8CFEPitchD2Ev @001fb9d4 */
uvria_CFEPitch *uvria_CFEPitch_destroi(uvria_CFEPitch *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

/* _ZN8CFEPitchD0Ev @001fb9d8 */
void uvria_CFEPitch_destroi_e_apaga(uvria_CFEPitch *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN8CFEPitch25GetPlayerPosColourFromPosEh @001fcfcc
*/
uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t posicao)
{
    static const uint32_t cores[] = {0xff3264ff, 0xff10c864, 0xffffc832};
    return posicao < 3 ? cores[posicao] : 0xffff323c;
}

/* _ZN8CFEPitch17SetHighlightIndexEib @001fd038
*/
void uvria_CFEPitch_SetHighlightIndex(uvria_CFEPitch *este, int32_t indice, bool ativo)
{
    este->destaques[indice] = ativo;
}

/* _ZN8CFEPitch7ProcessEv @001fd044 */
void uvria_CFEPitch_Process(uvria_CFEPitch *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}
