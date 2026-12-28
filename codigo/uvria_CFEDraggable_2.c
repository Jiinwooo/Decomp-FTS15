#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;uint8_t arrastando,pad[3];float x,y,w,h;uvria_TPoint pontos[32];int32_t total;uint8_t pressionado;} uvria_Draggable_2;
UVRIA_LAYOUT32(uvria_Draggable_2,pontos,0xb8);
UVRIA_LAYOUT32(uvria_Draggable_2,total,0x1b8);
UVRIA_LAYOUT32(uvria_Draggable_2,pressionado,0x1bc);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent *,int32_t);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *posicao);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent9GetTouchWEv) extern float uvria_CFEComponent_GetTouchW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent9GetTouchHEv) extern float uvria_CFEComponent_GetTouchH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *,float);
/* _ZN12CFEDraggable7ProcessEv @001e05d8
*/
bool uvria_CFEDraggable_Process(uvria_Draggable_2 *este)
{
    uvria_CFEComponent *p=&este->peca;
    if(uvria_CFETouchPointer_PressDown()&&uvria_CFEComponent_InTouchRect(p,5)) este->pressionado=1;
    if(uvria_CFETouchPointer_Released()) este->pressionado=0;
    bool ativo=uvria_CFETouchPointer_HeldDown()&&este->pressionado;
    uvria_TPoint posicao;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&posicao);
    if(ativo) {
        uvria_CFEComponent_SetDrawX(p,(float)posicao.x-uvria_CFEComponent_GetDrawW(p)*0.5f);
        uvria_CFEComponent_SetDrawY(p,(float)posicao.y-uvria_CFEComponent_GetDrawH(p)*0.5f);
        este->arrastando=1;
    } else if(este->arrastando) {
        uvria_TPoint *melhor=NULL;
        int32_t distancia=INT32_MAX;
        for(int32_t i=0;i<este->total;++i) {
            uvria_TPoint *t=&este->pontos[i];
            if(t->x!=-1&&t->y!=-1) {
                float x1=uvria_CFEComponent_GetDrawX(p)-(float)t->x;
                float x2=uvria_CFEComponent_GetDrawX(p)-(float)t->x;
                float y1=uvria_CFEComponent_GetDrawY(p)-(float)t->y;
                float y2=uvria_CFEComponent_GetDrawY(p)-(float)t->y;
                int32_t d=(int32_t)(x1*x2+y1*y2);
                if(d<distancia) {melhor=t;distancia=d;}
            }
        }
        if(melhor) {
            uvria_CFEComponent_SetDrawX(p,(float)melhor->x);
            uvria_CFEComponent_SetDrawY(p,(float)melhor->y);
            float x=uvria_CFEComponent_GetDrawX(p),tw=uvria_CFEComponent_GetTouchW(p),w=uvria_CFEComponent_GetDrawW(p);
            uvria_CFEComponent_SetTouchX(p,x-(tw-w)*0.5f);
            float y=uvria_CFEComponent_GetDrawY(p),th=uvria_CFEComponent_GetTouchH(p),h=uvria_CFEComponent_GetDrawH(p);
            uvria_CFEComponent_SetTouchY(p,y-(th-h)*0.5f);
        }
        este->arrastando=0;
    }
    float novo;
    if(este->x!=-1.0f&&uvria_CFEComponent_GetDrawX(p)<este->x) {
        novo=este->x;
        uvria_CFEComponent_SetDrawX(p,novo);uvria_CFEComponent_SetTouchX(p,novo);
    } else if(este->w!=-1.0f) {
        float x=uvria_CFEComponent_GetDrawX(p),w=uvria_CFEComponent_GetDrawW(p);
        if(este->x+este->w<x+w) {
            novo=(este->x+este->w)-uvria_CFEComponent_GetDrawW(p);
            uvria_CFEComponent_SetDrawX(p,novo);uvria_CFEComponent_SetTouchX(p,novo);
        }
    }
    if(este->y!=-1.0f&&uvria_CFEComponent_GetDrawY(p)<este->y) {
        novo=este->y;
        uvria_CFEComponent_SetDrawY(p,novo);uvria_CFEComponent_SetTouchY(p,novo);
    } else if(este->h!=-1.0f) {
        float y=uvria_CFEComponent_GetDrawY(p),h=uvria_CFEComponent_GetDrawH(p);
        if(y+h>este->y+este->h) {
            novo=(este->y+este->h)-uvria_CFEComponent_GetDrawH(p);
            uvria_CFEComponent_SetDrawY(p,novo);uvria_CFEComponent_SetTouchY(p,novo);
        }
    }
    return ativo;
}
