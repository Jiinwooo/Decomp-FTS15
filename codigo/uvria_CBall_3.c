/* Variáveis derivadas da bola e colisões. */
#include "uvria_CBallProj.h"
#include "uvria_CMatchSetup.h"
typedef struct {int32_t x,y,z,w;} uvria_QuatBola_3;
typedef struct {
 uvria_TPoint3D posicao,velocidade,giro;int rapidez_plana,rapidez;
 uvria_TPoint3D velocidade_anterior,aceleracao;uvria_TPoint direcao,posicao_anterior;
 uvria_QuatBola_3 quat;uint8_t d64[0x74-0x64];uvria_TPoint3D projecao;
 int quadro_proj;uvria_TPoint3D anterior;uvria_TPoint3D velocidade_abs;
 uvria_TPoint queda;int tempo_queda;uint8_t dA8[0xcc-0xa8];uvria_TPoint altura1;int tempo_altura1;uvria_TPoint altura2;int tempo_altura2;
} uvria_BolaCompleta_3;
UVRIA_TAMANHO_FIXO(uvria_BolaCompleta_3,0xe4);
UVRIA_LAYOUT_FIXO(uvria_BolaCompleta_3,anterior,0x84);
typedef struct {uvria_BolaCompleta_3 bola;int total,dE8,inicio;uvria_AmostraBola amostras[320];} uvria_ProjecaoCompleta_3;
UVRIA_LAYOUT_FIXO(uvria_ProjecaoCompleta_3,amostras,0xf0);
typedef struct {uint8_t d0[0xd2];uint16_t sem_reacao;} uvria_AtletaBola_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_TPlayerInfo *elenco;uint8_t resto[0x8 + UVRIA_PONTEIROS(2)];} uvria_EquipeBola_3;
typedef struct {
 int quadro;uint8_t d4[0x10 + UVRIA_PONTEIROS(3)];uvria_AtletaBola_3 *jogadores[2][11];uint8_t d6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];uvria_EquipeBola_3 times[2];
 uint8_t d4a30[0x89fc - 0x4a30 + UVRIA_PONTEIROS(52)];uint8_t bloqueia_gol,d89fd[3];int modo,fase,tipo_lance;
 uint8_t d8a0c[0x8a38-0x8a0c];int inicio_lance,numero,lado;uint8_t d8a44[8];int lado_antigo,tipo_ultimo;
 uint8_t d8a54[4];int8_t autor_antigo,lado_passe,autor_passe,d8a5b;int tipo_passe;uint8_t d8a60[4];int marca,lado_autor;uvria_TPoint ponto_lance;int quadro_lance;int8_t autor;uint8_t d8a79[0x8a8b-0x8a79];
 uint8_t rede_interna,rede_perto,gol_lado;uint16_t gol_autor;uint8_t gol_contra,d8a91[0x8a9e - 0x8a91],comentario,d8a9f[0x8aac-0x8a9f],disputa,d8aad[7],placar[2];uint8_t d8ab6[0x8c68-0x8ab6 + UVRIA_PONTEIROS(8)];int distancia[2];
 uint8_t d8c70[0x9174-0x8c70 + UVRIA_PONTEIROS(4)];int idade_posse,intervalo_comentario;uint8_t d917c[0x919c-0x917c];int espera_chao;uint8_t d91a0[0x91d4-0x91a0];int rebote,evento;uint8_t d91dc[0x9212-0x91dc];uint16_t impedimento;uint8_t d9214[0x9350-0x9214],placar_disputa[2],d9352[0x9430-0x9352],especial,d9431[0x9498-0x9431];int espera_replay,espera_som;uint8_t d94a0[12];void (*avisa_gol)(bool lado,uint16_t autor,bool contra);
} uvria_PartidaBola_3;
UVRIA_LAYOUT32(uvria_PartidaBola_3,avisa_gol,0x94ac);
UVRIA_LAYOUT32(uvria_PartidaBola_3,rede_interna,0x8a8b);
UVRIA_LAYOUT32(uvria_PartidaBola_3,quadro_lance,0x8a74);
UVRIA_JOGO(cBall) extern uvria_BolaCompleta_3 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_ProjecaoCompleta_3 uvria_cBallProj;
UVRIA_JOGO(tGame) extern uvria_PartidaBola_3 uvria_tGame;
UVRIA_JOGO(_ZN9CBallProj13GetHeightTimeEii) extern int uvria_CBallProj_GetHeightTime(uvria_ProjecaoCompleta_3 *este,int altura,int sentido);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern int uvria_CBallProj_GetTimePos(uvria_ProjecaoCompleta_3 *este,uvria_TPoint *saida,int tempo);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_ProjecaoCompleta_3 *este,uvria_TPoint3D *saida,int tempo);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *este,int tamanho);
UVRIA_JOGO(_Z21XMATH_QuatRotateEulerP5TQuatP8TPoint3D) extern void uvria_XMATH_QuatRotateEuler(uvria_QuatBola_3 *q,const uvria_TPoint3D *angulos);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *c,uvria_TPoint *encontro,int *fracao);
UVRIA_JOGO(_ZN5CBall7DeflectEb) extern void uvria_CBall_Deflect(uvria_BolaCompleta_3 *este,bool desvio);
UVRIA_JOGO(_ZN5CBall9CalcSpeedEv) extern void uvria_CBall_CalcSpeed(void);
static int mult_bola_3(int a,int b){return (int)((unsigned)a*b);}
static int soma_bola_3(int a,int b){return (int)((unsigned)a+b);}
static int dif_bola_3(int a,int b){return (int)((unsigned)a-b);}
static int abs_bola_3(int a){return a<0?dif_bola_3(0,a):a;}
static int sqrt_bola_3(int a){double d=sqrt((double)(float)a);return d!=d?0:d>=2147483647.0?INT32_MAX:d<=-2147483648.0?INT32_MIN:(int)d;}
static uvria_TPoint3D diff3_bola_3(uvria_TPoint3D a,uvria_TPoint3D b){
    return (uvria_TPoint3D){dif_bola_3(a.x,b.x),dif_bola_3(a.y,b.y),dif_bola_3(a.z,b.z)};
}
/* _ZN5CBall8CalcVarsEv @002b97e8
 * Mutantes da inicialização temporária de queda são equivalentes: confirmei ambos os caminhos de CBallProj::GetTimePos, que preenchem x e y antes de retornar; o valor inicial não é utilizado.
*/
void uvria_CBall_CalcVars(void){
    uvria_BolaCompleta_3 *b=&uvria_cBall,*p=&uvria_cBallProj.bola;
    int x=b->velocidade.x/16,y=b->velocidade.y/16,z=b->velocidade.z/16;
    int q=(int)((unsigned)x*x+(unsigned)y*y);
    b->rapidez_plana=mult_bola_3(sqrt_bola_3(q),16);b->rapidez=mult_bola_3(sqrt_bola_3((int)((unsigned)q+(unsigned)z*z+1u)),16);
    b->aceleracao=diff3_bola_3(b->velocidade,b->velocidade_anterior);b->velocidade_anterior=b->velocidade;
    p->aceleracao=diff3_bola_3(p->velocidade,p->velocidade_anterior);
    if(b->posicao.z<4097)uvria_tGame.espera_chao=0;
    b->tempo_queda=uvria_CBallProj_GetHeightTime(&uvria_cBallProj,4096,0);
    if(b->tempo_queda<320){uvria_TPoint queda={0,0};uvria_CBallProj_GetTimePos(&uvria_cBallProj,&queda,b->tempo_queda);b->queda=queda;}
    b->direcao=(uvria_TPoint){dif_bola_3(b->posicao.x,b->posicao_anterior.x),dif_bola_3(b->posicao.y,b->posicao_anterior.y)};
    b->posicao_anterior=(uvria_TPoint){b->posicao.x,b->posicao.y};
    if(b->direcao.x||b->direcao.y)uvria_XMATH_Normalize(&b->direcao,4096);
    uvria_XMATH_QuatRotateEuler(&b->quat,&b->giro);
    b->velocidade_abs.x=abs_bola_3(b->velocidade.x);b->velocidade_abs.y=abs_bola_3(b->velocidade.y);
    b->quadro_proj=b->tempo_altura1<320&&b->tempo_altura1>=16?b->tempo_altura1:15;
    b->velocidade_abs.z=b->velocidade_abs.y;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&b->projecao,b->quadro_proj);
    b->tempo_altura1=uvria_CBallProj_GetHeightTime(&uvria_cBallProj,65536,0);
    if(b->tempo_altura1<320)uvria_CBallProj_GetTimePos(&uvria_cBallProj,&b->altura1,b->tempo_altura1);
    b->tempo_altura2=uvria_CBallProj_GetHeightTime(&uvria_cBallProj,98304,0);
    if(b->tempo_altura2<320)uvria_CBallProj_GetTimePos(&uvria_cBallProj,&b->altura2,b->tempo_altura2);
}
static uvria_TPoint interpola_bola_3(uvria_TPoint a,uvria_TPoint b,int f){
    return (uvria_TPoint){soma_bola_3(a.x,mult_bola_3(dif_bola_3(b.x,a.x),f)/1024),soma_bola_3(a.y,mult_bola_3(dif_bola_3(b.y,a.y),f)/1024)};
}
static void rebote_poste_3(uvria_TPoint a,uvria_TPoint b,const uvria_TPoint *poste,int f){
    uvria_BolaCompleta_3 *bola=&uvria_cBall;
    uvria_TPoint p=interpola_bola_3(a,b,f);bola->posicao.x=p.x;bola->posicao.y=p.y;
    uvria_TPoint normal={dif_bola_3(p.x,poste->x),dif_bola_3(p.y,poste->y)};
    int vx=bola->velocidade.x,vy=bola->velocidade.y;
    uvria_XMATH_Normalize(&normal,4096);
    int componente=mult_bola_3(soma_bola_3(mult_bola_3(normal.x,vx),mult_bola_3(normal.y,vy))/4096,5)/3;
    bola->velocidade.x=dif_bola_3(bola->velocidade.x,mult_bola_3(componente,normal.x)/4096);
    bola->velocidade.y=dif_bola_3(bola->velocidade.y,mult_bola_3(componente,normal.y)/4096);
    bola->giro.x/=2;bola->giro.y/=2;bola->giro.z/=2;
    /* A original deixa em r0 a última metade do giro, não um ponteiro. Deflect não usa a receptora. */
    uvria_CBall_Deflect(bola,false);
    uvria_tGame.evento=8;uvria_tGame.rebote=0;
    bola->posicao.x=soma_bola_3(bola->posicao.x,mult_bola_3(1024-f,bola->velocidade.x)/1024);
    bola->posicao.y=soma_bola_3(bola->posicao.y,mult_bola_3(1024-f,bola->velocidade.y)/1024);
    uvria_CBall_CalcSpeed();
}
/* _ZN5CBall14CheckPostXYColE8TPoint3D @002b7ec8
 * Mutantes 1024 para 1025 nos limites dos dois laços são equivalentes: f começa em zero, avança de 32 em 32, e jamais é 1025. A troca no valor atribuído ao limitar f>1024 também equivale: o resultado continua não nulo, o encontro é o mesmo e f é zerado antes de ser utilizado no avanço.
*/
bool uvria_CBall_CheckPostXYCol(uvria_BolaCompleta_3 *este,uvria_TPoint3D pos){
    (void)este;
    uvria_TPoint p={pos.x,pos.y},a={uvria_cBall.anterior.x,uvria_cBall.anterior.y},b={uvria_cBall.posicao.x,uvria_cBall.posicao.y},encontro;
    if(uvria_XMATH_DistanceSq((const uvria_TPoint *)&uvria_cBall.posicao,&p)>32768)return false;
    int f;uvria_XMATH_LineIntersect(&a,&b,&p,&encontro,&f);
    if(f<0){f=0;encontro=a;}else if(f>1024){f=1024;encontro=b;}
    if(uvria_XMATH_Distance(&p,&encontro)>=6144)return false;
    if(f==0){do{encontro=interpola_bola_3(a,b,f);if(uvria_XMATH_Distance(&p,&encontro)>6144)break;f+=32;}while(f<=1024);if(f>1024)return false;}
    else f=0;
    do{
      encontro=interpola_bola_3(a,b,f);
      if(uvria_XMATH_Distance(&p,&encontro)<6144){if(f>1024)return false;rebote_poste_3(a,b,&p,f-32);return true;}
      f+=32;
    }while(f<=1024);
    return false;
}

