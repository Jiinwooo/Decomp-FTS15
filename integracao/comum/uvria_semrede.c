/* O multijogador fica para depois. Aqui está só o que o jogo de uma pessoa usa dele: as mesmas respostas da original quando não há rede. */
#include "uvria_fts15_tipos.h"
extern int32_t uvria_CMyProfile_GetFavTeamID(void *perfil);
extern uint8_t uvria_MP_cMyProfile[];

/* dois jogadores: quem já quer avançar e quem quer voltar */
typedef struct { uint8_t avanca[2], volta[2], resto; } Pacote;

int32_t uvria_XNET_Process(bool espera) { return 1; }
int32_t uvria_XGSNet_GetConnType(void) { return -1; }
int32_t uvria_XGSNet_GetHostStatus(void) { return 0; }
void uvria_XNET_ResetInternals(void) {}
void uvria_XNET_Shutdown(void) {}

int32_t uvria_CXNetworkGame_GameGetNumPlayers(void) { return 1; }
bool uvria_CXNetworkGame_GameIsOnline(void) { return false; }
int32_t uvria_CXNetworkGame_GameGetFavTeamID(int32_t jogador) { return uvria_CMyProfile_GetFavTeamID(uvria_MP_cMyProfile); }
void uvria_CXNetworkGame_GameSetWaitingMessage(bool mostra) {}
bool uvria_CXNetworkGame_GameShowWaitingMessage(void) { return false; }
void uvria_CXNetworkGame_GameTimeOutClear(void) {}
bool uvria_CXNetworkGame_FinishMessageReceived(void) { return false; }

void uvria_CXSyncPacket_Clear(Pacote *p) { *p = (Pacote){0}; }
void uvria_CXSyncPacket_SetReadyForward(Pacote *p, int32_t jogador, bool pronto) { p->avanca[jogador] = pronto; }
void uvria_CXSyncPacket_SetReadyBack(Pacote *p, int32_t jogador, bool pronto) { p->volta[jogador] = pronto; }
int32_t uvria_CXSyncPacket_TimerGetRemaining(void) { return -1; }
void uvria_CXSyncPacket_TimerSet(int32_t segundos, int32_t tela, bool avanca) {}
bool uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(const Pacote *p, int32_t bytes) { return p->avanca[0] != 0; }
bool uvria_CXNetworkGameFlow_GameFlowSyncCheckBack(const Pacote *p, int32_t bytes) { return p->volta[0] != 0; }
void uvria_CXNetworkKeyShareManager_KeyShareSetActive(bool liga, bool agora) {}
void uvria_CXNetworkWaitSyncManager_WaitSyncBlockingInit(void) {}
void uvria_CXNetworkDataShareManager_DataShareClear(bool tudo) {}
int32_t uvria_CXNetworkDataShareManager_DataShareCheckTimeout(int32_t limite) { return limite; }
