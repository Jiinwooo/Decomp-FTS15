/* IA de equipe: formação, corridas, marcação e estratégias de jogo. */
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"

typedef struct uvria_JogadorAITEAM_2 uvria_JogadorAITEAM_2;
struct uvria_JogadorAITEAM_2 {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[4];
    uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[0xc],equipe,numero,fora,desconhecido_2f;
    int32_t estado;
    uint8_t desconhecido_34[0x58-0x34];
    uvria_TPoint destino;
    int16_t urgencia,urgencia_destino;
    uint8_t desconhecido_64[4],cabeca_presa,desconhecido_69[0xd8-0x69];
    int32_t estado_ia;
    uint8_t desconhecido_dc[2];
    int16_t espera_ia;
    uint8_t desconhecido_e0[4];
    int32_t espera_destino;
    uvria_TPoint destino_ia;
    uint32_t distancia_marcacao;
    uvria_JogadorAITEAM_2 *marcado;
};
UVRIA_LAYOUT32(uvria_JogadorAITEAM_2,equipe,0x2c);
UVRIA_LAYOUT32(uvria_JogadorAITEAM_2,urgencia_destino,0x62);
UVRIA_LAYOUT32(uvria_JogadorAITEAM_2,estado_ia,0xd8);
UVRIA_LAYOUT32(uvria_JogadorAITEAM_2,destino_ia,0xe8);
UVRIA_LAYOUT32(uvria_JogadorAITEAM_2,marcado,0xf4);

