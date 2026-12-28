/* Informações de um dos times na apresentação da partida. */
#include "uvria_CFETeamInfo.h"
UVRIA_JOGO(_ZTV11CFETeamInfo) extern const void *const uvria_vt_CFETeamInfo[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN11CFETeamInfoC1Ev @0021c424 */
uvria_CFETeamInfo *uvria_CFETeamInfo_cria(uvria_CFETeamInfo *este)
{
    uvria_CFEComponent_cria(&este->peca);este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamInfo+2);
    este->barras=NULL;return este;
}
static void desmontar(uvria_CFETeamInfo *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamInfo+2);
    if(este->barras){uvria_CFEComponent *p=&este->barras->peca;p->vt->destroi_e_apaga(p);este->barras=NULL;}
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN11CFETeamInfoD2Ev @0021c458
*/
uvria_CFETeamInfo *uvria_CFETeamInfo_destroi(uvria_CFETeamInfo *este){desmontar(este);return este;}
/* _ZN11CFETeamInfoD0Ev @0021c4ac
*/
void uvria_CFETeamInfo_destroi_e_apaga(uvria_CFETeamInfo *este){desmontar(este);uvria_apaga(este);}
/* _ZN11CFETeamInfo7ProcessEv @0021c688 */
bool uvria_CFETeamInfo_Process(uvria_CFETeamInfo *este){(void)este;return true;}
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float y);
/* _ZN11CFETeamInfo15SetStatsBarsPosEffff @0021cbfc
*/
void uvria_CFETeamInfo_SetStatsBarsPos(uvria_CFETeamInfo *este,float x,float y,float largura,float altura)
{
    if(!este->barras)return;
    uvria_CFEComponent *p=&este->barras->peca;
    uvria_CFEComponent_SetDrawX(p,x);uvria_CFEComponent_SetTouchX(p,x);
    p=&este->barras->peca;uvria_CFEComponent_SetDrawY(p,y);uvria_CFEComponent_SetTouchY(p,y);
    p=&este->barras->peca;p->vt->SetW(p,largura);p=&este->barras->peca;p->vt->SetH(p,altura);
}

UVRIA_TAMANHO32(uvria_CFEStatsBars,0xac);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEStatsBarsC2Eib) extern uvria_CFEStatsBars *uvria_CFEStatsBars_cria(uvria_CFEStatsBars *este,int32_t time,bool esquerda);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t id,int32_t formato,bool localizado,int32_t lado);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t capacidade);
/* _ZN11CFETeamInfo4InitEi5TRectbbb @0021c508
*/
void uvria_CFETeamInfo_Init(uvria_CFETeamInfo *este,int32_t time,uvria_TRect area,bool esquerda,bool com_barras,bool ativo)
{
    uvria_CFEComponent_SetPosition(&este->peca,area.x,area.y,0,NULL);
    uvria_CFEComponent_SetDrawDimensions(&este->peca,area.largura,area.altura);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,area.largura,area.altura);
    este->esquerda=esquerda;este->time=time;este->ativo=ativo;este->em_rede=uvria_XNET_bAreLinked;
    if(com_barras){
        uvria_CFEStatsBars *barras=uvria_novo(sizeof *barras,0,0);
        uvria_CFEStatsBars_cria(barras,este->time,esquerda);este->barras=barras;
        float x=uvria_CFEComponent_GetDrawX(&este->peca);
        if(esquerda)x+=35.0f;else x=(x-uvria_CFEComponent_GetDrawW(&este->peca))-35.0f;
        float y=uvria_CFEComponent_GetDrawY(&este->peca);
        uvria_CFEComponent_SetPosition(&barras->peca,x,y,0,NULL);
        uvria_CFEComponent *p=&este->barras->peca;
        uvria_CFEComponent_SetDrawDimensions(p,area.largura,area.altura);
        uvria_CFEComponent_SetTouchDimensions(p,area.largura,area.altura);
    }else este->barras=NULL;
    const uvria_letra *nome=uvria_CDataBase_GetTeamName(este->time,2,true,este->esquerda?0:1);
    uvria_FESU_Capitalize(este->nome,nome,128);
}
