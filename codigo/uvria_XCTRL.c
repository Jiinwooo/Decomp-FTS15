/* Entrada local e amostras de controle usadas pela lógica da partida. */
#include "uvria_XCTRL.h"
UVRIA_JOGO(s_tInputData) extern uvria_TControlInput uvria_s_tInputData[2];
UVRIA_JOGO(s_tHWInputData) extern uvria_TControlInput uvria_s_tHWInputData[2];
UVRIA_JOGO(_Z15XCTRL_TouchInitv) extern void uvria_XCTRL_TouchInit(void);
UVRIA_JOGO(_Z20XCTRL_TouchProcessHWv) extern void uvria_XCTRL_TouchProcessHW(void);
UVRIA_JOGO(_Z25XCTRL_TouchProcessHWExtrav) extern void uvria_XCTRL_TouchProcessHWExtra(void);
UVRIA_JOGO(_Z38XCTRL_ExpandFromCompressedKeyShareDataiP23TKeyshareControllerData) extern void uvria_XCTRL_ExpandFromCompressedKeyShareData(int controle, uvria_TKeyshareControle *pacote);
UVRIA_JOGO(_Z30XCTRL_CompressIntoKeyShareDataP23TKeyshareControllerDataP13TControlInput) extern void uvria_XCTRL_CompressIntoKeyShareData(uvria_TKeyshareControle *pacote,const uvria_TControlInput *entrada);
/* _Z10XCTRL_Initv @001a56a4 */
void uvria_XCTRL_Init(void)
{
    uvria_XCTRL_TouchInit();
}
/* _Z44XCTRL_InputXExpandFromCompressedKeyShareDataiP23TKeyshareControllerData @001a56a8 */
void uvria_XCTRL_InputXExpandFromCompressedKeyShareData(int controle, uvria_TKeyshareControle *pacote)
{
    uvria_XCTRL_ExpandFromCompressedKeyShareData(controle, pacote);
}
/* _Z36XCTRL_InputXCompressIntoKeyShareDataP23TKeyshareControllerDatai @001a57c0
*/
void uvria_XCTRL_InputXCompressIntoKeyShareData(uvria_TKeyshareControle *pacote, int controle)
{
    uvria_XCTRL_CompressIntoKeyShareData(pacote, &uvria_s_tInputData[controle]);
}
/* _Z15XCTRL_ProcessHWv @001a58e8 */
void uvria_XCTRL_ProcessHW(void)
{
    uvria_XCTRL_TouchProcessHW();
    uvria_XCTRL_TouchProcessHWExtra();
}
/* _Z27XCTRL_Process_ClearTriggersv @001a5a9c */
void uvria_XCTRL_Process_ClearTriggers(void)
{
    for (int c = 0; c < 2; ++c) {
        uvria_TControlInput *entrada = &uvria_s_tInputData[c];
        entrada->pressionado = 0;
        entrada->solto = 0;
        for (int i = 0; i < 4; ++i) entrada->gatilhos[i] = 0;
    }
}
/* _Z20XCTRL_GetAnalogueRoti @001a5d98
*/
int uvria_XCTRL_GetAnalogueRot(int controle)
{
    return uvria_s_tInputData[controle].rotacao;
}
/* _Z22XCTRL_GetAnaloguePoweri @001a5dc0
*/
int uvria_XCTRL_GetAnaloguePower(int controle)
{
    return uvria_s_tInputData[controle].forca;
}
/* _Z17XCTRL_GetDeekTypei @001a5de8
*/
int uvria_XCTRL_GetDeekType(int controle)
{
    return uvria_s_tInputData[controle].drible;
}
/* _Z21XCTRL_GetGameTouchPosi @001a5e10
*/
uvria_TPoint uvria_XCTRL_GetGameTouchPos(int controle)
{
    return uvria_s_tInputData[controle].toque;
}
/* _Z20XCTRL_GetGameDownPosi @001a5e44
*/
uvria_TPoint uvria_XCTRL_GetGameDownPos(int controle)
{
    return uvria_s_tInputData[controle].inicio;
}
/* _Z25XCTRL_GetGameTouchPressedi @001a5e78
*/
uint8_t uvria_XCTRL_GetGameTouchPressed(int controle)
{
    return uvria_s_tInputData[controle].pressionado;
}
/* _Z26XCTRL_GetGameTouchReleasedi @001a5ea0
*/
uint8_t uvria_XCTRL_GetGameTouchReleased(int controle)
{
    return uvria_s_tInputData[controle].solto;
}
/* _Z26XCTRL_GetGameTouchTouchingi @001a5ec8
*/
uint8_t uvria_XCTRL_GetGameTouchTouching(int controle)
{
    return uvria_s_tInputData[controle].tocando;
}
/* _Z32XCTRL_CompressHWIntoKeyShareDataP23TKeyshareControllerDatai @001a5ef0
*/
void uvria_XCTRL_CompressHWIntoKeyShareData(uvria_TKeyshareControle *pacote, int controle)
{
    uvria_XCTRL_CompressIntoKeyShareData(pacote, &uvria_s_tHWInputData[controle]);
}
/* _Z11XCTRL_Resetv @001a5f14 */
void uvria_XCTRL_Reset(void)
{
    for (int c = 0; c < 2; ++c) {
        uvria_s_tInputData[c] = (uvria_TControlInput){0};
        uvria_s_tInputData[c].rotacao = -1;
    }
}
/* _Z35XCTRL_GetDistanceBetweenZoomTouchesv @001a629c */
float uvria_XCTRL_GetDistanceBetweenZoomTouches(void)
{
    return 250.0f;
}

