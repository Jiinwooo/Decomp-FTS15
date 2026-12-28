/* Encaminha os eventos aos quatro quadros na ordem usada pela interface. */
#include "uvria_CFESeasonTournamentStats.h"
typedef struct {uint8_t desconhecido_00[0x84 + UVRIA_PONTEIROS(16)];int32_t estado;} uvria_Contexto_estat_torneio;
UVRIA_LAYOUT32(uvria_Contexto_estat_torneio,estado,0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_estat_torneio *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN17CFESSeasonOptions7m_pMenuE) extern uvria_CFEPanelMenu *uvria_CFESSeasonOptions_menu;
UVRIA_JOGO(_ZN24CFESeasonTournamentStats22SetupAndFillStatsTableEP8CFEPanel) extern void uvria_CFESeasonTournamentStats_SetupAndFillStatsTable(uvria_CFESeasonTournamentStats *este,uvria_CFEPanel *painel);
/* _ZN24CFESeasonTournamentStats4InitEP8CFEPanel @0020abb8
*/
void uvria_CFESeasonTournamentStats_Init(uvria_CFESeasonTournamentStats *este,uvria_CFEPanel *painel)
{
    if(uvria_CContext_ms_pThis->estado != 2)uvria_CFESeasonTournamentStats_SetupAndFillStatsTable(este,painel);
}
static void processar(uvria_CFEComponent *q){if(q)q->vt->Process(q);}
/* _ZN24CFESeasonTournamentStats7ProcessEv @0020b9f8
*/
bool uvria_CFESeasonTournamentStats_Process(uvria_CFESeasonTournamentStats *este)
{
    processar(este->quadros[0]);processar(este->quadros[1]);processar(este->quadros[3]);processar(este->quadros[2]);
    return false;
}
/* _ZN24CFESeasonTournamentStats6RenderEv @0020ba68
*/
void uvria_CFESeasonTournamentStats_Render(uvria_CFESeasonTournamentStats *este)
{
    (void)este;uvria_CFEComponent *m=&uvria_CFESSeasonOptions_menu->peca;m->vt->Render(m);
}
UVRIA_JOGO(_ZTV24CFESeasonTournamentStats) extern const void *const uvria_vt_CFESeasonTournamentStats[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void apagar_quadro(uvria_CFEComponent **lugar)
{
    uvria_CFEComponent *q=*lugar;
    if(q){q->vt->destroi_e_apaga(q);*lugar=NULL;}
}
static void desmontar(uvria_CFESeasonTournamentStats *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESeasonTournamentStats+2);
    apagar_quadro(&este->quadros[0]);apagar_quadro(&este->quadros[1]);
    apagar_quadro(&este->quadros[3]);apagar_quadro(&este->quadros[2]);
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN24CFESeasonTournamentStatsD2Ev @0020a9bc
*/
uvria_CFESeasonTournamentStats *uvria_CFESeasonTournamentStats_destroi(uvria_CFESeasonTournamentStats *este){desmontar(este);return este;}
/* _ZN24CFESeasonTournamentStatsD0Ev @0020aafc
*/
void uvria_CFESeasonTournamentStats_destroi_e_apaga(uvria_CFESeasonTournamentStats *este){desmontar(este);uvria_apaga(este);}
