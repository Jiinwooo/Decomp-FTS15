/* Tela para nomear o treinador. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEKeyboard.h"
typedef struct { uvria_CFEPanelScreen tela; uvria_CFEKeyboard *teclado; } uvria_CFESSeasonManagerName_2;
UVRIA_LAYOUT32(uvria_CFESSeasonManagerName_2,teclado,0xec);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoSeasonName_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoSeasonName_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este,bool mostra,const uvria_letra *dica,int32_t tipo,float largura,bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este,int32_t maximo);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
/* _ZN21CFESSeasonManagerName4InitEPvS0_ @0025264c
*/
void uvria_CFESSeasonManagerName_Init(uvria_CFESSeasonManagerName_2 *este,void *dados,void *extra)
{
    (void)dados;(void)extra;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x794,-1);
    uvria_CFEKeyboard *k=uvria_novo(sizeof *k,0,0);
    uvria_CFEKeyboard_cria(k,true,uvria_FTSstring(0x9e0),0,-1.0f,false);
    este->teclado=k;
    uvria_CFEKeyboard_SetMaxNumChars(k,32);
    uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,1.0f);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CFEPanel_AddComponent(p,&este->teclado->peca,uvria_CContext_s_fViewportWidth*0.5f,48.0f,0,false,false);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x95a));
}
