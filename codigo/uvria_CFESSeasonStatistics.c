/* Estatísticas de temporada, classificação de ligas e resultados de torneios. */
#include "uvria_CFESSeasonStatistics.h"
typedef struct uvria_Menu_estat_temporada uvria_Menu_estat_temporada;
typedef struct {
    void (*destroi)(uvria_Menu_estat_temporada *); void (*destroi_e_apaga)(uvria_Menu_estat_temporada *);
    bool (*Process)(uvria_Menu_estat_temporada *); void (*Render)(uvria_Menu_estat_temporada *);
} uvria_Menu_estat_temporada_vt;
struct uvria_Menu_estat_temporada {
    const uvria_Menu_estat_temporada_vt *vt; uvria_TRect desenho;
    uvria_CFEScreen *tela; uvria_CFEScroller *rolagem; uint8_t transicao[4]; uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0xb4-0x24]; int32_t selecao;
};
UVRIA_LAYOUT32(uvria_Menu_estat_temporada,selecao,0xb4);
UVRIA_JOGO(_ZN20CFESSeasonStatistics7m_pMenuE) extern uvria_Menu_estat_temporada *uvria_CFESSeasonStatistics_menu;
UVRIA_JOGO(_ZTV20CFESSeasonStatistics) extern const void *const uvria_vt_CFESSeasonStatistics[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
/* _ZN20CFESSeasonStatisticsC1Ev @0025b180 */
uvria_CFESSeasonStatistics *uvria_CFESSeasonStatistics_cria(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonStatistics + 2);
    este->quadros=NULL; return este;
}
/* _ZN20CFESSeasonStatisticsD2Ev @0025b1b4 */
uvria_CFESSeasonStatistics *uvria_CFESSeasonStatistics_destroi(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); return este;
}
/* _ZN20CFESSeasonStatisticsD0Ev @0025b1b8 */
void uvria_CFESSeasonStatistics_destroi_e_apaga(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN20CFESSeasonStatistics12InitHelpTextEv @0025b1c8 */
void uvria_CFESSeasonStatistics_InitHelpText(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
}
/* _ZN20CFESSeasonStatistics6RenderEv @0025c9f8 */
void uvria_CFESSeasonStatistics_Render(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_CFESSeasonStatistics_menu->vt->Render(uvria_CFESSeasonStatistics_menu);
}
/* _ZN20CFESSeasonStatistics12IsFullscreenEv @0025ca48 */
bool uvria_CFESSeasonStatistics_IsFullscreen(const uvria_CFESSeasonStatistics *este)
{
    (void)este; return true;
}
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { int32_t time, saldo, pontos; } uvria_Posicao_liga;
typedef struct {
    uvria_letra titulo[256]; int32_t time_usuario, total;
    uvria_Posicao_liga posicoes[48]; int32_t exibicao;
} uvria_Quadro_liga;
UVRIA_LAYOUT32(uvria_Quadro_liga,time_usuario,0x200);
UVRIA_LAYOUT32(uvria_Quadro_liga,posicoes,0x208);
UVRIA_LAYOUT32(uvria_Quadro_liga,exibicao,0x448);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t qual);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CLeagueTable *liga,int32_t grupo);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_TLeagueTableEntry *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *liga,int32_t indice);
UVRIA_JOGO(_ZN17TLeagueTableEntry17GetGoalDifferenceEv) extern int32_t uvria_TLeagueTableEntry_GetGoalDifference(const uvria_TLeagueTableEntry *linha);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int32_t uvria_TLeagueTableEntry_GetNumPoints(const uvria_TLeagueTableEntry *linha);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(uvria_CTournament *torneio);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *saida,const char *formato,...);
/* _ZN20CFESSeasonStatistics14GetLeagueTableER5CStat16ETournamentIndexi @0025c5c0
*/
bool uvria_CFESSeasonStatistics_GetLeagueTable(uvria_CFESSeasonStatistics *este,uvria_Quadro_liga *quadro,int32_t indice,int32_t opcao)
{
    (void)este; (void)opcao;
    uvria_CTournament *torneio=uvria_CSeason_GetSpecificTournament(indice);
    if (!torneio) return false;
    uvria_CLeagueTable *liga=uvria_CTournament_GetLeagueTable(torneio);
    int32_t grupo=0;
    if (uvria_CTournament_IsTeamInTournament(torneio,uvria_CSeason_GetUserTeamID()))
        grupo=uvria_CTournament_GetTeamGroup(torneio,uvria_CSeason_GetUserTeamID());
    quadro->time_usuario=uvria_CSeason_GetUserTeamID();
    quadro->total=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,grupo);
    for (int32_t i=0; i<quadro->total; ++i) {
        int32_t por_grupo=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,grupo);
        uvria_TLeagueTableEntry *linha=uvria_CLeagueTable_GetLeagueTableEntryByIndex(liga,grupo*por_grupo+i);
        uint16_t time; __builtin_memcpy(&time,linha->desconhecido_0,sizeof time);
        quadro->posicoes[i].time=time;
        quadro->posicoes[i].saldo=uvria_TLeagueTableEntry_GetGoalDifference(linha);
        quadro->posicoes[i].pontos=uvria_TLeagueTableEntry_GetNumPoints(linha);
    }
    int32_t id=uvria_CTournament_GetNumStartingGroups(torneio)<2 ? 0x8e3 : 0xda+grupo;
    uvria_xsprintf_c(quadro->titulo,"%s",uvria_FTSstring(id));
    quadro->exibicao=9; return true;
}
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool b,bool c);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
/* _ZN20CFESSeasonStatistics7ProcessEv @0025c834
*/
void uvria_CFESSeasonStatistics_Process(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESSeasonStatistics_menu->vt->Process(uvria_CFESSeasonStatistics_menu)) {
        int32_t indice=-1;
        switch (uvria_CFESSeasonStatistics_menu->selecao) {
        case 0: uvria_FE_ForwardToScreen(0x31,true,NULL,NULL); break;
        case 1:
            indice=0;
            if (uvria_CSeason_GetSeasonID()==8 && uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(0))) {
                indice=uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(11)) ? 12 : 11;
            }
            break;
        case 2: indice=3; break;
        case 3: indice=uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(1)) ? 4 : 1; break;
        case 4: indice=uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(2)) ? 5 : 2; break;
        }
        if (uvria_CFESSeasonStatistics_menu->selecao!=0) {
            uvria_CSeason_SetDisplayTournIndex(indice);
            (void)uvria_CTournament_HasStarted(uvria_CSeason_GetSpecificTournament(indice));
            uvria_FE_ForwardToScreen(0x30,true,NULL,NULL);
        }
    }
    if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)==1) uvria_FE_BackToScreen(true,false,true);
    for (int32_t i=0;i<este->total;++i) {
        uvria_CFEComponent *quadro=este->quadros[i];
        if (quadro) quadro->vt->Process(quadro);
    }
}