typedef struct {
    uvria_TPoint ponto;
    int32_t raio,quadrado;
} uvria_ZonaEvitarAITEAM_2;
UVRIA_TAMANHO32(uvria_ZonaEvitarAITEAM_2,0x10);
typedef struct {
    uvria_TPoint ponto;
    int16_t ativa;
    uint8_t desconhecido_a[2];
} uvria_CorridaAITEAM_2;
UVRIA_TAMANHO32(uvria_CorridaAITEAM_2,0xc);
typedef struct {
    uint8_t desconhecido_0[0x2bc];
    uvria_TPoint foco;
    int32_t linha_atras,linha_frente,linha_meio;
    uint8_t desconhecido_2d0[0x448 - 0x2d0];
    uvria_ZonaEvitarAITEAM_2 evitar[10];
    int32_t total_evitar;
    uint8_t desconhecido_4ec[0x51c - 0x4ec];
    uvria_CorridaAITEAM_2 corridas[4];
    uint8_t desconhecido_54c[0x59c - 0x54c];
    uint16_t estrategia;
    uint8_t desconhecido_59e[0x608 - 0x59e];
} uvria_EstadoAITEAM_2;
UVRIA_LAYOUT32(uvria_EstadoAITEAM_2,foco,0x2bc);
UVRIA_LAYOUT32(uvria_EstadoAITEAM_2,evitar,0x448);
UVRIA_LAYOUT32(uvria_EstadoAITEAM_2,total_evitar,0x4e8);
UVRIA_LAYOUT32(uvria_EstadoAITEAM_2,corridas,0x51c);
UVRIA_LAYOUT32(uvria_EstadoAITEAM_2,estrategia,0x59c);
UVRIA_TAMANHO32(uvria_EstadoAITEAM_2,0x608);
typedef struct {
    uint8_t desconhecido_0[0xf2], altura_linha, desconhecido_f3[0x10f8 - 0xf3 + UVRIA_PONTEIROS(3)];
} uvria_TimeAITEAM_2;
UVRIA_TAMANHO32(uvria_TimeAITEAM_2,0x10f8);
typedef struct {
    uint8_t desconhecido_0[0xc];
    uvria_JogadorAITEAM_2 *jogador;
} uvria_ControleAITEAM_2;
typedef struct {
    uint8_t automatico,desconhecido_1[3];
    uvria_ControleAITEAM_2 *lista[6];
    int32_t individual;
} uvria_ControlesAITEAM_2;
UVRIA_TAMANHO32(uvria_ControlesAITEAM_2,0x20);
typedef struct {
    uint8_t ativa,desconhecido_1[3];
    uvria_TPoint destino;
    uint8_t desconhecido_c[4];
    int16_t jogador_indice;
    uint8_t desconhecido_12[6];
    int16_t espera;
    uint8_t desconhecido_1a[6];
    uvria_JogadorAITEAM_2 *jogador;
    uint8_t desconhecido_24[4];
} uvria_CorridaManualAITEAM_2;
UVRIA_TAMANHO32(uvria_CorridaManualAITEAM_2,0x28);
typedef struct {
    uint8_t bloqueia_estrategia, desconhecido_1[0x13 + UVRIA_PONTEIROS(3)];
    uvria_JogadorAITEAM_2 *jogadores[2][11];
    uint8_t desconhecido_6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];
    uvria_TimeAITEAM_2 times[2];
    uint8_t desconhecido_4a30[0x7a2c-0x4a30 + UVRIA_PONTEIROS(33)];
    uvria_EstadoAITEAM_2 ia[2];
    uint8_t desconhecido_863c[0x89bc-0x863c + UVRIA_PONTEIROS(7)];
    uvria_ControlesAITEAM_2 controles[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase;
    uint8_t desconhecido_8a04[8];
    uvria_TPoint reinicio;
    uint8_t desconhecido_8a14[0x8a40-0x8a14];
    int32_t time_reinicio,posse[2];
    uint8_t desconhecido_8a4c[0x8a88-0x8a4c],time_bola,formando;
    uint8_t desconhecido_8a8a[0x8aac-0x8a8a],bloqueia_ia;
    uint8_t desconhecido_8aad[0x8ab4-0x8aad],placar[2];
    uint8_t desconhecido_8ab6[0x8c34-0x8ab6 + UVRIA_PONTEIROS(2)];
    int32_t espaco[2];
    uint8_t desconhecido_8c3c[0x8e4c-0x8c3c + UVRIA_PONTEIROS(6)];
    int32_t alvo_ataque[2];
    uint8_t desconhecido_8e54[0x8ed4-0x8e54 + UVRIA_PONTEIROS(1)];
    uvria_CorridaManualAITEAM_2 corrida_manual[2];
    uint8_t desconhecido_8f24[0x91e0-0x8f24 + UVRIA_PONTEIROS(1)];
    int32_t tempo;
    uint8_t desconhecido_91e4[0x920b-0x91e4],prorrogacao;
} uvria_GameAITEAM_2;
UVRIA_LAYOUT32(uvria_GameAITEAM_2,jogadores,0x14);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,times[0].altura_linha,0x2932);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,ia[0].foco,0x7ce8);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,ia[0].estrategia,0x7fc8);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,controles,0x89bc);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,time_reinicio,0x8a40);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,formando,0x8a89);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,placar,0x8ab4);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,espaco,0x8c34);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,alvo_ataque,0x8e4c);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,corrida_manual[0].jogador,0x8ef4);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,tempo,0x91e0);
UVRIA_LAYOUT32(uvria_GameAITEAM_2,prorrogacao,0x920b);
typedef struct {
    uvria_TPoint posicao;
    uint8_t desconhecido_8[0x24-8];
    int32_t velocidade_plana;
    uint8_t desconhecido_28[0x74-0x28];
    uvria_TPoint futura;
} uvria_BolaAITEAM_2;
UVRIA_LAYOUT32(uvria_BolaAITEAM_2,futura,0x74);
UVRIA_JOGO(tGame) extern uvria_GameAITEAM_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaAITEAM_2 uvria_cBall;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(GAI_iStratMutuallyExclusive) extern uint32_t uvria_GAI_iStratMutuallyExclusive[4];
UVRIA_JOGO(_Z15AIGAME_IsCornerv) extern bool uvria_AIGAME_IsCorner(void);
UVRIA_JOGO(_Z17AIGAME_InOpenPlayv) extern bool uvria_AIGAME_InOpenPlay(void);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
static int32_t soma_ai(int a,int b){return (int32_t)((uint32_t)a+b);}
static int32_t dif_ai(int a,int b){return (int32_t)((uint32_t)a-b);}
static int32_t mult_ai(int a,int b){return (int32_t)((uint32_t)a*b);}
static int32_t abs_ai(int a){return a<0?dif_ai(0,a):a;}

/* _Z24AITEAM_FormationAvoidAddi6TPointi @002a5a58
 * A igualdade de endereço da zona global com o ponto temporário da pilha é impossível.
*/
void uvria_AITEAM_FormationAvoidAdd(int time,uvria_TPoint ponto,int raio)
{
    uvria_EstadoAITEAM_2 *ia=&uvria_tGame.ia[time];
    uvria_ZonaEvitarAITEAM_2 *z=&ia->evitar[ia->total_evitar];
    z->ponto=ponto;
    z->raio=raio;
    z->quadrado=mult_ai(raio/1024,raio/1024);
    ia->total_evitar++;
}