typedef struct { uint32_t anteriores[26];uvria_TPoint posicao; uint8_t desc_70,soltou,apertou,tocando,duplo,resto[11]; } uvria_TelaTouch;
UVRIA_TAMANHO_FIXO(uvria_TelaTouch,128);
UVRIA_JOGO(dado_00714370) extern uvria_TelaTouch uvria_touch_hardware;
UVRIA_JOGO(dado_007143f0) extern uvria_TPoint uvria_touch_zoom[2];
/* _Z23XCTRL_TouchHWIsTouchingv @001a61b8 */
uint8_t uvria_XCTRL_TouchHWIsTouching(void)
{
    return uvria_touch_hardware.tocando;
}
/* _Z21XCTRL_TouchIsTouchingv @001a61fc */
uint8_t uvria_XCTRL_TouchIsTouching(void)
{
    return uvria_touch_hardware.tocando;
}
/* _Z17XCTRL_TouchGetPosv @001a6240 */
uvria_TPoint uvria_XCTRL_TouchGetPos(void)
{
    return uvria_touch_hardware.posicao;
}
/* _Z27XCTRL_GetZoomTouchPositionsR6TPointS0_ @001a6264 */
void uvria_XCTRL_GetZoomTouchPositions(uvria_TPoint *primeiro,uvria_TPoint *segundo)
{
    *primeiro=uvria_touch_zoom[0];*segundo=uvria_touch_zoom[1];
}
/* _Z29XCTRL_ResetZoomTouchPositionsv @001a62a8 */
void uvria_XCTRL_ResetZoomTouchPositions(void)
{
    uvria_touch_zoom[0]=(uvria_TPoint){-1,-1};uvria_touch_zoom[1]=(uvria_TPoint){-1,-1};
}
/* _Z20XCTRL_TouchIsPressedv @001a62d4 */
uint8_t uvria_XCTRL_TouchIsPressed(void)
{
    return uvria_touch_hardware.apertou;
}
/* _Z21XCTRL_TouchIsReleasedv @001a62f4 */
uint8_t uvria_XCTRL_TouchIsReleased(void)
{
    return uvria_touch_hardware.soltou;
}
/* _Z25XCTRL_TouchIsDoubleTappedv @001a6334 */
uint8_t uvria_XCTRL_TouchIsDoubleTapped(void)
{
    return uvria_touch_hardware.duplo;
}
/* _Z18XCTRL_TouchResetHWv @001a6374 */
void uvria_XCTRL_TouchResetHW(void)
{
    memset(&uvria_touch_hardware,0,sizeof(uvria_touch_hardware));
}
