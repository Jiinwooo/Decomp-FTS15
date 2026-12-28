/* Diálogo de controles virtuais: escolhe opções ou continua. */
#include "uvria_CMessageBox.h"
typedef struct uvria_Botao_controle_virtual uvria_Botao_controle_virtual;
typedef struct {
    void (*destroi)(uvria_Botao_controle_virtual *);void (*destroi_e_apaga)(uvria_Botao_controle_virtual *);
    int32_t (*Process)(uvria_Botao_controle_virtual *);
} uvria_Botao_controle_virtual_vt;
struct uvria_Botao_controle_virtual {const uvria_Botao_controle_virtual_vt *vt;};
UVRIA_JOGO(_ZN20CFEVirtualPadControl27m_pViewControlOptionsButtonE) extern uvria_Botao_controle_virtual *uvria_CFEVirtualPadControl_opcoes;
UVRIA_JOGO(_ZN20CFEVirtualPadControl17m_pContinueButtonE) extern uvria_Botao_controle_virtual *uvria_CFEVirtualPadControl_continuar;
UVRIA_JOGO(_ZN20CFEVirtualPadControl14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEVirtualPadControl_caixa;
static void libera_botao(uvria_Botao_controle_virtual **slot)
{
    uvria_Botao_controle_virtual *b=*slot;
    if(b){b->vt->destroi_e_apaga(b);*slot=NULL;}
}
/* _ZN20CFEVirtualPadControl8ShutdownEv @00225670
*/
void uvria_CFEVirtualPadControl_Shutdown(void)
{
    libera_botao(&uvria_CFEVirtualPadControl_opcoes);libera_botao(&uvria_CFEVirtualPadControl_continuar);
}
/* _ZN20CFEVirtualPadControl7ProcessEv @00225f20
*/
int32_t uvria_CFEVirtualPadControl_Process(void)
{
    uvria_Botao_controle_virtual *opcoes=uvria_CFEVirtualPadControl_opcoes;
    if(!opcoes && !uvria_CFEVirtualPadControl_continuar)return -1;
    if(opcoes && opcoes->vt->Process(opcoes)){uvria_CFEVirtualPadControl_caixa->selecao=0;return 1;}
    uvria_Botao_controle_virtual *b=uvria_CFEVirtualPadControl_continuar;
    if(b && b->vt->Process(b)){uvria_CFEVirtualPadControl_caixa->selecao=1;return 1;}
    return 0;
}