/* _Z26AITEAM_FormationGetPositon10EFormationi @002a6340
*/
int uvria_AITEAM_FormationGetPositon(int esquema,int posto)
{
    static const int32_t tabela[10][20]={
        {1,1,1,1,1,5,5,1,1,1,1,1,1,5,1,1,5,1,1,1},
        {5,5,5,5,5,7,7,5,5,5,5,5,5,7,5,5,7,5,5,5},
        {7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,7,7,7,7},
        {2,2,2,7,7,12,12,2,2,2,2,2,2,12,2,7,13,2,7,7},
        {12,12,11,2,2,11,11,12,14,14,13,12,12,11,13,2,11,12,2,2},
        {11,11,11,12,12,11,11,11,11,11,11,11,11,18,8,12,15,14,11,17},
        {11,13,20,11,11,11,13,11,18,18,22,11,11,11,18,11,14,11,18,11},
        {13,20,20,11,13,13,20,11,11,11,12,13,13,13,12,13,11,15,13,11},
        {20,19,21,13,20,20,19,13,15,15,20,18,22,20,20,20,12,13,20,16},
        {21,21,21,19,21,21,21,19,19,19,21,19,19,21,21,21,19,19,21,19}
    };
    if (posto==0) return 0;
    if ((uint32_t)esquema>=20 || posto<1 || posto>10) return -1;
    return tabela[posto-1][esquema];
}

/* _Z25AITEAM_UpdateTeamStrategyi @002a25d4
*/
void uvria_AITEAM_UpdateTeamStrategy(int time)
{
    int modo=uvria_CMatchSetup_ms_tInfo.modo;
    if (modo==7 || modo==12 || uvria_tGame.bloqueia_estrategia || !uvria_tGame.controles[time].automatico) return;
    int saldo=(int)uvria_tGame.placar[time]-(int)uvria_tGame.placar[1-time];
    uint32_t estrategia=4;
    if (saldo>=-3) {
        int faltam=dif_ai(uvria_tGame.prorrogacao?120:90,uvria_tGame.tempo);
        if (faltam<20 && saldo<0) estrategia=8;
        else estrategia=(faltam<20 && saldo==1)?4:0;
    }
    uint32_t e=estrategia;
    for (int i=0;i<4;i++) {
        uint32_t m=uvria_GAI_iStratMutuallyExclusive[i];
        if ((e&m)==m) e=(e&~m)|(estrategia&m);
    }
    uvria_tGame.ia[time].estrategia=(uint16_t)e;
}

/* _Z32AITEAM_FormationMidLineCalculateii @002a684c
*/
void uvria_AITEAM_FormationMidLineCalculate(int time,int ataque)
{
    uvria_EstadoAITEAM_2 *ia=&uvria_tGame.ia[time];
    int lado=2*time-1,inverso=-lado;
    int meio=soma_ai(ia->linha_frente,ia->linha_atras)/2;
    ia->linha_meio=meio;
    uint32_t fase=(uint32_t)uvria_tGame.fase;
    if (fase<9 && ((1u<<fase)&0x11au)) {
        if (!ataque) {
            if (mult_ai(meio,lado)>0x158000) meio=lado*0x158000;
        } else {
            if (mult_ai(dif_ai(meio,ia->foco.y),inverso)<0) meio=ia->foco.y;
            if (mult_ai(meio,inverso)>0x100000) meio=inverso*0x100000;
        }
    } else if (uvria_AIGAME_IsCorner()) {
        meio=ataque?soma_ai(ia->linha_atras,mult_ai(ia->linha_frente,2))/3:
            soma_ai(ia->linha_frente,mult_ai(ia->linha_atras,2))/3;
    }
    if (mult_ai(dif_ai(meio,ia->linha_frente),inverso)>0) meio=soma_ai(ia->linha_frente,lado*0x8000);
    if (mult_ai(dif_ai(meio,ia->linha_atras),lado)>0) meio=soma_ai(ia->linha_atras,inverso*0x8000);
    ia->linha_meio=meio;
}

