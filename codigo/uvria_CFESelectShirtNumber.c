/* Escolha dos números de camisa; a alteração vale tanto na ficha quanto na base do time. */
#include "uvria_CFEButton.h"
typedef struct {uint16_t id;uint8_t desconhecido_2[0x55-2],camisa,desconhecido_56[0x74-0x56];} uvria_FichaCamisa;
UVRIA_LAYOUT_FIXO(uvria_FichaCamisa,camisa,0x55);
UVRIA_TAMANHO_FIXO(uvria_FichaCamisa,0x74);
typedef struct {int32_t time;} uvria_VinculoCamisa;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pPlayerE) extern uvria_FichaCamisa *uvria_CFESelectShirtNumber_jogador;
UVRIA_JOGO(_ZN20CFESelectShirtNumber15ms_pOtherPlayerE) extern uvria_FichaCamisa *uvria_CFESelectShirtNumber_ms_pOtherPlayer;
UVRIA_JOGO(_ZN20CFESelectShirtNumber8ms_pLinkE) extern uvria_VinculoCamisa *uvria_CFESelectShirtNumber_vinculo;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pAcceptE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pAccept;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pCancelE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pCancel;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN20CFESelectShirtNumber9SetPlayerEP11TPlayerInfoP15TTeamPlayerLink @0020c874 */
void uvria_CFESelectShirtNumber_SetPlayer(uvria_FichaCamisa *jogador,uvria_VinculoCamisa *vinculo)
{
    uvria_CFESelectShirtNumber_vinculo=vinculo;uvria_CFESelectShirtNumber_jogador=jogador;
    if(uvria_CFESelectShirtNumber_ms_pOtherPlayer){uvria_apaga(uvria_CFESelectShirtNumber_ms_pOtherPlayer);uvria_CFESelectShirtNumber_ms_pOtherPlayer=NULL;}
}
static void libera_camisa(uvria_CFEButton **slot)
{
    if(*slot){
        uvria_CFEComponent *b=&(*slot)->peca;b->vt->destroi_e_apaga(b);*slot=NULL;
    }
}
/* _ZN20CFESelectShirtNumber8ShutdownEv @0020cc04
*/
void uvria_CFESelectShirtNumber_Shutdown(void)
{
    libera_camisa(&uvria_CFESelectShirtNumber_ms_pAccept);
    libera_camisa(&uvria_CFESelectShirtNumber_ms_pCancel);
}
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;
UVRIA_JOGO(_ZN20CFESelectShirtNumber13m_bHasSwappedE) extern bool uvria_CFESelectShirtNumber_trocou;
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uint8_t *uvria_CDataBase_GetTeamSpecificData(int32_t time,int32_t id,void *ligacao,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN9CFEButton7SetTextEPKw) extern void uvria_CFEButton_SetText(uvria_CFEButton *este,const uvria_letra *texto);
/* _ZN20CFESelectShirtNumber16SwapShirtNumbersEv @0020d2c8
*/
void uvria_CFESelectShirtNumber_SwapShirtNumbers(void)
{
    uint8_t anterior=uvria_CFESelectShirtNumber_jogador->camisa;
    uvria_CFESelectShirtNumber_jogador->camisa=(uint8_t)uvria_CFESelectShirtNumber_numero;
    uvria_CFESelectShirtNumber_ms_pOtherPlayer->camisa=anterior;
    uint8_t *atual=uvria_CDataBase_GetTeamSpecificData(uvria_CFESelectShirtNumber_vinculo->time,uvria_CFESelectShirtNumber_jogador->id,NULL,0);
    uint8_t *outro=uvria_CDataBase_GetTeamSpecificData(uvria_CFESelectShirtNumber_vinculo->time,uvria_CFESelectShirtNumber_ms_pOtherPlayer->id,NULL,0);
    *atual=(uint8_t)uvria_CFESelectShirtNumber_numero;*outro=anterior;
    uvria_CDataBase_Save(NULL);uvria_CFESelectShirtNumber_trocou=true;
    if(uvria_CFESelectShirtNumber_ms_pOtherPlayer){
        uvria_CFEButton *b=uvria_CFESelectShirtNumber_ms_pAccept;
        uvria_CFEButton_SetText(b,uvria_FTSstring(0xe6));
    }
}
