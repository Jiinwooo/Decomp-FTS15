/* Escolhe uma referência de comentário na lista de goleiros. */
#include "uvria_COMM_3.h"
typedef struct { int tipo; uint16_t jogador, extra; } uvria_NomeGoleiro_3;
UVRIA_TAMANHO_FIXO(uvria_NomeGoleiro_3,8);
UVRIA_JOGO(X_iComm_CommRef_PlayerID_Count) extern const int uvria_qtd_nomes[8];
UVRIA_JOGO(X_iComm_CommRef_PlayerID_Lookup) extern const uvria_NomeGoleiro_3 *uvria_nomes_comentario[8];
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int maximo);
void uvria_COMM_PlayCommentary(int tipo,int fala,int variante,bool fila);

/* _Z25COMM_PlayCommentaryKeeperii @003654d0
*/
bool uvria_COMM_PlayCommentaryKeeper(int jogador, int fala)
{
    if (uvria_XSYS_RandomNoSync(100) > 75)
        return false;
    const uvria_NomeGoleiro_3 *nomes = uvria_nomes_comentario[6];
    for (int i=0; i<uvria_qtd_nomes[6]; ++i) {
        if (nomes[i].jogador == jogador) {
            uvria_COMM_PlayCommentary(nomes[i].tipo, fala, -1, false);
            return true;
        }
    }
    return false;
}

UVRIA_JOGO(tGame) extern uvria_JogoFala_3 uvria_tGame;
UVRIA_JOGO(GS_iCommScores) extern const int uvria_GS_iCommScores[14][2];
static int uvria_tipo_placar_3(unsigned maior,unsigned menor)
{
    for(int i=0;i<14;++i)if((unsigned)uvria_GS_iCommScores[i][0]==maior && (unsigned)uvria_GS_iCommScores[i][1]==menor)return 0xb8+i;
    if(!maior&&!menor)return -1;return maior-menor<=1?0x86:0x87;
}
/* 0x3659b8..0x3659e4: o ARM testa menor - maior == 1 após ordenar dois bytes de placar: a diferença fica entre -255 e zero. O ramo para tipo 0x35 não é alcançável. */
/* _Z14COMM_PlayScorei @003658f8
*/
void uvria_COMM_PlayScore(int lado)
{
    unsigned a=uvria_tGame.placar[0],b=uvria_tGame.placar[1],maior=a>b?a:b,menor=a>b?b:a;
    bool tarde=uvria_tGame.minuto>(uvria_tGame.prorrogacao?112:80);int tipo;
    if(maior+menor==1){if(tarde)return;tipo=0x36;}
    else if(menor==maior && menor){if(tarde)return;tipo=0x34;}
    else if(menor-maior==1 && uvria_tGame.placar[lado]==menor){if(tarde)return;tipo=0x35;}
    else{tipo=uvria_tipo_placar_3(maior,menor);if(tipo<0)return;}
    uvria_COMM_PlayCommentary(tipo,0x46,-1,false);
}

