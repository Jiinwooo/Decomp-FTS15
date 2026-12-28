/* Conquistas, estatísticas da partida e apresentação. */
#include "uvria_CTeam.h"
#include "uvria_CTRL_3.h"
#include "uvria_XGSFont.h"
#include "uvria_FTS2D.h"
#include "uvria_CMyProfile.h"
typedef struct {uvria_letra texto[128];int tempo,duracao;char imagem[128];} uvria_ConquistaTela_3;
typedef struct {
    uint8_t d0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];uint8_t d4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)], lado, d863d[3];uvria_ControlePartida_3 *controle;
    uint8_t d8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];uvria_GrupoControles_3 grupos[2];
    uint8_t d89fc[0x8a08-0x89fc];int tipo_lance;uint8_t d8a0c[0x8a20-0x8a0c];int tempo_lance;
    uint8_t d8a24[0x8a50-0x8a24];int tipo_ultimo;uint8_t d8a54[6];int8_t autor_passe;uint8_t d8a5b[5];int tipo_toque;uint8_t d8a64[8];uvria_TPoint ponto;uint8_t d8a74[4];int8_t autor;uint8_t d8a79[0x8a8d-0x8a79],gol_lado;uint16_t gol_autor;uint8_t gol_contra,d8a91[0x8a9e - 0x8a91],cabeca,passe_alto,bola_parada,d8aa1[0x8aac - 0x8aa1],disputa,d8aad[7],placar[2],d8ab6[7],bloqueia,tela_cheia;
    uint8_t d8abf[0x8af4-0x8abf + UVRIA_PONTEIROS(2)];int giro;uint8_t d8af8[0x916c-0x8af8 + UVRIA_PONTEIROS(10)];int inicio_posse;uint8_t d9170[8];int tempo_posse;uint8_t d917c[12];int passes[2];uint8_t d9190[12];int tempo_chao;uint8_t d91a0[0x91d4-0x91a0];int desvio;uint8_t d91d8[8];int minuto;uint8_t d91e4[0x9204-0x91e4],interrompido,d9205[0x9430-0x9205],especial;
} uvria_PartidaFeats_3;
UVRIA_LAYOUT32(uvria_PartidaFeats_3,tela_cheia,0x8abe);
UVRIA_LAYOUT32(uvria_PartidaFeats_3,especial,0x9430);
UVRIA_JOGO(tGame) extern uvria_PartidaFeats_3 uvria_tGame;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN13CXGSBannerAds17GetIsBannerActiveEv) extern bool uvria_CXGSBannerAds_GetIsBannerActive(void);
UVRIA_JOGO(_ZN13CXGSBannerAds11GetAdHeightEbfb) extern int uvria_CXGSBannerAds_GetAdHeight(bool a,float escala,bool b);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(unsigned cor,unsigned fundo);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida,const uvria_letra *texto,int limite);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsWrap(int modo,float largura,const uvria_letra *texto);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float x,float y,int modo,float largura,float altura,const uvria_letra *texto);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int indice,bool b,bool c);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *tex,uint16_t unidade);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x,float y,float w,float h,uint32_t cor,float angulo,float cx,float cy);
static float anima_conquista_3(float altura,int tempo,int duracao){
    float t=(float)tempo,d=(float)duracao;float rampa=d*0.15f;
    if(t<rampa)return (altura/100.f)*((t/rampa)*100.f);
    float fim=d*0.85f;if(t>fim)return altura-(altura/100.f)*(((t-fim)/rampa)*100.f);
    return altura;
}
static float largura_conquista_3(float sx){return sx*(uvria_CContext_s_fViewportWidth*0.5f+45.f);}
/* _ZN10CGameFeats17RenderAchievementEP12TAchievement @00312334
*/
void uvria_CGameFeats_RenderAchievement(uvria_ConquistaTela_3 *conquista){
    float sx=1.f,sy=1.f;
    if(uvria_tGame.tela_cheia){bool pausado=uvria_CGameLoop_IsPaused();if(!uvria_MR_bReplayViewer&&!pausado){
       sx=uvria_CContext_s_fHardwareWidth/uvria_CContext_s_fViewportWidth;sy=uvria_CContext_s_fHardwareHeight/uvria_CContext_s_fViewportHeight;
    }}
    float h=sy*44.f,extra=sy*20.f,meio=uvria_CContext_s_fViewportWidth*0.5f;
    float banner=uvria_CXGSBannerAds_GetIsBannerActive()?(float)uvria_CXGSBannerAds_GetAdHeight(false,-1.f,false):0.f;
    meio=sx*meio;float margem=sx*6.f,desloc=anima_conquista_3(h+extra,conquista->tempo,conquista->duracao);
    uvria_FESU_SetFont(2);uvria_FESU_SetFontScale(sx*0.8f,-1.f);uvria_XGSFont_SetAlign(2);uvria_XGSFont_SetColour(0xff000000u,0);
    float y=banner+desloc,base=y-h,w=largura_conquista_3(sx);
    uvria_FTS2D_DrawRectCol(meio-w*0.5f,base,w,h,0xc8ffffffu);
    uvria_letra texto[128];uvria_FESU_Capitalize(texto,conquista->texto,128);
    float icone=sx*32.f,espacos=margem*3.f;
    uvria_MedidasFonte tamanho=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,(largura_conquista_3(sx)-espacos)-icone,texto);
    uvria_XGSFont_PrintWrapUnicode((icone+margem)*0.5f+meio,y-(h+tamanho.altura)*0.5f,2,(largura_conquista_3(sx)-espacos)-icone,h,texto);
    uvria_Imagem_2d imagem;uvria_FETU_GetImage(&imagem,conquista->imagem,false,-1,false,false);
    uvria_XGS2D_SetTexture(imagem.textura,0);
    uvria_XGS2D_DrawTexturedRect(margem+(meio-largura_conquista_3(sx)*0.5f),base+(h-icone)*0.5f,icone,icone,UINT32_MAX,0.f,-999999.f,-999999.f);
}