/* _Z33AITEAM_FormationBackLineCalculateii @002a66c8
*/
void uvria_AITEAM_FormationBackLineCalculate(int time,int ataque)
{
    uvria_EstadoAITEAM_2 *ia=&uvria_tGame.ia[time];
    int lado=2*time-1,peso=ataque==1?60:ataque==-1?75:45;
    int foco=ia->foco.y;
    int linha=soma_ai(mult_ai(foco,peso),lado*(100-peso)*0x1b8000)/100;
    ia->linha_atras=linha;
    int ajuste=lado*((int)uvria_tGame.times[time].altura_linha-50)*0x60000/100;
    int d=mult_ai(dif_ai(linha,ajuste),lado);
    ia->linha_atras=(d>0?d:0)*lado;
    int minimo=-0x188000,maximo=0x188000;
    if (uvria_AIGAME_InOpenPlay()==1) {
        if (!ataque) {
            if (foco<minimo) minimo=foco;
            if (foco>maximo) maximo=foco;
        } else { minimo=-0x108000;maximo=0x108000; }
    }
    linha=uvria_XMATH_Clamp(ia->linha_atras,minimo,maximo);
    if (ia->estrategia&16) linha=dif_ai(linha,lado*5*0x8000);
    else if (ia->estrategia&32) linha=soma_ai(linha,lado*5*0x8000);
    ia->linha_atras=mult_ai(linha,lado)<0?0:linha;
}

UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_JogadorAITEAM_2 *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_JogadorAITEAM_2 *jogador,int urgencia);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z25AIGAME_IsAttackingThrowInv) extern bool uvria_AIGAME_IsAttackingThrowIn(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z16GM_GetPointSpacei6TPoint) extern int uvria_GM_GetPointSpace(int time,uvria_TPoint ponto);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z24GM_GetPlayerNearestPointi6TPointiPi) extern int uvria_GM_GetPlayerNearestPoint(int time,uvria_TPoint ponto,int ignorado,int *distancia);

static int raiz_ai(int quadrado)
{
    return quadrado>=0?(int)sqrt((double)(float)quadrado):0;
}
static int dist_ponderada_ai(uvria_TPoint a,uvria_TPoint b)
{
    int x=dif_ai(a.x,b.x)/4096,y=dif_ai(a.y,b.y)/1024;
    return raiz_ai(soma_ai(mult_ai(x,x),mult_ai(y,y)));
}
static int urgencia_formacao_ai(uvria_JogadorAITEAM_2 *j)
{
    uvria_EstadoAITEAM_2 *ia=&uvria_tGame.ia[j->equipe];
    int foco=dist_ponderada_ai(j->destino_ia,ia->foco);
    uvria_TPoint atual={j->posicao.x,j->posicao.y};
    int propria=dist_ponderada_ai(j->destino_ia,atual);
    int d=dif_ai(0x125555,abs_ai(ia->foco.y));
    int margem=d<0?0:d/4;
    return uvria_XMATH_InterpolateClamp(dif_ai(propria,foco),(margem-0xa0000)/1024,(margem+0xa0000)/1024,0,0x1000);
}

/* _Z26AITEAM_PlayerAssistProcessP7CPlayeriiib @002a3c84
 * Os dois fallbacks de sqrt quando o quadrado transborda para negativo são impossíveis em posições válidas do campo.
*/
void uvria_AITEAM_PlayerAssistProcess(uvria_JogadorAITEAM_2 *jogador,int time,int numero,int posse,bool recua)
{
    (void)time;(void)numero;(void)posse;(void)recua;
    uvria_CPlayer_SetMoveDest_ponto(jogador,jogador->destino_ia);
    uvria_CPlayer_SetUrgency(jogador,urgencia_formacao_ai(jogador));
}

/* _Z27AITEAM_PlayerMarkingProcessP7CPlayerii @002a3668
 * Os dois fallbacks de sqrt quando o quadrado transborda para negativo são impossíveis em posições válidas do campo.
*/
void uvria_AITEAM_PlayerMarkingProcess(uvria_JogadorAITEAM_2 *jogador,int time,int numero)
{
    (void)time;(void)numero;
    int urgencia=jogador->marcado->velocidade.x<101 || jogador->distancia_marcacao<=0x20000?urgencia_formacao_ai(jogador):0x1000;
    uvria_CPlayer_SetUrgency(jogador,urgencia);
    uvria_CPlayer_SetMoveDest_ponto(jogador,jogador->destino_ia);
}

