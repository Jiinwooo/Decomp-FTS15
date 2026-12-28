/* Ações com bola: força, direção e efeito dos chutes. */
#include "uvria_ACT_3.h"
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int32_t alcance;uint8_t d28[0x74-0x28];uvria_TPoint3D futura;} uvria_BolaAcao_3;
UVRIA_JOGO(cBall) extern uvria_BolaAcao_3 uvria_cBall;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int a,int b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int de,int ate,int minimo,int maximo);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_JogadorAcao_3 *este,int atributo,int de,int ate,int minimo,int maximo,int valor);
UVRIA_JOGO(_ZN5CBall9ApplySpinEP8TPoint3DS1_ii) extern void uvria_CBall_ApplySpin(uvria_BolaAcao_3 *bola,uvria_TPoint3D *giro,const uvria_TPoint3D *chute,int modulo,int altura);
static float uvria_rad_chute_3(int rot)
{return (float)(int32_t)(2u*rot)*3.14159274f*0.00006103515625f;}
static void uvria_componente_chute_3(uvria_JogadorAcao_3 *j,const uvria_TPoint3D *bola,int elev,int forca,int rot)
{
    int s=(int)((double)sinf(uvria_rad_chute_3(elev))*16384.0);
    j->chute.z=(int32_t)((uint32_t)s*forca)/16384;
    j->chute.z=(int32_t)((uint32_t)j->chute.z-bola->z/16);
    int q=(int32_t)((uint32_t)forca*forca-(uint32_t)j->chute.z*j->chute.z);
    int plano=(int)sqrt((double)(float)q);float ang=uvria_rad_chute_3(rot);
    int sn=(int)((double)sinf(ang)*16384.0)/16;j->chute.x=(int32_t)((uint32_t)sn*plano)/1024;
    int cs=(int)((double)cosf(ang)*16384.0)/16;j->chute.y=(int32_t)((0u-cs)*plano)/1024;
}
/* _Z17ACT_FreeKickSetupP11TControllerP8TPoint3D @00299c08
*/
void uvria_ACT_FreeKickSetup(uvria_ControleAcao_3 *controle,const uvria_TPoint3D *bola)
{
    uvria_JogadorAcao_3 *j=controle->jogador;
    int forca=uvria_XMATH_InterpolateClamp(controle->forca,0,30,16020,21627);
    int rot=controle->rot_chute;if(rot==-1)rot=j->rot;
    int attr=uvria_CPlayer_AttributeInterpolate_Internal(j,10,0,100,-1,-1,-1);
    int qualidade=uvria_XMATH_Clamp((int32_t)((uint32_t)attr+uvria_XSYS_Random(61)-30),0,100);
    int elev=uvria_XMATH_InterpolateClamp(qualidade,0,100,1001,500);
    uvria_componente_chute_3(j,bola,elev,forca,rot);j->receptor=255;
    int erro=uvria_CPlayer_AttributeInterpolate_Internal(j,7,bola->z/16,0,-1,-1,-1);
    int z=uvria_XSYS_Random(erro);j->chute.z=(int32_t)((uint32_t)j->chute.z+z);
    int x=uvria_XSYS_Random(erro);j->chute.x=(int32_t)((uint32_t)j->chute.x+x-erro/2);
    int y=uvria_XSYS_Random(erro);j->chute.y=(int32_t)((uint32_t)j->chute.y+y-erro/2);
    int efeito=uvria_XMATH_InterpolateClamp(qualidade,0,100,500,-3000);
    efeito=uvria_XMATH_InterpolateClamp(controle->forca,6,30,2048,efeito);
    efeito=(int32_t)((uint32_t)efeito+uvria_XSYS_Random(256)-128);
    uvria_CBall_ApplySpin(&uvria_cBall,&j->giro,&j->chute,efeito,0);
}

