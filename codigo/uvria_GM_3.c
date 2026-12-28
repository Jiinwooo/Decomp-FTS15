/* Fluxos de competição e geometria da partida. */
#include "uvria_GM_3.h"
UVRIA_JOGO(FE_iFlowStep) extern int uvria_FE_iFlowStep;
UVRIA_JOGO(FE_iFlowDir) extern int uvria_FE_iFlowDir;
UVRIA_JOGO(FE_eMode) extern int uvria_FE_eMode;
UVRIA_JOGO(MC_iWorldTrophyTeamIDs) extern int uvria_MC_iWorldTrophyTeamIDs[32];
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_Z13FE_SetupStackPii) extern void uvria_FE_SetupStack(const int *telas,int n);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int tela,bool anima,void *a,void *b);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int etapa);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int n,int *telas);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool anima);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *info);
UVRIA_JOGO(_ZN7CSeason23AdvanceToNextActiveTurnEv) extern bool uvria_CSeason_AdvanceToNextActiveTurn(void);
UVRIA_JOGO(_ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo) extern void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *turno);
UVRIA_JOGO(_ZN7CSeason24SetActiveTournamentIndexEv) extern void uvria_CSeason_SetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason16SetSimmingSeasonEb) extern void uvria_CSeason_SetSimmingSeason(bool simula);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool op,const char *nome);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_) extern void uvria_CSeason_GetCurTurnTeamFixture(int time,int *jogo,int *lado);
UVRIA_JOGO(_Z24MCU_SetupTournamentMatchiib) extern void uvria_MCU_SetupTournamentMatch(int jogo,int lado,bool simula);
UVRIA_JOGO(_ZN11CMatchSetup17AdjustTeamLineupsEb) extern void uvria_CMatchSetup_AdjustTeamLineups(bool op);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *info,bool simula);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *info);
UVRIA_JOGO(_ZN7CSeason20SetSeasonSummaryInfoEv) extern void uvria_CSeason_SetSeasonSummaryInfo(void);
UVRIA_JOGO(_ZN7CSeason6DeleteE9ESaveSlotb) extern void uvria_CSeason_Delete(int slot,bool definitivo);
static void uvria_avanca_torneio_3(bool inicio){
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);bool achou=uvria_CSeason_AdvanceToNextActiveTurn();
    if(inicio&&!achou)uvria_FE_SetFlowStep(7);if(!inicio&&achou)uvria_FE_SetFlowStep(1);uvria_FE_FlowForward();
}
static void uvria_prepara_turno_3(void){
    int telas[2]={1,50};uvria_FE_DeleteScreenStack(2,telas);uvria_TTurnInfo turno;uvria_CSeason_GetCurrentTurnMatchInfo(&turno);if(turno.jogos)uvria_CSeason_SetActiveTournamentIndex();
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);uvria_CSeason_SetSimmingSeason(false);uvria_CSeason_Save(false,0);
}
static void uvria_inicia_partida_torneio_3(void){
    uvria_CMatchSetup_MatchReset();int jogo=-1,lado=1,time=uvria_CSeason_GetUserTeamID();uvria_CSeason_GetCurTurnTeamFixture(time,&jogo,&lado);
    uvria_MCU_SetupTournamentMatch(jogo,lado,false);uvria_CMatchSetup_AdjustTeamLineups(false);
}
/* _Z25GM_SingleTournamentFEFlowv @00359d1c
*/
void uvria_GM_SingleTournamentFEFlow(void){
    int tela=0;switch(uvria_FE_iFlowStep){
    case 0:if(uvria_FE_eMode==4)for(int i=0;i<32;i++)uvria_MC_iWorldTrophyTeamIDs[i]=-2;if(uvria_FE_iFlowDir<0){uvria_FE_BackToScreen(true,false,true);return;}uvria_CFESSingleTeamSelect_ms_eTSFlags=0x100;tela=10;break;
    case 1:if(uvria_FE_eMode!=4){uvria_FE_FlowForward();return;}tela=11;break;
    case 2:case 7:uvria_avanca_torneio_3(uvria_FE_iFlowStep==2);return;
    case 3:uvria_prepara_turno_3();tela=42;break;case 4:uvria_inicia_partida_torneio_3();tela=34;break;
    case 5:uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,false);uvria_CSeason_GenerateCurrentTurnScores(0);uvria_Context_SwitchTo(1,true);return;
    case 6:uvria_FE_FlowForward();return;case 8:uvria_CSeason_SetSeasonSummaryInfo();uvria_CSeason_Save(false,0);tela=45;break;
    case 9:uvria_CSeason_Delete(-1,true);uvria_FE_DeleteScreenStack(0,0);tela=1;break;
    default:if(uvria_FE_iFlowStep<0){if(uvria_FE_eMode==4){int pilha=1;uvria_FE_SetupStack(&pilha,1);}else{uvria_CSeason_SetActive(false);uvria_FE_BackToScreen(true,false,true);}}return;}
    uvria_FE_ForwardToScreen(tela,true,0,0);
}

