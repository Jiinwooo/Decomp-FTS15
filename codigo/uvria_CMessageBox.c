/* Ciclo de vida e interação das caixas de mensagem. */
#include "uvria_CMessageBox.h"
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN11CMessageBoxD0Ev @001f56d4 */
void uvria_CMessageBox_destroi_e_apaga(uvria_CMessageBox *este)
{
    uvria_CFEComponent_destroi(&este->peca);uvria_apaga(este);
}

UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida,const uvria_letra *origem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
/* _ZN11CMessageBox4InitEPFbiPvES0_PFvPS_EPFvvEPFvS0_EPFivEPKwi @001f37f8
*/
void uvria_CMessageBox_Init_personalizada(uvria_CMessageBox *este,uvria_Resposta_caixa resposta,void *dados,uvria_Abrir_caixa abrir,uvria_Fechar_caixa fechar,uvria_Desenho_caixa desenhar,uvria_Processo_caixa processar,const uvria_letra *titulo,int32_t flags)
{
    este->flags=flags;este->render3d=false;
    if(titulo) {
        uint32_t n=(uint32_t)uvria_xstrlen(titulo)+1u;
        este->titulo=uvria_novo_vetor(n>UINT32_MAX/2u?UINT32_MAX:n*2u,0,0);
        uvria_xstrcpy(este->titulo,titulo);
    } else este->titulo=NULL;
    este->tipo=5;este->resposta=resposta;este->abrir=abrir;este->fechar=fechar;
    este->processar=processar;este->desenhar=desenhar;este->dados=dados;
    uvria_CFEComponent_SetManualOffset(&este->peca,0.0f,0.0f);este->alfa=1.0f;este->estado=1;este->total=0;
    abrir(este);este->som_emitido=false;
}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *area,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t qual,float volume);
uvria_TRect uvria_CMessageBox_GetOptionRect(uvria_CMessageBox *este,int32_t qual);
/* _ZN11CMessageBox7ProcessEv @001f3edc
*/
int32_t uvria_CMessageBox_Process(uvria_CMessageBox *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    bool manteve=uvria_CFETouchPointer_HeldDown(),soltou=uvria_CFETouchPointer_Released(),pressionou=uvria_CFETouchPointer_PressDown();
    float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    if (manteve||soltou||pressionou) {
        for (int32_t i=0;i<este->total;++i) {
            uvria_TRect r=uvria_CMessageBox_GetOptionRect(este,i);
            if(r.x<=x && x<=r.x+r.largura && r.y<=y && y<=r.y+r.altura){
                if(este->selecao==i && soltou) return 1;
                este->selecao=i;if(pressionou)uvria_SNDFE_PlaySFX(0,1.0f);return 0;
            }
        }
        if(manteve||soltou)este->selecao=-1;
        if(!(este->flags&1) && soltou) {
            este->selecao=-1;uvria_TRect r;float px=uvria_CFEComponent_GetDrawX(&este->peca),py=uvria_CFEComponent_GetDrawY(&este->peca);
            float w=uvria_CFEComponent_GetDrawW(&este->peca),h=uvria_CFEComponent_GetDrawH(&este->peca);
            uvria_XMATH_SetupRect(&r,px,py,w,h);
            if(x<r.x || r.x+r.largura<x || y<r.y || r.y+r.altura<y){uvria_SNDFE_PlaySFX(2,1.0f);return 1;}
        }
    }
    if(este->tipo==5) return este->processar();
    if(!manteve&&!pressionou)este->selecao=-1;return 0;
}
/* _ZN11CMessageBox13GetOptionRectEi @001f40e8
*/
uvria_TRect uvria_CMessageBox_GetOptionRect(uvria_CMessageBox *este,int32_t qual)
{
    int32_t colunas=este->total,primeira=3,linhas=1;
    if(este->total>=2){linhas=este->total/2;if(este->total%2==0){primeira=2;colunas=2;}else colunas=qual>2?2:3;}
    int32_t pos=(este->tipo|2)==3?1-qual:qual,linha;
    if(pos<primeira)linha=qual/3;else{pos-=primeira;linha=1+(qual-primeira)/colunas;}
    uvria_TRect r;
    float w=uvria_CFEComponent_GetDrawW(&este->peca);r.largura=(float)(int32_t)((float)(int32_t)(w/(float)colunas));r.altura=30.0f;
    int32_t k=pos%colunas;float x=uvria_CFEComponent_GetDrawX(&este->peca);
    w=uvria_CFEComponent_GetDrawW(&este->peca);
    r.x=(float)(int32_t)((float)k*r.largura+((x+w*0.5f)-(float)colunas*r.largura*0.5f));
    float y=uvria_CFEComponent_GetDrawY(&este->peca),h=uvria_CFEComponent_GetDrawH(&este->peca);
    r.y=(y+h)-(float)((linhas-linha)*35);return r;
}
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN10CFEEffects23InitHorizontalPulseAnimEffiiii) extern void *uvria_CFEEffects_InitHorizontalPulseAnim(float a,float b,int32_t c,int32_t d,int32_t e,int32_t f);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern void *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area,bool horizontal,bool inverter,float tempo,int32_t cor,bool repetir);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor);
/* _ZN11CMessageBox9RenderBoxEffff @001f4268
*/
void uvria_CMessageBox_RenderBox(uvria_CMessageBox *este,float x,float y,float w,float h)
{
    uvria_FESU_SetFont(2);float minimo=0.0f;
    for(int32_t i=0;i<este->total;++i){uvria_CXGSVector32x2 tam=uvria_XGSFont_GetUnicodeTextDimensionsf(este->opcoes[i]);
        float ideal=(tam.x*0.5f+36.0f)+72.0f; if(!(ideal<minimo))minimo=ideal;}
    if(w<minimo){x-=(minimo-w)*0.5f;w=minimo;}
    uvria_TRect area={x,y,w,h};
    if(!este->contorno && uvria_CFEComponent_s_fTransitionTime==0.0f && este->peca.desvio_y==0){
        este->pulso=uvria_CFEEffects_InitHorizontalPulseAnim(x,y+20.0f,(int32_t)w,48,150,200);
        este->contorno=uvria_CFEEffects_InitRectTracerAnim(&area,true,false,8.0f,96,false);
    }
    uvria_FTS2D_DrawRectCol(area.x,area.y,area.largura,area.altura,0xe1f0f0f0u);
    uvria_FTS2D_DrawRectCol(x,y,w,20.0f,0xffe6293bu);
}
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CMessageBox10RenderTextEv) extern void uvria_CMessageBox_RenderText(uvria_CMessageBox *este);
/* _ZN11CMessageBox6RenderEv @001f44fc */
void uvria_CMessageBox_Render(uvria_CMessageBox *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca))return;
    if(!este->som_emitido){uvria_SNDFE_PlaySFX(40,1.0f);este->som_emitido=true;}
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    float x=uvria_CFEComponent_GetDrawX(&este->peca),y=uvria_CFEComponent_GetDrawY(&este->peca);
    float w=uvria_CFEComponent_GetDrawW(&este->peca),h=uvria_CFEComponent_GetDrawH(&este->peca);
    if(este->total || este->tipo==5){uvria_CMessageBox_RenderBox(este,x,y,w,h);uvria_CMessageBox_RenderText(este);}
}
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* _ZN11CMessageBox8ShutDownEv @001f4e9c */
void uvria_CMessageBox_ShutDown(uvria_CMessageBox *este)
{
    este->estado=0;
    if(este->opcoes[0])for(int32_t i=0;i<este->total;++i) {
        if(este->opcoes[i]){uvria_apaga_vetor(este->opcoes[i]);este->opcoes[i]=NULL;}
    }
    este->total=0;
    if(este->corpo){uvria_apaga_vetor(este->corpo);este->corpo=NULL;}
    if(este->titulo){uvria_apaga_vetor(este->titulo);este->titulo=NULL;}
    if(este->tipo==5)este->fechar();
    este->pulso=NULL;este->contorno=NULL;
}
UVRIA_JOGO(_ZN10CFEEffects20StopTwinkleAnimationEP18TStaticTwinkleAnim) extern void uvria_CFEEffects_StopTwinkleAnimation(void *brilho);
UVRIA_JOGO(_ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim) extern void uvria_CFEEffects_StopHorizontalPulseAnimation(void *pulso);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
/* _ZN11CMessageBox18StartTransitionOutEb @001f4f50 */
void uvria_CMessageBox_StartTransitionOut(uvria_CMessageBox *este,bool som)
{
    este->estado=2;este->alfa=1.0f;este->quadro=0;este->atraso=0;
    for(size_t i=0;i<sizeof este->brilhos/sizeof *este->brilhos;++i)
        if(este->brilhos[i]){uvria_CFEEffects_StopTwinkleAnimation(este->brilhos[i]);este->brilhos[i]=NULL;}
    uvria_CFEEffects_StopHorizontalPulseAnimation(este->pulso);uvria_CFEEffects_StopRectTracerAnimation(este->contorno);
    if(som)uvria_SNDFE_PlaySFX(40,1.0f);
}
