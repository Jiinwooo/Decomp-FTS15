/* Estado do toque lido no início de cada atualização da interface. */
#include "uvria_pontos.h"

UVRIA_JOGO(_Z17XCTRL_TouchGetPosv) extern uvria_TPoint uvria_XCTRL_TouchGetPos(void);
UVRIA_JOGO(_Z21XCTRL_TouchIsTouchingv) extern bool uvria_XCTRL_TouchIsTouching(void);
UVRIA_JOGO(_Z20XCTRL_TouchIsPressedv) extern bool uvria_XCTRL_TouchIsPressed(void);
UVRIA_JOGO(_Z25XCTRL_TouchIsDoubleTappedv) extern bool uvria_XCTRL_TouchIsDoubleTapped(void);
UVRIA_JOGO(_Z21XCTRL_TouchIsReleasedv) extern bool uvria_XCTRL_TouchIsReleased(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ms_bHeldE) extern bool uvria_toque_mantido;
UVRIA_JOGO(_ZN15CFETouchPointer11ms_bPressedE) extern bool uvria_toque_iniciado;
UVRIA_JOGO(_ZN15CFETouchPointer13ms_bDoubleTapE) extern bool uvria_toque_duplo;
UVRIA_JOGO(_ZN15CFETouchPointer12ms_bReleasedE) extern bool uvria_toque_solto;
UVRIA_JOGO(_ZN15CFETouchPointer5ms_fXE) extern float uvria_toque_x;
UVRIA_JOGO(_ZN15CFETouchPointer5ms_fYE) extern float uvria_toque_y;

/* _ZN15CFETouchPointer6UpdateEf @001cd174 */
void uvria_CFETouchPointer_Update(float intervalo)
{
    (void)intervalo;
    uvria_TPoint pos=uvria_XCTRL_TouchGetPos();
    uvria_toque_mantido=uvria_XCTRL_TouchIsTouching();
    uvria_toque_iniciado=uvria_XCTRL_TouchIsPressed();
    uvria_toque_duplo=uvria_XCTRL_TouchIsDoubleTapped();
    uvria_toque_solto=uvria_XCTRL_TouchIsReleased();
    uvria_toque_x=(float)pos.x;
    uvria_toque_y=(float)pos.y;
}
/* _ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_ @001cd2c8 */
void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y)
{
    *x=uvria_toque_x;
    *y=uvria_toque_y;
}
/* _ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint @001cd300 */
void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *pos)
{
    int32_t x=(int32_t)uvria_toque_x, y=(int32_t)uvria_toque_y;
    pos->x=x; pos->y=y;
}
/* _ZN15CFETouchPointer9PressDownEv @001cd3c0 */
bool uvria_CFETouchPointer_PressDown(void){return uvria_toque_iniciado;}
/* _ZN15CFETouchPointer8HeldDownEv @001cd3e0 */
bool uvria_CFETouchPointer_HeldDown(void){return uvria_toque_mantido;}
/* _ZN15CFETouchPointer8ReleasedEv @001cd420 */
bool uvria_CFETouchPointer_Released(void){return uvria_toque_solto;}