UVRIA_JOGO(tGame) extern uvria_PartidaGM_3 uvria_tGame;
UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *atleta,uvria_TPoint *encontro,int *fracao);
static int uvria_raiz_gm_3(int q){double v=sqrt((double)(float)q);return v==v?(int)v:0;}
static int uvria_dif_gm_3(int a,int b){return (int)((unsigned)a-b);}
static int uvria_distancia_escalada_3(uvria_TPoint a,uvria_TPoint b,int escala){int x=uvria_dif_gm_3(a.x,b.x)/escala,y=uvria_dif_gm_3(a.y,b.y)/escala;return (int)((unsigned)escala*uvria_raiz_gm_3((int)((unsigned)x*x+(unsigned)y*y)));}
typedef struct {int ponderada,distancia,camisa,fracao;} uvria_MelhorLinhaGM_3;
static void uvria_julga_linha_3(uvria_CPlayer_3 *j,int numero,uvria_TPoint *inicio,uvria_TPoint *fim,int a,int b,uvria_MelhorLinhaGM_3 *melhor){
    int f;uvria_TPoint p;uvria_XMATH_LineIntersect(inicio,fim,&j->pos_futura,&p,&f);
    if(f<=0){f=0;p=*inicio;}else if(f>=1024){f=1024;p=*fim;}
    int d=uvria_distancia_escalada_3(j->pos_futura,p,1024);
    int peso=(int)((unsigned)a+(int)((unsigned)f*uvria_dif_gm_3(b,a))/1024);
    int ponderada=(int)((unsigned)peso*d);if(ponderada<melhor->ponderada)*melhor=(uvria_MelhorLinhaGM_3){ponderada,d,numero,f};
}
/* _Z37GM_GetPlayerFutureNearestLineWeightediiP7CPlayer6TPointS1_iiPiS2_ @0030f9d8
*/
int uvria_GM_GetPlayerFutureNearestLineWeighted(int lado,int reservado,uvria_CPlayer_3 *este,uvria_TPoint inicio,uvria_TPoint fim,int peso_inicio,int peso_fim,int *distancia,int *fracao){
    (void)reservado;uvria_MelhorLinhaGM_3 m={INT32_MAX,INT32_MAX,-1,0};
    for(int t=0;t<2;t++)if(lado==-1||lado==t)for(int i=0;i<11;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][i];if(j!=este)uvria_julga_linha_3(j,i,&inicio,&fim,peso_inicio,peso_fim,&m);}
    if(distancia)*distancia=m.distancia;if(fracao)*fracao=m.fracao;return m.camisa;
}