UVRIA_JOGO(COMM_tInfo) extern uvria_InfoFala_3 uvria_COMM_tInfo;
UVRIA_JOGO(COMM_bPlaySetpieceWaitComm) extern bool uvria_COMM_espera_bola_parada;
typedef struct {uint16_t id;} uvria_RefTrecho_3;
UVRIA_JOGO(X_iCommXRef) extern uvria_RefTrecho_3 *uvria_X_indices_narracao[1462];
UVRIA_JOGO(X_iCommCnt) extern const uint8_t uvria_quantidades_falas[1462];
UVRIA_JOGO(X_iCommXRef_CALL_CORNER) extern const uint16_t uvria_ref_escanteio[15];
UVRIA_JOGO(X_iCommXRef_CALL_FK_DIRECT) extern const uint16_t uvria_ref_falta_direta[6];
UVRIA_JOGO(X_iCommXRef_CALL_FREEKICK) extern const uint16_t uvria_ref_falta[6];
UVRIA_JOGO(X_iCommXRef_CORNER_WAIT) extern const uint16_t uvria_ref_espera_escanteio[8];
UVRIA_JOGO(X_iCommXRef_FREEKICK_WAIT) extern const uint16_t uvria_ref_espera_falta[7];
UVRIA_JOGO(X_iCommXRef_FREEKICK_GOOD_WAIT) extern const uint16_t uvria_ref_espera_falta_boa[3];
UVRIA_JOGO(X_iCommXRef_PENALTY_WAIT) extern const uint16_t uvria_ref_espera_penalti[17];
UVRIA_JOGO(_Z37SNDGAME_Commentary_QueueTypeXPriorityiii) extern void uvria_SNDGAME_Commentary_QueueTypeXPriority(int tipo,int indice,int prioridade);
static int uvria_idade_quadro_3(int quadro,int anterior){return (int32_t)((uint32_t)quadro-(uint32_t)anterior);}
static int uvria_ultimo_trecho_3(int tipo,int variante){return uvria_COMM_tInfo.tempo_fala[uvria_X_indices_narracao[tipo][variante].id];}
/* _Z19COMM_PlayCommentary9ECommTypeiib @003650ec
*/
void uvria_COMM_PlayCommentary(int tipo,int prioridade,int variante,bool fila)
{
    (void)fila;
    if(tipo==-1 || uvria_tGame.muda)return;
    if((uvria_tGame.jogada==6||uvria_tGame.jogada==15)&&uvria_tGame.etapa==1&&uvria_tGame.tempo<240)return;
    if((unsigned)tipo-46<2||tipo==43||tipo==130){
        if(!uvria_COMM_espera_bola_parada)return;uvria_COMM_espera_bola_parada=false;
    }
    int quadro=uvria_tGame.quadro;
    if(quadro>240 && (uvria_idade_quadro_3(quadro,uvria_COMM_tInfo.tempo_tipo[tipo])<240 ||
       (variante>=0&&quadro>600&&uvria_idade_quadro_3(quadro,uvria_ultimo_trecho_3(tipo,variante))<600)))return;
    if(variante==-1){
        int restante=10;
        for(;;--restante){
            variante=uvria_XSYS_RandomNoSync(uvria_quantidades_falas[tipo]);quadro=uvria_tGame.quadro;
            if(restante==0||quadro<=600||uvria_idade_quadro_3(quadro,uvria_ultimo_trecho_3(tipo,variante))>=600)break;
        }
        if(restante<2)return;
    }
    for(int i=0;i<4;++i){uvria_FalaAgendada_3 *e=&uvria_COMM_tInfo.eventos[i];if(e->espera){if(prioridade<e->prioridade)return;e->espera=0;}}
    uvria_COMM_tInfo.tempo_tipo[tipo]=quadro;
    uvria_COMM_tInfo.tempo_fala[uvria_X_indices_narracao[tipo][variante].id]=quadro;
    uvria_SNDGAME_Commentary_QueueTypeXPriority(tipo,variante,prioridade);
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN9CGameData18GetRolePlayerIndexEi7TTDRole) extern int uvria_CGameData_GetRolePlayerIndex(int lado,int papel);
UVRIA_JOGO(_Z23AITEAM_PlayerIsDefenderii) extern bool uvria_AITEAM_PlayerIsDefender(int lado,int numero);
UVRIA_JOGO(_Z22AITEAM_PlayerIsForwardii) extern bool uvria_AITEAM_PlayerIsForward(int lado,int numero);
static int uvria_abs_fala_3(int n){return n<0?(int)(0u-(unsigned)n):n;}
static int uvria_troca_flanco_3(void)
{
    int x=uvria_cBall.posicao.x,largura=uvria_abs_fala_3(x);
    if(largura>=0x94000 && largura<=0xde000)return -1;
    const volatile int *origem_x=&uvria_tGame.anterior.x;
    int ant=*origem_x,origem=uvria_abs_fala_3(ant);
    int tipo=largura>0xde000&&origem<0x94000?0x7e:largura<0x94000&&origem>0x94000?0x79:-1;
    if(tipo!=-1){int dx=uvria_abs_fala_3((unsigned)x-ant),dy=uvria_abs_fala_3((unsigned)uvria_cBall.posicao.y-uvria_tGame.anterior.y);
        if((int)((unsigned)dy*2)<dx)return tipo;}
    return -1;
}
static int64_t uvria_busca_nome_3(int tabela,unsigned id,int chance)
{
    if(uvria_XSYS_RandomNoSync(100)>=chance)return INT64_MIN;
    for(int i=0;i<uvria_qtd_nomes[tabela];i++)if(uvria_nomes_comentario[tabela][i].jogador==id)return uvria_nomes_comentario[tabela][i].tipo;
    return INT64_MIN;
}
static int64_t uvria_detalhe_passe_3(int lado,int numero,int distancia)
{
    int outro=1-lado;
    if(distancia>0x78000 && uvria_XMATH_DistanceSq((const uvria_TPoint *)&uvria_cBall.posicao,&uvria_G_vGoalPos[outro])<0x51000&&uvria_abs_fala_3(uvria_cBall.posicao.x)<0x50000)return 0x73;
    if((int)(((unsigned)uvria_cBall.posicao.y-uvria_tGame.linha[outro])*(1u-(unsigned)lado*2))>0)return 0x75;
    if(distancia>0x78000 && uvria_tGame.distancia_gol[outro]<0x190000&&uvria_tGame.jogadores[lado][numero]->ajuste_disputa>0x19000)
        return uvria_XSYS_RandomNoSync(3)?0x78:INT64_MIN;
    int64_t nome=uvria_busca_nome_3(0,(uint16_t)uvria_tGame.times[lado].elenco[numero].id,76);if(nome!=INT64_MIN)return nome;
    if(distancia>0x78000){int flanco=uvria_troca_flanco_3();if(flanco!=-1)return flanco;}
    if(uvria_CGameData_GetRolePlayerIndex(lado,0)==numero&&uvria_XSYS_RandomNoSync(100)<15)return 0x74;
    if(uvria_XSYS_RandomNoSync(100)>=15)return INT64_MIN;
    if(uvria_AITEAM_PlayerIsDefender(lado,numero))return 0x77;
    return uvria_AITEAM_PlayerIsForward(lado,numero)?0x7c:INT64_MIN;
}
/* _Z21COMM_PlayPassReceivedii @00365c60
*/
void uvria_COMM_PlayPassReceived(int lado,int numero)
{
    if(uvria_tGame.tempo_passe>=240||uvria_tGame.tempo_toque!=uvria_tGame.tempo_passe||uvria_tGame.fase!=1)return;
    int distancia=uvria_XMATH_Distance((const uvria_TPoint *)&uvria_cBall.posicao,&uvria_tGame.anterior);int64_t tipo;
    if(!numero)tipo=0x7a;
    else if(lado==uvria_tGame.lado_local&&uvria_tGame.controle->fixo==numero&&!uvria_XSYS_RandomNoSync(3))tipo=0x7d;
    else tipo=uvria_detalhe_passe_3(lado,numero,distancia);
    if(tipo!=INT64_MIN)uvria_COMM_PlayCommentary(tipo,0x40,-1,false);
}

