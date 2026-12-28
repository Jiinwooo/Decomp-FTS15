/* Câmera que acompanha um jogador específico. */
#include "uvria_CAM_3.h"
UVRIA_JOGO(tGame) extern uvria_JogoCamera_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z17XMATH_ClipVectorXP6TPointS0_i) extern void uvria_XMATH_ClipVectorX(const uvria_TPoint *inicio,uvria_TPoint *fim,int limite);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio,uvria_TPoint *fim,int limite);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p,int tamanho);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *p,int tamanho);
static void uvria_limita_camera_3(const uvria_TPoint *inicio,uvria_TPoint *fim,int x,int y)
{
    if(fim->x< -x)uvria_XMATH_ClipVectorX(inicio,fim,-x);
    if(fim->x>x)uvria_XMATH_ClipVectorX(inicio,fim,x);
    if(fim->y< -y)uvria_XMATH_ClipVectorY(inicio,fim,-y);
    if(fim->y>y)uvria_XMATH_ClipVectorY(inicio,fim,y);
}
static int uvria_distancia_camera_3(uvria_TPoint a,uvria_TPoint b)
{
    int x=(int32_t)((uint32_t)a.x-b.x)/256,y=(int32_t)((uint32_t)a.y-b.y)/256;
    return (int)sqrt((double)(float)(int32_t)((uint32_t)x*x+(uint32_t)y*y));
}
/* _Z27CAM_FixedPersonControlSetupiR8TPoint3DS0_RiP7TCamera @002badf8
*/
void uvria_CAM_FixedPersonControlSetup(int controle,uvria_PontoCamera_3 *pos,uvria_PontoCamera_3 *alvo,int *zoom,uvria_Camera_3 *cam)
{
    (void)cam;uvria_PessoaCamera_3 *j=uvria_tGame.controles[controle].pessoa;*zoom=4096;
    uvria_TPoint p={uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    uvria_limita_camera_3(&j->pos.xy,&p,0x128000,0x1b8000);
    int d=uvria_distancia_camera_3(p,j->pos.xy);
    if((int32_t)((uint32_t)d<<8)>>8 < 0x1900){
        alvo->xy.x=(int32_t)((uint32_t)j->pos.xy.x+p.x)/2;
        alvo->xy.y=(int32_t)((uint32_t)j->pos.xy.y+p.y)/2;
    }else{
        uvria_TPoint v={(uint32_t)p.x-j->pos.xy.x,(uint32_t)p.y-j->pos.xy.y};
        uvria_XMATH_Normalize(&v,0xc8000);
        alvo->xy.x=(uint32_t)j->pos.xy.x+v.x;alvo->xy.y=(uint32_t)j->pos.xy.y+v.y;
    }
    alvo->z=0;int r=(int32_t)((uint32_t)d*272);if(r<0xa0000)r=0xa0000;else if(r>0x1a9000)r=0x1a9000;
    uvria_TPoint gol=uvria_G_vGoalPos[1-j->time];
    uvria_TPoint3D v={(uint32_t)alvo->xy.x-gol.x,(uint32_t)alvo->xy.y-gol.y,0};
    uvria_XMATH_Normalize3D(&v,r);
    pos->xy.x=(uint32_t)alvo->xy.x+v.x;pos->xy.y=(uint32_t)alvo->xy.y+v.y;pos->z=r/3;
    uvria_limita_camera_3(&alvo->xy,&pos->xy,0x178000,0x230000);
}

typedef struct {uint8_t prefixo[0x8c10 + UVRIA_PONTEIROS(6)];int camera,zoom;} uvria_PerfilCamera_3;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN7CReplay13s_eReplayViewE) extern int uvria_CReplay_s_eReplayView;
UVRIA_JOGO(g_bDebugCam) extern bool uvria_g_bDebugCam;
UVRIA_JOGO(_Z17NISTEST_CamActivev) extern bool uvria_NISTEST_CamActive(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z31TRAINING_StateInPenaltyTrainingv) extern bool uvria_TRAINING_StateInPenaltyTraining(void);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilCamera_3 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN13CXNetworkGame14ms_iCameraTypeE) extern int16_t uvria_CXNetworkGame_ms_iCameraType[2];
static int uvria_camera_replay_3(void)
{
    switch(uvria_CReplay_s_eReplayView){
    case 1:return 18;case 2:return 19;case 3:return 23;case 4:return 20;case 5:return 21;case 6:return 22;
    case 7:return uvria_g_bDebugCam?15:16;case 8:return 24;case 9:return 25;default:return 17;
    }
}
static int uvria_camera_penalti_3(int controle)
{
    if(uvria_tGame.fase==1 && (uvria_tGame.cameras[controle].modo&~1)!=8)return 8;
    if(!uvria_tGame.penalti){
        int lado=uvria_cBall.posicao.y<0?-1:1;
        if(lado!=(int32_t)(1u-2u*uvria_tGame.time_batedor))return 8;
        int vy=uvria_cBall.velocidade.y;if(vy && (vy<0?-1:1)!=lado)return 8;
    }
    return uvria_tGame.time_batedor==uvria_tGame.time_local?8:9;
}
/* _Z11CAM_GetModei @002ba048
*/
int uvria_CAM_GetMode(int controle)
{
    if(uvria_CReplay_Playing())return uvria_camera_replay_3();
    if(uvria_NISTEST_CamActive())return 14;if(uvria_NIS_Active(false))return 13;
    if(uvria_tGame.disputa_penaltis)return uvria_camera_penalti_3(controle);
    if(uvria_tGame.penalti || (uvria_CMatchSetup_ms_tInfo.modo==7 && uvria_TRAINING_StateInPenaltyTraining()))return 8;
    uvria_ControleCamera_3 *c=&uvria_tGame.controles[controle];
    if(uvria_tGame.fase==4 && uvria_tGame.etapa==1 && !uvria_CReplay_Playing() && uvria_tGame.time_batedor==uvria_tGame.time_local && uvria_tGame.batedor==c->jogador)return 6;
    int fase=uvria_tGame.fase,etapa=uvria_tGame.etapa;
    if((fase==7 || fase==8) && etapa==1 && uvria_tGame.time_batedor==uvria_tGame.time_local && uvria_tGame.batedor==c->jogador)return fase==7?10:12;
    if(fase==2 && etapa!=2 && !uvria_CReplay_Playing() && uvria_tGame.time_batedor==uvria_tGame.time_local && uvria_tGame.etapa && c->fixo==-1)return 11;
    if(c->fixo!=-1)return 4;
    int perfil=uvria_MP_cMyProfile.camera;
    return perfil!=3 && uvria_XNET_bAreLinked?uvria_CXNetworkGame_ms_iCameraType[controle]:perfil;
}

