/* Quadro de comparação dos times e exibição do melhor jogador. */
#include "uvria_CFEMatchStats.h"
UVRIA_JOGO(_ZTV13CFEMatchStats) extern const void *const uvria_vt_CFEMatchStats[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN13CFEMatchStatsC1Ev @001f0c4c */
uvria_CFEMatchStats *uvria_CFEMatchStats_cria(uvria_CFEMatchStats *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEMatchStats+2);
    memset(este->estatisticas,0,sizeof este->estatisticas);
    memset(este->cores,0,sizeof este->cores);
    return este;
}
/* _ZN13CFEMatchStatsD1Ev @001f0c9c */
uvria_CFEMatchStats *uvria_CFEMatchStats_destroi(uvria_CFEMatchStats *este){uvria_CFEComponent_destroi(&este->peca);return este;}
/* _ZN13CFEMatchStatsD0Ev @001f0ca0 */
void uvria_CFEMatchStats_destroi_e_apaga(uvria_CFEMatchStats *este){uvria_CFEComponent_destroi(&este->peca);uvria_apaga(este);}
/* _ZN13CFEMatchStats7ProcessEv @001f0d8c */
bool uvria_CFEMatchStats_Process(uvria_CFEMatchStats *este){(void)este;return false;}

#include "uvria_CGraphicsHUD.h"
typedef struct {
    uvria_TGame_graphud partida;
    uint8_t ate_em_partida[0x8abe - 0x86e8 + UVRIA_PONTEIROS(16)]; bool em_partida;
} uvria_Jogo_quadro_stats;
UVRIA_LAYOUT32(uvria_Jogo_quadro_stats,em_partida,0x8abe);
UVRIA_JOGO(tGame) extern uvria_Jogo_quadro_stats uvria_tGame;
UVRIA_JOGO(STAT_tTeamStats) extern int32_t uvria_STAT_tTeamStats[2][25];
UVRIA_JOGO(_Z18STAT_ManOfTheMatchRiS_) extern void uvria_STAT_ManOfTheMatch(int32_t *time,int32_t *jogador);
UVRIA_JOGO(_ZN13CHudComponent13GetTeamColourEi) extern uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado);
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time,int32_t uniforme);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t cor,uint32_t fundo,float proporcao);
/* _ZN13CFEMatchStats4InitEb @001f0cb0 */
void uvria_CFEMatchStats_Init(uvria_CFEMatchStats *este,bool compacto)
{
    este->compacto=compacto;
    /* A cópia integral substitui o memset redundante da original. */
    memcpy(este->estatisticas,uvria_STAT_tTeamStats,sizeof este->estatisticas);
    if(uvria_tGame.em_partida){este->equipe_destaque=0;este->jogador_destaque=0;}
    else uvria_STAT_ManOfTheMatch(&este->equipe_destaque,&este->jogador_destaque);
    for(int32_t lado=0;lado<2;++lado)este->cores[lado].fundo=uvria_XMixCol(uvria_CHudComponent_GetTeamColour(lado),0xff303030u,0.1f);
    for(int32_t lado=0;lado<2;++lado)este->cores[lado].texto=uvria_CHudComponent_GetBestTextTeamColourBW(lado,-1);
}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN13CFEMatchStats13RenderStatBarEifbi) extern void uvria_CFEMatchStats_RenderStatBar(uvria_CFEMatchStats *este,int32_t indice,float y,bool destaque,int32_t oposto);
void uvria_CFEMatchStats_RenderMOTM(uvria_CFEMatchStats *este,float y);
/* _ZN13CFEMatchStats6RenderEv @001f0d94 */
void uvria_CFEMatchStats_Render(uvria_CFEMatchStats *este)
{
    if(!este->peca.painel)return;
    float y=uvria_CFEComponent_GetDrawY(&este->peca.painel->peca);
    y=(y+uvria_CFEComponent_GetDrawH(&este->peca.painel->peca))-103.0f;
    if(!este->compacto)y-=60.0f;
    if(!uvria_tGame.em_partida){uvria_CFEMatchStats_RenderMOTM(este,y);y+=15.0f;}
    static const int32_t linhas[]={0,2,3,5,11,16,17};
    for(int i=0;i<7;++i){
        uvria_CFEMatchStats_RenderStatBar(este,linhas[i],y,i==0||i==3,i==3?4:-1);
        if(i!=6)y+=15.0f;
    }
    if(!este->compacto){
        y+=15.0f;
        if(uvria_tGame.em_partida){uvria_CFEMatchStats_RenderStatBar(este,1,y,true,-1);y+=15.0f;}
        uvria_CFEMatchStats_RenderStatBar(este,23,y,false,-1);y+=15.0f;
        uvria_CFEMatchStats_RenderStatBar(este,14,y,false,-1);y+=15.0f;
        uvria_CFEMatchStats_RenderStatBar(este,15,y,false,-1);
    }
}
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x,float y,const uvria_letra *texto);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float escala);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
/* _ZN13CFEMatchStats10RenderMOTMEf @001f0fa4
*/
void uvria_CFEMatchStats_RenderMOTM(uvria_CFEMatchStats *este,float linha)
{
    float largura=uvria_CFEComponent_GetDrawW(&este->peca);
    float esquerda=uvria_CFEComponent_GetDrawX(&este->peca);
    const uvria_Jogador_graphud *elenco=uvria_tGame.partida.equipes[este->equipe_destaque].jogadores;
    int32_t indice=este->jogador_destaque;
    uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(2);
    int32_t w=(int32_t)(largura-84.0f),x=(int32_t)(esquerda+84.0f),y=(int32_t)linha;
    uvria_Paleta_partida *cores=&este->cores[este->equipe_destaque!=0];
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cores->texto,uvria_CFEComponent_s_fAlpha_General),0);
    uvria_FTS2D_DrawRectCol((float)x,(float)y,(float)w,12.0f,cores->fundo);
    uvria_XGSFont_PrintUnicode((float)(x+w/2),(float)y,elenco[indice].nome);
    uint32_t fundo=este->compacto?0x32ffffffu:0x32000000u;
    uvria_FTS2D_DrawRectCol(uvria_CFEComponent_GetDrawX(&este->peca),(float)y,84.0f,12.0f,fundo);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General),0);
    uvria_FESU_SetFontScaleForWidth(uvria_FTSstring(831),78,-1.0f);
    float meio=uvria_CFEComponent_GetDrawX(&este->peca)+42.0f;
    uvria_XGSFont_PrintUnicode(meio,(float)y,uvria_FTSstring(831));
}
