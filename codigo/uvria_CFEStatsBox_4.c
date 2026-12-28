/* Recorte, fundo dos quadros e encaminhamento para os renderizadores existentes. */
#include "uvria_CFEStatsBox.h"
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN11CFEStatsBox15ShouldDuplicateEP5CStat) extern bool uvria_CFEStatsBox_ShouldDuplicate(uvria_CFEStatsBox *,const uvria_Estatistica_caixa *);
UVRIA_JOGO(_ZN11CFEStatsBox8GetAlphaEfff) extern float uvria_CFEStatsBox_GetAlpha(uvria_CFEStatsBox *,float,float,float);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_ZN11CFEStatsBox15RenderBasicTextEP5CStatb) extern void uvria_CFEStatsBox_RenderBasicText(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox13RenderFixtureEP5CStatb) extern void uvria_CFEStatsBox_RenderFixture(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox12RenderResultEP5CStatb) extern void uvria_CFEStatsBox_RenderResult(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox17RenderLeagueTableEP5CStatb) extern void uvria_CFEStatsBox_RenderLeagueTable(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox17RenderFixtureListEP5CStatb) extern void uvria_CFEStatsBox_RenderFixtureList(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox14RenderTeamInfoEP5CStatb) extern void uvria_CFEStatsBox_RenderTeamInfo(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox11RenderSquadEP5CStatb) extern void uvria_CFEStatsBox_RenderSquad(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox19RenderTransfersInfoEP5CStatb) extern void uvria_CFEStatsBox_RenderTransfersInfo(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox17RenderManagerInfoEP5CStatb) extern void uvria_CFEStatsBox_RenderManagerInfo(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox15RenderAgentListEP5CStatb) extern void uvria_CFEStatsBox_RenderAgentList(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
UVRIA_JOGO(_ZN11CFEStatsBox15RenderCoachListEP5CStatb) extern void uvria_CFEStatsBox_RenderCoachList(uvria_CFEStatsBox *,uvria_Estatistica_caixa *,bool);
static int32_t trunca(float a)
{
    if(a!=a)return 0;
    if(a>=2147483648.0f)return INT32_MAX;
    if(a<=-2147483648.0f)return INT32_MIN;
    return (int32_t)a;
}
static float abre_recorte(uvria_CFEStatsBox *este)
{
    uvria_CFEComponent *p=&este->peca.painel->peca;
    float dx=p->vt->GetXOffset(p);
    bool horizontal=este->direcao==1;
    float x=uvria_CFEComponent_GetDrawX(p);
    float x0=uvria_CContext_GetNativeXFromUniformX(horizontal?x+2.0f:x);
    float y=uvria_CFEComponent_GetDrawY(p);
    float y0=uvria_CContext_GetNativeYFromUniformY(y);
    x=uvria_CFEComponent_GetDrawX(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    float x1=uvria_CContext_GetNativeXFromUniformX(horizontal?(x+w)-2.0f:x+w);
    y=uvria_CFEComponent_GetDrawY(p);
    float h=uvria_CFEComponent_GetDrawH(p);
    float y1=uvria_CContext_GetNativeYFromUniformY(y+h);
    uvria_XGS2D_EnableScissorTesting(trunca(x0),trunca(y0),trunca(x1),trunca(y1));
    return dx;
}
static float posicao_y(uvria_CFEStatsBox *este,uvria_Estatistica_caixa *item,bool dup)
{
    float y=este->y;
    if(este->tipo==0){
        for(uvria_Estatistica_caixa *p=este->itens;p!=item;++p)y=(y+p->altura)+14.0f;
    }else if(este->tipo==1&&este->direcao==0&&este->total>0){
        float ciclo=0.0f;bool chegou=false;
        for(int32_t i=0;i<este->total;i++){
            uvria_Estatistica_caixa *p=&este->itens[i];
            ciclo+=p->altura;
            if(p==item)chegou=true;
            if(!chegou)y=(y+p->altura)+14.0f;
            ciclo+=14.0f;
        }
        if(dup)y=ciclo+y;
        if(y+item->altura<este->area.y)y=ciclo+y;
    }
    return y;
}
static void desenha(uvria_CFEStatsBox *este,uvria_Estatistica_caixa *item,bool dup)
{
    switch(item->tipo){
        case 0:uvria_CFEStatsBox_RenderBasicText(este,item,dup);break;
        case 1:uvria_CFEStatsBox_RenderFixture(este,item,dup);break;
        case 2:uvria_CFEStatsBox_RenderResult(este,item,dup);break;
        case 3:uvria_CFEStatsBox_RenderLeagueTable(este,item,dup);break;
        case 4:uvria_CFEStatsBox_RenderFixtureList(este,item,dup);break;
        case 5:uvria_CFEStatsBox_RenderTeamInfo(este,item,dup);break;
        case 6:uvria_CFEStatsBox_RenderSquad(este,item,dup);break;
        case 7:uvria_CFEStatsBox_RenderTransfersInfo(este,item,dup);break;
        case 8:uvria_CFEStatsBox_RenderManagerInfo(este,item,false);break;
        case 9:uvria_CFEStatsBox_RenderAgentList(este,item,dup);break;
        case 10:uvria_CFEStatsBox_RenderCoachList(este,item,dup);break;
    }
}
/* _ZN11CFEStatsBox6RenderEv @0021006c
*/
void uvria_CFEStatsBox_Render(uvria_CFEStatsBox *este)
{
    float inicio=este->area.x,dx=abre_recorte(este),largura=este->area.largura;
    float x=inicio+dx,centro=x+largura*0.5f;
    float rx=(float)trunca(x),rw=(float)trunca(largura);
    for(int32_t i=0;i<este->total;i++){
        if(este->tipo==2&&i!=este->atual)continue;
        uvria_Estatistica_caixa *item=&este->itens[i];
        bool duas=uvria_CFEStatsBox_ShouldDuplicate(este,item);
        for(int32_t j=0;j<(duas?2:1);j++){
            bool dup=j>0;
            float y=posicao_y(este,item,dup),h=este->itens[i].altura;
            if((i==0||este->direcao!=1)&&este->itens[i].tipo!=8){
                float alpha=uvria_CFEStatsBox_GetAlpha(este,centro,y,h);
                uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0x32ffffffu,alpha);
                uvria_FEBU_RoundedBox_coordenadas(rx,(float)trunca(y)-2.0f,rw,(float)trunca(h)+4.0f,cor,false,0.0f,15,1.0f,false,0xff000000u);
            }
            desenha(este,&este->itens[i],dup);
        }
    }
    uvria_XGS2D_DisableScissorTesting();
}
