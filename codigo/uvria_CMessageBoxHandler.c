/* Gerenciador da única caixa modal: abertura, seleção e transição. */
#include "uvria_CMessageBox.h"
UVRIA_JOGO(_ZN18CMessageBoxHandler10ms_bActiveE) extern bool uvria_CMessageBoxHandler_ativa;
UVRIA_JOGO(_ZN18CMessageBoxHandler14ms_tMessageBoxE) extern uvria_CMessageBox uvria_CMessageBoxHandler_caixa;
UVRIA_JOGO(_ZN18CMessageBoxHandler26ms_bNewMessageBoxTriggeredE) extern bool uvria_CMessageBoxHandler_reaberta;
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
UVRIA_JOGO(_ZN11CMessageBox8ShutDownEv) extern void uvria_CMessageBox_ShutDown(uvria_CMessageBox *este);
UVRIA_JOGO(_ZN11CMessageBox4InitEPFbiPvES0_PFvPS_EPFvvEPFvS0_EPFivEPKwi) extern void uvria_CMessageBox_Init_personalizada(uvria_CMessageBox *este,uvria_Resposta_caixa resposta,void *dados,uvria_Abrir_caixa abrir,uvria_Fechar_caixa fechar,uvria_Desenho_caixa desenhar,uvria_Processo_caixa processar,const uvria_letra *titulo,int32_t flags);
UVRIA_JOGO(_ZN11CMessageBox4InitEPFbiPvES0_15EMessageBoxTypePKwS5_iPwii) extern void uvria_CMessageBox_Init_padrao(uvria_CMessageBox *este,uvria_Resposta_caixa resposta,void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t selecao,uvria_letra *entrada,int32_t limite,int32_t largura);
UVRIA_JOGO(_ZN11CMessageBox18StartTransitionOutEb) extern void uvria_CMessageBox_StartTransitionOut(uvria_CMessageBox *este,bool som);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id,float volume);
/* _ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib @001f4ffc */
void uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_Resposta_caixa resposta,void *dados,uvria_Abrir_caixa abrir,uvria_Fechar_caixa fechar,uvria_Desenho_caixa desenhar,uvria_Processo_caixa processar,const uvria_letra *titulo,int32_t flags,bool sobre3d)
{
    uvria_CMessageBoxHandler_ativa=true;uvria_CFEEffects_StopAllAnimations();
    uvria_CMessageBox_ShutDown(&uvria_CMessageBoxHandler_caixa);
    uvria_CMessageBox_Init_personalizada(&uvria_CMessageBoxHandler_caixa,resposta,dados,abrir,fechar,desenhar,processar,titulo,flags);
    uvria_CMessageBoxHandler_caixa.render3d=sobre3d;uvria_CMessageBoxHandler_reaberta=true;
}
/* _ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib @001f509c */
void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta,void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t selecao,uvria_letra *entrada,int32_t limite,int32_t largura,bool sobre3d)
{
    uvria_CMessageBoxHandler_ativa=true;uvria_CMessageBox_ShutDown(&uvria_CMessageBoxHandler_caixa);
    uvria_CMessageBox_Init_padrao(&uvria_CMessageBoxHandler_caixa,resposta,dados,tipo,titulo,mensagem,selecao,entrada,limite,largura);
    uvria_CMessageBoxHandler_caixa.render3d=sobre3d;uvria_CMessageBoxHandler_reaberta=true;
}
/* _ZN18CMessageBoxHandler9GetActiveEv @001f5148 */
bool uvria_CMessageBoxHandler_GetActive(void) { return uvria_CMessageBoxHandler_ativa; }
/* _ZN18CMessageBoxHandler8ShutDownEv @001f5380 */
void uvria_CMessageBoxHandler_ShutDown(void)
{
    if(uvria_CMessageBoxHandler_ativa)uvria_SNDFE_PlaySFX(40,1.0f);
    uvria_CMessageBox_StartTransitionOut(&uvria_CMessageBoxHandler_caixa,false);
    uvria_CMessageBox_ShutDown(&uvria_CMessageBoxHandler_caixa);uvria_CMessageBoxHandler_ativa=false;
}
/* _ZN18CMessageBoxHandler15GetRenderOver3DEv @001f5608 */
bool uvria_CMessageBoxHandler_GetRenderOver3D(void){return uvria_CMessageBoxHandler_caixa.render3d;}
/* _ZN18CMessageBoxHandler12IsTopMessageEP11CMessageBox @001f5628 */
bool uvria_CMessageBoxHandler_IsTopMessage(const uvria_CMessageBox *caixa){return caixa==&uvria_CMessageBoxHandler_caixa && uvria_CMessageBoxHandler_ativa;}

UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionDeltaTimeE) extern float uvria_CFEComponent_s_fTransitionDeltaTime;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor,float minimo,float maximo);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
UVRIA_JOGO(_ZN11CMessageBox7ProcessEv) extern int32_t uvria_CMessageBox_Process(uvria_CMessageBox *este);
/* _ZN18CMessageBoxHandler7ProcessEv @001f5168
*/
bool uvria_CMessageBoxHandler_Process(void)
{
    uvria_CMessageBox *c=&uvria_CMessageBoxHandler_caixa;
    if (!uvria_CMessageBoxHandler_ativa) return false;
    c->alfa=c->alfa+uvria_CFEComponent_s_fTransitionDeltaTime*(-4.0f);c->alfa=uvria_XMATH_ClampFloat(c->alfa,0,1);
    if(c->estado==2){
        if(c->alfa<=0.0f || uvria_XNET_bAreLinked){
            uvria_CMessageBoxHandler_reaberta=false;
            if(c->resposta){c->resposta(c->selecao,c->dados);}
            if(!uvria_CMessageBoxHandler_reaberta){
                if(uvria_CMessageBoxHandler_ativa)uvria_SNDFE_PlaySFX(40,1);
                uvria_CMessageBox_StartTransitionOut(c,false);uvria_CMessageBox_ShutDown(c);uvria_CMessageBoxHandler_ativa=false;
            }
            uvria_CMessageBoxHandler_reaberta=false;
        }
    }else if(c->estado==1){
        if(c->alfa<=0){c->estado=0;c->reservado_f4=255;uvria_CFEComponent_SetManualOffset(&c->peca,0,0);}
    }else{
        c->estado=0;if(uvria_CMessageBox_Process(c))uvria_CMessageBox_StartTransitionOut(c,true);
    }
    return false;
}
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x,float inicio,float fim,float a,float b);
UVRIA_JOGO(_ZN11CMessageBox6RenderEv) extern void uvria_CMessageBox_Render(uvria_CMessageBox *este);
/* _ZN18CMessageBoxHandler6RenderEv @001f53f0
*/
void uvria_CMessageBoxHandler_Render(void)
{
    if(!uvria_CMessageBoxHandler_ativa)return;
    uvria_CMessageBox *c=&uvria_CMessageBoxHandler_caixa;
    float largura=uvria_CContext_s_fViewportWidth,altura=uvria_CContext_s_fViewportHeight;
    (void)uvria_CFEComponent_GetDrawX(&c->peca);(void)uvria_CFEComponent_GetDrawX(&c->peca);(void)uvria_CFEComponent_GetDrawW(&c->peca);
    (void)uvria_CFEComponent_GetDrawY(&c->peca);(void)uvria_CFEComponent_GetDrawY(&c->peca);(void)uvria_CFEComponent_GetDrawH(&c->peca);
    int32_t opacidade=(int32_t)((uint32_t)c->reservado_f4*2u)/3;
    uvria_FTS2D_DrawRectCol(0,0,largura,altura,(uint32_t)opacidade<<24);
    float y;
    if(c->estado==1){
        c->reservado_f4=(int32_t)uvria_XMATH_InterpolateClampFloat(c->alfa,1,0,0,255);
        float fora=(uvria_CContext_s_fViewportHeight+64.0f)-c->peca.desenho.y;
        y=uvria_XMATH_InterpolateClampFloat(c->alfa,1,0,fora,0);
    }else if(c->estado==2){
        c->reservado_f4=(int32_t)uvria_XMATH_InterpolateClampFloat(c->alfa,1,0,255,0);
        float fora=(-64.0f-uvria_CFEComponent_GetDrawH(&c->peca))-c->peca.desenho.y;
        y=uvria_XMATH_InterpolateClampFloat(c->alfa,1,0,0,fora);
    }else{if(!c->estado)uvria_CMessageBox_Render(c);return;}
    uvria_CFEComponent_SetManualOffset(&c->peca,0,y);c->peca.vt->Render(&c->peca);
}