/* _Z34AITEAM_FormationFrontLineCalculateii @002a6988
*/
void uvria_AITEAM_FormationFrontLineCalculate(int time,int ataque)
{
    uvria_EstadoAITEAM_2 *ia=&uvria_tGame.ia[time];
    int lado=1-2*time,linha;
    if (ataque && uvria_AIGAME_IsCorner()==1) linha=lado*0x188000;
    else if (ataque && uvria_AIGAME_IsAttackingThrowIn()==1) linha=lado*0x168000;
    else {
        int margem=(50-(int)uvria_tGame.times[time].altura_linha)*0x78000/100;
        if (!ataque) margem+=0x28000;
        if (margem<0x4000) margem=0x4000;
        linha=soma_ai(uvria_tGame.ia[1-time].linha_atras,-lado*margem);
    }
    ia->linha_frente=linha;
    if (mult_ai(linha,lado)<0) ia->linha_frente=linha=0;
    uint32_t fase=(uint32_t)uvria_tGame.fase;
    if (fase<16 && ((1u<<fase)&0x8640u)) ia->linha_frente=linha=0;
    if (!ataque && uvria_AIGAME_IsCorner()) ia->linha_frente=linha=lado*-0x40000;
    if (mult_ai(linha,lado)>0x1a8000) ia->linha_frente=lado*0x1a8000;
}

static bool distancia_corridas_ai(int time,const uvria_TPoint *p)
{
    for(int i=0;i<4;i++) {
        const uvria_CorridaAITEAM_2 *c=&uvria_tGame.ia[time].corridas[i];
        if (c->ativa && uvria_XMATH_DistanceSq(p,&c->ponto)<0x19000) return false;
    }
    return true;
}

/* _Z22AITEAM_RunGetSpaceDestiP6TPoint @002a9af0
 * A comparação de endereço entre o ponto da pilha e a saída mutável não pode dar igualdade em chamada válida.
*/
bool uvria_AITEAM_RunGetSpaceDest(int time,uvria_TPoint *destino)
{
    uvria_TPoint p=uvria_cBall.futura;
    p.x=soma_ai(p.x,p.x>0?-0x78000:0x78000);
    int x=dif_ai(soma_ai(p.x,uvria_XSYS_Random(0x50000)),0x28000);
    int y=dif_ai(soma_ai(p.y,uvria_XSYS_Random(0x50000)),0x28000);
    p.x=uvria_XMATH_Clamp(x,-0x128000,0x128000);
    p.y=uvria_XMATH_Clamp(y,-0x1b8000,0x1b8000);
    if (uvria_GM_GetPointSpace(time,p)<0x19000 || uvria_GM_GetPointSpace(1-time,p)<0x19000 || !distancia_corridas_ai(time,&p)) return false;
    *destino=p;
    return true;
}

/* _Z27AITEAM_RunGetAggressiveDestiP6TPoint @002a9d40
 * O fallback sqrt sobre quadrado negativo exige posição fora do campo. O destino de saída também não pode ser a variável temporária da pilha.
*/
bool uvria_AITEAM_RunGetAggressiveDest(int time,uvria_TPoint *destino)
{
    uvria_TPoint p;
    do {
        p.x=dif_ai(uvria_XSYS_Random(0x240000),0x120000);
    } while (abs_ai(dif_ai(p.x,uvria_cBall.posicao.x))>0x140000);
    int y=uvria_XMATH_Clamp(uvria_tGame.alvo_ataque[1-time],-0x168000,0x168000);
    p.y=uvria_XMATH_Clamp(y,dif_ai(uvria_cBall.posicao.y,0xa0000),soma_ai(uvria_cBall.posicao.y,0xa0000));
    if (!distancia_corridas_ai(time,&p)) return false;
    int d;
    int i=uvria_GM_GetPlayerNearestPoint(time,p,-1,&d);
    int distancia=mult_ai(raiz_ai(d),1024);
    if (i!=-1 && distancia<=0x60000) return false;
    *destino=p;
    return true;
}

