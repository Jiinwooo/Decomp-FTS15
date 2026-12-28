/* Composição dos quadros de calendário e estatísticas de torneios. */
#include "uvria_CFESSeasonStatistics_4.h"
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este,int32_t tipo,int32_t total,uvria_Estatistica_caixa *entrada,int32_t direcao);
UVRIA_JOGO(_ZN18CFESSeasonSchedule16GetScheduleStatsEP11CFEStatsBox) extern bool uvria_CFESSeasonSchedule_GetScheduleStats(uvria_CFEStatsBox *caixa);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZN20CFESSeasonStatistics13GetTournStatsE16ETournamentIndexP11CFEStatsBox) extern void uvria_CFESSeasonStatistics_GetTournStats(uvria_CFESSeasonStatistics_3 *este,int32_t torneio,uvria_CFEStatsBox *caixa);
UVRIA_JOGO(_ZN20CFESSeasonStatistics23GetTournTableOrFixturesE16ETournamentIndexP11CFEStatsBox) extern void uvria_CFESSeasonStatistics_GetTournTableOrFixtures(uvria_CFESSeasonStatistics_3 *este,int32_t torneio,uvria_CFEStatsBox *caixa);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t qual);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);

static void quadro_inteiro(uvria_CFESSeasonStatistics_3 *este,int32_t i,uvria_CFEPanel *p)
{
    uvria_CFEStatsBox *c=uvria_novo(sizeof *c,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEStatsBox_cria(c,r,true);
    este->quadros[i].caixa=c;
    uvria_CFEStatsBox_Setup(este->quadros[i].caixa,1,0,NULL,0);
}
static void anexar(uvria_CFESSeasonStatistics_3 *este,int32_t i,uvria_CFEPanel *p,bool inteiro)
{
    uvria_CFEPanel_AddComponent(p,&este->quadros[i].caixa->peca,0,inteiro?-40.0f:0.0f,inteiro?4:7,false,false);
}
static void torneio(uvria_CFESSeasonStatistics_3 *este,int32_t i,int32_t qual)
{
    /* No ARM GetTournStats sobrescreve r0 por r1 na entrada, nunca lê o primeiro argumento. */
    uvria_CFESSeasonStatistics_GetTournStats(este,qual,este->quadros[i].caixa);
    uvria_CFESSeasonStatistics_GetTournTableOrFixtures(este,qual,este->quadros[i].caixa);
}
static void quadro_complementar(uvria_CFESSeasonStatistics_3 *este,int32_t i,int32_t rodada)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,rodada);
    quadro_inteiro(este,i,p);
    int32_t qual=i+1;
    if(!uvria_CTournament_HasStarted(uvria_CSeason_GetSpecificTournament(qual)))qual-=3;
    torneio(este,i,qual);
    anexar(este,i,p,true);
}
/* _ZN20CFESSeasonStatistics9InitStatsEv @0025b5e8
*/
void uvria_CFESSeasonStatistics_InitStats(uvria_CFESSeasonStatistics_3 *este)
{
    if(este->quadros){
        /* Ambos operator delete/delete[] da biblioteca chamam o mesmo Free_Internal. */
        uvria_apaga(este->quadros);este->quadros=NULL;
    }
    bool reduzido=((uint32_t)uvria_CSeason_GetSeasonID()-7u)<2u;
    uint32_t total=reduzido?3u:5u;
    este->quadros=uvria_novo_vetor(total*sizeof *este->quadros,0,0);
    memset(este->quadros,0,total*sizeof *este->quadros);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    quadro_inteiro(este,0,p);
    if(uvria_CFESSeasonSchedule_GetScheduleStats(este->quadros[0].caixa))anexar(este,0,p,true);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,reduzido?2:1,0);
    quadro_inteiro(este,1,p);
    /* Defeito da original: o quadro anterior desse painel é substituído sem desalocar. */
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEStatsBox *c=uvria_novo(sizeof *c,0,0);
    este->quadros[1].caixa=uvria_CFEStatsBox_cria(c,r,true);
    uvria_CFEStatsBox_Setup(este->quadros[1].caixa,0,0,NULL,-1);
    torneio(este,1,0);
    anexar(este,1,p,false);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,reduzido?3:2,0);
    quadro_inteiro(este,2,p);
    torneio(este,2,3);
    anexar(este,2,p,true);
    if(!reduzido){quadro_complementar(este,3,0);quadro_complementar(este,4,1);}
}