UVRIA_JOGO(_ZN5CBall12PlayNetSoundEv) extern void uvria_CBall_PlayNetSound(uvria_BolaCompleta_3 *este);
static void amortece_giro_bola_3(uvria_BolaCompleta_3 *b){b->giro.x/=2;b->giro.y/=2;b->giro.z/=2;}
static int rebote_eixo_bola_3(int v,int sinal){return sinal*(abs_bola_3(v/8)+256);}
static bool profundidade_rede_bola_3(int y){return (unsigned)abs_bola_3(y)-0x1b9867u<0x13ceeu;}
static bool rede_externa_bola_3(uvria_BolaCompleta_3 *b,int teto){
    if(teto<=b->posicao.z)return false;
    bool som=false;
    if(profundidade_rede_bola_3(b->posicao.y)){
       if(b->posicao.x>=-0x1ffff&&b->anterior.x< -0x1ffff){
          b->posicao.x=-0x20000;b->velocidade.x=rebote_eixo_bola_3(b->velocidade.x,-1);amortece_giro_bola_3(b);som=true;
       }
       if(b->anterior.x>0x1ffff&&b->posicao.x<0x20000){
          b->posicao.x=0x20000;b->velocidade.x=rebote_eixo_bola_3(b->velocidade.x,1);amortece_giro_bola_3(b);som=true;
       }
    }
    if(b->posicao.y> -0x1cd555&&b->anterior.y< -0x1cd554&&abs_bola_3(b->posicao.x)<0x20000){
       b->posicao.y=-0x1cd555;b->velocidade.y=rebote_eixo_bola_3(b->velocidade.y,-1);amortece_giro_bola_3(b);som=true;
    }
    if(b->posicao.y<0x1cd555&&b->anterior.y>0x1cd554&&abs_bola_3(b->posicao.x)<0x20000){
       b->posicao.y=0x1cd555;b->velocidade.y=rebote_eixo_bola_3(b->velocidade.y,1);amortece_giro_bola_3(b);som=true;
    }
    if(b->posicao.z<0x17555&&abs_bola_3(b->posicao.x)<0x20000&&profundidade_rede_bola_3(b->posicao.y)){
       b->posicao.z=0x17555;if(b->velocidade.z<197)b->velocidade.z=abs_bola_3(b->velocidade.z/2)+196;
       som=true;
    }
    return som;
}
static bool rede_interna_bola_3(uvria_BolaCompleta_3 *b,int teto){
    bool som=false;
    if(b->posicao.x< -0x20000){b->posicao.x=-0x20000;b->velocidade.x=rebote_eixo_bola_3(b->velocidade.x,1);amortece_giro_bola_3(b);som=true;}
    else if(b->posicao.x>0x20000){b->posicao.x=0x20000;b->velocidade.x=rebote_eixo_bola_3(b->velocidade.x,-1);amortece_giro_bola_3(b);som=true;}
    if(b->posicao.y< -0x1cd555){b->posicao.y=-0x1cd555;b->velocidade.y=rebote_eixo_bola_3(b->velocidade.y,1);amortece_giro_bola_3(b);som=true;}
    else if(b->posicao.y>0x1cd555){b->posicao.y=0x1cd555;b->velocidade.y=rebote_eixo_bola_3(b->velocidade.y,-1);amortece_giro_bola_3(b);som=true;}
    if(teto<b->posicao.z){
       if(b->velocidade.z>=-98)b->velocidade.z=-98-abs_bola_3(b->velocidade.z/2);
       amortece_giro_bola_3(b);b->posicao.z=teto;som=true;
    }
    return som;
}
/* _ZN5CBall16DoBallGoalBounceEv @002b7820
*/
void uvria_CBall_DoBallGoalBounce(uvria_BolaCompleta_3 *este){
    uvria_BolaCompleta_3 *b=&uvria_cBall;int teto=0x14555-dif_bola_3(abs_bola_3(b->posicao.y),0x1b8000)/3;
    bool som=uvria_tGame.rede_interna?rede_interna_bola_3(b,teto):rede_externa_bola_3(b,teto);
    if(som)uvria_CBall_PlayNetSound(este);
}