typedef struct {uint8_t d0[0x1c];uvria_CProfileStats estatisticas;uint8_t conquistas[0x8a8c-0x11ec + UVRIA_PONTEIROS(3)], primeiro_gol;} uvria_PerfilFeats_3;
typedef struct {
 uint8_t d0[12];int passe,completo,chute,no_alvo;uint8_t d1c[0x30-0x1c];int gols_chute,gols_cabeca,gols_falta;uint8_t d3c[0x54-0x3c];int faltas;
} uvria_EstatFeats_3;
typedef struct {int minuto,tipo;} uvria_TGoalTimeFeats_3;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilFeats_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uint8_t *feitos,int feito,bool completo,bool avisa);
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern const uvria_EstatFeats_3 *uvria_STAT_GetPlayerStatPointer(int lado,uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime) extern void uvria_STAT_GetGoalTimes(int lado,uvria_TPlayerInfo *jogador,int *quantidade,uvria_TGoalTimeFeats_3 *gols);
static const uvria_EstatFeats_3 *ficha_feitos_3(int i){
    int lado=uvria_tGame.lado;return uvria_STAT_GetPlayerStatPointer(lado,&uvria_tGame.times[lado].jogadores[i]);
}
static void completa_feito_3(int feito){uvria_CProfileFeats_SetFeatComplete(uvria_MP_cMyProfile.conquistas,feito,true,true);}
static void consulta_resultado_feitos_3(void){
    for(int i=0;i<uvria_tGame.times[uvria_tGame.lado].total_jogadores;i++){
       const uvria_EstatFeats_3 *p=ficha_feitos_3(i);
       if(p&&p->faltas)break;
       p=ficha_feitos_3(i);int a=p?p->no_alvo:0;p=ficha_feitos_3(i);int b=p?p->chute:0;if(a!=b)break;
       p=ficha_feitos_3(i);a=p?p->completo:0;p=ficha_feitos_3(i);b=p?p->passe:0;if(a!=b)break;
       ficha_feitos_3(i);ficha_feitos_3(i);
    }
    for(int i=0;i<uvria_tGame.times[uvria_tGame.lado].total_jogadores;i++){ficha_feitos_3(i);ficha_feitos_3(i);}
}
/* _ZN10CGameFeats18ProcessResultFeatsEv @00310fa8
 * Mutante de inicialização do vetor/contador local: ambos são preenchidos por STAT_GetGoalTimes antes de ler os itens retornados (confirmei a gravação de todos os elementos e da quantidade no ARM da chamada). A inicialização diferente não muda a saída.
*/
void uvria_CGameFeats_ProcessResultFeats(void){
    if(uvria_tGame.bloqueia||uvria_XNET_bAreLinked)return;
    int lado=uvria_tGame.lado;
    if(uvria_tGame.placar[lado]>uvria_tGame.placar[1-lado])consulta_resultado_feitos_3();
    int total=0;
    for(int i=0;i<uvria_tGame.times[uvria_tGame.lado].total_jogadores;i++){
       uvria_TGoalTimeFeats_3 gols[64]={{0}};int n=0;lado=uvria_tGame.lado;
       uvria_STAT_GetGoalTimes(lado,&uvria_tGame.times[lado].jogadores[i],&n,gols);
       for(int j=0;j<n;j++)if(gols[j].minuto==90)total++;
    }
    if(total>1)completa_feito_3(15);
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento,bool final,const uvria_letra *valor,const uvria_letra *nome);
UVRIA_JOGO(_ZN13CProfileStats16GetCombinedStatsEv) extern uvria_CUserStats uvria_CProfileStats_GetCombinedStats(uvria_CProfileStats *perfil);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida,const char *formato,...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
static bool gol_local_feitos_3(void){
    int lado=uvria_tGame.gol_lado;
    if(uvria_XNET_bAreLinked||lado!=uvria_tGame.lado||uvria_tGame.gol_contra)return false;
    int alvo=uvria_tGame.controle->fixo;return alvo==-1||alvo==(int)uvria_tGame.gol_autor;
}
static int setor_flurry_3(int x){int n=0;for(int i=1;i<=6;i++)if(x>i*0x30000||x< -i*0x30000)n=i;return n;}
static void log_feitos_3(int evento,const uvria_letra *valor){
    uvria_FootballAnalytics_LogEvent_valor(evento,false,valor,uvria_aEvents[evento]);
}
/* _ZN10CGameFeats23ProcessGoalFlurryEventsEv @00311d44
*/
void uvria_CGameFeats_ProcessGoalFlurryEvents(void){
    if(!gol_local_feitos_3())return;
    int lado=uvria_tGame.gol_lado;
    int setor=setor_flurry_3(uvria_tGame.ponto.x),limite=uvria_G_vGoalPos[1-lado].y,y=uvria_tGame.ponto.y;
    if(limite<y){int de=(int)((unsigned)limite+0x30000u);if(y>de)de=y;setor+=((unsigned)de-1u-(unsigned)limite)/0x30000u*9u+9u;}
    uvria_letra texto[128];uvria_xsprintf_c(texto,"%i",setor);
    int dificuldade=uvria_CMatchSetup_ms_tInfo.dificuldade,tipo=dificuldade<100?0:dificuldade<300?1:2;
    log_feitos_3(0x21+tipo,texto);
    uvria_CUserStats stats=uvria_CProfileStats_GetCombinedStats(&uvria_MP_cMyProfile.estatisticas);
    if(uvria_tGame.placar[uvria_tGame.gol_lado]==1&&stats.gols_pro==0){
       int minuto=uvria_tGame.minuto/10*10;uvria_letra faixa[129];uvria_xsprintf_c(faixa,"%i: %i-%i",stats.jogos+1,minuto,minuto+9);
       log_feitos_3(0x24+tipo,faixa);
    }
    const uvria_letra *nome;
    switch(uvria_tGame.tipo_toque){case 1:case 5:nome=u"A";break;case 2:nome=u"B";break;case 3:nome=u"C";break;default:nome=u"Error";break;}
    uvria_letra toque[128];uvria_xstrcpy(toque,nome);log_feitos_3(0x2d,toque);
}