UVRIA_JOGO(STAT_tTeamStats) extern int32_t uvria_STAT_tTeamStats[2][25];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
static int uvria_gols_trazidos_3(unsigned lado){return lado?uvria_CMatchSetup_ms_tInfo.desconhecido_1c:uvria_CMatchSetup_ms_tInfo.desconhecido_18;}
static int uvria_previsao_placar_3(void)
{
    unsigned lado=uvria_tGame.mandante,a=uvria_gols_trazidos_3(lado)+ (unsigned)uvria_tGame.placar[0],b=uvria_gols_trazidos_3(lado^1)+(unsigned)uvria_tGame.placar[1];
    int modo=uvria_CMatchSetup_ms_tInfo.modo;if(a==b)return modo==3?0x18:modo==4?0x13:0x16;
    if(uvria_abs_fala_3((int)(a-b))==1)return modo==4?0x12:modo==3?0x17:0x14;
    const volatile int *tipo=&uvria_CMatchSetup_ms_tInfo.tipo_jogo;
    return modo==4&&*tipo==3?0x11:0x15;
}
/* _Z24COMM_ProcessIdleCommentsv @003663dc
*/
void uvria_COMM_ProcessIdleComments(void)
{
    if(uvria_tGame.etapa!=1)return;
    int fase=uvria_tGame.fase;if(fase!=8&&fase!=2&&(fase!=4||uvria_tGame.adulto))return;
    uint8_t *feito=uvria_COMM_tInfo.idle;
    if(!feito[2]&&uvria_tGame.restante<=1320&&uvria_tGame.periodo==1){
        int chutes=(unsigned)uvria_STAT_tTeamStats[0][14]+uvria_STAT_tTeamStats[0][15]+uvria_STAT_tTeamStats[1][14]+uvria_STAT_tTeamStats[1][15];
        if(!chutes||chutes>=4)uvria_COMM_PlayCommentary(chutes?0x1e:0x1f,64,-1,false);feito[2]=1;
    }
    if(uvria_tGame.restante>=2100&&!uvria_tGame.periodo&&!feito[1]&&!uvria_tGame.prorrogacao){
        int clima=uvria_CMatchSetup_ms_tInfo.clima;if((unsigned)clima<=2){int tipo=clima==2?0x28:clima==1?0x27:uvria_CMatchSetup_ms_tInfo.hora_do_dia?0x26:0x25;uvria_COMM_PlayCommentary(tipo,56,-1,false);}feito[1]=1;
    }
    if(!feito[4]&&uvria_tGame.restante<=1800&&uvria_tGame.periodo==1&&uvria_tGame.controle->fixo!=-1&&!uvria_XSYS_RandomNoSync(2)){uvria_COMM_PlayCommentary(0x23,64,-1,false);feito[4]=1;}
    if(!feito[3]&&uvria_tGame.restante<=240&&uvria_tGame.periodo==1){uvria_COMM_PlayCommentary(uvria_previsao_placar_3(),64,-1,false);feito[3]=1;}
    if(!feito[0]&&uvria_tGame.restante<=1800&&!uvria_tGame.placar[0]&&!uvria_tGame.placar[1]){
        if((int)((unsigned)uvria_STAT_tTeamStats[0][2]+uvria_STAT_tTeamStats[1][2])>3)uvria_COMM_PlayCommentary(0x21,64,-1,false);feito[0]=1;
    }
}

