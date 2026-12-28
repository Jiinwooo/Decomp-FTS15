/* Previsão de movimento, interceptação e disputa de pênaltis. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"

UVRIA_JOGO(_ZN5CBall23s_iPassProjectionLengthE) extern int32_t uvria_CBall_s_iPassProjectionLength[8000];
UVRIA_JOGO(_ZN5CBall22s_iLobProjectionLengthE) extern int32_t uvria_CBall_s_iLobProjectionLength[8000];

static int32_t mult_gm(int a,int b) { return (int32_t)((uint32_t)a*b); }
static int32_t soma_gm(int a,int b) { return (int32_t)((uint32_t)a+b); }
static int32_t dif_gm(int a,int b) { return (int32_t)((uint32_t)a-b); }
static int32_t abs_gm(int a) { return a<0?dif_gm(0,a):a; }

static int tempo_fora(const int32_t tabela[8000],uvria_TPoint origem,int rot,int forca)
{
    float a=(float)mult_gm(rot,2)*3.14159274f*0.00006103515625f;
    int minimo=0,maximo=208,tempo=104;
    int linha=soma_gm(forca,133)/267;
    do {
        int x=(int)((double)sinf(a)*16384.0)/16;
        int y=-(int)((double)cosf(a)*16384.0)/16;
        int comprimento=tabela[linha*100+(tempo-10)/2];
        if (abs_gm(soma_gm(origem.x,mult_gm(comprimento,x)/1024))<0x128000 &&
            abs_gm(soma_gm(origem.y,mult_gm(comprimento,y)/1024))<0x1b8000) minimo=tempo;
        else maximo=tempo;
        tempo=(minimo+maximo+1)/2;
    } while (maximo-minimo>1);
    return tempo;
}

/* _Z23GM_GetPassOutOfPlayTime6TPointii @0030de60
*/
int uvria_GM_GetPassOutOfPlayTime(uvria_TPoint origem,int rot,int forca)
{
    return tempo_fora(uvria_CBall_s_iPassProjectionLength,origem,rot,forca);
}

/* _Z22GM_GetLobOutOfPlayTime6TPointii @0030e760
*/
int uvria_GM_GetLobOutOfPlayTime(uvria_TPoint origem,int rot,int forca)
{
    return tempo_fora(uvria_CBall_s_iLobProjectionLength,origem,rot,forca);
}

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x58-0x10];
    uvria_TPoint destino;
    uint8_t desconhecido_60[0x78-0x60];
    uvria_TPoint pos_futura;
    uint8_t desconhecido_80[0x174-0x80 + UVRIA_PONTEIROS(1)];
} uvria_CPlayer_GM_2;
UVRIA_LAYOUT32(uvria_CPlayer_GM_2,pos_futura,0x78);
UVRIA_TAMANHO32(uvria_CPlayer_GM_2,0x174);

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer_GM_2 *escalacao[2][11];
} uvria_TGame_GM_2;
UVRIA_LAYOUT32(uvria_TGame_GM_2,escalacao,0x14);
typedef struct { uvria_TPoint posicao; } uvria_CBall_GM_2;
UVRIA_JOGO(tGame) extern uvria_TGame_GM_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_GM_2 uvria_cBall;
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot,int distancia);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN7CPlayer10IsStandingEv) extern bool uvria_CPlayer_IsStanding(uvria_CPlayer_GM_2 *este);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *este,int tamanho);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_GM_2 *este,uvria_TPoint ponto);


UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *c,uvria_TPoint *intersecao,int *fracao);