UVRIA_JOGO(STAT_tTeamStats) extern int uvria_STAT_tTeamStats[2][25];
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN5CBall15CheckBallInGoalEv) extern void uvria_CBall_CheckBallInGoal(void);
UVRIA_JOGO(_ZN5CBall20DoBallPostCollisionsEv) extern int uvria_CBall_DoBallPostCollisions(uvria_BolaCompleta_3 *este);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int i);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito,bool prolonga);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_AtletaBola_3 *j,int a,int b,int c);
UVRIA_JOGO(_ZN14CPlayerManager15SetPlayersUpsetEii) extern void uvria_CPlayerManager_SetPlayersUpset(int lado,int espera);
UVRIA_JOGO(_Z24GL_ShootoutCheckFinishedv) extern bool uvria_GL_ShootoutCheckFinished(void);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int maximo);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo,int lado,bool novo);
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool novo);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int prioridade,int variante,bool fila);
UVRIA_JOGO(_Z16GL_OffsideUpdatev) extern void uvria_GL_OffsideUpdate(void);
UVRIA_JOGO(_ZN5CBall16BannerCollisionXEi) extern bool uvria_CBall_BannerCollisionX(uvria_BolaCompleta_3 *este,int sinal);
UVRIA_JOGO(_ZN5CBall16BannerCollisionYEi) extern bool uvria_CBall_BannerCollisionY(uvria_BolaCompleta_3 *este,int sinal);
UVRIA_JOGO(_ZN5CBall19CornerFlagCollisionEii) extern void uvria_CBall_CornerFlagCollision(uvria_BolaCompleta_3 *este,int x,int y);
void uvria_CBall_DoBallGoalBounce(uvria_BolaCompleta_3 *este);
static void espera_evento_bola_3(void){
    uvria_tGame.espera_replay=90;uvria_tGame.espera_som=soma_bola_3(uvria_XSYS_Random(10),50);
}
static void comentario_evento_bola_3(int tipo){uvria_COMM_PlayCommentary(tipo,70,-1,false);}
static void perto_rede_bola_3(uvria_BolaCompleta_3 *b){
    uvria_tGame.rede_perto=0;
    bool perto=soma_bola_3(abs_bola_3(b->posicao.y),0x30000)>=0x1b8001;
    if(perto){const volatile int *vz=&b->velocidade.z,*pz=&b->posicao.z;int altura=*pz,v=*vz;if(v<1)altura=soma_bola_3(altura,v);perto=altura<=0x2e554;}
    if(perto){const volatile int *vx=&b->velocidade.x,*px=&b->posicao.x;int x=*px,v=*vx,novo=soma_bola_3(x,v);perto=(v>0?novo:x)>=-0x38fff&&(v>0?x:novo)<=0x38fff;}
    if(perto)uvria_tGame.rede_perto=1;else uvria_tGame.rede_interna=0;
    uvria_CBall_CheckBallInGoal();
    if(uvria_tGame.rede_perto)uvria_CBall_DoBallGoalBounce(b);
}
static void poste_evento_bola_3(uvria_BolaCompleta_3 *b){
    int y=abs_bola_3(b->posicao.y),x=b->posicao.x,z=b->posicao.z;
    int dir=soma_bola_3(x,8192),esq=dif_bola_3(x,8192);
    if(soma_bola_3(y,8192)<0x1b7800||dif_bola_3(z,8192)>0x16554||dir< -0x20fff||esq>=0x21000)return;
    if(dir<=0x20000&&soma_bola_3(z,8192)<=0x15555&&esq> -0x20001)return;
    if(!uvria_CBall_DoBallPostCollisions(b))return;
    uvria_tGame.rede_interna=0;uvria_CBall_CheckBallInGoal();uvria_SNDGAME_Crowd_PlayReaction(1);uvria_SNDGAME_PlaySFX(20,false);
    int lado=uvria_tGame.lado,autor=uvria_tGame.lado_autor;
    y=b->posicao.y;
    if(lado==autor&&autor!=(y>0)&&b->rapidez_plana>2670&&mult_bola_3(y/1024,b->velocidade.y)<0)
       uvria_CPlayer_SetReaction(uvria_tGame.jogadores[autor][uvria_tGame.autor],3,4,0);
    espera_evento_bola_3();uvria_tGame.evento=8;
    if(uvria_tGame.lado==uvria_tGame.lado_autor&&uvria_tGame.lado==(b->posicao.y<1)){
      z=b->posicao.z;int v=mult_bola_3(b->posicao.y/1024,b->velocidade.y);
      if(!uvria_tGame.especial||(z<0x14556?(v<1||(unsigned)b->posicao.x+0x1f000u>0x3e000u):(v<1||z>0x15555)))comentario_evento_bola_3(z<0x14556?0x6a:0x66);
    }
}
static void marca_gol_bola_3(int lado,int outro,int y){
    uvria_PartidaBola_3 *g=&uvria_tGame;
    if(g->bloqueia_gol)return;
    uvria_GL_NewPlayModeState(2);uvria_SNDGAME_Crowd_PlayReaction(14);
    int autor,origem;
    if(g->tipo_ultimo<9||dif_bola_3(g->quadro,g->quadro_lance)>180){autor=g->autor_antigo;origem=g->lado_antigo;}
    else {autor=g->autor;origem=g->lado_autor;if(g->tipo_passe<9){autor=g->autor_passe;origem=g->lado_passe;}}
    g->gol_contra=origem==outro;g->gol_lado=y<1;g->numero=autor;g->lado=lado;
    if(!g->disputa)g->placar[lado]++;else g->placar_disputa[lado]++;
    if(g->placar[lado]>99)g->placar[lado]=99;
    int placar=g->placar[lado],rival=g->placar[outro],d=placar-rival;
    if(uvria_STAT_tTeamStats[lado][18]<d)uvria_STAT_tTeamStats[lado][18]=d>0?d:0;
    if(placar-1==rival)uvria_STAT_tTeamStats[lado][19]++;
    g->gol_autor=(uint16_t)autor;
    if(origem==outro)uvria_CPlayerManager_SetPlayersUpset(outro,0x190000);
    else {
       g->times[lado].elenco[(int16_t)g->gol_autor].desconhecido_6c[0]++;
       uint8_t *gols=&g->times[g->lado].elenco[g->numero].desconhecido_6c[0];
       if(*gols>99)*gols=99;g->gol_autor=(uint16_t)g->numero;
    }
    if(g->avisa_gol)g->avisa_gol(g->gol_lado,g->gol_autor,g->gol_contra);
}
static void comentario_fora_bola_3(uvria_BolaCompleta_3 *b){
    uvria_PartidaBola_3 *g=&uvria_tGame;
    if(g->lado_autor!=g->lado||((uvria_G_vGoalPos[g->lado].y<0)==(b->posicao.y<0)))return;
    if(!g->especial){
       if(g->intervalo_comentario>g->rebote)return;
       const volatile int *ini=&g->inicio_lance;bool lancamento=g->tipo_lance==4&&*ini<=g->intervalo_comentario;
       int tipo;
       if(g->comentario&&uvria_XSYS_Random(100)<=49)tipo=0x68;
       else if(lancamento&&uvria_XMATH_Distance(&g->ponto_lance,&uvria_G_vGoalPos[1-g->lado_autor])>0xf0000)tipo=0x32;
       else {
          int x=abs_bola_3(b->posicao.x),z=b->posicao.z;
          if(z>0x1d554||x>=0x30000)tipo=z<0x1d556||x>0x27fff?0x6b:0x69;
          else tipo=lancamento?0x31:0x67;
       }
       comentario_evento_bola_3(tipo);
    }else if(!g->disputa||!uvria_GL_ShootoutCheckFinished())comentario_evento_bola_3(abs_bola_3(b->posicao.x)<0x28001?0x80:0x83);
}
static void reacao_fora_bola_3(uvria_BolaCompleta_3 *b,int lado,int outro){
    uvria_PartidaBola_3 *g=&uvria_tGame;
    if(g->distancia[outro]<0x70000&&b->posicao.z<0x2d555){
       uvria_SNDGAME_Crowd_PlayReaction(1);
       if(g->lado==g->lado_autor&&g->tipo_ultimo!=11){uvria_CPlayer_SetReaction(g->jogadores[g->lado][g->autor],3,4,0);uvria_CPlayerManager_SetPlayersUpset(g->lado_autor,0xa0000);}
       comentario_fora_bola_3(b);
    }else if(g->marca==2)g->marca=1;
    espera_evento_bola_3();
    if(!g->disputa){
       if(g->lado==lado)uvria_GL_NewPlayMode(2,outro,false);else uvria_GL_NewPlayMode(7,lado,false);
       uvria_AtletaBola_3 *j=g->jogadores[g->lado][g->numero];
       if(g->tipo_ultimo<9&&(g->idade_posse<60||(!j->sem_reacao&&b->rapidez_plana<0x14dc)))uvria_CPlayer_SetReaction(j,3,4,0);
       else if(g->numero==0)uvria_CPlayer_SetReaction(j,9,2,0);
    }else uvria_GL_NewPlayMode(2,outro,false);
    if(uvria_CMatchSetup_ms_tInfo.modo==7){uvria_GL_NewPlayMode(2,outro,true);uvria_TRAINING_Init(false);}
}
static void lateral_evento_bola_3(uvria_BolaCompleta_3 *b){
    uvria_PartidaBola_3 *g=&uvria_tGame;
    if(g->modo!=1||g->fase!=1||(unsigned)b->posicao.x+0x129866u<=0x2530ccu)return;
    uvria_GL_NewPlayMode(8,1-g->lado,false);
    if(uvria_XSYS_Random(100)<30)uvria_SNDGAME_Crowd_PlayReaction(soma_bola_3(uvria_XSYS_Random(2),4));
    if(g->tipo_ultimo!=11&&(g->idade_posse<60||(!g->jogadores[g->lado][g->numero]->sem_reacao&&b->rapidez_plana<0x14dc)))
       uvria_CPlayer_SetReaction(g->jogadores[g->lado][g->numero],3,4,0);
}
static void limites_evento_bola_3(uvria_BolaCompleta_3 *b){
    if(b->posicao.z<0x5555){
       if(uvria_CBall_BannerCollisionX(b,1)||uvria_CBall_BannerCollisionX(b,-1))uvria_SNDGAME_PlaySFX(27,false);
       if(uvria_CBall_BannerCollisionY(b,1)||uvria_CBall_BannerCollisionY(b,-1))uvria_SNDGAME_PlaySFX(27,false);
    }
    uvria_CBall_CornerFlagCollision(b,0x128000,0x1b8000);uvria_CBall_CornerFlagCollision(b,-0x128000,0x1b8000);
    uvria_CBall_CornerFlagCollision(b,0x128000,-0x1b8000);/* Defeito da original: repete o terceiro canto em vez de testar o quarto. */
    uvria_CBall_CornerFlagCollision(b,0x128000,-0x1b8000);
    b->anterior=b->posicao;
}
/* _ZN5CBall11CheckEventsEv @002b59c8
*/
void uvria_CBall_CheckEvents(uvria_BolaCompleta_3 *este){
    uvria_PartidaBola_3 *g=&uvria_tGame;
    perto_rede_bola_3(este);
    if(g->fase!=1||((g->modo&~4)!=1&&g->modo!=14)){uvria_CBall_DoBallPostCollisions(este);limites_evento_bola_3(este);return;}
    int y=este->posicao.y,lado=y<1,outro=lado^1;
    poste_evento_bola_3(este);
    if(g->modo==1&&g->rede_interna){
       if(g->impedimento){g->impedimento=1;uvria_GL_OffsideUpdate();return;}
       marca_gol_bola_3(lado,outro,y);
    }else{
       if(g->modo==1&&g->fase==1&&abs_bola_3(este->posicao.y)>0x1b9866)reacao_fora_bola_3(este,lado,outro);
       lateral_evento_bola_3(este);
    }
    limites_evento_bola_3(este);
}
