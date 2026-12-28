/* Encerramento da interface de pré-jogo e transição para carregamento. */
#include "uvria_CFEScreen.h"
#include "uvria_CTeamManagement.h"
typedef struct {
    uvria_CFEScreen tela;
    uvria_CFEComponent *componentes[3];
    bool carregando;
    uint8_t desconhecido_39[3];
    void **dados;
} uvria_CFESPreGame_2;
UVRIA_LAYOUT32(uvria_CFESPreGame_2,componentes,0x2c);
UVRIA_LAYOUT32(uvria_CFESPreGame_2,dados,0x3c);
UVRIA_JOGO(_ZN14CLoadingScreen8ShutdownEb) extern void uvria_CLoadingScreen_Shutdown(bool completo);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
static void apaga_componentes(uvria_CFESPreGame_2 *este)
{
    for(int32_t i=0;i<3;++i) {
        if(este->componentes[i]) este->componentes[i]->vt->destroi_e_apaga(este->componentes[i]);
        este->componentes[i]=NULL;
    }
}

/* _ZN11CFESPreGame4ExitEv @00239d5c
*/
void uvria_CFESPreGame_Exit(uvria_CFESPreGame_2 *este)
{
    if(este->carregando) uvria_CLoadingScreen_Shutdown(true);
    apaga_componentes(este);
    if(este->dados) {
        if(*este->dados) {
            uvria_apaga_vetor(*este->dados);
            *este->dados=NULL;
        }
        uvria_apaga_vetor(este->dados);
        este->dados=NULL;
    }
}

UVRIA_JOGO(_ZN11CFESPreGame11s_bLoadGameE) extern bool uvria_CFESPreGame_s_bLoadGame;
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t tipo,bool ativo);
UVRIA_JOGO(_ZN14CLoadingScreen17RemoveExtraPanelsEv) extern void uvria_CLoadingScreen_RemoveExtraPanels(void);
UVRIA_JOGO(_ZN14CLoadingScreen20DeleteMatchInfoTableEv) extern void uvria_CLoadingScreen_DeleteMatchInfoTable(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN11CMatchSetup24GetPreGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t lado);
UVRIA_JOGO(_ZN7CSeason17SetTeamManagementEP15CTeamManagement) extern void uvria_CSeason_SetTeamManagement(uvria_CTeamManagement *gerencia);

/* _ZN11CFESPreGame11SetLoadGameEv @0023a65c
*/
void uvria_CFESPreGame_SetLoadGame(uvria_CFESPreGame_2 *este)
{
    uvria_CFESPreGame_s_bLoadGame=true;
    static const int32_t botoes[]={0,1,6,11,16};
    for(int32_t i=0;i<5;++i) uvria_CFEHelpTextManager_SetActive(este->tela.ajuda,botoes[i],false);
    apaga_componentes(este);
    uvria_CLoadingScreen_RemoveExtraPanels();
    uvria_CLoadingScreen_DeleteMatchInfoTable();
    uvria_SNDFE_PlaySFX(36,1.0f);
    if((uint32_t)uvria_FE_eMode<=12 && (0x1038u&(1u<<uvria_FE_eMode))) {
        int32_t lado=uvria_CMatchSetup_GetUserSide(0);
        uvria_CSeason_SetTeamManagement(uvria_CMatchSetup_GetPreGameTeamManagement(lado));
    }
}
