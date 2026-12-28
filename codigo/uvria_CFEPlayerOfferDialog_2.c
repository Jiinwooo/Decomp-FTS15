/* Liberação dos componentes do diálogo de ofertas. */
#include "uvria_CFEComponent.h"
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ms_pMenuE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pMenu;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog15ms_pOfferButtonE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pOfferButton;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_pCancelButtonE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pCancelButton;

/* _ZN20CFEPlayerOfferDialog8ShutdownEv @001ffae8
*/
void uvria_CFEPlayerOfferDialog_Shutdown(void)
{
    if(uvria_CFEPlayerOfferDialog_ms_pMenu) {
        uvria_CFEPlayerOfferDialog_ms_pMenu->vt->destroi_e_apaga(uvria_CFEPlayerOfferDialog_ms_pMenu);
        uvria_CFEPlayerOfferDialog_ms_pMenu=NULL;
    }
    if(uvria_CFEPlayerOfferDialog_ms_pOfferButton) {
        uvria_CFEPlayerOfferDialog_ms_pOfferButton->vt->destroi_e_apaga(uvria_CFEPlayerOfferDialog_ms_pOfferButton);
        uvria_CFEPlayerOfferDialog_ms_pOfferButton=NULL;
    }
    if(uvria_CFEPlayerOfferDialog_ms_pCancelButton) {
        uvria_CFEPlayerOfferDialog_ms_pCancelButton->vt->destroi_e_apaga(uvria_CFEPlayerOfferDialog_ms_pCancelButton);
        uvria_CFEPlayerOfferDialog_ms_pCancelButton=NULL;
    }
}
