/* Linha de ajuda: o desenho individual é vazio; a rolagem é da base. */
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;} uvria_CFEHelpText;
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN11CFEHelpText6RenderEv @001e9560 */
void uvria_CFEHelpText_Render(uvria_CFEHelpText *este){(void)este;}
/* _ZN11CFEHelpTextD0Ev @001eaee0 */
void uvria_CFEHelpText_destroi_e_apaga(uvria_CFEHelpText *este){uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
/* _ZN11CFEHelpText7ProcessEv @001eaef0 */
void uvria_CFEHelpText_Process(uvria_CFEHelpText *este){uvria_CFEComponent_Scroller_Process_Component(&este->peca);}
