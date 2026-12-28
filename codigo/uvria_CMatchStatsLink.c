/* Troca entre os dois aparelhos o aviso de quem está na tela de estatísticas da partida. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_0[5]; bool recebe; } uvria_MatchStatsLink_2;
UVRIA_TAMANHO_FIXO(uvria_MatchStatsLink_2, 6);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(g_cMatchStatsLink) extern uvria_MatchStatsLink_2 uvria_g_cMatchStatsLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket7s_uTickE) extern uint32_t uvria_CXSyncPacket_tick;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14s_bDataSharingE) extern bool uvria_CXNetworkDataShareManager_compartilhando;
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_ZN17CXNetworkGameFlow23GameFlowGetHashIteratorEv) extern uint32_t uvria_CXNetworkGameFlow_GameFlowGetHashIterator(void);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager13DataShareInitEPvS0_jjbPFvvE) extern void uvria_CXNetworkDataShareManager_DataShareInit(void *local,void *outro,uint32_t bytes,uint32_t id,bool espera,void (*fim)(void));
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowDataShareSentUpdateEv) extern void uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate(void);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager21DataShareCheckTimeoutEi) extern void uvria_CXNetworkDataShareManager_DataShareCheckTimeout(int32_t limite);
enum { UVRIA_TICKS_ENTRE_ENVIOS = 16 };

/* _ZN15CMatchStatsLink6UpdateEv @002318d4 : a original soma o tick duas vezes quando já há troca em curso
*/
void uvria_CMatchStatsLink_Update(void)
{
    int32_t eu = uvria_XNET_iLinkNumber;
    uint32_t tick = uvria_CXSyncPacket_tick++;
    if (tick % UVRIA_TICKS_ENTRE_ENVIOS && !uvria_g_cMatchStatsLink[eu].recebe) return;
    if (uvria_CXNetworkDataShareManager_compartilhando) {
        tick = uvria_CXSyncPacket_tick++;
        if (tick % UVRIA_TICKS_ENTRE_ENVIOS == 0) uvria_CXNetworkDataShareManager_DataShareCheckTimeout(5);
        return;
    }
    uint32_t id = uvria_XGSHash("CMatchStatsLink");
    id += uvria_CXNetworkGameFlow_GameFlowGetHashIterator();
    uvria_CXNetworkDataShareManager_DataShareInit(&uvria_g_cMatchStatsLink[eu], &uvria_g_cMatchStatsLink[1 - eu], sizeof uvria_g_cMatchStatsLink[0], id, false, NULL);
    uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate();
}
