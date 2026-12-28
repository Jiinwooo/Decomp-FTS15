/* Pausa da partida em rede. */
#include "uvria_CFESPauseMenu.h"
#include "uvria_CMatchSetup.h"
typedef struct {uint16_t sequencia,temporizador;uint8_t ativa,pronto,confirmado,reserva;} uvria_Cabecalho_link_pausa;
typedef struct {int32_t valor;uint8_t opcao;} uvria_Selecao_link_pausa;
typedef struct {uvria_Cabecalho_link_pausa cabecalho;uvria_CTeamManagement tecnico;uvria_Selecao_link_pausa selecao;} uvria_Pacote_link_pausa;
UVRIA_LAYOUT_FIXO(uvria_Cabecalho_link_pausa,pronto,5);
UVRIA_TAMANHO32(uvria_Pacote_link_pausa,0x87c);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(g_cPauseMenuLink) extern uvria_Pacote_link_pausa uvria_g_cPauseMenuLink[2];
UVRIA_JOGO(_ZN13CFESPauseMenu19ms_bPauseMenuActiveE) extern bool uvria_CFESPauseMenu_ativo;
UVRIA_JOGO(_ZN14CPauseMenuLink6UpdateEv) extern void uvria_CPauseMenuLink_Update(void);
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN13CXNetworkGame8SetErrorE13ENetErrorTypei) extern void uvria_CXNetworkGame_SetError(int32_t erro, int32_t detalhe);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket17TimerGetRemainingEv) extern int32_t uvria_CXSyncPacket_TimerGetRemaining(void);
enum { UVRIA_ERRO_PAUSA_FORA_DE_HORA = 0x69 };      /* nome provável */

/* _Z21IGM_MPPauseUpdateLinkv @00238bfc : falso quando a pausa em rede precisa acabar
*/
bool uvria_IGM_MPPauseUpdateLink(void)
{
    if (!uvria_CFESPauseMenu_ativo) return true;
    uvria_CPauseMenuLink_Update();
    if (uvria_g_cPauseMenuLink[1 - uvria_XNET_iLinkNumber].cabecalho.pronto) {
        uvria_CXNetworkGame_SetError(UVRIA_ERRO_PAUSA_FORA_DE_HORA, -1);
        return false;
    }
    return !uvria_CXNetworkGame_GameIsOnline() || uvria_CXSyncPacket_TimerGetRemaining() > 0;
}
