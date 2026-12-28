/* Escolha do jogador controlado: confirmação e troca das chuteiras. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CTeam.h"
#include "uvria_CGfxKits.h"
#include "uvria_CCustomData.h"

enum { UVRIA_ONZE = 11, UVRIA_CONDICAO_BOA = 0x47c7, UVRIA_LUGAR_PADRAO = 7 };
enum { UVRIA_SELECAO_TREINO = 0, UVRIA_SELECAO_EDITAR = 1, UVRIA_SELECAO_DESAFIO = 2, UVRIA_SELECAO_CARREIRA = 3 };   /* nomes prováveis */
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_TGame_selecao_14;
UVRIA_LAYOUT32(uvria_TGame_selecao_14, times, 0x2840);
UVRIA_JOGO(tGame) extern uvria_TGame_selecao_14 uvria_tGame;
UVRIA_JOGO(_ZN16CFESSelectPlayer13ms_pTeamTableE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pTeamTable;
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern uvria_TPlayerInfo *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN12CFETeamTable22GetSelectedPlayerIndexEi) extern int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFEComponent *este, int32_t coluna);
UVRIA_JOGO(_ZN12CFETeamTable17GetSelectedPlayerEi) extern uvria_TPlayerInfo *uvria_CFETeamTable_GetSelectedPlayer(uvria_CFEComponent *este, int32_t coluna);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_TexturasUniforme *uniforme);
UVRIA_JOGO(_ZN5CTeam11SwapPlayersEii) extern void uvria_CTeam_SwapPlayers(uvria_CTeam *este, int a, int b);

UVRIA_JOGO(_ZN22CFEBootsColourSelector9ms_iBootsE) extern int32_t uvria_CFEBootsColourSelector_ms_iBoots;
UVRIA_JOGO(_ZN9CDataBase19GetCustomPlayerDataEi) extern uvria_TCustomPlayerData *uvria_CDataBase_GetCustomPlayerData(int32_t id);
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_iPlayerIDE) extern int32_t uvria_CFESSelectPlayer_ms_iPlayerID;
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN9CDataBase12UpdatePlayerEP17TCustomPlayerData) extern void uvria_CDataBase_UpdatePlayer(uvria_TCustomPlayerData *jogador);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18UpdateAtlasTextureEv) extern void uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN16CFESSelectPlayer16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pPlayerDialog;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReloadKitsE) extern bool uvria_CFESCustomDataHub_ms_bReloadKits;
/* _ZN16CFESSelectPlayer11EditBootsCBEiPv @00240434 : guarda a chuteira escolhida na ficha personalizada.
 * versão segura: nomes com limite de 17 letras.
 * guarda: sem ficha no banco, nada é gravado (a original grava o que estiver na pilha).
*/
bool uvria_CFESSelectPlayer_EditBootsCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    uint8_t chuteira = (uint8_t)uvria_CFEBootsColourSelector_ms_iBoots;
    uvria_TCustomPlayerData nova = { 0 }, *ficha = uvria_CDataBase_GetCustomPlayerData(uvria_CFESSelectPlayer_ms_iPlayerID);
    if (!ficha) {
        uvria_TPlayerInfo jogador;
        if (!uvria_CDataBase_GetPlayerInfo(&jogador, uvria_CFESSelectPlayer_ms_iPlayerID, -2, true, NULL, -1)) return false;
        nova.desconhecido_4 = jogador.desconhecido_71;
        nova.id = uvria_CFESSelectPlayer_ms_iPlayerID;
        uvria_xstrlcpy(nova.nomes[0], jogador.nomes[0], 17);
        uvria_xstrlcpy(nova.nomes[1], jogador.nomes[1], 17);
        ficha = &nova;
    }
    uvria_CFESSelectPlayer_ms_pPlayerInfo->desconhecido_71 = chuteira;
    ficha->desconhecido_4 = chuteira;
    uvria_CDataBase_UpdatePlayer(ficha);
    uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESSelectPlayer_ms_pPlayerDialog);
    uvria_CFESCustomDataHub_ms_bReloadKits = true;
    return false;
}

static uvria_TPlayerInfo *escolhido(void)
{
    return uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESSelectPlayer_ms_pTeamTable, 0);
}

