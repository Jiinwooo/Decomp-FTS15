/* Sincroniza os estados dos dois menus de pausa a cada 16 atualizações. */
#include "uvria_CFESPauseMenu.h"
#include "uvria_CMatchSetup.h"
typedef struct {uint16_t sequencia,temporizador;uint8_t ativa,pronto,confirmado,reserva;} uvria_Cabecalho_link_pausa;
typedef struct {int32_t valor;uint8_t opcao;} uvria_Selecao_link_pausa;
typedef struct {uvria_Cabecalho_link_pausa cabecalho;uvria_CTeamManagement tecnico;uvria_Selecao_link_pausa selecao;} uvria_Pacote_link_pausa;
UVRIA_LAYOUT32(uvria_Pacote_link_pausa,selecao,0x874);
UVRIA_TAMANHO32(uvria_Pacote_link_pausa,0x87c);
UVRIA_JOGO(g_cPauseMenuLink) extern uvria_Pacote_link_pausa uvria_g_cPauseMenuLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket7s_uTickE) extern uint32_t uvria_CXSyncPacket_tick;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14s_bDataSharingE) extern bool uvria_CXNetworkDataShareManager_compartilhando;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager21DataShareCheckTimeoutEi) extern void uvria_CXNetworkDataShareManager_DataShareCheckTimeout(int32_t limite);
UVRIA_JOGO(_ZN13CFESPauseMenu16LocalDataSyncSetEv) extern void uvria_CFESPauseMenu_LocalDataSyncSet(void);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *nome);
UVRIA_JOGO(_ZN17CXNetworkGameFlow23GameFlowGetHashIteratorEv) extern uint32_t uvria_CXNetworkGameFlow_GameFlowGetHashIterator(void);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager13DataShareInitEPvS0_jjbPFvvE) extern void uvria_CXNetworkDataShareManager_DataShareInit(void *local,void *outro,uint32_t bytes,uint32_t id,bool espera,void (*fim)(void));
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowDataShareSentUpdateEv) extern void uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate(void);
/* _ZN14CPauseMenuLink6UpdateEv @00239308
*/
void uvria_CPauseMenuLink_Update(void)
{
    uint32_t tick=uvria_CXSyncPacket_tick++;
    if(tick & 15u)return;
    if(uvria_CXNetworkDataShareManager_compartilhando){uvria_CXNetworkDataShareManager_DataShareCheckTimeout(5);return;}
    uvria_CFESPauseMenu_LocalDataSyncSet();
    int32_t local=uvria_XNET_iLinkNumber,remoto=1-local;
    uint32_t id=uvria_XGSHash("CPauseMenuLink");id+=uvria_CXNetworkGameFlow_GameFlowGetHashIterator();
    uvria_CXNetworkDataShareManager_DataShareInit(&uvria_g_cPauseMenuLink[local],&uvria_g_cPauseMenuLink[remoto],sizeof(uvria_Pacote_link_pausa),id,false,NULL);
    uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate();
}