UVRIA_JOGO(tGame) extern uvria_PartidaAcao_3 uvria_tGame;
UVRIA_JOGO(_Z27ACT_PressureDribblerProcessP7CPlayerii) extern void uvria_ACT_PressureDribblerProcess(uvria_JogadorAcao_3 *j,int time,int numero);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimAcao_3 *uvria_CPlayer_GetAnimData(uvria_JogadorAcao_3 *j);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_JogadorAcao_3 *j,uvria_TPoint3D p);
UVRIA_JOGO(_Z23GM_PointIsBetweenPoints6TPointS_S_i) extern bool uvria_GM_PointIsBetweenPoints(uvria_TPoint a,uvria_TPoint b,uvria_TPoint c,int abertura);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot,int dist);
UVRIA_JOGO(_Z24ACT_TackleSetPlayerStateP7CPlayeriii7EACTIONP12TActionSetup) extern bool uvria_ACT_TackleSetPlayerState(uvria_JogadorAcao_3 *j,int estado,int a,int ritmo,int acao,uvria_TActionSetup *preparo);
UVRIA_JOGO(_Z16STAT_TackleStartiih) extern void uvria_STAT_TackleStart(int time,int numero,uint8_t carrinho);
UVRIA_JOGO(_Z18COMM_SetTackleInfoiii) extern void uvria_COMM_SetTackleInfo(int quadro,int time,int numero);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_ControleAcao_3 *controle,bool total);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_ZN7CPlayer4TripEii) extern int uvria_CPlayer_Trip(uvria_JogadorAcao_3 *j,int tipo,int rot);
static int uvria_dif_rot_acao_3(unsigned base,int rot){int d=(int)((base-rot+8192)&16383)-8192;return d<0?-d:d;}
static uvria_TPoint uvria_xy_acao_3(uvria_TPoint3D p){return (uvria_TPoint){p.x,p.y};}
static int uvria_dif_acao_3(int a,int b){return (int32_t)((uint32_t)a-b);}
static int uvria_vel_disputa_3(int adversario,int jogador)
{return (int32_t)((uint32_t)adversario-jogador+(int32_t)((uint32_t)adversario+jogador)/2);}
/* _Z34ACT_PressureConservativeTackleInitiP11TControllerP7CPlayerS2_ @0029b384
 * Prova na fronteira de 36 unidades rejeitou /1025 no X no caso 116;
 * no Y, com X=0 e diferença Y=36864, 292 casos iguais e mutante reprovado no caso 25.
*/
int uvria_ACT_PressureConservativeTackleInit(int time,uvria_ControleAcao_3 *controle,uvria_JogadorAcao_3 *j,uvria_JogadorAcao_3 *outro)
{
    int anterior=0;
    if(controle->pressao && uvria_cBall.posicao.z<32768 && outro->posse) {
        uvria_ACT_PressureDribblerProcess(j,time,controle->numero);anterior=1;
    }
    if(!outro->posse && (uvria_tGame.lado==time || (uint32_t)uvria_cBall.alcance-0x14dc>0x3426))return anterior;
    if(uvria_tGame.tempo_toque<10 || outro->tempo_bola>65536)return 0;
    if(j->tempo_bola>=131072)return anterior;
    const uvria_AnimAcao_3 *anim=uvria_CPlayer_GetAnimData(j);
    unsigned base=(unsigned)j->rot+anim->rot_corrida;
    int agora=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.posicao);
    int depois=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.futura);
    if(uvria_dif_rot_acao_3(base,agora)>3184 && uvria_dif_rot_acao_3(base,depois)>3184)return anterior;
    if(uvria_GM_PointIsBetweenPoints(uvria_xy_acao_3(outro->posicao),uvria_xy_acao_3(j->posicao),uvria_xy_acao_3(uvria_cBall.posicao),6144) && !controle->pressao)return anterior;
    /* O original calcula a projeção após o fim da estrutura, sem usar o resultado. */
    (void)uvria_XMATH_Project(j->rot,0x28000);
    uvria_TActionSetup preparo;
    if(uvria_ACT_TackleSetPlayerState(j,10,0,2,8,&preparo)==1){
        uvria_STAT_TackleStart(time,j->numero,0);uvria_COMM_SetTackleInfo(uvria_tGame.quadro,time,j->numero);uvria_GC_ControllerZero(controle,false);return 2;
    }
    int dx=uvria_dif_acao_3(outro->posicao.x,j->posicao.x)/1024,dy=uvria_dif_acao_3(outro->posicao.y,j->posicao.y)/1024;
    if((int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy)<1296){
        int x=uvria_vel_disputa_3(outro->velocidade.x,j->velocidade.x),y=uvria_vel_disputa_3(outro->velocidade.y,j->velocidade.y);
        uvria_CPlayer_Trip(j,0,uvria_XMATH_ArcTan((int32_t)(0u-y),x));
    }
    return anterior;
}