UVRIA_JOGO(_ZN7CReplay13s_vReplayViewE) extern uvria_TPoint uvria_CReplay_s_vReplayView;
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *v);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int minimo,int maximo);
static void uvria_ajusta_vista_3(uvria_Camera_3 *c,int fase,bool imediato)
{
    if(fase==6 || fase==15){c->ajuste=0;return;}
    if(!uvria_tGame.time_batedor){
        if(imediato)c->ajuste=0x28000;else if(c->ajuste<0x28000)c->ajuste=(uint32_t)c->ajuste+1024;
    }else{
        if(imediato)c->ajuste=-0x28000;else if(c->ajuste> -0x28000)c->ajuste=(uint32_t)c->ajuste-1024;
    }
}
static int uvria_limita_passo_3(int d){return d< -6?-6:d>6?6:d;}
static void uvria_vista_padrao_3(int cont,uvria_TPoint *p)
{
    int fase=uvria_tGame.fase;uvria_Camera_3 *c=&uvria_tGame.cameras[cont];
    if(uvria_CMatchSetup_ms_tInfo.modo!=7 && fase==1 && uvria_tGame.etapa==2 && uvria_tGame.tempo>90){
        *p=uvria_tGame.jogadores[uvria_tGame.time_autor^uvria_tGame.contra][uvria_tGame.autor]->pos.xy;return;
    }
    if(fase==9 || (fase==10 && uvria_tGame.placar[0]!=uvria_tGame.placar[1] && uvria_tGame.tempo>30))return;
    if(fase==8 && uvria_tGame.etapa==1)*p=uvria_tGame.jogadores[uvria_tGame.time_batedor][uvria_tGame.batedor]->pos.xy;
    else *p=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    if(c->modo==3){
        int lado=uvria_tGame.controles[cont].lado;
        uvria_TPoint gol=uvria_G_vGoalPos[lado];
        uvria_TPoint d={(uint32_t)gol.x-p->x,(uint32_t)gol.y-p->y};
        int cap=(int32_t)((uint32_t)(lado*2048-1024)*c->ajuste+0xa000000);
        cap=(int32_t)((uint32_t)(cap/0x50000)*0x50000)>>10;
        int norma=uvria_XMATH_Mag(&d);
        uvria_XMATH_Normalize(&d,cap<norma?cap:norma);
        p->x=(uint32_t)p->x+d.x;p->y=(uint32_t)p->y+d.y;
    }else{
        p->y=(uint32_t)p->y+c->ajuste;p->y=uvria_XMATH_Clamp(p->y,-0x190000,0x190000);
    }
}
/* _Z16CAM_SetViewPointbi @002ba6a0
*/
void uvria_CAM_SetViewPoint(bool imediato,int cont)
{
    uvria_TPoint *p=&uvria_tGame.vistas[cont],antes=*p;
    uvria_ajusta_vista_3(&uvria_tGame.cameras[cont],uvria_tGame.fase,imediato);
    if(uvria_tGame.orientando && uvria_tGame.controles[cont].jogador==uvria_tGame.batedor){
        float a=(float)(int32_t)((uint32_t)uvria_tGame.angulo*2)*3.14159274f*0.00006103515625f;
        int sn=(int)((double)sinf(a)*16384.0)/16,cs=(int)((double)cosf(a)*16384.0)/16;
        p->x=(uint32_t)uvria_cBall.posicao.x+sn*160;p->y=(uint32_t)uvria_cBall.posicao.y-cs*160;
    }else uvria_vista_padrao_3(cont,p);
    uvria_CReplay_s_vReplayView=*p;
    if(uvria_tGame.orientando && !imediato && uvria_tGame.controles[cont].jogador==uvria_tGame.batedor){
        p->x=(uint32_t)antes.x+uvria_limita_passo_3((uint32_t)p->x-antes.x);
        p->y=(uint32_t)antes.y+uvria_limita_passo_3((uint32_t)p->y-antes.y);
    }
}

