/* O botão de alternância libera a base comum da interface. */
#include "uvria_CFEButton.h"
UVRIA_JOGO(_ZN9CFEButtonD2Ev) extern uvria_CFEButton *uvria_CFEButton_destroi(uvria_CFEButton *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN23CFETransferToggleButtonD0Ev @0022531c */
void uvria_CFETransferToggleButton_destroi_e_apaga(uvria_CFEButton *este)
{uvria_apaga(uvria_CFEButton_destroi(este));}
