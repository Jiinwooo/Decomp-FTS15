#include "uvria_CFETableCell.h"
#include "uvria_CFEPanel.h"
struct uvria_CFETableCell_tabela {uvria_CFETableCell celula;};
typedef struct {uvria_CFETable base;uint8_t desconhecido_110[12 + UVRIA_PONTEIROS(1)];int32_t *notas[2];uint8_t modo;} uvria_PlayerStatsTable_2;
UVRIA_LAYOUT32(uvria_PlayerStatsTable_2,notas,0x11c);
UVRIA_LAYOUT32(uvria_PlayerStatsTable_2,modo,0x124);
UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_CFETable *);
UVRIA_JOGO(_ZN8CFETable21RenderTitleBackgroundEv) extern void uvria_CFETable_RenderTitleBackground(uvria_CFETable *);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFETableCell7IsEmptyEv) extern bool uvria_CFETableCell_IsEmpty(uvria_CFETableCell *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z28FESU_GetPlayerStatTextColouriRiS_) extern void uvria_FESU_GetPlayerStatTextColour(int32_t,uint32_t *,uint32_t *);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_ZN12CFEComponent17s_fAlpha_MenuItemE) extern float uvria_CFEComponent_s_fAlpha_MenuItem;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
/* A tabela montada tem painel pai. Sem painel e sem cabecalho a original usa s18 antes de defini-lo; o estado invalido nao fornece coordenada portavel. */
/* _ZN19CFEPlayerStatsTable6RenderEv @00200f04
*/
void uvria_CFEPlayerStatsTable_Render(uvria_PlayerStatsTable_2 *este)
{
    uvria_CFETable *t=&este->base;
    uvria_CFETable_RefreshCellPositions(t);
    float ancora=0;
    if(t->peca.painel) {
        uvria_CFEComponent *p=&t->peca.painel->peca;
        float x=uvria_CFEComponent_GetDrawX(p)+1.0f;
        ancora=uvria_CFEComponent_GetDrawY(p)+1.0f;
        float w=uvria_CFEComponent_GetDrawW(p)-2.0f,h=uvria_CFEComponent_GetDrawH(p)-2.0f;
        uvria_FTS2D_DrawRectCol(x,ancora,w,h,0x8c141428u);
    }
    uvria_CFETable_RenderTitleBackground(t);uvria_FESU_SetFont(1);
    for(int32_t i=-1;i<t->colunas;++i) for(int32_t j=-1;j<t->linhas;++j) {
        uvria_CFETableCell *c=&t->celulas[uvria_CFETable_GetCellIndex(t,i,j)]->celula;
        if(uvria_CFETableCell_IsEmpty(c)) continue;
        uint32_t cor1=UINT32_MAX,cor2=UINT32_MAX;
        uvria_FESU_SetFontScale(0.85f,0.85f);
        if(j==-1) {
            uvria_XGSFont_SetAlign(2);
            float x=uvria_CFEComponent_GetDrawX(&c->peca),w=uvria_CFEComponent_GetDrawW(&c->peca);
            uvria_FESU_SetFontScaleForWidth(c->rotulo,53,-1.0f);
            ancora=x+w*0.5f;
        }
        if(!este->modo&&(i==1||i==3)) {
            int32_t k=i==1?0:1;
            if(j>=0&&j<t->linhas-2&&este->notas[k][j]>=0)
                uvria_FESU_GetPlayerStatTextColour(este->notas[k][j],&cor1,&cor2);
            uvria_XGSFont_SetAlign(2);
            if(j==-1) {
                float x=uvria_CFEComponent_GetDrawX(&c->peca),w=uvria_CFEComponent_GetDrawW(&c->peca);
                ancora=x+w*0.5f;
            }
            uvria_FESU_SetFontScaleForWidth(c->rotulo,(int32_t)uvria_CFEComponent_GetDrawW(&c->peca),-1.0f);
        } else if((!este->modo&&i==2)||(este->modo&&(i==0||i==1))) {
            if(este->modo) cor1=cor2=0xff242424u;
            uvria_XGSFont_SetAlign(2);
            float x=uvria_CFEComponent_GetDrawX(&c->peca),w=uvria_CFEComponent_GetDrawW(&c->peca);
            uvria_FESU_SetFontScaleForWidth(c->rotulo,(int32_t)uvria_CFEComponent_GetDrawW(&c->peca),-1.0f);
            ancora=x+w*0.5f;
        }
        float y=uvria_CFEComponent_GetDrawY(&c->peca),h=uvria_CFEComponent_GetDrawH(&c->peca);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(c->rotulo);
        (void)uvria_XGSColour_AddPercentileAlpha(cor1,uvria_CFEComponent_s_fAlpha_MenuItem);
        uvria_XGSFont_SetColour(cor1,cor2);
        uvria_XGSFont_PrintfUnicode(ancora,(y+h*0.5f)-dim.y*0.5f,c->rotulo);
    }
}