typedef struct {uint8_t d0[0x22],tela_larga;} uvria_Especificacao_3;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXUTIL_eAspectRatio) extern int uvria_GFXUTIL_eAspectRatio;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int minimo,int maximo);
static int uvria_faixa_camera_3(int zoom,int a,int b){return uvria_XMATH_InterpolateClamp(zoom,0,10,a,b);}
static int uvria_escala_camera_3(int d,int mult){return (int32_t)((uint32_t)(d/1024)*mult)/16;}
static void uvria_desloca_camera_3(const uvria_TPoint3D *alvo,uvria_TPoint3D *pos,uvria_TPoint3D v,int d)
{
    uvria_XMATH_Normalize3D(&v,d);
    pos->x=(uint32_t)alvo->x-v.x;pos->y=(uint32_t)alvo->y-v.y;pos->z=(uint32_t)alvo->z-v.z;
}
static void uvria_camera_lateral_3(int zoom,int d,uvria_TPoint3D *alvo,uvria_TPoint3D *pos)
{
    int aspecto=uvria_GFXUTIL_eAspectRatio,a,b,alto;
    if(uvria_GFXSPEC_pSpecification->tela_larga){
        a=aspecto==1?-0x108000:aspecto==0?-0x100000:-0xf0000;
        b=aspecto==1?-0xc0000:aspecto==0?-0xb0000:-0x88000;alto=0xf8000;
    }else{
        a=aspecto==1?-0xf8000:aspecto==0?-0xd8000:-0xb8000;
        b=aspecto==1?-0xa0000:aspecto==0?-0x58000:-0x8000;alto=0xf0000;
    }
    int xmin=uvria_faixa_camera_3(zoom,a,b),xmax=uvria_faixa_camera_3(zoom,alto,0xa8000);
    int ymin=uvria_faixa_camera_3(zoom,-0x188000,-0x158000),ymax=uvria_faixa_camera_3(zoom,0x188000,0x158000);
    alvo->z=(uint32_t)alvo->z-d/12;
    alvo->x=uvria_XMATH_Clamp(alvo->x,xmin,xmax);alvo->y=uvria_XMATH_Clamp(alvo->y,ymin,ymax);
    uvria_desloca_camera_3(alvo,pos,(uvria_TPoint3D){-0x50000,0,-0x28000},d);
}
static void uvria_camera_fundo_3(int zoom,int d,uvria_TPoint3D *alvo,uvria_TPoint3D *pos)
{
    int div=uvria_faixa_camera_3(uvria_MP_cMyProfile.zoom,48,12);
    alvo->z=(uint32_t)alvo->z-(d/div);
    bool larga=uvria_GFXUTIL_eAspectRatio==1;
    int ymax=uvria_faixa_camera_3(zoom, larga?0x1a0000:0x190000, larga?0x160000:0x130000);
    int ymin=uvria_faixa_camera_3(zoom,-0x188000,-0x140000),lim=uvria_faixa_camera_3(zoom,0xf0000,0xc8000);
    alvo->y=uvria_XMATH_Clamp(alvo->y,ymin,ymax);alvo->x=uvria_XMATH_Clamp(alvo->x,0u-(uint32_t)lim,lim);
    pos->x=alvo->x;pos->z=uvria_escala_camera_3(d,0x1e2b);pos->y=(uint32_t)alvo->y-uvria_escala_camera_3(d,0x3871);
}
/* A cópia para a pilha no modo 3 não pode coincidir com G_vGoalPos: o bloco que salta a cópia por igualdade de endereços (0x2bc8e8) não pode ser tomado. A cópia corrigida ali não participa do cálculo final. */
/* _Z19CAM_SetupGameCameraiiiR8TPoint3DS0_S0_Ri @002bc684
*/
void uvria_CAM_SetupGameCamera(int controle,int modo,int zoom,uvria_TPoint3D *alvo,uvria_TPoint3D *pos,uvria_TPoint3D *vertical,int *abertura)
{
    int d=(uint32_t)0xd0000+((uint32_t)((int32_t)((uint32_t)zoom*5)/2)<<15);
    switch(modo){
    case 0: uvria_camera_lateral_3(zoom,d,alvo,pos);break;
    case 1: uvria_camera_fundo_3(zoom,d,alvo,pos);break;
    case 2:
        alvo->x=uvria_XMATH_Clamp(alvo->x,-0xb0000,0xc8000);
        alvo->y=uvria_XMATH_Clamp(alvo->y,-0x190000,0x190000);alvo->z=(uint32_t)alvo->z-d/12;
        *pos=(uvria_TPoint3D){0x268000,0,0xf0000};
        uvria_desloca_camera_3(alvo,pos,(uvria_TPoint3D){(uint32_t)alvo->x-0x268000,alvo->y,(uint32_t)alvo->z-0xf0000},d);
        break;
    case 3:{
        uvria_PessoaCamera_3 *j=uvria_tGame.controles[controle].pessoa;*abertura=0xe38;
        alvo->x=uvria_XMATH_Clamp(alvo->x,-0x100000,0x100000);alvo->y=uvria_XMATH_Clamp(alvo->y,-0x190000,0x190000);
        uvria_TPoint gol=uvria_G_vGoalPos[1-j->time];
        uvria_TPoint3D v={(uint32_t)alvo->x-gol.x,(uint32_t)alvo->y-gol.y,0};uvria_XMATH_Normalize3D(&v,0xa0000);
        *pos=(uvria_TPoint3D){(uint32_t)alvo->x+v.x,(uint32_t)alvo->y+v.y,0x40000};
        v=(uvria_TPoint3D){(uint32_t)alvo->x-pos->x,(uint32_t)alvo->y-pos->y,(uint32_t)alvo->z-0x40000};
        int nove=(int32_t)((uint32_t)d*9);uvria_desloca_camera_3(alvo,pos,v,(nove/8)*2/3);
        break;}
    default:pos->x=(uint32_t)alvo->x+uvria_escala_camera_3(d,0x377d);pos->z=uvria_escala_camera_3(d,0x1fe2);pos->y=alvo->y;break;
    }
    *vertical=(uvria_TPoint3D){0,0,4096};
}

