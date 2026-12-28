/* Ataque, meio de campo e defesa na apresentação dos times. */
#include "uvria_CFEStatsBars.h"
UVRIA_JOGO(_ZTV12CFEStatsBars) extern const void *const uvria_vt_CFEStatsBars[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN12CFEStatsBarsC2Eib @0020dcc0 */
uvria_CFEStatsBars *uvria_CFEStatsBars_cria(uvria_CFEStatsBars *este,int32_t time,bool esquerda)
{
    uvria_CFEComponent_cria(&este->peca);este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEStatsBars+2);
    este->time=time;este->esquerda=esquerda;return este;
}
/* _ZN12CFEStatsBarsD0Ev @0020e098 */
void uvria_CFEStatsBars_destroi_e_apaga(uvria_CFEStatsBars *este){uvria_CFEComponent_destroi(&este->peca);uvria_apaga(este);}
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
/* _ZN12CFEStatsBars7ProcessEv @0020e0a8 */
void uvria_CFEStatsBars_Process(uvria_CFEStatsBars *este){uvria_CFEComponent_Scroller_Process_Component(&este->peca);}

UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CDataBase12GetTeamStatsEiRiS0_S0_) extern void uvria_CDataBase_GetTeamStats(int32_t time,int32_t *defesa,int32_t *meio,int32_t *ataque);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t posicao);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_ZN12CFEComponent17s_fAlpha_MenuItemE) extern float uvria_CFEComponent_s_fAlpha_MenuItem;
UVRIA_JOGO(_ZN12CFEStatsBars12DrawStatTextEffffi) extern float uvria_CFEStatsBars_DrawStatText(uvria_CFEStatsBars *este,float x,float y,float largura,float altura,int32_t grupo);
void uvria_CFEStatsBars_DrawStatBox(uvria_CFEStatsBars *este,float x,float y,int32_t valor,uint32_t cor);
/* _ZN12CFEStatsBars6RenderEv @0020dcfc
 * DrawStatText não lê a largura nem a altura; o ARM não prepara esses dois argumentos.
*/
void uvria_CFEStatsBars_Render(uvria_CFEStatsBars *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca))return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    /* GetTeamStats escreve os três resultados, inclusive quando não encontra o time. */
    enum { TOTAL_SETORES=3 };int32_t valores[TOTAL_SETORES];uvria_CDataBase_GetTeamStats(este->time,&valores[0],&valores[1],&valores[2]);
    float x=floorf(uvria_CFEComponent_GetDrawX(&este->peca)),y=floorf(uvria_CFEComponent_GetDrawY(&este->peca));
    for(int32_t i=0;i<TOTAL_SETORES;++i){
        bool esquerda=este->esquerda;float primeira=uvria_CFEComponent_GetDrawW(&este->peca);
        float w=esquerda?primeira:uvria_CFEComponent_GetDrawW(&este->peca);
        float h=uvria_CFEComponent_GetDrawH(&este->peca);
        float passo=uvria_CFEStatsBars_DrawStatText(este,esquerda?x:x+primeira,y,w,h,i);
        uint32_t base=uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)i);
        uint32_t cor=uvria_XGSColour_AddPercentileAlpha(base,uvria_CFEComponent_s_fAlpha_MenuItem);
        uvria_CFEStatsBars_DrawStatBox(este,esquerda?x+24.0f:x-22.0f,y+3.0f,valores[i],cor);
        y+=passo;
    }
}
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffjjjj) extern void uvria_FTS2D_DrawRectCol_quatro(float x,float y,float largura,float altura,uint32_t a,uint32_t b,uint32_t c,uint32_t d);
/* _ZN12CFEStatsBars11DrawStatBoxEffij @0020df6c */
void uvria_CFEStatsBars_DrawStatBox(uvria_CFEStatsBars *este,float x,float y,int32_t valor,uint32_t cor)
{
    float w=(float)((int32_t)uvria_CFEComponent_GetDrawW(&este->peca)-2);
    uvria_FTS2D_DrawRectCol(x,y,w,5.0f,0xff303030u);
    float preenchida=w*((float)valor/100.0f);
    uvria_FTS2D_DrawRectCol_quatro(este->esquerda?x:(w+x)-preenchida,y,preenchida,5.0f,cor,cor,cor,cor);
}
