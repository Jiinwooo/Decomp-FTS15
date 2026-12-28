/* Estatísticas da partida, com um quadro para cada equipe. */
#include "uvria_CFETeamMatchStat.h"
struct uvria_CFETeamInfo_partida {
    uvria_CFEComponent peca; uint8_t desconhecido_a4[0xc]; uvria_CFEComponent *barras;
    uint8_t desconhecido_b4[0x1b4-0xb4];
};
UVRIA_LAYOUT32(uvria_CFETeamInfo_partida,barras,0xb0);
UVRIA_TAMANHO32(uvria_CFETeamInfo_partida,0x1b4);
UVRIA_JOGO(_ZTV16CFETeamMatchStat) extern const void *const uvria_vt_CFETeamMatchStat[];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CFETeamInfoC1Ev) extern uvria_CFETeamInfo_partida *uvria_CFETeamInfo_cria(uvria_CFETeamInfo_partida *este);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
/* _ZN16CFETeamMatchStatC2Ev @0021f524
*/
uvria_CFETeamMatchStat *uvria_CFETeamMatchStat_cria(uvria_CFETeamMatchStat *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamMatchStat+2);
    este->mandante=uvria_CFETeamInfo_cria(uvria_novo(sizeof *este->mandante,0,0));
    este->visitante=uvria_CFETeamInfo_cria(uvria_novo(sizeof *este->visitante,0,0));
    return este;
}
static void uvria_libera_time_partida(uvria_CFETeamInfo_partida **campo)
{
    if (*campo) { uvria_CFEComponent *p=&(*campo)->peca; p->vt->destroi_e_apaga(p); *campo=NULL; }
}
static void uvria_desmonta_estatistica_partida(uvria_CFETeamMatchStat *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamMatchStat+2);
    uvria_libera_time_partida(&este->mandante); uvria_libera_time_partida(&este->visitante);
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN16CFETeamMatchStatD1Ev @0021f588
*/
uvria_CFETeamMatchStat *uvria_CFETeamMatchStat_destroi(uvria_CFETeamMatchStat *este)
{
    uvria_desmonta_estatistica_partida(este); return este;
}
/* _ZN16CFETeamMatchStatD0Ev @0021f5fc
*/
void uvria_CFETeamMatchStat_destroi_e_apaga(uvria_CFETeamMatchStat *este)
{
    uvria_desmonta_estatistica_partida(este); uvria_apaga(este);
}
/* _ZN16CFETeamMatchStat7ProcessEv @0021f7fc
*/
bool uvria_CFETeamMatchStat_Process(uvria_CFETeamMatchStat *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if (este->mandante) este->mandante->peca.vt->Process(&este->mandante->peca);
    if (este->visitante) este->visitante->peca.vt->Process(&este->visitante->peca);
    return true;
}
typedef struct { int32_t id; uint8_t desconhecido_4[0x10f8-4 + UVRIA_PONTEIROS(3)]; } uvria_Time_estatistica_partida;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_Time_estatistica_partida times[2];
    uint8_t desconhecido_4a30[0x8aab-0x4a30 + UVRIA_PONTEIROS(52)], lado; bool encerrada;
    uint8_t desconhecido_8aad[0x8abe - 0x8aad]; bool em_partida;
} uvria_TGame_estatistica_partida;
UVRIA_LAYOUT32(uvria_TGame_estatistica_partida,times,0x2840);
UVRIA_LAYOUT32(uvria_TGame_estatistica_partida,lado,0x8aab);
UVRIA_LAYOUT32(uvria_TGame_estatistica_partida,em_partida,0x8abe);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_Partida_estatistica_banco;
UVRIA_JOGO(tGame) extern uvria_TGame_estatistica_partida uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_estatistica_banco uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN11CFETeamInfo4InitEi5TRectbbb) extern void uvria_CFETeamInfo_Init(uvria_CFETeamInfo_partida *este,int32_t id,uvria_TRect area,bool esquerda,bool extra,bool ativo);
/* _ZN16CFETeamMatchStat4InitEfb @0021f678
*/
void uvria_CFETeamMatchStat_Init(uvria_CFETeamMatchStat *este,float posicao,bool margem)
{
    (void)posicao; este->largura_time=uvria_CFEComponent_GetDrawW(&este->peca)*0.5f-10.0f;
    float y=uvria_CFEComponent_GetDrawY(&este->peca); este->y=margem?y+15.0f:y;
    este->x=uvria_CFEComponent_GetDrawX(&este->peca); este->altura=uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_TRect esquerda,direita;
    uvria_XMATH_SetupRect(&esquerda,5.0f,este->y+5.0f,este->largura_time,35.0f);
    uvria_CFETeamInfo_Init(este->mandante,uvria_tGame.times[uvria_tGame.lado].id,esquerda,true,false,true);
    float largura=uvria_CFEComponent_GetDrawW(&este->peca);
    uvria_XMATH_SetupRect(&direita,largura-este->largura_time-5.0f,este->y+5.0f,este->largura_time,35.0f);
    uvria_CFETeamInfo_Init(este->visitante,uvria_tGame.times[uvria_tGame.lado^1].id,direita,false,false,true);
    este->area=(uvria_TRect){0};
}
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
UVRIA_JOGO(_ZN16CFETeamMatchStat21RenderScoreAndScorersEf) extern void uvria_CFETeamMatchStat_RenderScoreAndScorers(uvria_CFETeamMatchStat *este,float y);
static void uvria_desenha_time_partida(uvria_CFETeamMatchStat *este,uvria_CFETeamInfo_partida **campo)
{
    if (!*campo) return;
    uvria_CFEComponent *p=&(*campo)->peca;
    uvria_CFEComponent_SetManualOffset(p,uvria_CFEComponent_GetDrawX(&este->peca),0.0f);
    p=&(*campo)->peca; p->vt->Render(p);
}
/* _ZN16CFETeamMatchStat6RenderEv @0021f840
*/
void uvria_CFETeamMatchStat_Render(uvria_CFETeamMatchStat *este)
{
    este->x=uvria_CFEComponent_GetDrawX(&este->peca);
    if (uvria_CMatchSetup_ms_tInfo.modo!=7) {
        bool em_partida=uvria_tGame.em_partida;
        float x=uvria_CFEComponent_GetDrawX(&este->peca); float y=este->y;
        float w=uvria_CFEComponent_GetDrawW(&este->peca);
        uvria_FTS2D_DrawRectCol(x+1.0f,y,w-2.0f,em_partida?39.0f:38.0f,em_partida?0x1effffffu:0x50000000u);
        uvria_desenha_time_partida(este,&este->mandante); uvria_desenha_time_partida(este,&este->visitante);
    }
    uvria_CFETeamMatchStat_RenderScoreAndScorers(este,este->y);
}
UVRIA_JOGO(_Z19FESU_GetMatchStringPwi) extern void uvria_FESU_GetMatchString(uvria_letra *texto,int32_t limite);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t limite);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x,float y,const uvria_letra *texto);
/* _ZN16CFETeamMatchStat15RenderMatchTypeEf @002200e0 */
void uvria_CFETeamMatchStat_RenderMatchType(uvria_CFETeamMatchStat *este,float y)
{
    if (!uvria_tGame.em_partida) return;
    uvria_letra nome[64]; uvria_FESU_GetMatchString(nome,64); uvria_FESU_Capitalize(nome,nome,64);
    uvria_FESU_SetFont(1); uvria_XGSFont_SetColour(0xffffffffu,0); uvria_XGSFont_SetAlign(2);
    float x=uvria_CFEComponent_GetDrawX(&este->peca); float w=uvria_CFEComponent_GetDrawW(&este->peca);
    uvria_FTS2D_DrawRectCol(x+1.0f,y+1.0f,w-2.0f,14.0f,0x32000000u);
    x=uvria_CFEComponent_GetDrawX(&este->peca); w=uvria_CFEComponent_GetDrawW(&este->peca);
    uvria_XGSFont_PrintUnicode(x+w*0.5f,y+2.0f,nome);
}
