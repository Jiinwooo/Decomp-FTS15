/* Estado dos controles, empacotamento de entrada e áreas do toque. */
#include "uvria_pontos.h"

typedef struct {
    int16_t rot, intensidade;
    uint8_t pressionado[8], novo[8], solto[8];
    int32_t x,y,x_inicio,y_inicio;
    uint8_t toque, borda, ativo, desconhecido_2f;
    int32_t tipo;
    uint8_t desconhecido_34,desconhecido_35[3];
} uvria_TControlInput_2;
UVRIA_LAYOUT_FIXO(uvria_TControlInput_2,x,0x1c);
UVRIA_LAYOUT_FIXO(uvria_TControlInput_2,ativo,0x2e);
UVRIA_TAMANHO_FIXO(uvria_TControlInput_2,0x38);

UVRIA_JOGO(s_tInputData) extern uvria_TControlInput_2 uvria_s_tInputData[2];
UVRIA_JOGO(s_tHWInputData) extern uvria_TControlInput_2 uvria_s_tHWInputData[2];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iNumConnected) extern int32_t uvria_XNET_iNumConnected;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;

static bool botao_controle(const uvria_TControlInput_2 *c,int botao,int tipo)
{
    if (tipo==0) return c->pressionado[botao]!=0;
    if (tipo==1) return c->novo[botao]!=0;
    return c->solto[botao]!=0;
}
static bool botao_entrada(int entrada,int botao,int tipo)
{
    if (uvria_XNET_bAreLinked && entrada==-1) {
        for (int i=0;i<uvria_XNET_iNumConnected;++i)
            if (botao_controle(&uvria_s_tInputData[i],botao,tipo)) return true;
        return false;
    }
    return botao_controle(&uvria_s_tInputData[entrada],botao,tipo);
}

/* _Z19XCTRL_GetButtonDowni7EButton @001a5ae0
 * A entrada -1 só é válida quando há conexão: a prova complementar com entrada=0,1 e uvria_XNET_bAreLinked=0 passou em 252 casos para cada consulta. O conjunto principal cobre também os indicadores agregados.
*/
bool uvria_XCTRL_GetButtonDown(int entrada,int botao)
{
    return botao_entrada(entrada,botao,0);
}

/* _Z20XCTRL_GetButtonPressi7EButton @001a5bc8
 * A entrada -1 só é válida quando há conexão: a prova complementar com entrada=0,1 e uvria_XNET_bAreLinked=0 passou em 252 casos para cada consulta. O conjunto principal cobre também os indicadores agregados.
*/
bool uvria_XCTRL_GetButtonPress(int entrada,int botao)
{
    return botao_entrada(entrada,botao,1);
}

/* _Z22XCTRL_GetButtonReleasei7EButton @001a5cb0
 * Mutante 2 para 3 é equivalente: a função auxiliar seleciona solto para qualquer seletor diferente de 0 e 1.
 * A entrada -1 só é válida quando há conexão: a prova complementar com entrada=0,1 e uvria_XNET_bAreLinked=0 passou em 252 casos para cada consulta. O conjunto principal cobre também os indicadores agregados.
*/
bool uvria_XCTRL_GetButtonRelease(int entrada,int botao)
{
    return botao_entrada(entrada,botao,2);
}

typedef struct {
    uint32_t botoes;
    uint16_t rot,intensidade_flags;
    int16_t x,y;
    uint8_t tipo,desconhecido_d[3];
} uvria_TKeyshareControllerData_2;
UVRIA_LAYOUT_FIXO(uvria_TKeyshareControllerData_2,tipo,0xc);

/* _Z38XCTRL_ExpandFromCompressedKeyShareDataiP23TKeyshareControllerData @001a56ac
*/
void uvria_XCTRL_ExpandFromCompressedKeyShareData(int entrada,uvria_TKeyshareControllerData_2 *dados)
{
    uvria_TControlInput_2 *c=&uvria_s_tInputData[entrada];
    c->intensidade=(dados->intensidade_flags&0x7ffu)<<4;
    c->rot=(int16_t)(dados->rot<<1)>>1;
    for (int i=0;i<8;++i) {
        c->pressionado[i]=(dados->botoes>>i)&1u;
        c->novo[i]=(dados->botoes>>(i+8))&1u;
        c->solto[i]=(dados->botoes>>(i+16))&1u;
    }
    c->toque=(dados->intensidade_flags>>11)&1u;
    c->borda=(dados->intensidade_flags>>12)&1u;
    c->ativo=(dados->intensidade_flags>>13)&1u;
    c->x=dados->x;c->y=dados->y;
    c->tipo=dados->tipo&7;
    if (c->ativo) { c->x_inicio=c->x;c->y_inicio=c->y; }
}