UVRIA_JOGO(_Z26AITEAM_FormationDynamicSetii) extern void uvria_AITEAM_FormationDynamicSet(int time,int ativa);
UVRIA_JOGO(_Z39AITEAM_FormationDynamicResetZoneIndexesi) extern void uvria_AITEAM_FormationDynamicResetZoneIndexes(int time);
UVRIA_JOGO(_Z19AITEAM_MarkingReseti) extern void uvria_AITEAM_MarkingReset(int time);
UVRIA_JOGO(_Z19AITEAM_RunningReseti) extern void uvria_AITEAM_RunningReset(int time);
UVRIA_JOGO(_ZN7CPlayer10GetTrueRotEv) extern uint16_t uvria_CPlayer_GetTrueRot(uvria_JogadorAITEAM_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_JogadorAITEAM_2 *este,uvria_TPoint ponto);
UVRIA_JOGO(_Z23AITEAM_FormationZoneAddi6TPointiiii) extern void uvria_AITEAM_FormationZoneAdd(int time,uvria_TPoint ponto,int tipo,int min,int max,int jogador);
typedef struct { int a,b; } uvria_DuplaKickOff_AITEAM_2;
UVRIA_JOGO(_Z20GL_KickOffGetPlayersPi) extern void uvria_GL_KickOffGetPlayers(uvria_DuplaKickOff_AITEAM_2 *dupla);
UVRIA_JOGO(_Z27AITEAM_PlayerHoldingProcessP7CPlayeriii) extern void uvria_AITEAM_PlayerHoldingProcess(uvria_JogadorAITEAM_2 *jogador,int time,int numero,int posse);
UVRIA_JOGO(_Z27AITEAM_PlayerRunningProcessP7CPlayerii) extern void uvria_AITEAM_PlayerRunningProcess(uvria_JogadorAITEAM_2 *jogador,int desconhecido,int time);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_JogadorAITEAM_2 *jogador,uvria_TPoint ponto);

/* _Z18AITEAM_ResetTeamAIi @002a2fb8
*/
void uvria_AITEAM_ResetTeamAI(int time)
{
    for(int i=0;i<11;i++) uvria_tGame.jogadores[time][i]->estado_ia=0;
    uvria_AITEAM_FormationDynamicSet(time,1);
    uvria_AITEAM_FormationDynamicResetZoneIndexes(time);
    uvria_AITEAM_MarkingReset(time);
    uvria_AITEAM_RunningReset(time);
}

/* _Z28AITEAM_ValidatePlayerSprintsi @002a2e58
*/
void uvria_AITEAM_ValidatePlayerSprints(int time)
{
    for(int i=0;i<11;i++) {
        uvria_JogadorAITEAM_2 *j=uvria_tGame.jogadores[time][i];
        if (j->urgencia_destino<=0x800 || j->rot_destino!=-2) continue;
        int x=dif_ai(j->destino.x,j->posicao.x)/1024,y=dif_ai(j->destino.y,j->posicao.y)/1024;
        if (soma_ai(mult_ai(x,x),mult_ai(y,y))>=0x4000) continue;
        int rot=uvria_CPlayer_GetTrueRot(j);
        int alvo=uvria_CPlayer_GetRotPoint(j,j->destino);
        int ang=(int)(((uint32_t)rot+0x2000u-alvo)&0x3fffu)-0x2000;
        if (abs_ai(ang)>0xc00) uvria_CPlayer_SetUrgency(j,0x800);
    }
}

/* _Z28AITEAM_SetPieceCornerProcessii @002aa0a0
*/
void uvria_AITEAM_SetPieceCornerProcess(int time,int posse)
{
    (void)posse;
    uvria_AITEAM_FormationAvoidAdd(time,uvria_cBall.posicao,uvria_tGame.time_reinicio==time?0x28000:0x50000);
    int lado=1-2*time;
    if (uvria_tGame.time_reinicio!=time) {
        int y=lado*-0x1b6aab;
        uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){0x1c000,y},4,120,120,-1);
        uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){-0x1c000,y},4,120,120,-1);
        if (uvria_tGame.time_reinicio!=time) return;
    }
    uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){0,lado*0x118000},4,60,120,-1);
}

/* _Z29AITEAM_SetPieceKickOffProcessii @002aa678
*/
void uvria_AITEAM_SetPieceKickOffProcess(int time,int posse)
{
    (void)posse;
    int lado=1-2*time;
    if (uvria_tGame.time_reinicio!=time) uvria_AITEAM_FormationAvoidAdd(time,uvria_cBall.posicao,0x50000);
    if (uvria_tGame.time_reinicio==time) {
        uvria_DuplaKickOff_AITEAM_2 dupla;
        uvria_GL_KickOffGetPlayers(&dupla);
        uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){-0xc000,lado*0x800},4,0,120,dupla.b);
        uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){0x4000,lado*-0x1000},4,0,120,dupla.a);
    }
    uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){-0x58000,lado*-0x8000},4,0,120,-1);
    uvria_AITEAM_FormationZoneAdd(time,(uvria_TPoint){0x58000,lado*-0x8000},4,0,120,-1);
}

