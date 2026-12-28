/* Proposta de compra, ficha do jogador e área do modelo. */
#include "uvria_CFEPlayerInfoDialog.h"

typedef struct {
    uint16_t id;
    uint8_t desconhecido_2[0x72];
} uvria_TPlayerInfo_proposta;
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo_proposta, id, 0);
UVRIA_TAMANHO_FIXO(uvria_TPlayerInfo_proposta, 0x74);

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog20ms_pPlayerInfoDialogE) extern uvria_CFEPlayerInfoDialog *uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog20ms_eBackupDialogModeE) extern int32_t uvria_CFEPlayerOfferDialog_ms_eBackupDialogMode;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog7SetModeE17EPlayerDialogMode) extern void uvria_CFEPlayerInfoDialog_SetMode(uvria_CFEPlayerInfoDialog *este, int32_t modo);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog10ms_tPlayerE) extern uvria_TPlayerInfo_proposta uvria_CFEPlayerOfferDialog_ms_tPlayer;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9ms_iOfferE) extern int32_t uvria_CFEPlayerOfferDialog_ms_iOffer;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog14ms_pMessageBoxE) extern void *uvria_CFEPlayerOfferDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN18CMessageBoxHandler12IsTopMessageEP11CMessageBox) extern bool uvria_CMessageBoxHandler_IsTopMessage(void *caixa);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_t3DPlayerRectE) extern uvria_TRect uvria_CFEPlayerOfferDialog_ms_t3DPlayerRect;

/* _ZN20CFEPlayerOfferDialog19SetPlayerInfoDialogEP19CFEPlayerInfoDialog17EPlayerDialogMode @001fff70 */
void uvria_CFEPlayerOfferDialog_SetPlayerInfoDialog(uvria_CFEPlayerInfoDialog *ficha, int32_t modo)
{
    uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog = ficha;
    uvria_CFEPlayerOfferDialog_ms_eBackupDialogMode = uvria_CFEPlayerInfoDialog_ms_eMode;
    uvria_CFEPlayerInfoDialog_SetMode(ficha, modo);
}

/* _ZN20CFEPlayerOfferDialog9SetPlayerE11TPlayerInfob @001fffb8 */
void uvria_CFEPlayerOfferDialog_SetPlayer(uvria_TPlayerInfo_proposta jogador, bool limpar)
{
    uvria_CFEPlayerOfferDialog_ms_tPlayer = jogador;
    if (limpar) uvria_CFEPlayerOfferDialog_ms_iOffer = 0;
}

/* _ZN20CFEPlayerOfferDialog9GetActiveEv @00200bf0 */
bool uvria_CFEPlayerOfferDialog_GetActive(void)
{
    void *caixa = uvria_CFEPlayerOfferDialog_ms_pMessageBox;
    return caixa && uvria_CMessageBoxHandler_IsTopMessage(caixa);
}

/* _ZN20CFEPlayerOfferDialog8GetOfferEv @00200c1c */
int32_t uvria_CFEPlayerOfferDialog_GetOffer(void)
{
    return uvria_CFEPlayerOfferDialog_ms_iOffer;
}

/* _ZN20CFEPlayerOfferDialog8SetOfferEi @00200c3c */
void uvria_CFEPlayerOfferDialog_SetOffer(int32_t valor)
{
    uvria_CFEPlayerOfferDialog_ms_iOffer = valor;
}

/* _ZN20CFEPlayerOfferDialog15Get3DPlayerRectEv @00200c5c */
uvria_TRect uvria_CFEPlayerOfferDialog_Get3DPlayerRect(void)
{
    return uvria_CFEPlayerOfferDialog_ms_t3DPlayerRect;
}
