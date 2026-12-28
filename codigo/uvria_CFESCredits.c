/* Créditos do jogo: ajuda, recursos da tela e rolagem por toque. */
#include "uvria_CFESCredits.h"
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN11CFESCredits12InitHelpTextEv @00228784 */
void uvria_CFESCredits_InitHelpText(uvria_CFESCredits *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
}
/* _ZN11CFESCredits4ExitEv @00228c38 */
void uvria_CFESCredits_Exit(uvria_CFESCredits *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if(este->linhas)uvria_apaga_vetor(este->linhas);
    if(este->categorias)uvria_apaga_vetor(este->categorias);
}
/* _ZN11CFESCreditsD0Ev @00229328 */
void uvria_CFESCredits_destroi_e_apaga(uvria_CFESCredits *este)
{uvria_apaga(uvria_CFEPanelScreen_destroi(&este->tela));}
/* _ZN11CFESCredits12IsFullscreenEv @00229338 */
bool uvria_CFESCredits_IsFullscreen(const uvria_CFESCredits *este){(void)este;return true;}
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor,float minimo,float maximo);
UVRIA_JOGO(_Z15XMATH_WrapFloatfff) extern float uvria_XMATH_WrapFloat(float valor,float minimo,float maximo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool a,bool b);
static bool dentro_da_lista(float x,float y)
{
    return x>=20.0f && y>=22.0f && x<=(uvria_CContext_s_fViewportWidth-40.0f)+20.0f &&
           y<=((uvria_CContext_s_fViewportHeight-22.0f)-22.0f)+22.0f;
}
/* _ZN11CFESCredits7ProcessEv @00228c68
*/
void uvria_CFESCredits_Process(uvria_CFESCredits *este)
{
    float x,y;
    uvria_CFEPanelScreen_Process(&este->tela);
    if(uvria_CFETouchPointer_PressDown()){
        uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
        este->toque_inicial_y=dentro_da_lista(x,y)?y:-1.0f;
    }else if(este->toque_inicial_y!=-1.0f && uvria_CFETouchPointer_HeldDown()){
        uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
        if(dentro_da_lista(x,y)){
            if(este->toque_inicial_y == y)
                este->velocidade=este->velocidade == 0.0f?1.0f:0.0f;
            /* Igualdade já tratada acima; não altere a velocidade para NaN. */
            else if(y < este->toque_inicial_y || y > este->toque_inicial_y)
                este->velocidade=(este->toque_inicial_y - y) * 0.5f;
        }
    }
    este->velocidade=uvria_XMATH_ClampFloat(este->velocidade,-1.5f,1.5f);
    este->posicao-=este->velocidade;
    float fim=(float)(int32_t)(0u-(uint32_t)este->altura_lista) - uvria_CContext_s_fViewportHeight;
    este->posicao=uvria_XMATH_WrapFloat(este->posicao,fim,-5.0f);
    if(uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == 1)uvria_FE_BackToScreen(true,false,true);
}