/* _Z20AITEAM_PlayerProcessiiP7CPlayeri @002a31d4
 * A original deixou r1 apontando para a tabela de salto nas chamadas Running/Marking/Assist. As três funções descartam esse argumento: Running sobrescreve r1 em 0x2a383c, Marking em 0x2a3678-0x2a3688 e Assist em 0x2a3c94.
*/
void uvria_AITEAM_PlayerProcess(int time,int numero,uvria_JogadorAITEAM_2 *este,int posse)
{
    if (este->fora || este->cabeca_presa) return;
    if (este->espera_ia) este->espera_ia=(int16_t)((uint16_t)este->espera_ia-1u);
    switch(este->estado_ia) {
        case 0: uvria_AITEAM_PlayerHoldingProcess(este,time,numero,posse);break;
        case 1: uvria_AITEAM_PlayerRunningProcess(este,0,time);break;
        case 2: uvria_AITEAM_PlayerMarkingProcess(este,0,numero);break;
        case 3: uvria_AITEAM_PlayerAssistProcess(este,0,numero,posse,false);break;
        case 4:
            uvria_CPlayer_SetMoveDest_ponto(este,este->destino_ia);
            uvria_CPlayer_SetFace_ponto(este,uvria_cBall.posicao);
            if (!este->espera_destino) este->estado_ia=0;
            este->espera_destino=dif_ai(este->espera_destino,1);
            if (uvria_tGame.corrida_manual[time].espera>0 && uvria_tGame.corrida_manual[time].jogador==este)
                uvria_CPlayer_SetUrgency(este,0x1000);
            break;
    }
}

typedef struct { uint8_t desconhecido_0[0x32f0]; } uvria_BolaProjAITEAM_2;
UVRIA_JOGO(cBallProj) extern uvria_BolaProjAITEAM_2 uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_BolaProjAITEAM_2 *este,uvria_TPoint *ponto,int tempo);
UVRIA_JOGO(_Z30AITEAM_SetPieceFreeKickProcessii) extern void uvria_AITEAM_SetPieceFreeKickProcess(int time,int posse);
UVRIA_JOGO(_Z21AITEAM_MarkingProcessii) extern void uvria_AITEAM_MarkingProcess(int time,int posse);
UVRIA_JOGO(_Z21AITEAM_RunningProcessii) extern void uvria_AITEAM_RunningProcess(int time,int posse);
UVRIA_JOGO(_Z23AITEAM_FormationProcessii) extern void uvria_AITEAM_FormationProcess(int time,int posse);
UVRIA_JOGO(_Z14GAI_GKSetStateP7CPlayer14TPlayerAIState) extern void uvria_GAI_GKSetState(uvria_JogadorAITEAM_2 *jogador,int estado);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_JogadorAITEAM_2 *jogador);
UVRIA_JOGO(_Z22AIGAME_CheckPossessioniPiS_) extern void uvria_AIGAME_CheckPossession(int time,int *posse,int *outro);
UVRIA_JOGO(_Z24AITEAM_EvaluateSpaceInfoi) extern void uvria_AITEAM_EvaluateSpaceInfo(int time);
UVRIA_JOGO(_Z13GAI_GKProcessi) extern void uvria_GAI_GKProcess(int time);
UVRIA_JOGO(_Z29AITEAM_FormationSetFocalPointi) extern uvria_TPoint uvria_AITEAM_FormationSetFocalPoint(int time);
UVRIA_JOGO(_Z16EX_ProcessTeamAIi) extern bool uvria_EX_ProcessTeamAI(int time);
UVRIA_JOGO(_Z19GAI_NeedToAvoidBallii) extern bool uvria_GAI_NeedToAvoidBall(int time,int tem_bola);
UVRIA_JOGO(_Z27AIGAME_AllowAIPlayerProcessP7CPlayer) extern bool uvria_AIGAME_AllowAIPlayerProcess(uvria_JogadorAITEAM_2 *jogador);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time,int jogador);
UVRIA_JOGO(_ZN7CPlayer10CheckAvoidEP6TPointii) extern bool uvria_CPlayer_CheckAvoid(uvria_JogadorAITEAM_2 *jogador,const uvria_TPoint *ponto,int raio,int angulo);

/* _Z20AITEAM_AssistProcessii @002a797c
*/
void uvria_AITEAM_AssistProcess(int time,int posse)
{
    if (posse!=-1 && uvria_tGame.fase==1 && uvria_tGame.espaco[0]>0x20000 && uvria_tGame.espaco[1]>0x20000 && uvria_cBall.velocidade_plana<0x14dc) {
        uvria_TPoint p;
        uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,30);
        uvria_AITEAM_FormationZoneAdd(time,p,3,-1,100,-1);
    }
}

