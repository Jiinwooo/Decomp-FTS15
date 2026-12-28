/* Geometria e rolagem das tabelas de resultados. */
#include "uvria_CFESMatchStats_3.h"
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 area,float velocidade);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t qual);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este,int32_t qual,float y);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEb) extern void uvria_CFEScreen_Scroller_Enable(uvria_CFEScreen *este,bool ativo);
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static bool excede(uvria_CFEComponent **slot)
{
    if(!*slot)return false;
    float y=uvria_CFEComponent_GetDrawY(*slot);
    float h=uvria_CFEComponent_GetDrawH(*slot);
    return (((y+h)+22.0f)+20.0f)+5.0f>uvria_CContext_s_fViewportHeight;
}
static void area_rolavel(uvria_CFESMatchStats_3 *este,uint32_t i,uvria_CFEComponent *p,float h)
{
    float x=uvria_CFEComponent_GetDrawX(p);
    float y=uvria_CFEComponent_GetDrawY(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    uvria_CFEScreen_Scroller_SetScrollableArea(&este->tela.tela,i,x,y,w,h);
}
static void estilo_rolagem(uvria_CFESMatchStats_3 *este,uint32_t i)
{
    uvria_CFEScreen_Scroller_SetStyle(&este->tela.tela,i,1,0,
          (uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
}
static void liga_rolagem(uvria_CFESMatchStats_3 *este,uvria_CFEComponent *c,uint32_t i)
{
    uvria_CFEScroller *rolagem=uvria_CFEScreen_Scroller_Get(&este->tela.tela,i);
    uvria_CFEComponent_SetScroller(c,rolagem,&este->tela.tela);
}
static void varias_tabelas(uvria_CFESMatchStats_3 *este)
{
    uvria_CFEScreen_Scroller_Init(&este->tela.tela,(uint32_t)este->total);
    este->rolagem_ativa=true;
    for(int32_t i=0;i<este->total;i++) {
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        uvria_CFEComponent *p=&painel->peca,*c=este->tabelas[i];
        float altura=uvria_CFEComponent_GetDrawH(c);
        float h=uvria_CFEComponent_GetDrawH(p);
        int32_t tamanho=trunca(altura+20.0f);
        if(trunca(h)<tamanho) {
            area_rolavel(este,(uint32_t)i,p,(float)tamanho);
            uvria_Altura_adicional_stats_3 *extra=este->extra;
            float x=uvria_CFEComponent_GetDrawX(p);
            float y=uvria_CFEComponent_GetDrawY(p);
            float w=uvria_CFEComponent_GetDrawW(p);
            h=uvria_CFEComponent_GetDrawH(p);
            if(extra)h-=este->extra->altura;
            uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela.tela,(uint32_t)i,x,y,w,h);
            liga_rolagem(este,c,(uint32_t)i);
            uvria_CFEComponent_Scroller_Process_Component(c);
            estilo_rolagem(este,(uint32_t)i);
            /* A original usa sempre o índice zero para este deslocamento. */
            uvria_CFEScreen_Scroller_SetOffset(&este->tela.tela,0,este->posicao_esquerda);
        }
    }
}
static void uma_tabela(uvria_CFESMatchStats_3 *este,uint32_t i,bool direita)
{
    este->rolagem_ativa=true;
    uvria_CFEComponent **slot=direita?&este->tabelas_direita[0]:&este->tabelas[0];
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,direita?3:1,0);
    uvria_CFEComponent *p=&painel->peca;
    float h=uvria_CFEComponent_GetDrawH(*slot);
    float altura=0.0f;
    if(!direita)altura=uvria_CFEComponent_GetDrawH(p);
    area_rolavel(este,i,p,(float)trunca(h+20.0f));
    float x=uvria_CFEComponent_GetDrawX(p);
    float y=uvria_CFEComponent_GetDrawY(p)+2.0f;
    float w=uvria_CFEComponent_GetDrawW(p);
    if(direita)altura=uvria_CFEComponent_GetDrawH(p);
    else altura=(float)trunca(altura);
    uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela.tela,i,x,y,w,altura-4.0f);
    estilo_rolagem(este,i);
    liga_rolagem(este,*slot,i);
    uvria_CFEComponent_Scroller_Process_Component(*slot);
    uvria_CFEScreen_Scroller_SetOffset(&este->tela.tela,(int32_t)i,direita?este->posicao_direita:este->posicao_esquerda);
}
/* _ZN14CFESMatchStats13SetupScrollerEv @0022e704
*/
void uvria_CFESMatchStats_SetupScroller(uvria_CFESMatchStats_3 *este)
{
    este->rolagem_ativa=false;
    if(este->total>=2)varias_tabelas(este);
    else {
        bool esquerda=excede(&este->tabelas[0]),direita=excede(&este->tabelas_direita[0]);
        if(esquerda){
            uvria_CFEScreen_Scroller_Init(&este->tela.tela,direita?2u:1u);
            uma_tabela(este,0,false);
            if(direita)uma_tabela(este,1,true);
        } else if(direita) {
            uvria_CFEScreen_Scroller_Init(&este->tela.tela,1);
            uma_tabela(este,0,true);
        }
    }
    if(este->rolagem_ativa)uvria_CFEScreen_Scroller_Enable(&este->tela.tela,este->modo==3);
}

