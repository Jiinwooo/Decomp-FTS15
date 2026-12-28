/* Caixa de oferta de emprego: dados da oferta e botões de resposta. */
#include "uvria_CFEJobOfferDialog.h"
UVRIA_JOGO(_ZN17CFEJobOfferDialog16ms_pAcceptButtonE) extern uvria_BotaoOferta *uvria_CFEJobOfferDialog_ms_pAcceptButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog17ms_pDeclineButtonE) extern uvria_BotaoOferta *uvria_CFEJobOfferDialog_ms_pDeclineButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog15m_tJobOfferInfoE) extern uvria_OfertaCarreira uvria_CFEJobOfferDialog_oferta;
/* _ZN17CFEJobOfferDialog8ShutdownEv @001eaf98
*/
void uvria_CFEJobOfferDialog_Shutdown(void)
{
    uvria_BotaoOferta *b=uvria_CFEJobOfferDialog_ms_pAcceptButton;
    if(b){b->vt->destroi_e_apaga(b);uvria_CFEJobOfferDialog_ms_pAcceptButton=NULL;}
    b=uvria_CFEJobOfferDialog_ms_pDeclineButton;
    if(b){b->vt->destroi_e_apaga(b);uvria_CFEJobOfferDialog_ms_pDeclineButton=NULL;}
}
/* _ZN17CFEJobOfferDialog11SetJobOfferE13TJobOfferInfo @001eb030 : a ABI passa o endereço da cópia da oferta. */
void uvria_CFEJobOfferDialog_SetJobOffer(const uvria_OfertaCarreira *oferta)
{memcpy(&uvria_CFEJobOfferDialog_oferta,oferta,sizeof *oferta);}
UVRIA_JOGO(_ZN17CFEJobOfferDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEJobOfferDialog_ms_pMessageBox;
UVRIA_LAYOUT32(uvria_CMessageBox,selecao,0xe8);
/* _ZN17CFEJobOfferDialog7ProcessEv @001eb05c
*/
int32_t uvria_CFEJobOfferDialog_Process(void)
{
    uvria_BotaoOferta *b=uvria_CFEJobOfferDialog_ms_pAcceptButton;
    if(b->vt->Process(b)){uvria_CFEJobOfferDialog_ms_pMessageBox->selecao=0;return true;}
    b=uvria_CFEJobOfferDialog_ms_pDeclineButton;
    return b->vt->Process(b)!=0;
}
