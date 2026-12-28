/* Estado e desenho das transições entre cenas. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t saindo,reservado[3]; int tipo; } uvria_EstadoFade;
UVRIA_LAYOUT_FIXO(uvria_EstadoFade,tipo,4);
UVRIA_JOGO(dado_00706a48) extern uvria_EstadoFade uvria_fade;
UVRIA_JOGO(dado_006c3564) extern uint8_t uvria_tickFade;
UVRIA_JOGO(_Z24GFXRENDER_SetForceRenderb) extern void uvria_GFXRENDER_SetForceRender(bool);
UVRIA_JOGO(_Z24GFXRENDER_ResetFrameTimev) extern void uvria_GFXRENDER_ResetFrameTime(void);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void cobre_tela(float alfa)
{
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xff000000u,alfa);
    uvria_FTS2D_DrawRectCol(0,0,uvria_CContext_s_fHardwareWidth,uvria_CContext_s_fHardwareHeight,cor);
}

/* _Z24GFXFADE_SetUpWithoutFadev @00181a30 */
void uvria_GFXFADE_SetUpWithoutFade(void)
{
    return;
}

/* _Z15GFXFADE_FadeOut9EFadeType @00181a34
*/
bool uvria_GFXFADE_FadeOut(int tipo)
{
    bool anterior=uvria_fade.saindo!=0;
    if(!anterior){uvria_tickFade=20;uvria_fade.saindo=1;uvria_fade.tipo=tipo;}
    return anterior;
}

/* _Z14GFXFADE_FadeIn9EFadeType @00181a8c
*/
int uvria_GFXFADE_FadeIn(int tipo)
{
    if(!uvria_fade.saindo) return 1;
    if(uvria_fade.saindo==1 && uvria_tickFade<20) return 2;
    uvria_tickFade=0;uvria_fade.saindo=0;uvria_fade.tipo=tipo;return 0;
}

/* _Z19GFXFADE_IsFadingOutv @00181b10
*/
uint8_t uvria_GFXFADE_IsFadingOut(void)
{
    return uvria_fade.saindo;
}

/* _Z18GFXFADE_IsFadingInv @00181b2c
*/
bool uvria_GFXFADE_IsFadingIn(void)
{
    return !uvria_fade.saindo && uvria_tickFade<20;
}

/* _Z19GFXFADE_GetFadeTickv @00181b78
*/
uint8_t uvria_GFXFADE_GetFadeTick(void)
{
    return uvria_tickFade;
}

/* _Z18GFXFADE_IsFadedOutv @00181b94
*/
bool uvria_GFXFADE_IsFadedOut(void)
{
    return uvria_fade.saindo==1 && uvria_tickFade>=20;
}

/* _Z16GFXFADE_IsFadingv @00181be0
*/
bool uvria_GFXFADE_IsFading(void)
{
    return uvria_fade.saindo!=0 || uvria_tickFade<20;
}

/* _Z13GFXFADE_Resetv @00181c64 */
void uvria_GFXFADE_Reset(void)
{
    uvria_fade.tipo=0;uvria_fade.saindo=0;uvria_tickFade=255;
}

/* _Z14GFXFADE_Updateb @00181ca0
*/
void uvria_GFXFADE_Update(bool permitir_troca)
{
    if(!uvria_fade.saindo && uvria_tickFade>=20) return;
    bool forcar=(uvria_tickFade&3u)==0;
    if(forcar) uvria_GFXRENDER_SetForceRender(true);
    uint8_t proximo=(uint8_t)(uvria_tickFade+1);
    bool saindo=forcar ? uvria_fade.saindo!=0 : uvria_fade.saindo==1;
    if(saindo){
        if(proximo<20 && uvria_fade.tipo!=1){uvria_tickFade=proximo;return;}
        if(!permitir_troca){uvria_tickFade=20;return;}
        if(proximo<20){uvria_tickFade=proximo;return;}
        uvria_tickFade=0;uvria_fade.saindo=0;return;
    }
    bool primeiro=uvria_tickFade==0;uvria_tickFade=proximo;
    if(primeiro) uvria_GFXRENDER_ResetFrameTime();
    if(uvria_tickFade>=20 || uvria_fade.tipo==1){uvria_fade.tipo=0;uvria_tickFade=255;uvria_fade.saindo=0;}
}

/* _Z14GFXFADE_Renderv @00181e08
*/
void uvria_GFXFADE_Render(void)
{
    if(!uvria_fade.saindo && uvria_tickFade>=20) return;
    if(uvria_fade.saindo){
        float alfa=uvria_XMATH_InterpolateClampFloat(uvria_tickFade,0,20,0,1);
        if(uvria_fade.tipo==0 || uvria_fade.tipo==2){
            bool mostra=uvria_fade.tipo==2 && alfa>0.75f;
            cobre_tela(alfa);
            if(mostra){
                uvria_FESU_SetFont(2);uvria_FESU_SetFontScale(2.5f,-1.0f);
                uvria_XGSFont_SetColour(UINT32_MAX,0);uvria_XGSFont_SetAlign(1);
                float x=uvria_CContext_s_fHardwareWidth-8.0f,y=uvria_CContext_s_fHardwareHeight-40.0f;
                const uvria_letra *texto=uvria_FTSstring(0x118);uvria_XGSFont_PrintfUnicode(x,y,texto);
            }
        }
        if(uvria_fade.saindo) return;
    }
    float alfa=uvria_XMATH_InterpolateClampFloat(uvria_tickFade,0,20,1,0);
    (void)uvria_XMATH_InterpolateClampFloat(uvria_tickFade,0,15,1,0.1f);
    (void)uvria_XMATH_InterpolateClampFloat(uvria_tickFade,5,20,0,-0x1.5fdbcp+3f);
    cobre_tela(alfa);
}