UVRIA_JOGO(_Z23AITEAM_SetPiecesProcessii) extern void uvria_AITEAM_SetPiecesProcess(int time,int posse);

/* _Z33AITEAM__FormationSecondaryProcessii @002a5e0c
*/
void uvria_AITEAM__FormationSecondaryProcess(int time,int posse)
{
    uvria_AITEAM_SetPiecesProcess(time,posse);
    uvria_AITEAM_AssistProcess(time,posse);
    uvria_AITEAM_MarkingProcess(time,posse);
    uvria_AITEAM_RunningProcess(time,posse);
    if (uvria_tGame.fase!=1) return;
    uvria_CorridaManualAITEAM_2 *c=&uvria_tGame.corrida_manual[time];
    int jogador;
    if (c->ativa) jogador=c->jogador_indice;
    else {
        if (c->espera<=0 || !c->jogador) return;
        jogador=c->jogador->numero;
    }
    uvria_AITEAM_FormationZoneAdd(time,c->destino,4,0,140,jogador);
}

/* _Z20AITEAM_ResetPlayerAIb @002a3e10
 * A variável temporária local não pode ter o mesmo endereço do campo destino do jogador.
 * PLY_ACT_OK: retorno bool, somente 0 e 1 são representáveis.
*/
void uvria_AITEAM_ResetPlayerAI(bool move)
{
    int reinicio=uvria_tGame.time_reinicio;
    uint32_t fase=(uint32_t)uvria_tGame.fase-6;
    bool reposiciona=fase<10 && ((1u<<fase)&0x219u);
    uvria_tGame.formando=0;
    uvria_AITEAM_FormationProcess(0,reinicio==0);
    uvria_AITEAM_FormationProcess(1,reinicio==1);
    uvria_tGame.formando=1;
    for(int time=0;time<2;time++) for(int i=0;i<11;i++) {
        uvria_JogadorAITEAM_2 *j=uvria_tGame.jogadores[time][i];
        if (i==0) uvria_GAI_GKSetState(j,100);
        if (!j->fora && (uvria_PLY_ACT_OK(j)!=0 || j->estado==1)) {
            j->distancia_marcacao=0;
            if (move && reposiciona) uvria_CPlayer_SetMoveDest_ponto(j,j->destino_ia);
        }
    }
}

/* _Z18AITEAM_TeamProcessiPi @002a23a4
*/
void uvria_AITEAM_TeamProcess(int time,int *outro)
{
    uvria_AIGAME_CheckPossession(time,&uvria_tGame.posse[time],outro);
    uvria_AITEAM_UpdateTeamStrategy(time);
    uvria_AITEAM_EvaluateSpaceInfo(time);
    uvria_GAI_GKProcess(time);
    if (uvria_tGame.bloqueia_ia && uvria_tGame.fase==1) return;
    uvria_AITEAM_FormationSetFocalPoint(time);
    int posse=uvria_tGame.posse[time];
    uvria_AITEAM_FormationProcess(time,posse);
    if (uvria_CMatchSetup_ms_tInfo.modo==12 && uvria_EX_ProcessTeamAI(time)!=1) return;
    bool evita=uvria_GAI_NeedToAvoidBall(time,uvria_tGame.time_bola==time)==1,evita_jogador=false;
    uvria_TPoint futuro;
    if (evita) {
        uvria_JogadorAITEAM_2 *j=uvria_tGame.controles[time].lista[0]->jogador;
        futuro=(uvria_TPoint){soma_ai(j->posicao.x,mult_ai(j->velocidade.x,5)),soma_ai(j->posicao.y,mult_ai(j->velocidade.y,5))};
        evita_jogador=uvria_XMATH_DistanceSq(&futuro,&uvria_cBall.futura)>0x1000;
    }
    for(int i=1;i<11;i++) {
        uvria_JogadorAITEAM_2 *j=uvria_tGame.jogadores[time][i];
        if (uvria_AIGAME_AllowAIPlayerProcess(j)!=1) continue;
        uvria_AITEAM_PlayerProcess(time,i,j,posse);
        if (evita_jogador && !uvria_GC_PlayerIsControlled(j->equipe,j->numero)) uvria_CPlayer_CheckAvoid(j,&futuro,0x18000,0x1800);
        if (evita) uvria_CPlayer_CheckAvoid(j,&uvria_cBall.futura,0x18000,0x1800);
    }
}

