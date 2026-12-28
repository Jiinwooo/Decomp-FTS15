/* Inicialização e geometria do teclado, segunda frente. */
#include "uvria_CFEKeyboard.h"


/* _ZN11CFEKeyboard21RecalculateRowOffsetsEv @001ec2c8
*/
void uvria_CFEKeyboard_RecalculateRowOffsets(uvria_CFEKeyboard *este)
{
    /* Quantidade de teclas não vazias por linha nas três tabelas de teclado. */
    static const int32_t preenchidas[3][4]={{10,10,9,7},{10,10,9,7},{10,10,10,8}};
    for(int32_t i=0;i<4;++i) {
        int32_t vagas=i==3 ? 9 : 10;
        este->deslocamentos[i]=(float)((vagas-preenchidas[este->conjunto][i])*34-2)*0.5f;
    }
}

UVRIA_JOGO(_ZTV11CFEKeyboard) extern const void *const uvria_vt_CFEKeyboard[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_Z15SYS_IsIPadIdiomv) extern bool uvria_SYS_IsIPadIdiom(void);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);

/* _ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb @001ec078
*/
uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este,bool mostra,const uvria_letra *dica,int32_t tipo,float largura,bool flag)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEKeyboard+2);
    este->ultima_tecla=0x2e;
    este->tick_inicio=uvria_SYSCORE_GetTick();
    este->tick_repeticao=uvria_SYSCORE_GetTick();
    este->repeticao=true;
    este->conjunto=0;
    este->flag_8d0=false;
    este->tipo=tipo;
    este->flag_8ee=flag;
    este->alterado=false;
    este->flag_8eb=true;
    este->flag_8ec=true;
    este->flag_8ea=false;
    este->maximo=512;
    este->flag_8ed=false;
    este->auxiliar=0;
    este->componente=NULL;
    if(dica) uvria_xstrcpy(este->dica,dica);
    else memset(este->dica,0,sizeof este->dica);
    memset(este->texto,0,sizeof este->texto);
    uvria_CFEKeyboard_RecalculateRowOffsets(este);
    este->mostra_teclado=mostra;
    este->mostra_campo=mostra;
    if(largura==-1.0f) largura=(float)((int32_t)uvria_CContext_s_fViewportWidth*2/3);
    este->fonte=uvria_SYS_IsIPadIdiom() ? 36 : 18;
    este->y=uvria_CFEComponent_GetDrawY(&este->peca)+8.0f;
    uvria_CFEComponent_SetDrawDimensions(&este->peca,largura,32.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,largura,32.0f);
    return este;
}

UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);

/* _ZN11CFEKeyboard10GetKeyRectEhP5TRectb @001ecaf0
*/
void uvria_CFEKeyboard_GetKeyRect(uvria_CFEKeyboard *este,uint8_t tecla,uvria_TRect *r,bool ampliada)
{
    float x=uvria_CContext_s_fViewportWidth*0.5f-170.0f+33.0f;
    float y=(uvria_CContext_s_fViewportHeight/5.0f)*4.0f-136.0f;
    if(tecla==3) {
        x=x+272.0f;
        if(este->conjunto==2) x=x+16.0f;
        uvria_XMATH_SetupRect(r,x,y+102.0f,64.0f,32.0f);
    } else if(tecla==4) {
        uvria_XMATH_SetupRect(r,x+85.0f,y+136.0f,128.0f,32.0f);
    } else if(tecla==5) {
        uvria_XMATH_SetupRect(r,(float)((double)x+85.0+128.0+2.0),y+136.0f,64.0f,32.0f);
    } else if(tecla<6) {
        r->x=x-66.0f;
        r->y=(este->flag_8eb?(float)tecla*34.0f:0.0f)+y;
        r->largura=64.0f;
        r->altura=32.0f;
        return;
    } else {
        uint32_t indice=(uint8_t)(tecla-6);
        uint32_t linha=indice/10,coluna=indice%10;
        r->x=este->deslocamentos[linha]+(x+(float)coluna*34.0f);
        r->y=(float)linha*34.0f+y;
        r->largura=32.0f;
        r->altura=32.0f;
        if(ampliada) {
            r->x=r->x-48.0f;
            r->y=r->y-48.0f;
            r->largura=48.0f;
            r->altura=48.0f;
        }
    }
    if(!este->flag_8eb && !este->flag_8ec) r->x=r->x-34.0f;
}