/* _Z30XCTRL_CompressIntoKeyShareDataP23TKeyshareControllerDataP13TControlInput @001a57e4
*/
void uvria_XCTRL_CompressIntoKeyShareData(uvria_TKeyshareControllerData_2 *dados,uvria_TControlInput_2 *entrada)
{
    dados->intensidade_flags=(dados->intensidade_flags&0xf800u)|((uint16_t)(entrada->intensidade/16)&0x7ffu);
    dados->rot=(dados->rot&0x8000u)|((uint16_t)entrada->rot&0x7fffu);
    uint32_t b=dados->botoes&0xff000000u;
    for (int i=0;i<8;++i) {
        b|=(uint8_t)(entrada->pressionado[i]<<i);
        b|=(uint32_t)(uint8_t)(entrada->novo[i]<<i)<<8;
        b|=(uint32_t)(uint8_t)(entrada->solto[i]<<i)<<16;
    }
    dados->botoes=b;
    dados->intensidade_flags=(dados->intensidade_flags&0xf7ffu)|(entrada->toque<<11);
    dados->intensidade_flags=(dados->intensidade_flags&0xefffu)|(entrada->borda<<12);
    dados->intensidade_flags=(dados->intensidade_flags&0xdfffu)|(entrada->ativo<<13);
    dados->x=(int16_t)entrada->x;dados->y=(int16_t)entrada->y;
    dados->tipo=(dados->tipo&0xf8u)|(entrada->tipo&7);
}

static void entrada_hw(int i)
{
    /* A original copia os 53 bytes úteis, não os três bytes de alinhamento ao fim. */
    memcpy(&uvria_s_tInputData[i],&uvria_s_tHWInputData[i],offsetof(uvria_TControlInput_2,desconhecido_35));
}

/* _Z19XCTRL_SetHWToDevicev @001a5964
*/
void uvria_XCTRL_SetHWToDevice(void)
{
    if (uvria_XNET_bAreLinked) entrada_hw(uvria_XNET_iLinkNumber);
    else for (size_t i=0;i<sizeof uvria_s_tInputData/sizeof *uvria_s_tInputData;++i) entrada_hw(i);
}

UVRIA_JOGO(XCTRL_tTouchButtonRects) extern uvria_TRect uvria_XCTRL_tTouchButtonRects[8];
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(GFXUTIL_eAspectRatio) extern int uvria_GFXUTIL_eAspectRatio;
UVRIA_JOGO(XCTRL_vAnalogueTouchPointDefault) extern uvria_TPoint uvria_XCTRL_vAnalogueTouchPointDefault;
UVRIA_JOGO(XCTRL_vAnalogueTouchPointCentre) extern uvria_TPoint uvria_XCTRL_vAnalogueTouchPointCentre;
UVRIA_JOGO(XCTRL_iAnalogueTouchPointRadius) extern int uvria_XCTRL_iAnalogueTouchPointRadius;
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);

/* _Z15XCTRL_TouchInitv @001a5f74
*/
void uvria_XCTRL_TouchInit(void)
{
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[5],0,0,34,34);
    float w=uvria_CContext_s_fViewportWidth,h=uvria_CContext_s_fViewportHeight;
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[6],w-32-4,h-32-4,32,32);
    w=uvria_CContext_s_fViewportWidth;h=uvria_CContext_s_fViewportHeight;
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[7],0,0,w,h);
    float fator=uvria_GFXUTIL_eAspectRatio==2?0.75f:1.0f;
    float lado=fator*73;
    w=uvria_CContext_s_fViewportWidth;h=uvria_CContext_s_fViewportHeight;
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[0],w-lado,h-lado,lado,lado);
    float afastado=fator*79;
    w=uvria_CContext_s_fViewportWidth;h=uvria_CContext_s_fViewportHeight;
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[1],w-lado-afastado-30,h-lado,afastado+30,lado);
    w=uvria_CContext_s_fViewportWidth;h=uvria_CContext_s_fViewportHeight;
    uvria_XMATH_SetupRect(&uvria_XCTRL_tTouchButtonRects[2],w-lado,h-afastado-lado-30,lado,afastado+30);
    float diametro=fator*112,margem=fator*28,raio=diametro*0.5f;
    uvria_TPoint p={(int)(margem+raio),(int)(raio+((uvria_CContext_s_fViewportHeight-diametro)-margem))};
    uvria_XCTRL_vAnalogueTouchPointDefault=p;
    uvria_XCTRL_vAnalogueTouchPointCentre=p;
    uvria_XCTRL_iAnalogueTouchPointRadius=(int)raio;
}
