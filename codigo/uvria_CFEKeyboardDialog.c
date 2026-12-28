/* Entrada de texto num diálogo modal, com os botões Aceitar e Cancelar. */
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"
#include "uvria_CFEKeyboard.h"
UVRIA_JOGO(_ZN17CFEKeyboardDialog8ms_pTextE) extern uvria_letra *uvria_CFEKeyboardDialog_texto;
/* _ZN17CFEKeyboardDialog7GetTextEv @001ee260 */
uvria_letra *uvria_CFEKeyboardDialog_GetText(void){return uvria_CFEKeyboardDialog_texto;}

UVRIA_JOGO(_ZN17CFEKeyboardDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEKeyboardDialog_caixa;
UVRIA_JOGO(_ZN17CFEKeyboardDialog12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFEKeyboardDialog_teclado;
UVRIA_JOGO(_ZN17CFEKeyboardDialog10ms_pCancelE) extern uvria_CFEButton *uvria_CFEKeyboardDialog_cancelar;
UVRIA_JOGO(_ZN17CFEKeyboardDialog10ms_pAcceptE) extern uvria_CFEButton *uvria_CFEKeyboardDialog_aceitar;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
static void apagar_teclado(void)
{
    if(uvria_CFEKeyboardDialog_teclado){
        uvria_CFEComponent *p=&uvria_CFEKeyboardDialog_teclado->peca;
        p->vt->destroi_e_apaga(p);uvria_CFEKeyboardDialog_teclado=NULL;
    }
}
static void apagar_botao(uvria_CFEButton **campo)
{
    if(*campo){uvria_CFEComponent *p=&(*campo)->peca;p->vt->destroi_e_apaga(p);*campo=NULL;}
}
/* _ZN17CFEKeyboardDialog8ShutdownEv @001ede24
*/
void uvria_CFEKeyboardDialog_Shutdown(void)
{
    apagar_teclado();apagar_botao(&uvria_CFEKeyboardDialog_aceitar);apagar_botao(&uvria_CFEKeyboardDialog_cancelar);
    if(uvria_CFEKeyboardDialog_texto){uvria_apaga_vetor(uvria_CFEKeyboardDialog_texto);uvria_CFEKeyboardDialog_texto=NULL;}
}
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float largura,float altura,uint32_t cor,bool a,bool b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static uvria_CFEButton *novo_botao_dialogo(void)
{
    uvria_CFEButton *p=uvria_novo(sizeof *p,0,0);uvria_CFEButton_cria(p);return p;
}
/* _ZN17CFEKeyboardDialog4InitEP11CMessageBox @001edf44
*/
void uvria_CFEKeyboardDialog_Init(uvria_CMessageBox *caixa)
{
    uvria_CFEKeyboardDialog_caixa=caixa;
    float w=uvria_CContext_s_fViewportWidth,h=uvria_CContext_s_fViewportHeight;
    float bw=(float)uvria_XMATH_Clamp((int32_t)(w-160.0f),(int32_t)(w*0.5f),(int32_t)h);
    uvria_TRect r;
    uvria_XMATH_SetupRect(&r,(uvria_CContext_s_fViewportWidth-bw)*0.5f,(uvria_CContext_s_fViewportHeight-224.0f)*0.5f,bw,224.0f);
    uvria_CFEComponent *p=&uvria_CFEKeyboardDialog_caixa->peca;
    uvria_CFEComponent_SetDrawX(p,r.x);uvria_CFEComponent_SetTouchX(p,r.x);
    p=&uvria_CFEKeyboardDialog_caixa->peca;uvria_CFEComponent_SetDrawY(p,r.y);uvria_CFEComponent_SetTouchY(p,r.y);
    p=&uvria_CFEKeyboardDialog_caixa->peca;p->vt->SetW(p,r.largura);
    p=&uvria_CFEKeyboardDialog_caixa->peca;p->vt->SetH(p,r.altura);
    float largura=(r.largura-8.0f)*0.5f;
    uvria_CFEKeyboardDialog_cancelar=novo_botao_dialogo();
    const uvria_letra *rotulo=uvria_FTSstring(231);
    float y=((r.y+r.altura)-30.0f)-2.0f-2.0f;
    uvria_CFEButton_Setup(uvria_CFEKeyboardDialog_cancelar,rotulo,r.x+2.0f,y,largura,30.0f,0xff1c619fu,false,false);
    uvria_CFEKeyboardDialog_aceitar=novo_botao_dialogo();rotulo=uvria_FTSstring(1645);
    y=((r.y+r.altura)-30.0f)-2.0f-2.0f;
    uvria_CFEButton_Setup(uvria_CFEKeyboardDialog_aceitar,rotulo,(r.x+r.largura-2.0f)-largura,y,largura,30.0f,0xff1c619fu,false,false);
}
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este,bool abre,const uvria_letra *titulo,int32_t tipo,float escala,bool opcao);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este,int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard12ShowKeyboardEb) extern void uvria_CFEKeyboard_ShowKeyboard(uvria_CFEKeyboard *este,bool mostrar);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino,const uvria_letra *origem,uint32_t cabe);
/* Primeiro byte da reserva do componente comum: foco da edição de texto. */
UVRIA_LAYOUT32(uvria_CFEKeyboard,peca.desconhecido_1c[0],0x1c);
static void foco_teclado(uvria_CFEKeyboard *t,bool ligado){t->peca.desconhecido_1c[0]=ligado;}
/* _ZN17CFEKeyboardDialog13SetupKeyboardEPKwS1_i13EKeyboardType @001ee280
 * A chamada SetPosition não troca o teclado global no simulador; o ARM usa 512 se o jogo o remover durante a chamada.
*/
void uvria_CFEKeyboardDialog_SetupKeyboard(const uvria_letra *titulo,const uvria_letra *texto,int32_t maximo,int32_t tipo)
{
    apagar_teclado();uvria_CFEKeyboard *t=uvria_novo(sizeof *t,0,0);
    uvria_CFEKeyboardDialog_teclado=uvria_CFEKeyboard_cria(t,true,titulo,tipo,-1.0f,false);
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboardDialog_teclado,maximo);
    foco_teclado(uvria_CFEKeyboardDialog_teclado,true);uvria_CFEKeyboard_ShowKeyboard(uvria_CFEKeyboardDialog_teclado,true);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&uvria_CFEKeyboardDialog_caixa->peca);
    uvria_CFEComponent_SetPosition(&uvria_CFEKeyboardDialog_teclado->peca,r.x+r.largura*0.5f,r.y+32.0f,0,NULL);
    if(uvria_CFEKeyboardDialog_texto){uvria_apaga_vetor(uvria_CFEKeyboardDialog_texto);uvria_CFEKeyboardDialog_texto=NULL;}
    uint32_t cap=uvria_CFEKeyboardDialog_teclado?(uint32_t)uvria_CFEKeyboardDialog_teclado->maximo:512u;
    uint32_t bytes=cap>UINT32_MAX/sizeof(uvria_letra)?UINT32_MAX:cap*sizeof(uvria_letra);
    uvria_CFEKeyboardDialog_texto=uvria_novo_vetor(bytes,0,0);
    if(texto)uvria_xstrlcpy(uvria_CFEKeyboardDialog_texto,texto,cap);
    else memset(uvria_CFEKeyboardDialog_texto,0,cap*2u);
    uvria_CFEComponent_SetPosition(&uvria_CFEKeyboardDialog_teclado->peca,r.largura*0.5f+r.x,r.y+30.0f,0,NULL);
    uvria_CFEComponent *p=&uvria_CFEKeyboardDialog_teclado->peca;
    uvria_CFEComponent_SetDrawDimensions(p,r.largura-20.0f,32.0f);uvria_CFEComponent_SetTouchDimensions(p,r.largura-20.0f,32.0f);
}
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
static void render_botao(uvria_CFEButton **campo,float y)
{
    if(!*campo)return;
    uvria_CFEComponent_SetManualOffset(&(*campo)->peca,0,y);
    uvria_CFEComponent *p=&(*campo)->peca;
    p->vt->Render(p);
}
/* _ZN17CFEKeyboardDialog6RenderEPv @001ee608
*/
void uvria_CFEKeyboardDialog_Render(void *dados)
{
    (void)dados;uvria_FESU_SetFont(2);uvria_XGSFont_SetColour(0xffffffffu,0);
    uvria_CFEComponent *p=&uvria_CFEKeyboardDialog_caixa->peca;float y=p->vt->GetYOffset(p);
    render_botao(&uvria_CFEKeyboardDialog_cancelar,y);render_botao(&uvria_CFEKeyboardDialog_aceitar,y);
    if(uvria_CFEKeyboardDialog_teclado){
        uvria_CFEComponent_SetManualOffset(&uvria_CFEKeyboardDialog_teclado->peca,0,y);
        p=&uvria_CFEKeyboardDialog_teclado->peca;p->vt->Render(p);
    }
}
