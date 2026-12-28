/* Remapeamento das teclas da linha selecionada na tela de controles. */
#include "uvria_CFEKeyboardInput.h"
#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(s_bKeyStatesPressed) extern uint8_t uvria_s_bKeyStatesPressed[343];
UVRIA_JOGO(_ZNK13CProfileInput17GetKeyboardButtonEi) extern int32_t uvria_CProfileInput_GetKeyboardButton(const uvria_CProfileInput *este,int32_t qual);
UVRIA_JOGO(_ZN13CProfileInput17SetKeyboardButtonEii) extern void uvria_CProfileInput_SetKeyboardButton(uvria_CProfileInput *este,int32_t qual,int32_t tecla);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaTeclas *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_PecaTeclas *este);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
/* _ZN16CFEKeyboardInput7ProcessEv @001eea38
*/
void uvria_CFEKeyboardInput_Process(uvria_CFEKeyboardInput *este)
{
    if (este->tabela) {
        este->tabela->peca.vt->Process(este->tabela);
        /* Índices 0..254; a tecla 255 não pertence ao intervalo da original. */
        for (int32_t tecla=0;tecla<255;tecla++) {
            if (!uvria_s_bKeyStatesPressed[tecla]) continue;
            int32_t linha=este->tabela->selecao.y;
            if (linha<0) continue;
            uvria_CProfileInput *perfil=&uvria_MP_cMyProfile.teclado;
            for (int32_t i=0;i<11;i++) {
                if (linha!=i && uvria_CProfileInput_GetKeyboardButton(perfil,i)==tecla) {
                    int32_t anterior=uvria_CProfileInput_GetKeyboardButton(perfil,linha);
                    uvria_CProfileInput_SetKeyboardButton(perfil,i,anterior);
                }
            }
            uvria_CProfileInput_SetKeyboardButton(perfil,linha,tecla);
            uvria_CFETable_SetSelection(este->tabela,-1,-1);
            break;
        }
        uvria_TabelaTeclas *tabela=este->tabela;
        void (*posicionar)(uvria_TabelaTeclas *,float,float,int32_t)=tabela->peca.vt->SetPosition;
        float x=uvria_CFEComponent_GetDrawX(&este->peca);
        float largura=uvria_CContext_s_fViewportWidth;
        float largura_tabela=uvria_CFEComponent_GetDrawW(&este->tabela->peca);
        x=x+(largura-largura_tabela)*0.5f;
        float y=uvria_CFEComponent_GetDrawY(&este->peca);
        posicionar(tabela,x,y,0);
    }
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}