typedef struct {uint8_t dados[0x8abe + UVRIA_PONTEIROS(93)];bool em_partida;} uvria_Jogo_matchstats_3;
UVRIA_JOGO(tGame) extern uvria_Jogo_matchstats_3 uvria_tGame;
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZN16CFETeamMatchStat4InitEfb) extern void uvria_CFETeamMatchStat_Init(uvria_CFEComponent *este,float posicao,bool margem);
UVRIA_JOGO(_ZN13CFEMatchStats4InitEb) extern void uvria_CFEMatchStats_Init(uvria_CFEComponent *este,bool compacto);
UVRIA_JOGO(_ZN14CFESMatchStats16SetupGroupSelectEv) extern void uvria_CFESMatchStats_SetupGroupSelect(uvria_CFESMatchStats_3 *este);
static void exibe(uvria_CFEComponent *peca,bool visivel)
{
    if(peca)peca->desconhecido_1c[0]=visivel;
}
static void quadros_partida(uvria_CFESMatchStats_3 *este,bool anexar)
{
    if(este->extra)exibe(&este->extra->peca,false);
    for(int32_t i=0;i<este->total;i++){
        exibe(este->tabelas[i],false);
        exibe(este->tabelas_direita[i],false);
    }
    exibe(este->quadro_equipe,true);
    exibe(este->quadro_partida,true);
    if(!anexar)return;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    if(este->quadro_equipe) {
        uvria_CFEPanel_AddComponent(p,este->quadro_equipe,0,0,0,true,true);
        if(este->quadro_equipe)uvria_CFETeamMatchStat_Init(este->quadro_equipe,0.0f,uvria_tGame.em_partida);
    }
    if(este->quadro_partida) {
        uvria_CFEPanel_AddComponent(p,este->quadro_partida,0,0,0,true,true);
        if(este->quadro_partida)uvria_CFEMatchStats_Init(este->quadro_partida,false);
    }
}
static void tabelas_ativas(uvria_CFESMatchStats_3 *este,bool anexar,int32_t tipo)
{
    if(tipo<1||tipo>5)return;
    bool duplas=(tipo==2||tipo==3||tipo==5);
    for(int32_t i=0;i<este->total;i++) {
        if(!este->tabelas[i]||(duplas&&!este->tabelas_direita[i]))continue;
        bool visivel=i==este->selecionada;
        exibe(este->tabelas[i],visivel);
        if(duplas)exibe(este->tabelas_direita[i],visivel);
        if(!anexar)continue;
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        uvria_CFEPanel_AddComponent(p,este->tabelas[i],0,0,0,true,tipo==3);
        if(duplas){
            p=uvria_CFEPanelScreen_GetPanel(&este->tela,tipo==3?1:3,tipo==3?1:0);
            float h=tipo==3?uvria_CFEComponent_GetDrawH(&p->peca):0.0f;
            uvria_CFEPanel_AddComponent(p,este->tabelas_direita[i],0,0,0,true,tipo==3);
            if(tipo==3) {
                uvria_CFEComponent *c=este->tabelas_direita[i];
                c->vt->SetH(c,(float)trunca((h-20.0f)-4.0f));
            }
        }
    }
    if(tipo==3||tipo==5){
        if(anexar)uvria_CFESMatchStats_SetupGroupSelect(este);
        if(este->extra)exibe(&este->extra->peca,true);
    }
}
/* _ZN14CFESMatchStats19SetActiveComponentsEbb @0022e154
*/
void uvria_CFESMatchStats_SetActiveComponents(uvria_CFESMatchStats_3 *este,bool anexar,bool manter_rolagem)
{
    if(!manter_rolagem&&este->rolagem_ativa)uvria_CFEScreen_Scroller_Enable(&este->tela.tela,false);
    if(este->modo==0)quadros_partida(este,anexar);
    else if(este->modo==3){
        exibe(este->quadro_equipe,false);
        exibe(este->quadro_partida,false);
        if(este->rolagem_ativa)uvria_CFEScreen_Scroller_Enable(&este->tela.tela,true);
        tabelas_ativas(este,anexar,este->tipo);
    }
}
