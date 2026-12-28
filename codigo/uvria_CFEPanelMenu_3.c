/* Seleção das opções e ajuste de controles numéricos do painel. */
#include "uvria_CFEPanelMenu_3.h"
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent17Scroller_IsMovingEv) extern bool uvria_CFEComponent_Scroller_IsMoving(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN12CFEPanelMenu12GetTouchRectEi) extern uvria_TRect uvria_CFEPanelMenu_GetTouchRect(uvria_CFEPanelMenu_3 *este,int32_t indice);
UVRIA_JOGO(_Z15XMATH_WrapLimitiii) extern int32_t uvria_XMATH_WrapLimit(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);

static int32_t soma_i(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static int32_t sub_i(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static bool dentro(uvria_TRect r,float x,float y)
{return r.x<=x && x<=r.x+r.largura && r.y<=y && y<=r.y+r.altura;}

static void ajusta_tipo_dois(uvria_CFEPanelMenu_3 *este,uvria_Opcao_painel_3 *o,int32_t i,uvria_TRect r,float x,float y)
{
    float meia=r.largura*0.5f;
    float largura=meia+4.0f;
    float topo=r.y-4.0f,altura=r.altura+4.0f;
    if (dentro((uvria_TRect){r.x-4.0f,topo,largura,altura},x,y)) {
        if (o->maximo==-1) {
            if (*o->valor>0) *o->valor=sub_i(*o->valor,1);
        } else {
            int32_t v=uvria_XMATH_WrapLimit(sub_i(*o->valor,o->passo),o->minimo,sub_i(o->maximo,1));
            *o->valor=v;
        }
        este->alteradas[i]=1;
    }
    if (dentro((uvria_TRect){r.x+meia,topo,largura,altura},x,y)) {
        int32_t v;
        if (o->maximo==-1) v=soma_i(*o->valor,1);
        else v=uvria_XMATH_WrapLimit(soma_i(*o->valor,o->passo),o->minimo,sub_i(o->maximo,1));
        *o->valor=v;
        este->alteradas[i]=1;
    }
}
static void ajusta_tipo_um(uvria_CFEPanelMenu_3 *este,uvria_Opcao_painel_3 *o,int32_t i,uvria_TRect r,float x,float y)
{
    float largura=r.largura*0.25f;
    float esquerda=r.x;
    if (o->id!=-1) esquerda+=r.largura*0.5f;
    if (esquerda<=x && x<=esquerda+largura) {
        int32_t v=uvria_XMATH_WrapLimit(sub_i(*o->valor,o->passo),o->minimo,sub_i(o->maximo,1));
        *o->valor=v;
        este->alteradas[i]=1;
    }
    float direita=r.x+(r.largura*3.0f)*0.25f;
    if (direita<=x && x<=direita+largura && r.y<=y && y<=r.y+r.altura) {
        int32_t v=uvria_XMATH_WrapLimit(soma_i(*o->valor,o->passo),o->minimo,sub_i(o->maximo,1));
        *o->valor=v;
        este->alteradas[i]=1;
    }
}
static int32_t soltou(uvria_CFEPanelMenu_3 *este)
{
    float x,y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    for(int32_t i=0;i<este->total;i++) {
        uvria_Opcao_painel_3 *o=&este->opcoes[i];
        if (o->inativa) continue;
        uvria_TRect r=uvria_CFEPanelMenu_GetTouchRect(este,i);
        if (!dentro(r,x,y) || i!=este->pressionada) continue;
        if (o->tipo==2) ajusta_tipo_dois(este,o,i,r,x,y);
        else if (o->tipo==1) ajusta_tipo_um(este,o,i,r,x,y);
        else {
            este->pressionada=i;
            if (este->selecao_fixa) {
                uvria_SNDFE_PlaySFX(1,1.0f);
                este->selecionada=i;
            }
            return 1;
        }
        if (este->alteradas[i]) {
            uvria_SNDFE_PlaySFX(1,1.0f);
            este->pressionada=i;
        }
    }
    return 0;
}
static bool mantem_pressao(uvria_CFEPanelMenu_3 *este,bool inicio)
{
    float x,y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    for (int32_t i=0;i<este->total;i++) {
        uvria_Opcao_painel_3 *o=&este->opcoes[i];
        if (o->inativa) continue;
        uvria_TRect r=uvria_CFEPanelMenu_GetTouchRect(este,i);
        if (o->tipo==1 && o->id!=-1) {
            r.largura*=0.5f;
            r.x+=r.largura;
        }
        if (dentro(r,x,y) && (i==este->pressionada || inicio)) {
            este->pressionada=i;
            return true;
        }
    }
    return false;
}
/* _ZN12CFEPanelMenu7ProcessEv @001f932c
*/
int32_t uvria_CFEPanelMenu_Process(uvria_CFEPanelMenu_3 *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    memset(este->alteradas,0,(size_t)(uint32_t)este->total);
    if (este->selecao_fixa && este->opcoes[este->selecionada].inativa) {
        for (int32_t i=0;i<este->total;i++) if (!este->opcoes[i].inativa) {
            este->selecionada=i;
            break;
        }
    }
    if (!uvria_CFEComponent_Scroller_IsMoving(&este->peca)) {
        bool liberou=uvria_CFETouchPointer_Released();
        bool inicio=uvria_CFETouchPointer_PressDown();
        uvria_CFETouchPointer_HeldDown();
        if (liberou) return soltou(este);
        if (uvria_CFETouchPointer_HeldDown() && mantem_pressao(este,inicio)) return 0;
    }
    este->pressionada=-1;
    return 0;
}
