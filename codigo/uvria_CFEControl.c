/* Controle de menu com modo de operação. */
#include "uvria_CFEControl.h"

UVRIA_JOGO(_ZTV10CFEControl) extern const void *const uvria_vt_CFEControl[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);

/* _ZN10CFEControlC1E14EFEControlMode @001deac4 */
uvria_CFEControl *uvria_CFEControl_cria(uvria_CFEControl *este, int32_t modo)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEControl + 2);
    este->modo = modo;
    return este;
}

/* _ZN10CFEControlD1Ev @001deaf8 */
uvria_CFEControl *uvria_CFEControl_destroi(uvria_CFEControl *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

/* _ZN10CFEControlD0Ev @001deafc */
void uvria_CFEControl_destroi_e_apaga(uvria_CFEControl *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN10CFEControl7ProcessEv @001df138 */
void uvria_CFEControl_Process(uvria_CFEControl *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}