UVRIA_JOGO(cBall) extern uvria_TPoint uvria_cBall;
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_PerfilFeats_3 *perfil);
static int abs_feitos_3(int a){return a<0?(int)(0u-(unsigned)a):a;}
static const uvria_EstatFeats_3 *estat_goleador_feitos_3(void){
    int t=uvria_tGame.gol_lado;return uvria_STAT_GetPlayerStatPointer(t,&uvria_tGame.times[t].jogadores[uvria_tGame.gol_autor]);
}
static bool tres_gols_feitos_3(void){
    int t=uvria_tGame.gol_lado;
    const uvria_TPlayerInfo *f=&uvria_tGame.times[t].jogadores[uvria_tGame.gol_autor];
    if(f->desconhecido_6c[0]<3)return false;
    const volatile uint8_t *parada=&uvria_tGame.bola_parada;
    bool cabeca=uvria_tGame.cabeca!=0;uint8_t parado=cabeca?0:*parada;
    const uvria_EstatFeats_3 *p=estat_goleador_feitos_3();
    if(cabeca){
       if(!p||p->gols_falta!=1)return false;
       p=estat_goleador_feitos_3();if(!p||!p->gols_chute)return false;
       p=estat_goleador_feitos_3();if(!p||!p->gols_cabeca)return false;
    }else{
       if(!p||!p->gols_falta)return false;
       p=estat_goleador_feitos_3();
       if(!parado){
          if(!p||p->gols_chute!=1)return false;
          p=estat_goleador_feitos_3();if(!p||!p->gols_cabeca)return false;
       }else{
          if(!p||!p->gols_chute)return false;
          p=estat_goleador_feitos_3();if(!p||p->gols_cabeca!=1)return false;
       }
    }
    return true;
}
static void feitos_distancia_3(void){
    uvria_PartidaFeats_3 *g=&uvria_tGame;
    int d=uvria_XMATH_DistanceSq(&g->ponto,&uvria_cBall);
    if(d>=0x1fa401&&g->tipo_ultimo<=7&&g->tipo_ultimo!=0)completa_feito_3(6);
    else if(g->cabeca&&abs_feitos_3(g->ponto.x)<0xb0000&&abs_feitos_3(g->ponto.y)<0x128000)completa_feito_3(0);
    else if(g->passe_alto&&g->tempo_posse>15)completa_feito_3(8);
    if(g->desvio<=g->tempo_posse)completa_feito_3(9);
    int t=g->gol_lado;
    if(!g->disputa&&!g->especial&&g->autor==g->autor_passe&&
       (int)((unsigned)(1-t*2)*(unsigned)g->ponto.y)>0xe8000&&
       (int)((unsigned)g->giro*(unsigned)(t*2-1))>0)completa_feito_3(4);
    if(g->inicio_posse<120&&!g->especial&&abs_feitos_3((int)((unsigned)g->tempo_posse-(unsigned)g->inicio_posse))<2){
       completa_feito_3(7);if(abs_feitos_3(g->ponto.y)>0x168000)completa_feito_3(12);
    }
    if(g->passes[g->gol_lado]>25)completa_feito_3(10);
    if(g->tipo_lance==2&&g->tempo_lance<=g->tempo_chao)completa_feito_3(3);
}
/* _ZN10CGameFeats16ProcessGoalFeatsEv @00311450
*/
void uvria_CGameFeats_ProcessGoalFeats(void){
    if(!gol_local_feitos_3())return;
    int t=uvria_tGame.gol_lado;
    if(!uvria_tGame.grupos[t].individual&&!uvria_MP_cMyProfile.primeiro_gol){
       uvria_MP_cMyProfile.primeiro_gol=1;uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    feitos_distancia_3();
    if(tres_gols_feitos_3())completa_feito_3(1);
    if(!uvria_tGame.interrompido&&uvria_tGame.tipo_lance==6&&uvria_tGame.tempo_lance<480)completa_feito_3(5);
    if(!uvria_tGame.gol_autor)completa_feito_3(2);
    if(uvria_tGame.especial)completa_feito_3(13);
}
