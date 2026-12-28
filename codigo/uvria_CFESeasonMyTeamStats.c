/* Resumo do clube: popula uma tabela e alterna o sentido de classificação. */
#include "uvria_CFESeasonMyTeamStats.h"
UVRIA_JOGO(_ZTV20CFESeasonMyTeamStats) extern const void *const uvria_vt_CFESeasonMyTeamStats[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
typedef struct {uint8_t desconhecido_00[0x84 + UVRIA_PONTEIROS(16)];int32_t estado;} uvria_Contexto_estat_time;
UVRIA_LAYOUT32(uvria_Contexto_estat_time,estado,0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_estat_time *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN17CFESSeasonOptions7m_pMenuE) extern uvria_CFEPanelMenu *uvria_CFESSeasonOptions_menu;
UVRIA_JOGO(_ZN20CFESeasonMyTeamStats22SetupAndFillStatsTableEP8CFEPanel) extern void uvria_CFESeasonMyTeamStats_SetupAndFillStatsTable(uvria_CFESeasonMyTeamStats *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *painel,uvria_CFEComponent *item,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN8CFETable4SortE10EGroupTypeibPi) extern void uvria_CFETable_Sort(uvria_CFETable *este,int32_t grupo,int32_t coluna,bool inverter,int32_t *ordem);
static void desmontar(uvria_CFESeasonMyTeamStats *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESeasonMyTeamStats+2);
    if(este->tabela){uvria_CFEComponent *p=&este->tabela->peca;p->vt->destroi_e_apaga(p);este->tabela=NULL;}
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN20CFESeasonMyTeamStatsD2Ev @00209308
*/
uvria_CFESeasonMyTeamStats *uvria_CFESeasonMyTeamStats_destroi(uvria_CFESeasonMyTeamStats *este){desmontar(este);return este;}
/* _ZN20CFESeasonMyTeamStatsD0Ev @00209388
*/
void uvria_CFESeasonMyTeamStats_destroi_e_apaga(uvria_CFESeasonMyTeamStats *este){desmontar(este);uvria_apaga(este);}
/* _ZN20CFESeasonMyTeamStats4InitEP8CFEPanelP9CFEScreen @0020982c
*/
void uvria_CFESeasonMyTeamStats_Init(uvria_CFESeasonMyTeamStats *este,uvria_CFEPanel *painel,uvria_CFEScreen *tela)
{
    (void)tela;if(uvria_CContext_ms_pThis->estado == 2)return;
    uvria_CFESeasonMyTeamStats_SetupAndFillStatsTable(este,painel);
    uvria_CFEPanel_AddComponent(painel,&este->tabela->peca,0,0,0,false,false);
}
/* _ZN20CFESeasonMyTeamStats7ProcessEv @002098a0
*/
bool uvria_CFESeasonMyTeamStats_Process(uvria_CFESeasonMyTeamStats *este)
{
    uvria_CFETable *tab=este->tabela;
    const uvria_Tabela_time_vt *vt=(const uvria_Tabela_time_vt *)tab->peca.vt;
    if(vt->Process(tab)){
        tab=este->tabela;
        if(tab->selecao.y == -1){
            este->inverter=tab->selecao.x == este->coluna && !este->inverter;
            este->coluna=tab->selecao.x;
            uvria_CFETable_Sort(tab,2,este->coluna,este->inverter,NULL);
        }
    }
    return false;
}
/* _ZN20CFESeasonMyTeamStats6RenderEv @00209924
*/
void uvria_CFESeasonMyTeamStats_Render(uvria_CFESeasonMyTeamStats *este)
{
    (void)este;uvria_CFEComponent *m=&uvria_CFESSeasonOptions_menu->peca;m->vt->Render(m);
}
