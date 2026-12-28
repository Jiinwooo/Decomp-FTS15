/* Botão de imagem: reage ao toque e reduz o realce enquanto fica solto. */
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;uint8_t desconhecido_a4[0x2a8-0xa4];bool bloqueado;uint8_t reserva[3];float realce;} uvria_CFEPictureMenuButton;
UVRIA_LAYOUT32(uvria_CFEPictureMenuButton,bloqueado,0x2a8);
UVRIA_LAYOUT32(uvria_CFEPictureMenuButton,realce,0x2ac);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent *este,int32_t area);
/* _ZN20CFEPictureMenuButton7ProcessEv @001fb324 */
bool uvria_CFEPictureMenuButton_Process(uvria_CFEPictureMenuButton *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if(uvria_CFEComponent_IsScrolling(&este->peca) || este->bloqueado)return false;
    if(uvria_CFETouchPointer_PressDown() && uvria_CFEComponent_InTouchRect(&este->peca,5)){
        este->realce=1.0f;return true;
    }
    /* Ao subtrair 0,03f, o único zero obtido por cancelamento é +0 no modo padrão; < ou <= dá o mesmo realce. */
    float novo=este->realce-0.03f;este->realce=novo < 0.0f ? 0.0f : novo;return false;
}
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN20CFEPictureMenuButtonD0Ev @001fb960 */
void uvria_CFEPictureMenuButton_destroi_e_apaga(uvria_CFEPictureMenuButton *este)
{uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