#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int peso);
static int uvria_volta_acao_3(int a,int b){return (int)(((uint32_t)a-b+8192)&16383);}
static int uvria_escolhe_mira_3(int mira,int margem,int goleiro,int poste_a,int poste_b)
{
    int ga=uvria_volta_acao_3(goleiro,poste_a),gb=uvria_volta_acao_3(goleiro,poste_b);
    int longe=uvria_dif_rot_acao_3(goleiro,poste_a)>uvria_dif_rot_acao_3(goleiro,poste_b)?poste_a:poste_b;
    int alvo=uvria_GM_BlendAngle(longe,mira,64);
    if(uvria_dif_rot_acao_3(alvo,mira)<(int32_t)(5u*margem)/4)return alvo;
    int ma=uvria_volta_acao_3(mira,poste_a),mb=uvria_volta_acao_3(mira,poste_b);
    bool dentro=ma>8192 && mb<8192;
    if(ga>=8192 && gb<=8192){
        bool esquerda=(uvria_volta_acao_3(mira,goleiro)&8192)!=0;
        return uvria_GM_BlendAngle(esquerda?poste_b:poste_a,dentro?mira:goleiro,128);
    }
    int meio=(poste_a+(uvria_volta_acao_3(poste_b,poste_a)-8192)/2)&16383;
    if(dentro)return uvria_GM_BlendAngle(mira,meio,192);
    if(ma<8192)return uvria_GM_BlendAngle(poste_a,meio,192);
    if(mb<=8192)return mira;
    return uvria_GM_BlendAngle(poste_b,meio,192);
}
/* _Z19ACT_ShotApplyAssistP11TControllerP8TPoint3DPiS3_ @0029939c
*/
void uvria_ACT_ShotApplyAssist(uvria_ControleAcao_3 *controle,const uvria_TPoint3D *bola,int *forca,int *mira)
{
    unsigned time=controle->time;int rot=*mira,pot=*forca;
    if((((unsigned)rot+time*8192+4096)&16383)>8192){
        uvria_JogadorAcao_3 *g=uvria_tGame.elenco[1-time][0];
        int margem=uvria_CPlayer_AttributeInterpolate_Internal(controle->jogador,7,-60,80,-1,-1,-1);
        if(margem<1)return;
        int gol_y=time?-0x1b8000:0x1b8000,largura=time?-0x1e000:0x1e000;
        int direcao=uvria_XMATH_ArcTan(uvria_dif_acao_3(bola->y,g->posicao.y),uvria_dif_acao_3(g->posicao.x,bola->x));
        int poste_a=uvria_XMATH_ArcTan(uvria_dif_acao_3(bola->y,gol_y),uvria_dif_acao_3(largura,bola->x));
        int poste_b=uvria_XMATH_ArcTan(uvria_dif_acao_3(bola->y,gol_y),uvria_dif_acao_3(-largura,bola->x));
        int alvo=uvria_escolhe_mira_3(rot,margem,direcao,poste_a,poste_b);int desvio=uvria_volta_acao_3(alvo,rot)-8192;
        int ajuste=desvio>0?margem:-margem;
        if(uvria_dif_rot_acao_3(alvo,rot)>margem)rot=(uint32_t)rot+ajuste+uvria_dif_acao_3(desvio,ajuste)/2;
        else rot=alvo;
        if(time==uvria_tGame.lado_local && !uvria_MP_cMyProfile.desconhecido_8a8c[0] && uvria_CMatchSetup_ms_tInfo.modo!=7 && !uvria_tGame.grupos[time].modo_controle){rot=alvo;pot=18823;}
    }
    *mira=rot;*forca=pot;
}