/* _Z29GM_GetPlayerFutureNearestLineiP7CPlayer6TPointS1_PiS2_ @0030fcf0
 * O mutante que troca o valor na raiz negativa também não é exercitável nas posições válidas. Raiz negativa apenas com transbordamento dos quadrados, fora da área de jogo. Prova complementar com escalacao=&este: 286 casos válidos, 98% pelo mesmo fallback; inclui situações de excluir o próprio jogador.
*/
int uvria_GM_GetPlayerFutureNearestLine(int time,uvria_CPlayer_GM_2 *este,uvria_TPoint inicio,uvria_TPoint fim,int *distancia,int *fracao)
{
    int melhor=-1,menor=INT32_MAX,fracao_melhor=0;
    for (int t=0;t<2;++t) {
        if (time!=-1 && time!=t) continue;
        for (int i=0;i<11;++i) {
            uvria_CPlayer_GM_2 *j=uvria_tGame.escalacao[t][i];
            if (j==este) continue;
            uvria_TPoint p;
            int k;
            uvria_XMATH_LineIntersect(&inicio,&fim,&j->pos_futura,&p,&k);
            if (k<=0) { k=0;p=inicio; }
            else if (k>=1024) { k=1024;p=fim; }
            int dx=dif_gm(j->pos_futura.x,p.x)/1024,dy=dif_gm(j->pos_futura.y,p.y)/1024;
            int q=soma_gm(mult_gm(dx,dx),mult_gm(dy,dy));
            if (q<menor) { melhor=i;menor=q;fracao_melhor=k; }
        }
    }
    if (distancia) {
        double d=sqrt((double)(float)menor);
        *distancia=mult_gm(d==d?(int)d:0,1024);
    }
    if (fracao) *fracao=fracao_melhor;
    return melhor;
}

typedef struct {
    uvria_TPoint3D posicao;
    uint8_t desconhecido_c[0x28-0xc];
} uvria_RegBola_GM_2;
typedef struct {
    uint8_t desconhecido_0[0xec];
    int32_t indice;
    uvria_RegBola_GM_2 registros[320];
} uvria_CBallProj_GM_2;
UVRIA_LAYOUT32(uvria_CBallProj_GM_2,registros,0xf0);
UVRIA_TAMANHO32(uvria_CBallProj_GM_2,0x32f0);
UVRIA_JOGO(cBallProj) extern uvria_CBallProj_GM_2 uvria_cBallProj;
UVRIA_JOGO(GM_iInterceptLookUp) extern int16_t uvria_GM_iInterceptLookUp[129][17];
UVRIA_JOGO(_ZN7CPlayer18GetAverageRunSpeedEv) extern int uvria_CPlayer_GetAverageRunSpeed(uvria_CPlayer_GM_2 *este);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_GM_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer12GetActOKTimeEv) extern int uvria_CPlayer_GetActOKTime(uvria_CPlayer_GM_2 *este);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);

/* _Z21GM_CheckInterceptionXP7CPlayeri @0030b794
*/
bool uvria_GM_CheckInterceptionX(uvria_CPlayer_GM_2 *este,int tempo)
{
    int vel=uvria_CPlayer_GetAverageRunSpeed(este),espera=0;
    if (!uvria_PLY_ACT_OK(este)) espera=uvria_CPlayer_GetActOKTime(este);
    uvria_TPoint origem=este->pos_futura;
    uvria_TPoint3D p=uvria_cBallProj.registros[(uvria_cBallProj.indice+tempo)%320].posicao;
    uvria_TPoint bola={p.x,p.y};
    uvria_XMATH_ArcTan(dif_gm(origem.y,bola.y),dif_gm(bola.x,origem.x));
    int d=dif_gm(uvria_XMATH_Distance(&origem,&bola),0x4000);
    int linha=d/0x4000,resto=d%0x4000,coluna=dif_gm(vel,0xc74)/33;
    if (d>=0x1fc000) { linha=127;resto=0; }
    int estimado=(uvria_GM_iInterceptLookUp[linha][coluna]*(0x4000-resto)+uvria_GM_iInterceptLookUp[linha+1][coluna]*resto)/0x4000;
    return estimado<=dif_gm(tempo,espera);
}

