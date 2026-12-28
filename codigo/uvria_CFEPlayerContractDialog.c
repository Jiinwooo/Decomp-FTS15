/* Valores propostos pelo diálogo de renovação de contrato. */
#include "uvria_TPlayerInfo.h"
#include "uvria_CMessageBox.h"
typedef struct {uint8_t prefixo[12];uint8_t meses_contrato;} uvria_Estado_contrato;
UVRIA_LAYOUT32(uvria_Estado_contrato,meses_contrato,0xc);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog10ms_pPlayerE) extern uvria_TPlayerInfo *uvria_CFEPlayerContractDialog_ms_pPlayer;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15ms_pPlayerStateE) extern uvria_Estado_contrato *uvria_CFEPlayerContractDialog_ms_pPlayerState;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog13ms_iWageOfferE) extern int32_t uvria_CFEPlayerContractDialog_salario;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog9ms_iYearsE) extern int32_t uvria_CFEPlayerContractDialog_anos;
/* _ZN23CFEPlayerContractDialog9SetPlayerEP11TPlayerInfoP18TSeasonPlayerState @001fd358 */
void uvria_CFEPlayerContractDialog_SetPlayer(uvria_TPlayerInfo *jogador,uvria_Estado_contrato *estado)
{
    uvria_CFEPlayerContractDialog_ms_pPlayer=jogador;uvria_CFEPlayerContractDialog_ms_pPlayerState=estado;
}
/* _ZN23CFEPlayerContractDialog19SetDefaultWageOfferEi @001fd388 */
void uvria_CFEPlayerContractDialog_SetDefaultWageOffer(int32_t salario){uvria_CFEPlayerContractDialog_salario=salario;}
/* _ZN23CFEPlayerContractDialog15GetRenewalYearsEv @001fdda0 */
int32_t uvria_CFEPlayerContractDialog_GetRenewalYears(void){return uvria_CFEPlayerContractDialog_anos;}
/* _ZN23CFEPlayerContractDialog12GetWageOfferEv @001fddc0 */
int32_t uvria_CFEPlayerContractDialog_GetWageOffer(void){return uvria_CFEPlayerContractDialog_salario;}

typedef struct uvria_Controle_contrato uvria_Controle_contrato;
typedef struct {
    void (*destroi)(uvria_Controle_contrato *);
    void (*destroi_e_apaga)(uvria_Controle_contrato *);
    int32_t (*Process)(uvria_Controle_contrato *);
} uvria_Controle_contrato_vt;
struct uvria_Controle_contrato {const uvria_Controle_contrato_vt *vt;};
UVRIA_LAYOUT32(uvria_Controle_contrato_vt,Process,8);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ms_pMenuE) extern uvria_Controle_contrato *uvria_CFEPlayerContractDialog_ms_pMenu;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog23ms_pOfferContractButtonE) extern uvria_Controle_contrato *uvria_CFEPlayerContractDialog_ms_pOfferContractButton;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog16ms_pCancelButtonE) extern uvria_Controle_contrato *uvria_CFEPlayerContractDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEPlayerContractDialog_ms_pMessageBox;
static void liberar_controle(uvria_Controle_contrato **campo)
{
    if(*campo){(*campo)->vt->destroi_e_apaga(*campo);*campo=NULL;}
}
/* _ZN23CFEPlayerContractDialog8ShutdownEv @001fd154
*/
void uvria_CFEPlayerContractDialog_Shutdown(void)
{
    liberar_controle(&uvria_CFEPlayerContractDialog_ms_pMenu);
    liberar_controle(&uvria_CFEPlayerContractDialog_ms_pOfferContractButton);
    liberar_controle(&uvria_CFEPlayerContractDialog_ms_pCancelButton);
}
/* _ZN23CFEPlayerContractDialog7ProcessEv @001fd234
*/
int32_t uvria_CFEPlayerContractDialog_Process(void)
{
    uvria_Controle_contrato *menu=uvria_CFEPlayerContractDialog_ms_pMenu;
    if(menu)(void)menu->vt->Process(menu);
    uvria_Controle_contrato *b=uvria_CFEPlayerContractDialog_ms_pOfferContractButton;
    if(b->vt->Process(b)){
        const uvria_Estado_contrato *estado=uvria_CFEPlayerContractDialog_ms_pPlayerState;
        uvria_CFEPlayerContractDialog_ms_pMessageBox->selecao=estado&&estado->meses_contrato<=24;
        return 1;
    }
    b=uvria_CFEPlayerContractDialog_ms_pCancelButton;
    return b->vt->Process(b)!=0;
}
