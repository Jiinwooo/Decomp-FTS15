/* Saída da pausa: anota a desistência, atualiza a partida e remove o anúncio. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t cabecalho[20 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t antes_lado[0x863c-0x6c + UVRIA_PONTEIROS(49)];uint8_t lado;
 uint8_t antes_pausa[0x8a91-0x863d + UVRIA_PONTEIROS(19)];uint8_t pausa;uint8_t antes_placar[0x8ab4-0x8a92];uint8_t gols[2];
 uint8_t antes_estado[0x9204-0x8ab6 + UVRIA_PONTEIROS(12)];uint8_t estado;} uvria_PartidaPausa;
typedef struct {uint8_t inicio[5], desistiu, resto[0x87c-6 + UVRIA_PONTEIROS(1)];} uvria_MensagemPausa;
UVRIA_LAYOUT32(uvria_PartidaPausa,estado,0x9204);
UVRIA_JOGO(tGame) extern uvria_PartidaPausa uvria_tGame;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(g_cPauseMenuLink) extern uvria_MensagemPausa uvria_g_cPauseMenuLink[2];
UVRIA_JOGO(_ZN13CFESPauseMenu11ms_bShownAdE) extern bool uvria_CFESPauseMenu_ms_bShownAd;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog13ms_bPlayVideoE) extern bool uvria_CFEPostMatchRewardDialog_ms_bPlayVideo;
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN13CXNetworkGame25UpdatePostGame_SetHomeWinEb) extern void uvria_CXNetworkGame_UpdatePostGame_SetHomeWin(bool);
UVRIA_JOGO(_ZN13CXNetworkGame25UpdatePostGame_SetAwayWinEb) extern void uvria_CXNetworkGame_UpdatePostGame_SetAwayWin(bool);
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int,int);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
/* _Z17PauseQuitCallbackiPv @00238dfc
*/
int uvria_PauseQuitCallback(int escolha,void *dados)
{
    (void)dados;
    if(escolha==0){
        uvria_CFESPauseMenu_ms_bShownAd=false;uvria_tGame.pausa=2;
        if(uvria_XNET_bAreLinked){
            uvria_g_cPauseMenuLink[uvria_XNET_iLinkNumber].desistiu=1;
            if((uvria_tGame.estado || uvria_tGame.gols[uvria_tGame.lado]<uvria_tGame.gols[1-uvria_tGame.lado]) && uvria_CXNetworkGame_GameIsOnline()){
                if(uvria_tGame.lado==0)uvria_CXNetworkGame_UpdatePostGame_SetAwayWin(true);
                else uvria_CXNetworkGame_UpdatePostGame_SetHomeWin(false);
            }
        }
        if(uvria_CConfig_GetShowAdvert(0,4))uvria_CFEPostMatchRewardDialog_ms_bPlayVideo=true;
        uvria_CXGSBannerAds_RemoveBanner();
    }
    return 0;
}