static void uvria_atualiza_esperas_fala_3(void)
{
    for(int i=0;i<4;i++){uvria_FalaAgendada_3 *e=&uvria_COMM_tInfo.eventos[i];if(e->espera){
        e->espera=(int)((unsigned)e->espera-1);if(!e->espera&&(!e->chute||uvria_tGame.tempo_posse>=9))uvria_COMM_PlayCommentary(e->tipo,e->prioridade,e->variante,false);
    }}
}
static int uvria_tipo_roubada_3(int lado)
{
    int y=uvria_cBall.posicao.y;if((int)((unsigned)y*((unsigned)lado*2-1))>0x128000&&uvria_abs_fala_3(uvria_cBall.posicao.x)<0xb0000)return 0x42;
    if(uvria_abs_fala_3(y)<0x60000)return 0x45;return uvria_tGame.distancia_gol[1-lado]<0xac440?0x44:0x43;
}
/* _Z12COMM_Processv @003668c0
*/
void uvria_COMM_Process(void)
{
    if(uvria_tGame.penaltis)return;uvria_atualiza_esperas_fala_3();
    if(uvria_tGame.momento==30&&uvria_cBall.posicao.z<0x5555){
        int lado=uvria_tGame.lado,numero=uvria_tGame.numero;
        if(uvria_tGame.jogadores[lado][numero]->espera_giro<(int)((unsigned)uvria_tGame.pressao[1-lado]->espera_giro+15)){
            if(uvria_COMM_tInfo.lado==lado){unsigned id=(uint16_t)uvria_tGame.times[lado].elenco[uvria_COMM_tInfo.numero].id;
                int64_t tipo=uvria_busca_nome_3(5,id,76);uvria_COMM_PlayCommentary(tipo==INT64_MIN?12:(int)tipo,64,-1,false);uvria_COMM_tInfo.lado=-1;
                uvria_COMM_ProcessIdleComments();return;}
            if(numero&&uvria_XSYS_RandomNoSync(100)<50)uvria_COMM_PlayCommentary(uvria_tipo_roubada_3(lado),64,-1,false);
        }
    }
    if(uvria_COMM_tInfo.lado>=0&&uvria_idade_quadro_3(uvria_tGame.quadro,uvria_COMM_tInfo.quadro)>=121)uvria_COMM_tInfo.lado=-1;
    uvria_COMM_ProcessIdleComments();
}