static int32_t lugar_escolhido(void)
{
    return uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESSelectPlayer_ms_pTeamTable, 0);
}

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,void *texturas,void *stats,int32_t qual,int32_t modo);
UVRIA_JOGO(_ZN16CFESSelectPlayer10ms_iTeamIDE) extern int32_t uvria_CFESSelectPlayer_time_id;
UVRIA_JOGO(_ZN16CFESSelectPlayer11ms_bHomeKitE) extern bool uvria_CFESSelectPlayer_ms_bHomeKit;
UVRIA_JOGO(_ZN16CFESSelectPlayer20ms_tBuildKitTexturesE) extern uvria_TexturasUniforme uvria_CFESSelectPlayer_ms_tBuildKitTextures;
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
static void mostra_ficha(uvria_CFEPanel *painel)
{
    uvria_TPlayerInfo *jogador = escolhido();
    uvria_CFESSelectPlayer_ms_pPlayerInfo = jogador;
    uvria_CFESSelectPlayer_ms_iPlayerID = jogador->id;
    uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFESSelectPlayer_ms_pPlayerDialog, uvria_CFESSelectPlayer_time_id, jogador, !uvria_CFESSelectPlayer_ms_bHomeKit,
                                          &uvria_CFESSelectPlayer_ms_tBuildKitTextures, NULL, -1, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_CFESSelectPlayer_ms_pPlayerInfo->nomes[1]);
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
static void avisa(int32_t texto)
{
    const uvria_letra *titulo = uvria_FTSstring(0x293);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(texto), 0, NULL, 0, 128, false);
}

/* O goleiro, o suspenso e o cansado não podem ser controlados. */
static bool pode_jogar(const uvria_TPlayerInfo *jogador)
{
    if (jogador->desconhecido_54[0] == 0) avisa(0x46b);
    else if (jogador->desconhecido_6c[3] == 2) avisa(0x9ed);
    else if (jogador->condicao >= UVRIA_CONDICAO_BOA) return true;
    else if (jogador->condicao == UVRIA_CONDICAO_BOA - 1) avisa(0x9f5);
    return false;
}

UVRIA_JOGO(_ZN16CFESSelectPlayer8ms_eModeE) extern int32_t uvria_CFESSelectPlayer_ms_eMode;
static bool modo_de_carreira(void)
{
    return (uvria_CFESSelectPlayer_ms_eMode & ~1) == UVRIA_SELECAO_DESAFIO;
}

UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int32_t uvria_CGameSetup_GetPlayerSide(int32_t jogador);
UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
static void fixa_controle(void)
{
    uvria_letra texto[256];
    int32_t lado = uvria_CGameSetup_GetPlayerSide(0);
    uvria_CGameSetup_SetFixedPlayerControlID(lado, escolhido()->id);
    uvria_xsnprintf(texto, 256, u"%i", escolhido()->id);
    if (uvria_CFESSelectPlayer_ms_eMode == UVRIA_SELECAO_DESAFIO) uvria_FootballAnalytics_LogEvent_valor(70, false, texto, uvria_aEvents[70]);
    else uvria_FootballAnalytics_LogEvent_valor(71, false, texto, uvria_aEvents[71]);
}

UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_Z23PU_IsPositionEquivalent15EPlayerPositionS_) extern bool uvria_PU_IsPositionEquivalent(int32_t a, int32_t b);
UVRIA_JOGO(_Z26AITEAM_FormationGetPositon10EFormationi) extern int uvria_AITEAM_FormationGetPositon(int esquema,int posto);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *j);
/* O titular mais fraco da mesma posição dá lugar ao escolhido. */
static int32_t acha_vaga(uvria_CTeamManagement *tecnico)
{
    int32_t posicao = escolhido()->desconhecido_54[0], vaga = -1, menor = -1;
    for (int32_t i = 1; i < UVRIA_ONZE; ++i) {
        int32_t formacao = (int8_t)uvria_CTeamManagement_GetTactics(tecnico)->formacao;
        if (!uvria_PU_IsPositionEquivalent(posicao, uvria_AITEAM_FormationGetPositon(formacao, i))) continue;
        uvria_CTeam *time = &uvria_tGame.times[uvria_CMatchSetup_GetUserSide(uvria_XNET_iLinkNumber) & 1];
        int32_t nota = uvria_PU_GetPlayerRating_ficha(&time->jogadores[i]);
        if (menor == -1 || nota < menor) {
            menor = nota;
            vaga = i;
        }
    }
    return vaga == -1 ? UVRIA_LUGAR_PADRAO : vaga;
}

UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN11CMatchSetup24GetPreGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t lado);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup4SwapEiiP15CTeamManagement) extern void uvria_CTeamLineup_Swap(uvria_CTeamLineup *este, int32_t a, int32_t b, uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11GetPlayerIDEi) extern int uvria_CTeamManagement_GetPlayerID(const uvria_CTeamManagement *este, int32_t lugar);
UVRIA_JOGO(_ZN10CTeamRoles4SwapEii) extern void uvria_CTeamRoles_Swap(uvria_CTeamRoles *este, int a, int b);
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bSetupTablesE) extern bool uvria_CLoadingScreen_atualiza_tabelas;
static void poe_no_time(void)
{
    uvria_CTeamManagement *tecnico;
    if ((uvria_FE_eMode & ~4) == 8) tecnico = uvria_CMatchSetup_GetPreGameTeamManagement(uvria_CMatchSetup_GetUserSide(0));
    else tecnico = uvria_CSeason_GetTeamManagement();
    int32_t vaga = acha_vaga(tecnico);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(tecnico);
    uvria_CTeamLineup_Swap(escalacao, lugar_escolhido(), vaga, tecnico);
    uvria_CTeamRoles *papeis = uvria_CTeamManagement_GetRoles(tecnico);
    int32_t entra = uvria_CTeamManagement_GetPlayerID(tecnico, lugar_escolhido());
    uvria_CTeamRoles_Swap(papeis, entra, uvria_CTeamManagement_GetPlayerID(tecnico, vaga));
    uvria_CTeam *time = &uvria_tGame.times[uvria_CMatchSetup_GetUserSide(uvria_XNET_iLinkNumber) & 1];
    uvria_CTeam_SwapPlayers(time, lugar_escolhido(), vaga);
    if (modo_de_carreira()) uvria_CLoadingScreen_atualiza_tabelas = true;
}

UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_bLoadGameE) extern bool uvria_CFESSelectPlayer_ms_bLoadGame;
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
static void segue_em_frente(void)
{
    int32_t modo = uvria_FE_eMode;
    if ((modo >= 3 && modo <= 5) || modo == 12) {
        uvria_CFESSelectPlayer_ms_bLoadGame = true;
        uvria_SNDFE_PlaySFX(36, 1.0f);
    } else if (modo == 8) {
        uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESSelectPlayer_ms_tBuildKitTextures);
        uvria_FE_FlowForward();
    }
}

UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN10CGameSetup8GetTeamsERiS0_) extern void uvria_CGameSetup_GetTeams(int32_t *,int32_t *);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int a,int b,uvria_CTeamManagement *ta,uvria_CTeamManagement *tb,bool c,bool d,int e);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN16CFESSelectPlayer13AcceptProcessEiPv @0023ed2c
 * versão segura: o número do jogador tem limite no texto local.
 * guarda: lado do usuário só 0 ou 1.

 *        ret(uvria_CFETeamTable_GetSelectedPlayer.desconhecido_54)=0,1,5,9,12 ret(uvria_CFETeamTable_GetSelectedPlayer.desconhecido_6c)=0,0,0,2 ret(uvria_CFETeamTable_GetSelectedPlayer.condicao)=18375,18375,18375,20000,18374,100
 *        ret(uvria_CMatchSetup_GetUserSide)=0,1 uvria_tGame.times.jogadores=[24] ret(uvria_CTeamManagement_GetTactics)=! ret(uvria_PU_IsPositionEquivalent)=0,0,1 ret(uvria_PU_GetPlayerRating_ficha)=40..90 */
bool uvria_CFESSelectPlayer_AcceptProcess(int32_t resposta, void *dados)
{
    (void)resposta;
    if (uvria_FE_eMode == 3) uvria_FE_eMode = 12;
    int32_t lugar = lugar_escolhido();
    mostra_ficha(dados);
    switch (uvria_CFESSelectPlayer_ms_eMode) {
    case UVRIA_SELECAO_EDITAR:
        uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESSelectPlayer_ms_tBuildKitTextures);
        uvria_FE_ForwardToScreen(0x3d, true, NULL, NULL);
        return false;
    case UVRIA_SELECAO_TREINO: case UVRIA_SELECAO_DESAFIO: case UVRIA_SELECAO_CARREIRA: break;
    default: return false;
    }
    const uvria_TPlayerInfo *jogador = escolhido();
    if (lugar == -1 || !jogador || !pode_jogar(jogador)) return false;
    if (modo_de_carreira()) fixa_controle();
    if (uvria_CFESSelectPlayer_ms_eMode != UVRIA_SELECAO_CARREIRA) {
        int32_t casa, fora;
        uvria_CGameSetup_GetTeams(&casa, &fora);
        uvria_CMatchSetup_SetMatchTeams(casa, fora, NULL, NULL, true, false, 0);
    }
    if (lugar >= UVRIA_ONZE) poe_no_time();
    segue_em_frente();
    return false;
}