UVRIA_JOGO(_Z11GU_IsDirRot6TPointS_ii) extern bool uvria_GU_IsDirRot(uvria_TPoint a,uvria_TPoint b,int dir,int margem);
UVRIA_JOGO(_Z23XMATH_LineLineIntersectPK6TPointS1_S1_S1_PS_) extern bool uvria_XMATH_LineLineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *c,const uvria_TPoint *d,uvria_TPoint *saida);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
static uvria_TPoint uvria_xy_gm_3(const uvria_CPlayer_3 *j){return (uvria_TPoint){j->posicao.x,j->posicao.y};}
static int uvria_espaco_marcadores_3(uvria_CPlayer_3 *j,int rot,int margem,int raio,int piso){
    /* A original escolhe o adversário pela ordem dos endereços. A comparação tem largura nativa; o endereço não é truncado e não se pressupõe que os objetos pertençam a um mesmo vetor. */
    int t=(uintptr_t)j<(uintptr_t)uvria_tGame.jogadores[1][0],menor=0x100000;uvria_TPoint origem=uvria_xy_gm_3(j);raio/=1024;
    for(int i=0;i<11;i++){uvria_TPoint p=uvria_xy_gm_3(uvria_tGame.jogadores[t][i]);int x=uvria_dif_gm_3(p.x,origem.x)/1024,y=uvria_dif_gm_3(p.y,origem.y)/1024;
        int q=(int)((unsigned)x*x+(unsigned)y*y);if(q<menor&&(int)((unsigned)raio*raio)<q&&(q<piso||uvria_GU_IsDirRot(origem,p,rot,margem)))menor=q;}
    return 1024u*uvria_raiz_gm_3(menor);
}
static int uvria_espaco_linha_3(uvria_TPoint inicio,int rot){
    const uvria_TPoint canto[4]={{-0x128000,-0x1b8000},{0x128000,-0x1b8000},{0x128000,0x1b8000},{-0x128000,0x1b8000}};
    unsigned r=(unsigned)rot&0x3fff;bool lado[4]={r<0x1000||r>0x3000,r>0&&r<0x2000,r>0x1000&&r<0x3000,r>0x2000};
    float rad=(float)(r*2u)*3.14159274f*0x1p-14f;int sx=(int)((double)sinf(rad)*16384.0),sy=(int)((double)cosf(rad)*16384.0);
    uvria_TPoint fim={(int)((unsigned)inicio.x+4096u*(sx/16)),(int)((unsigned)inicio.y-4096u*(sy/16))};int melhor=INT32_MAX;
    for(int i=0;i<4;i++)if(lado[i]){uvria_TPoint p;if(uvria_XMATH_LineLineIntersect(&inicio,&fim,&canto[i],&canto[(i+1)&3],&p)){int d=uvria_XMATH_DistanceSq(&inicio,&p);if(d<melhor)melhor=d;}}
    return 1024u*uvria_raiz_gm_3(melhor);
}
/* _Z20GM_GetPlayerSpaceRotP7CPlayeriiii @003103f8
*/
int uvria_GM_GetPlayerSpaceRot(uvria_CPlayer_3 *jogador,int rot,int margem,int raio,int piso){
    int espaco=uvria_espaco_marcadores_3(jogador,rot,margem,raio,piso),linha=uvria_espaco_linha_3(uvria_xy_gm_3(jogador),rot);return espaco<linha?espaco:linha;
}

