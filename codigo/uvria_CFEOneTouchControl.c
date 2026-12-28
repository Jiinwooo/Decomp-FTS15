/* Diálogo de controles por toque: escolhe opções ou continua. */
#include "uvria_CMessageBox.h"
typedef struct uvria_Botao_um_toque uvria_Botao_um_toque;
typedef struct {
    void (*destroi)(uvria_Botao_um_toque *);void (*destroi_e_apaga)(uvria_Botao_um_toque *);
    int32_t (*Process)(uvria_Botao_um_toque *);
} uvria_Botao_um_toque_vt;
struct uvria_Botao_um_toque {const uvria_Botao_um_toque_vt *vt;};
UVRIA_JOGO(_ZN18CFEOneTouchControl27m_pViewControlOptionsButtonE) extern uvria_Botao_um_toque *uvria_CFEOneTouchControl_opcoes;
UVRIA_JOGO(_ZN18CFEOneTouchControl17m_pContinueButtonE) extern uvria_Botao_um_toque *uvria_CFEOneTouchControl_continuar;
UVRIA_JOGO(_ZN18CFEOneTouchControl14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEOneTouchControl_caixa;
static void libera_botao(uvria_Botao_um_toque **slot)
{
    uvria_Botao_um_toque *b=*slot;
    if(b){b->vt->destroi_e_apaga(b);*slot=NULL;}
}
/* _ZN18CFEOneTouchControl8ShutdownEv @001f6940
*/
void uvria_CFEOneTouchControl_Shutdown(void)
{
    libera_botao(&uvria_CFEOneTouchControl_opcoes);libera_botao(&uvria_CFEOneTouchControl_continuar);
}
/* _ZN18CFEOneTouchControl7ProcessEv @001f7168
*/
int32_t uvria_CFEOneTouchControl_Process(void)
{
    uvria_Botao_um_toque *opcoes=uvria_CFEOneTouchControl_opcoes;
    if(!opcoes && !uvria_CFEOneTouchControl_continuar)return -1;
    if(opcoes && opcoes->vt->Process(opcoes)){uvria_CFEOneTouchControl_caixa->selecao=0;return 1;}
    uvria_Botao_um_toque *b=uvria_CFEOneTouchControl_continuar;
    if(b && b->vt->Process(b)){uvria_CFEOneTouchControl_caixa->selecao=1;return 1;}
    return 0;
}
