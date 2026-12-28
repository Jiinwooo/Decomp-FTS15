/* Montagem dos quadros de estatísticas do clube; consultas existentes da temporada. */
#include "uvria_CFESSeasonMyClub_3.h"
#include "uvria_CStat.h"
UVRIA_JOGO(_ZN5CStatC1Ev) extern uvria_CStat *uvria_CStat_cria(uvria_CStat *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *painel,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este,int32_t tipo,int32_t total,uvria_Estatistica_caixa *entrada,int32_t direcao);
UVRIA_JOGO(_ZN13CFESSeasonHub13GetCoachStatsEP11CFEStatsBoxb) extern void uvria_CFESSeasonHub_GetCoachStats(uvria_CFEStatsBox *caixa,bool breve);
UVRIA_JOGO(_ZN13CFESSeasonHub13GetAgentStatsEP11CFEStatsBoxb) extern void uvria_CFESSeasonHub_GetAgentStats(uvria_CFEStatsBox *caixa,bool breve);
UVRIA_JOGO(_ZN13CFESSeasonHub15GetFinanceStatsEP11CFEStatsBoxb) extern void uvria_CFESSeasonHub_GetFinanceStats(uvria_CFEStatsBox *caixa,bool breve);
UVRIA_JOGO(_ZN13CFESSeasonHub18GetObjectivesStatsEP11CFEStatsBox) extern void uvria_CFESSeasonHub_GetObjectivesStats(uvria_CFEStatsBox *caixa);
UVRIA_JOGO(_ZN13CFESSeasonHub18GetStatisticsStatsEP11CFEStatsBoxi) extern void uvria_CFESSeasonHub_GetStatisticsStats(uvria_CFEStatsBox *caixa,int32_t tipo);
UVRIA_JOGO(_ZN13CFESSeasonHub19GetStatisticsStats2EP11CFEStatsBox) extern void uvria_CFESSeasonHub_GetStatisticsStats2(uvria_CFEStatsBox *caixa);

static void remove_quadros(uvria_CFESSeasonMyClub_3 *este)
{
    static const uint8_t ordem[6]={0,1,5,2,3,4};
    static const uint8_t colunas[6]={2,0,0,0,2,3},linhas[6]={1,0,0,1,0,1};
    if(!este->quadros)return;
    for(int32_t i=0;i<6;i++){
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,colunas[i],linhas[i]);
        uvria_CFEStatsBox *c=este->quadros->itens[ordem[i]];
        uvria_CFEPanel_NullComponent(p,c?&c->peca:NULL);
    }
    for(int32_t i=0;i<6;i++){
        uvria_CFEStatsBox *c=este->quadros->itens[ordem[i]];
        if(c)c->peca.vt->destroi_e_apaga(&c->peca);
    }
    if(este->quadros)uvria_apaga_vetor(este->quadros);
    este->quadros=NULL;
}
static void quadro_inteiro(uvria_CFESSeasonMyClub_3 *este,int32_t campo,int32_t col,int32_t linha)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,col,linha);
    uvria_CFEStatsBox *c=uvria_novo(sizeof *c,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEStatsBox_cria(c,r,true);
    este->quadros->itens[campo]=c;
    uvria_CFEStatsBox_Setup(este->quadros->itens[campo],1,0,NULL,0);
    switch(campo){
        case 2:uvria_CFESSeasonHub_GetCoachStats(este->quadros->itens[campo],true);break;
        case 3:uvria_CFESSeasonHub_GetAgentStats(este->quadros->itens[campo],true);break;
        case 0:uvria_CFESSeasonHub_GetFinanceStats(este->quadros->itens[campo],true);break;
        case 4:uvria_CFESSeasonHub_GetObjectivesStats(este->quadros->itens[campo]);break;
    }
    uvria_CFEPanel_AddComponent(p,&este->quadros->itens[campo]->peca,0,0,7,false,false);
}
static void metades(uvria_CFESSeasonMyClub_3 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    r.largura*=0.5f;
    uvria_CFEStatsBox *c=uvria_novo(sizeof *c,0,0);
    este->quadros->itens[1]=uvria_CFEStatsBox_cria(c,r,true);
    uvria_CFEStatsBox_Setup(este->quadros->itens[1],0,0,NULL,-1);
    uvria_CFESSeasonHub_GetStatisticsStats(este->quadros->itens[1],7);
    uvria_CFEPanel_AddComponent(p,&este->quadros->itens[1]->peca,0,0,7,false,false);
    r.x+=uvria_CFEComponent_GetDrawW(&p->peca)*0.5f;
    c=uvria_novo(sizeof *c,0,0);
    este->quadros->itens[5]=uvria_CFEStatsBox_cria(c,r,true);
    uvria_CFEStatsBox_Setup(este->quadros->itens[5],0,0,NULL,-1);
    uvria_CFESSeasonHub_GetStatisticsStats2(este->quadros->itens[5]);
    uvria_CFEPanel_AddComponent(p,&este->quadros->itens[5]->peca,0,0,7,false,false);
}
/* _ZN16CFESSeasonMyClub9InitStatsEv @00252a08
*/
void uvria_CFESSeasonMyClub_InitStats(uvria_CFESSeasonMyClub_3 *este)
{
    uvria_CStat temporario;
    uvria_CStat_cria(&temporario);
    remove_quadros(este);
    este->quadros=uvria_novo_vetor(sizeof *este->quadros,0,0);
    memset(este->quadros,0,sizeof *este->quadros);
    quadro_inteiro(este,2,0,1);
    quadro_inteiro(este,3,2,0);
    quadro_inteiro(este,0,2,1);
    quadro_inteiro(este,4,3,1);
    metades(este);
}