UVRIA_JOGO(G_vGoalPos) extern uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(cBall) extern uvria_BolaGM_3 uvria_cBall;
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int c,int d);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
static int uvria_abs_gm_3(int x){return x<0?uvria_dif_gm_3(0,x):x;}
static void uvria_cruza_defesa_3(int t,int i,uvria_TPoint bola,uvria_TPoint gol,int dx,int dy){
    uvria_TPoint p=uvria_xy_gm_3(uvria_tGame.jogadores[t][i]);
    int x=uvria_dif_gm_3(p.x,bola.x)/1024,y=uvria_dif_gm_3(p.y,bola.y)/1024;
    int proj=(int)(2u*((unsigned)x*dx+(unsigned)y*dy));
    if(proj>0){int q=(int)(32u*((unsigned)x*x+(unsigned)y*y))/proj;
        uvria_TPoint encontro={(int)((unsigned)bola.x+32u*q*dx),(int)((unsigned)bola.y+32u*q*dy)};
        if(uvria_abs_gm_3(encontro.y)<0x1b8000){uvria_tGame.intersecao[t][i]=encontro;uvria_tGame.cobertura[t][i]=1;return;}}
    uvria_tGame.intersecao[t][i]=gol;
}
static void uvria_defesa_equipe_3(int t,uvria_TPoint bola){
    uvria_TPoint gol=uvria_G_vGoalPos[t];int dx=uvria_dif_gm_3(gol.x,bola.x)/1024,dy=uvria_dif_gm_3(gol.y,bola.y)/1024;
    int melhor=INT32_MAX,qual=0,curta=uvria_tGame.distancia_gol[t];
    for(int i=0;i<11;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][i];
        if(j->trava_estado){uvria_tGame.alcance[t][i]=0x800000;continue;}
        uvria_cruza_defesa_3(t,i,bola,gol,dx,dy);int d=uvria_distancia_escalada_3(uvria_tGame.intersecao[t][i],uvria_xy_gm_3(j),256);
        if(i&&d<melhor&&(uvria_PLY_RUN_OK(j)||j->estado==6)){qual=i;melhor=d;}
        uvria_tGame.alcance[t][i]=d;if(i&&d<curta)curta=d;
    }
    int dist=uvria_tGame.distancia_gol[t];
    int pressao=uvria_XMATH_InterpolateClamp(curta/1024,0,(int)(3u*dist)/4096,0,4096);
    uvria_tGame.pressao_final[1-t]=pressao;
    if(uvria_tGame.distancia_gol[t]>0x70000){int rot=uvria_XMATH_ArcTan(uvria_dif_gm_3(uvria_cBall.posicao.y,gol.y),uvria_dif_gm_3(gol.x,uvria_cBall.posicao.x));
        int ang=((unsigned)rot+(t?0:0x2000))&0x3fff;uvria_tGame.pressao_final[1-t]=(int)((unsigned)(0x400-uvria_abs_gm_3(ang-0x2000))*uvria_tGame.pressao_final[1-t])/1024;}
    uvria_tGame.indice[t]=qual;
}
/* _Z16GM_CheckGoalSidev @0028e0e4
 * 0x28e4b4: o temporário local precisaria coincidir com a projeção guardada em tGame; 0x28e558: uma posição do global G_vGoalPos precisaria ser o membro de outro global, tGame.intersecao. As duas identidades são impossíveis (quatro instruções cada).
*/
void uvria_GM_CheckGoalSide(void){
    uvria_TPoint bola=uvria_tGame.bola_livre;uvria_CPlayer_3 *j=uvria_tGame.pressao[uvria_tGame.lado_posse];if(j->cabeca_presa)bola=uvria_xy_gm_3(j);
    for(int t=0;t<2;t++)for(int i=0;i<11;i++)uvria_tGame.cobertura[t][i]=0;
    for(int t=0;t<2;t++)uvria_defesa_equipe_3(t,bola);
}

UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z20GL_CalculateBackLinev) extern void uvria_GL_CalculateBackLine(void);
static int uvria_quad_gm_3(uvria_TPoint a,uvria_TPoint b,int escala){
    int x=uvria_dif_gm_3(a.x,b.x)/escala,y=uvria_dif_gm_3(a.y,b.y)/escala;
    return (int)((unsigned)x*x+(unsigned)y*y);
}
static void uvria_dist_traves_3(uvria_TPoint bola){
    int x=bola.x>0x20000?0x20000:bola.x < -0x20000?-0x20000:bola.x;
    for(int t=0;t<2;t++){uvria_TPoint p={x,t?0x1b8000:-0x1b8000};
        uvria_tGame.quadrado_trave[t]=(unsigned)uvria_quad_gm_3(p,bola,1024)+1;
    }
    for(int t=0;t<2;t++)uvria_tGame.linear_trave[t]=1024u*uvria_raiz_gm_3(uvria_tGame.quadrado_trave[t]);
    for(int t=0;t<2;t++){int d=uvria_XMATH_Distance((const uvria_TPoint *)&uvria_cBall,&uvria_G_vGoalPos[t]);uvria_tGame.aproxima[t]=d<uvria_tGame.distancia_gol[t];uvria_tGame.distancia_gol[t]=d;}
}
static void uvria_dist_elenco_3(int t,uvria_TPoint bola){
    if(uvria_tGame.mais_perto[t]>10)uvria_tGame.mais_perto[t]=10;
    for(int i=0;i<11;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][i];int r=uvria_raiz_gm_3(uvria_quad_gm_3(bola,uvria_xy_gm_3(j),256));
        uvria_tGame.bola_atual[t][i]=256u*r;int quarto=r/4;j->dist_bola=(unsigned)quarto*quarto;
        j->tempo_bola=1024u*(int)sqrt((double)(float)(unsigned)j->dist_bola);}
    int a=INT32_MAX,b=INT32_MAX,idx=-1;uvria_tGame.menor_atual[t]=a;uvria_tGame.menor_linha[t]=b;uvria_tGame.mais_perto[t]=-1;uvria_tGame.mais_perto_linha[t]=-1;
    for(int i=0;i<11;i++){int d=uvria_tGame.bola_atual[t][i];if(d<a){uvria_tGame.menor_atual[t]=a=d;uvria_tGame.mais_perto[t]=idx=i;}if(i&&d<b){uvria_tGame.menor_linha[t]=b=d;uvria_tGame.mais_perto_linha[t]=i;}}
    /* Uma raiz de quadrado em int32 nunca ultrapassa 46341; deslocada 8 bits, melhora INT32_MAX já no primeiro jogador. */
    uvria_tGame.pressao[t]=uvria_tGame.jogadores[t][idx];
}
static void uvria_escolhe_futuro_3(int t){
    int a=INT32_MAX,idx=-1;uvria_tGame.menor_prevista[t]=a;uvria_tGame.indice_previsto[t]=-1;
    for(int i=0;i<11;i++){int d=uvria_distancia_escalada_3(uvria_cBall.projecao,uvria_xy_gm_3(uvria_tGame.jogadores[t][i]),256);uvria_tGame.bola_prevista[t][i]=d;if(d<a){uvria_tGame.menor_prevista[t]=a=d;uvria_tGame.indice_previsto[t]=idx=i;}}
    uvria_tGame.futuro[t]=uvria_tGame.jogadores[t][idx];
}
static void uvria_escolhe_gols_3(int t){
    int a=0x17a2000;uvria_tGame.melhor_ataque[t]=0xffffff;
    for(int i=0;i<11;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][i];uvria_TPoint p=uvria_xy_gm_3(j);
        int da=1u+uvria_quad_gm_3(uvria_G_vGoalPos[t],p,1024),db=1u+uvria_quad_gm_3(uvria_G_vGoalPos[1-t],p,1024);
        uvria_tGame.gol_proprio[t][i]=da;uvria_tGame.gol_adversario[t][i]=db;
        if(da<a){a=da;uvria_tGame.defensor[t]=i;}if(db<uvria_tGame.melhor_ataque[t]&&!j->cabeca_presa){uvria_tGame.atacante[t]=i;uvria_tGame.melhor_ataque[t]=db;}
        uvria_tGame.melhor_defesa[t]=uvria_tGame.gol_proprio[t][uvria_tGame.defensor[t]];}
}
static void uvria_dist_oficial_3(uvria_CPlayer_3 *j,uvria_TPoint bola){int r=uvria_raiz_gm_3(uvria_quad_gm_3(bola,uvria_xy_gm_3(j),256));j->tempo_bola=256u*r;int q=r/4;j->dist_bola=(unsigned)q*q;}
/* _Z17GM_CalcPlayerDistv @0028e7c0
 * 0x28ecec e 0x28eecc: a segunda raiz de cada equipe converte um uint32 em float. Nenhum valor é negativo nem NaN; o desvio de exceção (três instruções por equipe) é impossível.
*/
void uvria_GM_CalcPlayerDist(void){
    uvria_TPoint bola={uvria_cBall.posicao.x,uvria_cBall.posicao.y};uvria_dist_oficial_3(uvria_tGame.arbitro,bola);uvria_dist_oficial_3(uvria_tGame.bandeira_esq,bola);uvria_dist_oficial_3(uvria_tGame.bandeira_dir,bola);
    uvria_tGame.distancia_arbitro=uvria_tGame.arbitro->tempo_bola;uvria_dist_traves_3(bola);
    for(int t=0;t<2;t++)uvria_dist_elenco_3(t,bola);
    if(uvria_cBall.rapidez_plana<0x14dc&&uvria_tGame.menor_atual[uvria_tGame.lado_posse]>0x6000)
        uvria_tGame.lado_posse=(uvria_tGame.menor_atual[1]<uvria_tGame.menor_atual[0]&&uvria_tGame.menor_atual[1]<uvria_tGame.bola_atual[0][0])||uvria_tGame.bola_atual[1][0]<uvria_tGame.menor_atual[0];
    for(int t=0;t<2;t++)uvria_escolhe_futuro_3(t);
    for(int t=0;t<2;t++)uvria_escolhe_gols_3(t);uvria_GM_CheckGoalSide();uvria_GL_CalculateBackLine();
}
