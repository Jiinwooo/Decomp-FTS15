/* Tela do clube: menu com cinco caminhos, quadros de resumo e o pedido de demissão. */
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CFEPanelScreen.h"
#include "uvria_CMyProfile.h"

enum { TEXTO = 256, QUADROS = 6, OPCOES = 5 };
typedef struct { uvria_CFEComponent *itens[QUADROS]; } uvria_Quadros_clube_13;
typedef struct { uvria_CFEPanel *itens[OPCOES]; } uvria_Paineis_clube_13;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Quadros_clube_13 *quadros;
    uvria_CFEPanelMenu_13 *menu;
} uvria_CFESSeasonMyClub_13;
UVRIA_LAYOUT32(uvria_CFESSeasonMyClub_13, menu, 0xf0);

UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_ZN7CSeason6DeleteE9ESaveSlotb) extern void uvria_CSeason_Delete(int32_t slot,bool definitivo);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t total,int32_t *telas);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary20SetScreenForwardOnlyEb) extern void uvria_CFESSeasonFinanceSummary_SetScreenForwardOnly(bool ativo);
UVRIA_JOGO(_ZN16CFESSeasonMyClub12StatsPressedEv) extern void uvria_CFESSeasonMyClub_StatsPressed(void);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN20CFESSeasonObjectives15ms_bForwardOnlyE) extern bool uvria_CFESSeasonObjectives_ms_bForwardOnly;
UVRIA_JOGO(_ZN7CSeason24SetShownSeasonObjectivesEb) extern void uvria_CSeason_SetShownSeasonObjectives(bool valor);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(dado_006c4ea4) extern int32_t uvria_season_my_club_textos[OPCOES];
UVRIA_JOGO(sSeasonMyClubImages) extern const char *uvria_sSeasonMyClubImages[OPCOES];
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_CFEPanelMenu_13 *uvria_CFEPanelMenu_cria_imagens(void *este, uvria_CFEPanel **paineis, const int32_t *textos, const char **imagens, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN16CFESSeasonMyClub15ms_bResetMyClubE) extern bool uvria_CFESSeasonMyClub_ms_bResetMyClub;
UVRIA_JOGO(_ZN16CFESSeasonMyClub9InitStatsEv) extern void uvria_CFESSeasonMyClub_InitStats(uvria_CFESSeasonMyClub_13 *este);

/* Demissão confirmada: apaga a carreira e volta ao menu principal. */
/* _ZN16CFESSeasonMyClub14DeleteCallbackEiPv @00253508
*/
bool uvria_CFESSeasonMyClub_DeleteCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    if (uvria_CSeason_GetIsManagerMode()) {
        uvria_letra texto[TEXTO];
        uvria_xsnprintf(texto, TEXTO, u"%i", uvria_CSeason_GetUserTeamID());
        uvria_FootballAnalytics_LogEvent_valor(73, false, texto, uvria_aEvents[73]);
        if (!uvria_MP_cMyProfile.desconhecido_8a86) {       /* a primeira demissão desta conta */
            int32_t temporada = uvria_CSeason_GetSeasonCount();
            int32_t rodada = uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(0));
            uvria_xsnprintf(texto, TEXTO, u"Season %i, Domestic Week %i", temporada + 1, rodada);
            uvria_FootballAnalytics_LogEvent_valor(100, false, texto, uvria_aEvents[100]);
            uvria_MP_cMyProfile.desconhecido_8a86 = 1;
        }
    }
    uvria_CXGSTextureCache_EmptyCache();
    uvria_CSeason_Delete(-1, true);
    uvria_FE_DeleteScreenStack(0, NULL);
    uvria_FE_ForwardToScreen(1, true, NULL, NULL);
    return false;
}

/* _ZN16CFESSeasonMyClub8InitMenuEv @00252fb0
 * Trecho morto: o laço da original vai de 0 a 4 e sai no 4; o desvio para índice maior que 4 nunca acontece.
*/
void uvria_CFESSeasonMyClub_InitMenu(uvria_CFESSeasonMyClub_13 *este)
{
    static const struct { int8_t coluna, ordem; } lugares[OPCOES] = { {2, 1}, {1, 0}, {1, 1}, {2, 0}, {3, 1} };
    uvria_Paineis_clube_13 *paineis = uvria_novo_vetor(sizeof *paineis, 0, 0);
    memset(paineis, 0, sizeof *paineis);
    for (int32_t i = 0; i < OPCOES; ++i) paineis->itens[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, lugares[i].coluna, lugares[i].ordem);
    uvria_CFEPanelMenu_13 *menu = uvria_novo(sizeof *menu, 0, 0);
    este->menu = uvria_CFEPanelMenu_cria_imagens(menu, paineis->itens, uvria_season_my_club_textos, uvria_sSeasonMyClubImages, OPCOES, 90, false, -1);
}

/* _ZN16CFESSeasonMyClub4ExitEv @00253100
*/
void uvria_CFESSeasonMyClub_Exit(uvria_CFESSeasonMyClub_13 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        este->menu->peca.vt->destroi_e_apaga(&este->menu->peca);
        este->menu = NULL;
    }
    if (!este->quadros) return;
    for (int32_t i = 0; i < QUADROS; ++i) {
        uvria_CFEComponent *quadro = este->quadros->itens[i];
        if (!quadro) continue;
        quadro->vt->destroi_e_apaga(quadro);
        este->quadros->itens[i] = NULL;
    }
    uvria_apaga_vetor(este->quadros);
    este->quadros = NULL;
}

static void escolhe(int32_t opcao)
{
    switch (opcao) {
    case 0:
        uvria_CFESSeasonFinanceSummary_SetScreenForwardOnly(false);
        uvria_FE_ForwardToScreen(46, true, NULL, NULL);
        break;
    case 1: uvria_CFESSeasonMyClub_StatsPressed(); break;
    case 2:
        uvria_FE_ResetFlow();
        uvria_FE_eMode = 11;
        uvria_FE_FlowForward();
        break;
    case 3: uvria_FE_ForwardToScreen(52, true, NULL, NULL); break;
    case 4:
        uvria_CFESSeasonObjectives_ms_bForwardOnly = false;
        uvria_CSeason_SetShownSeasonObjectives(true);
        uvria_FE_ForwardToScreen(44, true, NULL, NULL);
        break;
    }
}

/* _ZN16CFESSeasonMyClub7ProcessEv @00253258
*/
void uvria_CFESSeasonMyClub_Process(uvria_CFESSeasonMyClub_13 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESSeasonMyClub_ms_bResetMyClub) {
        uvria_CFESSeasonMyClub_InitStats(este);
        uvria_CFESSeasonMyClub_ms_bResetMyClub = false;
    }
    if (este->menu->peca.vt->Process(&este->menu->peca)) escolhe(este->menu->selecao);
    for (int32_t i = 0; i < QUADROS; ++i) {
        uvria_CFEComponent *quadro = este->quadros->itens[i];
        if (quadro) quadro->vt->Process(quadro);
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) uvria_FE_BackToScreen(true, false, true);
    else if (botao == 13) {
        const uvria_letra *titulo = uvria_FTSstring(0x893);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonMyClub_DeleteCallback, NULL, 1, titulo, uvria_FTSstring(0x895), 0, NULL, 0, 128, false);
    }
}
