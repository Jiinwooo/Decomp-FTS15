/* Libera os dois kits, os personagens e o gestor de lotes do elenco em campo. */
#include "uvria_CGfxKits.h"
#include "uvria_CGfxSubBoard.h"
#include "uvria_CXGSBatchModelManager.h"
typedef struct { uvria_TexturasUniforme uniformes[2]; } uvria_UniformesPartida;
UVRIA_JOGO(GFXPLAYER_tGameKitTextures) extern uvria_UniformesPartida uvria_GFXPLAYER_tGameKitTextures;
UVRIA_JOGO(GFXPLAYER_pBatch) extern uvria_GestorLotesModelo *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(GFXPLAYER_iNumCharacters) extern int uvria_GFXPLAYER_iNumCharacters;
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_JogadoresPlacar uvria_placar_jogadores;
UVRIA_JOGO(_ZN13CGfxCharacter8s_iCountE) extern int uvria_CGfxCharacter_s_iCount;
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_TexturasUniforme *);
UVRIA_JOGO(_ZN21CXGSBatchModelManagerD1Ev) extern uvria_GestorLotesModelo *uvria_CXGSBatchModelManager_destroi(uvria_GestorLotesModelo *);
UVRIA_JOGO(_ZN13CGfxCharacterD1Ev) extern uvria_CGfxCharacter *uvria_CGfxCharacter_destroi(uvria_CGfxCharacter *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN10CGfxPlayer20FreeBuildKitTexturesEv @00186dec */
void uvria_CGfxPlayer_FreeBuildKitTextures(void)
{
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_GFXPLAYER_tGameKitTextures.uniformes[0]);
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_GFXPLAYER_tGameKitTextures.uniformes[1]);
}

/* _ZN10CGfxPlayer20ShutdownBatchManagerEv @00187148 */
void uvria_CGfxPlayer_ShutdownBatchManager(void)
{
    if(uvria_GFXPLAYER_pBatch){ uvria_apaga(uvria_CXGSBatchModelManager_destroi(uvria_GFXPLAYER_pBatch)); uvria_GFXPLAYER_pBatch=NULL; }
}

/* _ZN10CGfxPlayer11FreePlayersEv @00187874
*/
void uvria_CGfxPlayer_FreePlayers(void)
{
    for(int i=0;i<uvria_GFXPLAYER_iNumCharacters;i++) if(uvria_placar_jogadores.jogadores[i]){
        uvria_apaga(uvria_CGfxCharacter_destroi(uvria_placar_jogadores.jogadores[i])); uvria_placar_jogadores.jogadores[i]=NULL;
    }
    uvria_CGfxCharacter_s_iCount=0; uvria_GFXPLAYER_iNumCharacters=0;
}


