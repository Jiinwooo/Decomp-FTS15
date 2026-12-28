/* Calendário dos próximos jogos nos painéis de temporada. */
#include "uvria_CFESeasonFixtures.h"
UVRIA_JOGO(_ZTV17CFESeasonFixtures) extern const void *const uvria_vt_CFESeasonFixtures[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
static void desmontar(uvria_CFESeasonFixtures *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESeasonFixtures+2);
    if(este->menu){
        uvria_CFEComponent *m=&este->menu->peca;
        m->vt->destroi_e_apaga(m);este->menu=NULL;
    }
    for(int32_t i=0;i<este->total;++i){
        if(este->tabelas[i]){
            uvria_CFEComponent *t=&este->tabelas[i]->peca;t->vt->destroi_e_apaga(t);
        }
        este->tabelas[i]=NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN17CFESeasonFixturesD1Ev @0020879c
*/
uvria_CFESeasonFixtures *uvria_CFESeasonFixtures_destroi(uvria_CFESeasonFixtures *este){desmontar(este);return este;}
/* _ZN17CFESeasonFixturesD0Ev @002088a4
*/
void uvria_CFESeasonFixtures_destroi_e_apaga(uvria_CFESeasonFixtures *este){desmontar(este);uvria_apaga(este);}
/* _ZN17CFESeasonFixtures6RenderEv @002092b0
*/
void uvria_CFESeasonFixtures_Render(uvria_CFESeasonFixtures *este)
{
    if(!este->menu)return;
    uvria_CFEComponent *m=&este->menu->peca;
    float x=uvria_CFEComponent_GetDrawX(&este->painel->peca) + 1.0f;
    uvria_CFEComponent_SetDrawX(m,x);uvria_CFEComponent_SetTouchX(m,x);
    m=&este->menu->peca;m->vt->Render(m);
}
typedef struct {uint8_t desconhecido_00[0x84 + UVRIA_PONTEIROS(16)];int32_t estado;} uvria_Contexto_calendario;
UVRIA_LAYOUT32(uvria_Contexto_calendario,estado,0x84);
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_calendario *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(dado_006c46f0) extern int32_t uvria_rotulos_calendario[3];
UVRIA_JOGO(_ZN17CFESeasonFixtures26SetupAndFillFixturesTablesEP8CFEPanel) extern void uvria_CFESeasonFixtures_SetupAndFillFixturesTables(uvria_CFESeasonFixtures *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *painel,uvria_CFEComponent *item,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t indice);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_Menu_calendario *uvria_CFEMenu_cria(uvria_Menu_calendario *este,int32_t total,int32_t *itens,int32_t coluna,int32_t linha,int32_t estilo);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_Menu_calendario *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(uvria_Menu_calendario *este,int32_t *valor,int32_t indice);
UVRIA_JOGO(_ZN8CFETable21SetEffectsInitialisedEb) extern void uvria_CFETable_SetEffectsInitialised(uvria_CFETable *este,bool iniciados);
static void exibir_atual(uvria_CFESeasonFixtures *este)
{
    for(int32_t i=0;i<este->total;++i){
        uvria_Visibilidade_calendario *peca=(uvria_Visibilidade_calendario *)&este->tabelas[i]->peca;
        peca->visivel=i==este->atual;
    }
}
/* _ZN17CFESeasonFixtures4InitEP8CFEPanel @00208944
*/
void uvria_CFESeasonFixtures_Init(uvria_CFESeasonFixtures *este,uvria_CFEPanel *painel)
{
    if(uvria_CContext_ms_pThis->estado == 2)return;
    este->painel=painel;
    uvria_CFESeasonFixtures_SetupAndFillFixturesTables(este,painel);
    for(int32_t i=0; i < este->total; ++i)
        uvria_CFEPanel_AddComponent(painel,&este->tabelas[i]->peca,0,0,0,true,false);
    este->menu=NULL;
    if(este->total > 1){
        int32_t id=uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex()));
        uvria_rotulos_calendario[1]=id == 24?0x799:0xda;
        uvria_rotulos_calendario[2]=id == 24?0x79a:0xdb;
        uvria_Menu_calendario *m=uvria_novo(sizeof *m,0,0);
        uvria_CFEMenu_cria(m,1,uvria_rotulos_calendario,1,0,1);este->menu=m;
        float x=uvria_CFEComponent_GetDrawX(&este->tabelas[0]->peca);
        uvria_CFEComponent_SetPosition(&m->peca,x,(uvria_CContext_s_fViewportHeight-22.0f)-este->menu->altura,0,NULL);
        uvria_CFEMenu_SetOption(este->menu,0,1,false,&uvria_rotulos_calendario[1],0,este->total,&este->atual,1.0f,NULL,0);
    }
    exibir_atual(este);
}
/* _ZN17CFESeasonFixtures7ProcessEv @002091a4
*/
bool uvria_CFESeasonFixtures_Process(uvria_CFESeasonFixtures *este)
{
    if(este->menu){
        int32_t opcao=0; /* OptionChanged só escreve neste parâmetro de saída. */
        uvria_CFEComponent *m=&este->menu->peca;m->vt->Process(m);
        if(uvria_CFEMenu_OptionChanged(este->menu,&opcao,-1))exibir_atual(este);
    }
    bool ha_efeito=false;
    for(int32_t i=0; i < este->total; ++i){
        uvria_CFEComponent *t=&este->tabelas[i]->peca;t->vt->Process(t);
        ha_efeito|=este->tabelas[i]->efeitos_iniciados;
    }
    if(ha_efeito)for(int32_t i=0; i < este->total; ++i)uvria_CFETable_SetEffectsInitialised(este->tabelas[i],true);
    return false;
}