UVRIA_JOGO(CAM_vDebugStartPos) extern uvria_TPoint3D uvria_CAM_vDebugStartPos;
UVRIA_JOGO(_ZN13CNISCamAction10ms_tCameraE) extern uvria_Camera_3 uvria_CNISCamAction_ms_tCamera;
UVRIA_JOGO(_Z14NISTEST_GetCamv) extern uvria_Camera_3 *uvria_NISTEST_GetCam(void);
UVRIA_JOGO(_Z18GFXFADE_IsFadingInv) extern bool uvria_GFXFADE_IsFadingIn(void);
UVRIA_JOGO(_Z19GFXFADE_GetFadeTickv) extern uint8_t uvria_GFXFADE_GetFadeTick(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_ReplayCamera_3 *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay10s_iPlayCurE) extern int uvria_CReplay_s_iPlayCur;
UVRIA_JOGO(_ZN10CHighlight15s_bInHighlightsE) extern bool uvria_CHighlight_s_bInHighlights;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z16XMATH_Distance3DPK8TPoint3DS1_) extern int uvria_XMATH_Distance3D(const uvria_TPoint3D *a,const uvria_TPoint3D *b);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x,float a,float b,float minimo,float maximo);
UVRIA_JOGO(_Z18XMATH_PointProject8TPoint3Dii) extern uvria_TPoint3D uvria_XMATH_PointProject_3D(uvria_TPoint3D origem,int angulo,int distancia);
UVRIA_JOGO(_Z15XMATH_Normalize8TPoint3Di) extern uvria_TPoint3D uvria_XMATH_Normalize_ponto3(uvria_TPoint3D p,int comprimento);
UVRIA_JOGO(_Z15CAM_FinishSetupP8TPoint3DS0_S0_i) extern void uvria_CAM_FinishSetup(uvria_TPoint3D *pos,uvria_TPoint3D *alvo,uvria_TPoint3D *vertical,int abertura);
typedef struct {uvria_TPoint3D pos,alvo,vertical;int abertura;bool suave;} uvria_PlanoCamera_3;
static uvria_TPoint3D uvria_dif_camera_3(uvria_TPoint3D a,uvria_TPoint3D b)
{return (uvria_TPoint3D){(uint32_t)a.x-b.x,(uint32_t)a.y-b.y,(uint32_t)a.z-b.z};}
static uvria_TPoint3D uvria_soma_camera_3(uvria_TPoint3D a,uvria_TPoint3D b)
{return (uvria_TPoint3D){(uint32_t)a.x+b.x,(uint32_t)a.y+b.y,(uint32_t)a.z+b.z};}
static int uvria_onda_camera_3(int n,bool seno)
{
    float a=(float)(int32_t)((uint32_t)n*2)*3.14159274f*0.00006103515625f;
    return (int)((double)(seno?sinf(a):cosf(a))*16384.0);
}
static void uvria_camera_debug_3(uvria_PlanoCamera_3 *p,const uvria_Camera_3 *cam)
{
    uvria_TPoint3D d={0u-((uint32_t)uvria_onda_camera_3(cam->giro,false)<<13),((uint32_t)uvria_onda_camera_3(cam->giro,true)<<13),(uint32_t)cam->ajuste-((uint32_t)uvria_onda_camera_3(cam->inclinacao,false)<<13)};
    p->alvo=uvria_soma_camera_3(p->pos,d);uvria_XMATH_Normalize3D(&d,0x8000);
    p->pos.x+=(uint32_t)d.x*cam->distancia;p->pos.y+=(uint32_t)d.y*cam->distancia;p->pos.z+=(uint32_t)d.z*cam->distancia;p->abertura=0xe38;
}
static uvria_PessoaCamera_3 *uvria_entidade_camera_3(int i)
{
    if(i<0)return uvria_tGame.arbitros[3+i]; /* -1 aponta ao último árbitro no ARM32 */
    if(i<22)return uvria_tGame.jogadores[i/11][i%11];
    return uvria_tGame.arbitros[i-22];
}
static void uvria_camera_seguidora_3(uvria_PlanoCamera_3 *p,uvria_Camera_3 *cam,int cont)
{
    int distancia=cam->distancia;
    if(uvria_CHighlight_s_bInHighlights)uvria_tGame.alvo_replay[cont]=-1;
    bool bola=uvria_tGame.alvo_replay[cont]==-1;
    uvria_TPoint xy;
    if(bola)xy=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    else xy=uvria_entidade_camera_3(uvria_tGame.alvo_replay[uvria_XNET_iLinkNumber])->pos.xy;
    if(uvria_tGame.segue){
        if(uvria_tGame.seguido<22)xy=uvria_entidade_camera_3(uvria_tGame.seguido)->pos.xy;
        else xy=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    }
    int z=0xc000;if(bola){z=(uint32_t)uvria_cBall.posicao.z-cam->distancia/3;if(z<0x8000)z=0x8000;}
    p->alvo=(uvria_TPoint3D){xy.x,xy.y,z};
    p->pos.x=(uint32_t)xy.x+uvria_escala_camera_3(distancia,uvria_onda_camera_3(cam->giro,false));
    p->pos.y=(uint32_t)xy.y+uvria_escala_camera_3(distancia,uvria_onda_camera_3(cam->giro,true));
    p->pos.z=(uint32_t)z+uvria_escala_camera_3(distancia,uvria_onda_camera_3(cam->inclinacao,true));
    if(p->pos.z<0x4000)p->pos.z=0x4000;
    if(uvria_CReplay_Playing()){p->pos.x=uvria_XMATH_Clamp(p->pos.x,-0x168000,0x168000);p->pos.y=uvria_XMATH_Clamp(p->pos.y,-0x208000,0x208000);}
    p->abertura=0xe38;
}
static void uvria_camera_normal_replay_3(uvria_PlanoCamera_3 *p,int modo)
{
    int y=uvria_CReplay_s_pReplayPlay->origem.y;uvria_TPoint3D *b=&uvria_cBall.posicao;
    if(modo==17){
        p->pos.x=0;p->pos.y=y<1?-0x208000:0x208000;
        p->alvo.x=b->x;p->alvo.y=y<1?(b->y> -0x1b8000?b->y:-0x1b8000):(b->y<0x1b8000?b->y:0x1b8000);
        if(p->pos.z<0x4000)p->pos.z=0x4000;return;
    }
    int d;
    if(modo==18){
        p->pos=(uvria_TPoint3D){0,y>0?-0xa0000:0xa0000,0xf0000};p->alvo=(uvria_TPoint3D){b->x/2,b->y,0x4000};
        uvria_TPoint3D gol={0,y>0?0x1b8000:-0x1b8000,0};int dist=uvria_XMATH_Distance3D(b,&gol);
        d=(int)uvria_XMATH_InterpolateClampFloat((float)dist,0,1802240,1638400,983040);
    }else{
        p->pos=(uvria_TPoint3D){-0x1c8000,y>0?0xdc000:-0xdc000,0xf0000};
        p->alvo=(uvria_TPoint3D){b->x,(int32_t)((uint32_t)p->pos.y+b->y)/2,0x4000};d=0x190000;
    }
    uvria_TPoint3D v=uvria_XMATH_Normalize_ponto3(uvria_dif_camera_3(p->pos,p->alvo),d);
    p->pos=uvria_soma_camera_3(p->alvo,v);p->abertura=0x888;
}
static void uvria_camera_corte_3(uvria_PlanoCamera_3 *p)
{
    uvria_ReplayCamera_3 *r=uvria_CReplay_s_pReplayPlay;int sy=r->origem.y<0?-1:1;
    p->pos.y=sy*0x1e8000;p->alvo.z=0x4000;int x=uvria_cBall.posicao.x,y=uvria_cBall.posicao.y;
    p->alvo.x=uvria_XMATH_Clamp((int32_t)((uint32_t)x*3)/4,-0xd8000,0xd8000);
    p->alvo.y=uvria_XMATH_Clamp(y,-0x1a8000,0x1a8000);p->pos.z=0x10000;
    r=uvria_CReplay_s_pReplayPlay;uvria_TPoint inicio=r->origem,fim={(uint32_t)r->origem.x+r->vetor.x,(uint32_t)r->origem.y+r->vetor.y};
    uvria_XMATH_ClipVectorY(&inicio,&fim,p->pos.y);
    int ax=fim.x<0?(int32_t)(0u-(uint32_t)fim.x):fim.x;
    if(ax<0x40000){p->pos.z+=0x20000;p->pos.y=sy*0x208000;uvria_XMATH_ClipVectorY(&inicio,&fim,p->pos.y);}
    p->pos.x=uvria_XMATH_Clamp(fim.x,-0x168000,0x168000);p->pos.y=uvria_XMATH_Clamp(p->pos.y,-0x208000,0x208000);
}
static int uvria_camera_eixo_replay_3(int origem,int vetor,int quadro,int total)
{
    float dif=(float)(int32_t)((uint32_t)origem-vetor);
    int pos=(int)((float)vetor-dif*1.25f);
    if(quadro>=0){float t=(float)quadro/(float)total;pos=(int)((float)(int)(dif*0.5f)*t+(float)pos);}
    return pos;
}
static void uvria_camera_trajetoria_3(uvria_PlanoCamera_3 *p)
{
    uvria_ReplayCamera_3 *r=uvria_CReplay_s_pReplayPlay;int q=uvria_CReplay_s_iPlayCur;
    int total=q<0?0:r->total;
    p->pos=(uvria_TPoint3D){uvria_camera_eixo_replay_3(r->origem.x,r->vetor.x,q,total),uvria_camera_eixo_replay_3(r->origem.y,r->vetor.y,q,total),0x78000};
    p->alvo=(uvria_TPoint3D){(int32_t)((uint32_t)r->origem.x+uvria_cBall.posicao.x)/2,(int32_t)((uint32_t)r->origem.y+uvria_cBall.posicao.y)/2,-0x10000};
}