typedef struct { uint8_t desconhecido_0[0x30]; } uvria_TEnvConfig_GM_2;
typedef struct { uint8_t desconhecido_0[0x110]; uvria_TEnvConfig_GM_2 ambiente; } uvria_CTeam_GM_2;
UVRIA_LAYOUT32(uvria_CTeam_GM_2,ambiente,0x110);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int tipo,int a,bool b,int subtipo,int lado1,int lado2,bool c);
UVRIA_JOGO(_ZN10CGameSetup8GetTeamsERiS0_) extern void uvria_CGameSetup_GetTeams(int *a,int *b);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int a,int b,uvria_CTeamManagement *ta,uvria_CTeamManagement *tb,bool c,bool d,int e);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam_GM_2 *uvria_CDataBase_GetTeamByID(int time);
UVRIA_JOGO(_ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri) extern void uvria_CMatchSetup_SetMatchEnvironment(const uvria_TMatchDateTime *data,const uvria_TEnvConfig_GM_2 *ambiente,int clima,int estadio);
UVRIA_JOGO(_ZN11CMatchSetup7SetBallE5EBall) extern void uvria_CMatchSetup_SetBall(int bola);
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int uvria_CGameSetup_GetPlayerSide(int jogador);
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int lado,uvria_TControlSettings *controle);
UVRIA_JOGO(_ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchInitMatchCallBack(void (*fn)(void));
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*fn)(void));
UVRIA_JOGO(_Z15GL_ShootoutInitv) extern void uvria_GL_ShootoutInit(void);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);

static uvria_TControlSettings controles_penaltis(void)
{
    uvria_CProfileGameSettings *p=&uvria_MP_cMyProfile.opcoes;
    uvria_TControlSettings c={0};
    c.opcoes[0]=p->desconhecido_70;
    c.opcoes[1]=p->desconhecido_71;
    c.opcoes[2]=p->desconhecido_72;
    c.opcoes[3]=p->desconhecido_73;
    c.desconhecido_8=p->desconhecido_74;
    c.controle=-1;
    return c;
}

/* _Z23GM_SetupPenaltyShootoutv @0033c6cc
*/
void uvria_GM_SetupPenaltyShootout(void)
{
    uvria_CMatchSetup_MatchReset();
    uvria_CMatchSetup_SetMatchProperties(10,0,false,0,-1,-1,false);
    int a,b;
    uvria_CGameSetup_GetTeams(&a,&b);
    uvria_CMatchSetup_SetMatchTeams(a,b,NULL,NULL,true,false,0);
    uvria_TMatchDateTime data=uvria_MP_cMyProfile.opcoes.quando;
    int clima=uvria_MP_cMyProfile.opcoes.desconhecido_48;
    uvria_CTeam_GM_2 *time=uvria_CDataBase_GetTeamByID(uvria_CMatchSetup_ms_tInfo.times[0]);
    uvria_CMatchSetup_SetMatchEnvironment(&data,&time->ambiente,clima,-1);
    uvria_CMatchSetup_SetBall(-1);
    uvria_CMatchSetup_ms_tInfo.desconhecido_1090=-1;
    uvria_TControlSettings c=controles_penaltis();
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(uvria_CGameSetup_GetPlayerSide(0),&c);
    uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_GL_ShootoutInit);
    uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
}

UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(FE_iFlowDir) extern int32_t uvria_FE_iFlowDir;
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int jogador,int lado);
UVRIA_JOGO(_ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb) extern void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(uvria_CProfileGameSettings *este,bool b);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool b);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_Z9FE_SwitchibPvS_) extern void uvria_FE_Switch(int tela,bool b,void *a,void *c);

/* _Z17GM_ShootoutFEFlowv @0033c808
*/
void uvria_GM_ShootoutFEFlow(void)
{
    if (uvria_FE_iFlowStep<0) { uvria_FE_BackToScreen(true,false,true); return; }
    if (!uvria_FE_iFlowStep) { uvria_FE_Switch(6,true,NULL,NULL); return; }
    if (uvria_FE_iFlowStep!=1) return;
    uvria_GM_SetupPenaltyShootout();
    uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
    int a,b;
    uvria_CGameSetup_GetTeams(&a,&b);
    if (uvria_FE_iFlowDir==-1) { uvria_FE_FlowBack(); return; }
    uvria_TControlSettings c=controles_penaltis();
    uvria_CGameSetup_SetPlayerSide(0,0);
    for (int i=1;i<4;++i) uvria_CGameSetup_SetPlayerSide(i,2);
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(uvria_CGameSetup_GetPlayerSide(0),&c);
    uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.opcoes,true);
    uvria_Context_SwitchTo(1,true);
    uvria_FE_ResetFlow();
}