UVRIA_JOGO(_Z18ACT_ProcessKickRotP7CPlayerP8TPoint3DPi) extern bool uvria_ACT_ProcessKickRot(uvria_JogadorAcao_3 *j,const uvria_TPoint3D *p,int *rot);
static bool uvria_mira_no_gol_3(const uvria_TPoint3D *bola,unsigned time,int rot)
{
    int y=uvria_dif_acao_3(bola->y,time?-0x1b8000:0x1b8000);
    int e=uvria_XMATH_ArcTan(y,uvria_dif_acao_3(-0x60000,bola->x));
    int d=uvria_XMATH_ArcTan(y,uvria_dif_acao_3(0x60000,bola->x));
    return (uvria_volta_acao_3(rot,e)-8192)*(uvria_volta_acao_3(rot,d)-8192)<0;
}
/* _Z13ACT_KickSetupP11TControllerP8TPoint3Db @00299720
*/
void uvria_ACT_KickSetup(uvria_ControleAcao_3 *controle,const uvria_TPoint3D *bola,bool assistido)
{
    uvria_JogadorAcao_3 *j=controle->jogador;unsigned time=controle->time;
    int forca=uvria_XMATH_InterpolateClamp(controle->forca,0,30,16020,21627),rot=controle->rot_chute;
    if(rot==-1)rot=j->rot;
    if(uvria_tGame.distancia_gol[1-time]<0x118000 && uvria_mira_no_gol_3(bola,time,rot)){
        if(assistido)uvria_ACT_ShotApplyAssist(controle,bola,&forca,&rot);
    }else if(controle->gira_chute)uvria_ACT_ProcessKickRot(j,bola,&rot);
    int dist=(int)sqrt((double)(float)j->espaco[((j->rot+512)&16383)>>10]);
    int espaco=uvria_XMATH_InterpolateClamp((uint32_t)dist<<10,0x8000,0x30000,0,100);
    int tempo=uvria_XMATH_InterpolateClamp(uvria_tGame.pressao_time[j->time],0,240,0,100);
    int atributo=uvria_CPlayer_AttributeInterpolate_Internal(j,7,0,100,-1,-1,-1);
    int subtotal=(int32_t)((uint32_t)tempo+2u*espaco+3u*atributo)/6;
    int qualidade=uvria_XMATH_Clamp((uint32_t)subtotal+uvria_XSYS_Random(51)-25,0,100);
    int limite=uvria_XMATH_InterpolateClamp(qualidade,0,100,1001,500);
    int erro=(int32_t)(100u-qualidade),altura=uvria_XMATH_InterpolateClamp(controle->forca,0,30,273,limite);
    int aleatorio=uvria_XSYS_Random((int32_t)(128u*erro)/100);
    int elev=(uint32_t)altura+((int32_t)(8192u*aleatorio-65536)>>10);
    uvria_componente_chute_3(j,bola,elev>1001?1001:elev,forca,rot);j->receptor=255;
    int faixa=4u*erro,z=uvria_XSYS_Random(faixa);j->chute.z=(uint32_t)j->chute.z+z;
    int x=uvria_XSYS_Random(faixa);j->chute.x=(uint32_t)j->chute.x+x-2u*erro;
    int y=uvria_XSYS_Random(faixa);j->chute.y=(uint32_t)j->chute.y+y-2u*erro;
    int giro=uvria_XMATH_InterpolateClamp(qualidade,0,100,500,-3000);
    giro=uvria_XMATH_InterpolateClamp(controle->forca,6,30,500,giro);
    giro=(uint32_t)giro+uvria_XSYS_Random(256)-128;
    uvria_CBall_ApplySpin(&uvria_cBall,&j->giro,&j->chute,giro,0);
}

UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z29GM_GetPlayerFutureNearestLineiP7CPlayer6TPointS1_PiS2_) extern void uvria_GM_GetPlayerFutureNearestLine(int time,uvria_JogadorAcao_3 *j,uvria_TPoint a,uvria_TPoint b,int *distancia,int *outro);