static void uvria_camera_angulo_final_3(uvria_PlanoCamera_3 *p,int modo)
{
    if(modo==22){uvria_TPoint g=uvria_G_vGoalPos[1-uvria_tGame.time_autor];p->alvo=(uvria_TPoint3D){g.x,g.y,-0x8000};p->pos.y=g.y>0?-0x38000:0x38000;p->pos.z=0x98000;p->abertura=0x555;return;}
    if(modo==23){p->pos=(uvria_TPoint3D){-0x128000,uvria_CReplay_s_pReplayPlay->lado<0?-0x188000:0x188000,0x50000};p->abertura=0x888;p->alvo=(uvria_TPoint3D){uvria_cBall.posicao.x,uvria_cBall.posicao.y,0x4000};return;}
    if(modo==24){
        uvria_TPoint j=uvria_tGame.jogadores[1-uvria_tGame.lado_retorno][uvria_tGame.jogador_retorno]->pos.xy;
        p->alvo=(uvria_TPoint3D){j.x,j.y,0x4000};uvria_ReplayCamera_3 *r=uvria_CReplay_s_pReplayPlay;
        int x=(uint32_t)r->origem.x+(r->vetor.x>0?0x60000:-0x60000),y=(uint32_t)r->origem.y+(r->vetor.y>0?0x30000:-0x30000);
        p->pos.x=uvria_XMATH_Clamp(x,-0x19c000,0x19c000);p->pos.y=uvria_XMATH_Clamp(y,-0x1fc000,0x1fc000);p->pos.z=0x14000;return;
    }
    int lado=uvria_tGame.lado_linha;p->abertura=0x93e;p->alvo.x=uvria_XMATH_Clamp(uvria_tGame.linha_x,-0xd8000,0xd8000);
    p->alvo.y=(int32_t)((uint32_t)uvria_tGame.linha[lado]+uvria_cBall.posicao.y+uvria_tGame.linha_retorno)/3;p->alvo.z=0x4000;
    p->pos=(uvria_TPoint3D){uvria_tGame.linha_x<0?-0x150000:0x150000,uvria_tGame.linha[uvria_tGame.lado_linha],0x18000};
}
static void uvria_camera_bola_parada_3(uvria_PlanoCamera_3 *p,int modo)
{
    if(modo==8||modo==9){
        int s=-1;
        if(!uvria_tGame.penalti){const volatile int32_t *y=&uvria_cBall.posicao.y;s=*y<0?-1:1;}
        p->alvo=(uvria_TPoint3D){uvria_cBall.posicao.x/16,s*0x1b8000,-0xa000};
        p->pos=(uvria_TPoint3D){0,s*0x38000,0x60000};p->abertura=0x400;return;
    }
    p->alvo=uvria_XMATH_PointProject_3D(uvria_cBall.posicao,uvria_tGame.angulo,modo==11?0:0x28000);p->alvo.z=0;
    p->pos=uvria_XMATH_PointProject_3D(uvria_cBall.posicao,(uint32_t)uvria_tGame.angulo+0x2000,modo==11?0x78000:0x50000);p->pos.z=0x20000;p->abertura=0xe38;
}
static void uvria_modo_camera_3(uvria_PlanoCamera_3 *p,int modo,int cont,uvria_Camera_3 *c)
{
    switch(modo){
    case 4:uvria_CAM_FixedPersonControlSetup(cont,(uvria_PontoCamera_3 *)&p->pos,(uvria_PontoCamera_3 *)&p->alvo,&p->abertura,c);break;
    case 6:case 7:case 8:case 9:case 10:case 11:case 12:uvria_camera_bola_parada_3(p,modo);break;
    case 13:case 14:{uvria_Camera_3 *cena=modo==13?&uvria_CNISCamAction_ms_tCamera:uvria_NISTEST_GetCam();
        p->alvo=cena->alvo;p->pos=cena->pos;p->vertical=cena->vertical;p->abertura=cena->abertura;p->suave=cena->suavizar!=0;break;}
    case 15:uvria_camera_debug_3(p,c);break;
    case 16:uvria_camera_seguidora_3(p,c,cont);break;
    case 17:case 18:case 19:uvria_camera_normal_replay_3(p,modo);break;
    case 20:uvria_camera_corte_3(p);break;
    case 21:uvria_camera_trajetoria_3(p);break;
    case 22:case 23:case 24:case 25:uvria_camera_angulo_final_3(p,modo);break;
    default:uvria_CAM_SetupGameCamera(cont,c->modo,c->zoom,&p->alvo,&p->pos,&p->vertical,&p->abertura);break;
    }
}
static int uvria_amortece_camera_3(int antigo,int novo){return (int32_t)((uint32_t)antigo*3+novo)/4;}
static uvria_TPoint3D uvria_suaviza_camera_3(uvria_TPoint3D a,uvria_TPoint3D b)
{return (uvria_TPoint3D){uvria_amortece_camera_3(a.x,b.x),uvria_amortece_camera_3(a.y,b.y),uvria_amortece_camera_3(a.z,b.z)};}
static void uvria_conclui_camera_3(uvria_PlanoCamera_3 *p,int modo,int cont,uvria_Camera_3 *cam)
{
    int d1=uvria_XMATH_DistanceSq((const uvria_TPoint *)&cam->pos,(const uvria_TPoint *)&p->pos);
    int d2=uvria_XMATH_DistanceSq((const uvria_TPoint *)&cam->alvo,(const uvria_TPoint *)&p->alvo);
    if(uvria_CGameLoop_IsPaused()&&!uvria_CReplay_Playing()){
        /* O fator de deslocamento durante a pausa vale zero na original. */
        uvria_TPoint3D dif=uvria_dif_camera_3(p->alvo,p->pos);uvria_XMATH_Normalize3D(&dif,0x8000);
    }
    if(p->suave && d1<=65536 && d2<=65536){
        p->pos=uvria_suaviza_camera_3(cam->pos,p->pos);p->alvo=uvria_suaviza_camera_3(cam->alvo,p->alvo);
    }
    cam->pos=p->pos;cam->alvo=p->alvo;cam->vertical=p->vertical;cam->abertura=p->abertura;
    if(modo==13 && cont){
        *cam=uvria_tGame.cameras[0];p->pos=cam->pos;p->alvo=cam->alvo;p->vertical=cam->vertical;p->abertura=cam->abertura;
    }
    if(uvria_XNET_iLinkNumber==cont || !uvria_CMatchSetup_ms_tInfo.multijogador)
        uvria_CAM_FinishSetup(&p->pos,&p->alvo,&p->vertical,p->abertura);
}
/* _Z9CAM_Setupii @002bb258
*/
void uvria_CAM_Setup(int modo,int cont)
{
    uvria_TPoint xy=uvria_tGame.vistas[cont];uvria_Camera_3 *cam=&uvria_tGame.cameras[cont];
    uvria_PlanoCamera_3 p={{xy.x,xy.y,0x50000},{xy.x,xy.y,0},{0,0,4096},0xaaa,true};
    if(modo==15){
        if(uvria_CAM_vDebugStartPos.z){p.pos=uvria_CAM_vDebugStartPos;uvria_CAM_vDebugStartPos.z=0;}
        else p.pos=cam->pos;
    }
    if(uvria_GFXFADE_IsFadingIn()==1)p.suave=uvria_GFXFADE_GetFadeTick()>2;
    uvria_modo_camera_3(&p,modo,cont,cam);uvria_conclui_camera_3(&p,modo,cont,cam);
}
