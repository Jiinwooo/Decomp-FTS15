/* Remapeamento dos comandos de jogo quando uma linha está selecionada. */
#include "uvria_CFEKeyboardInput.h"
UVRIA_JOGO(_ZTV16CFEKeyboardInput) extern const void *const uvria_vt_CFEKeyboardInput[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void desmontar(uvria_CFEKeyboardInput *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEKeyboardInput+2);
    if(este->tabela){uvria_TabelaTeclas *t=este->tabela;t->peca.vt->destroi_e_apaga(t);este->tabela=NULL;}
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN16CFEKeyboardInputD1Ev @001ee81c
*/
uvria_CFEKeyboardInput *uvria_CFEKeyboardInput_destroi(uvria_CFEKeyboardInput *este){desmontar(este);return este;}
/* _ZN16CFEKeyboardInputD0Ev @001ee870
*/
void uvria_CFEKeyboardInput_destroi_e_apaga(uvria_CFEKeyboardInput *este){desmontar(este);uvria_apaga(este);}
/* _ZN16CFEKeyboardInput6RenderEv @001eea20
*/
void uvria_CFEKeyboardInput_Render(uvria_CFEKeyboardInput *este)
{
    uvria_TabelaTeclas *t=este->tabela;if(t)t->peca.vt->Render(t);
}
