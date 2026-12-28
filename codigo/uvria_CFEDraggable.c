/* O componente arrastável não tem recursos próprios a liberar. */
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;} uvria_CFEDraggable;
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN12CFEDraggableD1Ev @001e05c4 */
uvria_CFEDraggable *uvria_CFEDraggable_destroi(uvria_CFEDraggable *este)
{return (uvria_CFEDraggable *)uvria_CFEComponent_destroi(&este->peca);}
/* _ZN12CFEDraggableD0Ev @001e05c8 */
void uvria_CFEDraggable_destroi_e_apaga(uvria_CFEDraggable *este)
{uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
