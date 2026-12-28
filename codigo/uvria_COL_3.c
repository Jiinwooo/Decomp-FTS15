/* Contato de membros entre dois jogadores animados. */
#include "uvria_COL_3.h"
UVRIA_JOGO(COL_tBoneInfo) extern uvria_OssoCOL uvria_COL_tBoneInfo[14];
UVRIA_JOGO(COL_tBoneNodeInfo) extern uvria_NoCOL uvria_COL_tBoneNodeInfo[36];
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimContato_3 *uvria_CPlayer_GetAnimData(const uvria_AtletaColisao_3 *jogador);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_AtletaColisao_3 *jogador);
UVRIA_JOGO(_Z22X_PLAYEROPPONENTDISTSQiii) extern int uvria_X_PLAYEROPPONENTDISTSQ(int time,int jogador,int adversario);
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_AtletaColisao_3 *jogador);
UVRIA_JOGO(_ZN12CAnimManager20GetBoneWorldPositionEP7CPlayeriP8TPoint3Di) extern void uvria_CAnimManager_GetBoneWorldPosition_jogador(uvria_AtletaColisao_3 *jogador,int osso,uvria_TPoint3D *saida,int modo);
UVRIA_JOGO(_Z27UTILCOL_CapsuleCapsuleCheck8TPoint3DS_S_S_iiii) extern int uvria_UTILCOL_CapsuleCapsuleCheck(uvria_TPoint3D inicio_a,uvria_TPoint3D fim_a,uvria_TPoint3D inicio_b,uvria_TPoint3D fim_b,int raio_a,int raio_b,int comprimento_a,int comprimento_b);
static void uvria_pos_osso_col_3(uvria_PontosOssos_3 *cache,uvria_AtletaColisao_3 *j,const int *indice)
{
    int i=*indice;if(!cache->pronto[i]){
        uvria_CAnimManager_GetBoneWorldPosition_jogador(j,i,&cache->pontos[i],j->escala);
        cache->pronto[*indice]=1;
    }
}
static int uvria_raio_osso_col_3(const uvria_OssoCOL *o)
{
    int a=uvria_COL_tBoneNodeInfo[o->a].raio,b=uvria_COL_tBoneNodeInfo[o->b].raio;
    return a>b?a:b;
}
static bool uvria_toca_segmentos_col_3(uvria_AtletaColisao_3 *j,uvria_PontosOssos_3 *cache,const uvria_PontosOssos_3 *outro,const uvria_OssoCOL *osso,int raio)
{
    int a=osso->a,b=osso->b;
    for(int i=8;i<14;++i){
        const uvria_OssoCOL *alvo=&uvria_COL_tBoneInfo[i];
        uvria_pos_osso_col_3(cache,j,&alvo->a);uvria_pos_osso_col_3(cache,j,&alvo->b);
        if(uvria_UTILCOL_CapsuleCapsuleCheck(outro->pontos[a],outro->pontos[b],cache->pontos[alvo->a],cache->pontos[alvo->b],raio,uvria_raio_osso_col_3(alvo),osso->tamanho,alvo->tamanho))return true;
    }
    return false;
}
/* _Z31COL_DetectPlayerOnPlayerContactP7CPlayerS0_iiib @002fb140
*/
int uvria_COL_DetectPlayerOnPlayerContact(uvria_AtletaColisao_3 *jogador,uvria_AtletaColisao_3 *adversario,int indice,int oponente,int lado,bool opcao)
{
    (void)opcao;uvria_CPlayer_GetAnimData(jogador);
    if(uvria_X_PLAYEROPPONENTDISTSQ(lado,indice,oponente)>=0x2400)return -1;
    if((uint32_t)uvria_CPlayer_GetActionTime(jogador)+15>=26)return -1;
    uvria_CAnimManager_ApplyBoneAnimation(adversario);uvria_CAnimManager_ApplyBoneAnimation(jogador);
    uvria_PontosOssos_3 primeiro,segundo;memset(primeiro.pronto,0,sizeof(primeiro.pronto));memset(segundo.pronto,0,sizeof(segundo.pronto));
    for(int i=8;i<14;++i){
        const uvria_OssoCOL *osso=&uvria_COL_tBoneInfo[i];uvria_pos_osso_col_3(&segundo,adversario,&osso->a);uvria_pos_osso_col_3(&segundo,adversario,&osso->b);
        if(uvria_toca_segmentos_col_3(jogador,&primeiro,&segundo,osso,uvria_raio_osso_col_3(osso)))return i;
    }
    return -1;
}

UVRIA_JOGO(tGame) extern uvria_JogoContato_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern void *uvria_GC_GetPlayerControllerFromPlayer(uvria_AtletaColisao_3 *jogador);
UVRIA_JOGO(_Z19GC_DribblingControlP11TControlleriP7CPlayerS2_) extern void uvria_GC_DribblingControl(void *controle,int time,uvria_AtletaColisao_3 *jogador,uvria_AtletaColisao_3 *outro);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *p,int tamanho);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *p);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z26GM_DeflectBallFromDribblerP7CPlayerPi) extern void uvria_GM_DeflectBallFromDribbler(uvria_AtletaColisao_3 *jogador,int *energia);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_CBall *este,int x,int y,int z);
UVRIA_JOGO(_ZN5CBall9SetVelRelEiii) extern void uvria_CBall_SetVelRel(uvria_CBall *este,int x,int y,int z);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int numero,bool ativo,int tipo,const char *acao);
UVRIA_JOGO(_ZN7CPlayer4TripEii) extern int uvria_CPlayer_Trip(uvria_AtletaColisao_3 *jogador,int tipo,int rot);
UVRIA_JOGO(_ZN7CPlayer4FellE8TPoint3DS0_b) extern void uvria_CPlayer_Fell_pontos(uvria_AtletaColisao_3 *jogador,uvria_TPoint3D ate,uvria_TPoint3D de,bool grave);
UVRIA_JOGO(_ZN5CBall7DeflectEb) extern void uvria_CBall_Deflect(uvria_CBall *este,bool desvio);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
static uvria_TPoint3D uvria_sub_col_3(uvria_TPoint3D a,uvria_TPoint3D b){return (uvria_TPoint3D){(uint32_t)a.x-b.x,(uint32_t)a.y-b.y,(uint32_t)a.z-b.z};}
static int uvria_abs_col_3(int n){return n<0?(int32_t)(0u-(uint32_t)n):n;}
static bool uvria_inibe_contato_3(uvria_AtletaColisao_3 *j,const uvria_AnimContato_3 *anim,int osso)
{
    if(osso==-1)return true;int tempo=uvria_tGame.tempo_toque;
    if(tempo<10 && uvria_tGame.numero_toque==j->numero && uvria_tGame.lado_toque==j->time)return true;
    bool defesa=j->estado==1&&uvria_abs_col_3((uint32_t)uvria_cBall.posicao.z-j->ponto_defesa.z)<0x4000;
    if(!defesa && j->tipo_acao==11 && anim->tipo==2)defesa=j->quadro/anim->passo<tempo;
    return defesa&&(int8_t)j->acao_bloqueada>=0;
}
static bool uvria_tenta_dominar_3(uvria_AtletaColisao_3 *j,int osso)
{
    if(j->time>1||(j->estado!=4&&j->estado!=0)||uvria_tGame.fase!=1||(osso!=10&&osso!=13)||j->cabeca_presa)return false;
    if(uvria_cBall.rapidez_plana>0x1f49||uvria_cBall.posicao.z>=0x4000)return false;
    uvria_AtletaColisao_3 *p=uvria_tGame.pressao[1-j->time];
    if(!p->cabeca_presa && (uint32_t)p->estado-9>=2){
        j->cabeca_presa=1;int time=j->time;void *c=uvria_GC_GetPlayerControllerFromPlayer(j);uvria_GC_DribblingControl(c,time,j,0);
    }
    return true;
}
static int uvria_prod_col_3(int v,int d){return (int32_t)((uint32_t)v*(d/1024))/256;}
static bool uvria_afasta_mesmo_contato_3(uvria_AtletaColisao_3 *j)
{
    uvria_TPoint3D d=uvria_sub_col_3(uvria_tGame.inicio,uvria_tGame.fim),v=uvria_cBall.velocidade;
    int produto=(uint32_t)uvria_prod_col_3(v.x,d.x)+uvria_prod_col_3(v.y,d.y)+uvria_prod_col_3(v.z,d.z);
    if(produto>=0||uvria_tGame.ultimo!=j)return false;
    d=uvria_sub_col_3(uvria_tGame.fim,uvria_tGame.inicio);uvria_XMATH_Normalize3D(&d,(uint32_t)uvria_tGame.r1+uvria_tGame.r2);
    uvria_cBall.posicao=(uvria_TPoint3D){(uint32_t)uvria_tGame.inicio.x+d.x,(uint32_t)uvria_tGame.inicio.y+d.y,(uint32_t)uvria_tGame.inicio.z+d.z};
    return true;
}
static void uvria_velocidade_rebate_3(uvria_AtletaColisao_3 *j,const uvria_AnimContato_3 *anim,uvria_AtletaColisao_3 *dono,bool *tocou)
{
    int x=uvria_cBall.velocidade.x/64,y=uvria_cBall.velocidade.y/64,z=uvria_cBall.velocidade.z/64;
    int rad=(uint32_t)x*x+(uint32_t)y*y+(uint32_t)z*z;int norma=(int)sqrt((double)(float)rad);int energia=(uint32_t)norma<<6;
    uvria_TPoint3D v;
    if((uint32_t)j->estado-9<2){
        int n=(int32_t)((uint32_t)j->quadro-anim->acao)/j->passo;
        if(uvria_abs_col_3(n)<4)v=j->chute_vel;
        else{uvria_TPoint p=uvria_XMATH_Project(j->rot,0x8000);v=(uvria_TPoint3D){p.x,p.y,(int32_t)((uint32_t)uvria_tGame.fim.z-uvria_tGame.inicio.z)/8};
            if(energia<0x858)energia=0x858;uvria_XMATH_Normalize3D(&v,(int32_t)((uint32_t)energia<<2)/5);}
        uvria_CBall_SetVel(&uvria_cBall,v.x,v.y,v.z);*tocou=true;
    }else{
        v=uvria_sub_col_3(uvria_tGame.fim,uvria_tGame.inicio);v.z/=8;uvria_XMATH_Normalize3D(&v,energia);
        if(dono&&dono!=j&&uvria_XMATH_Mag((const uvria_TPoint *)&dono->velocidade)>(int32_t)((uint32_t)norma<<5)){
            uvria_GM_DeflectBallFromDribbler(j,&energia);*tocou=true;
        }else uvria_CBall_SetVel(&uvria_cBall,v.x,v.y,v.z);
    }
    int metade=energia/2;uvria_XMATH_Normalize3D(&uvria_cBall.velocidade,metade<0xfa5?0xfa5:metade);
    if(!dono||dono==j)uvria_CBall_SetVelRel(&uvria_cBall,j->velocidade.x/4,j->velocidade.y/4,0);
}
static void uvria_final_rebate_3(uvria_AtletaColisao_3 *j,int lado)
{
    if(uvria_tGame.fase==1&&uvria_tGame.etapa==1){
        if(j->time!=2){uvria_tGame.numero=j->numero;uvria_tGame.lado=j->time;}uvria_tGame.espera=0;
    }
    if(uvria_tGame.arbitro==j)uvria_tGame.origem_posse=11;
    else uvria_GL_SetTouch(lado,j->numero,false,11,"Deflection");
    if(j->estado!=16&&uvria_cBall.rapidez_plana>0x29b8){
        if(uvria_tGame.arbitro==j)uvria_CPlayer_Fell_pontos(j,uvria_tGame.fim,uvria_tGame.inicio,false);
        else {int rot=uvria_XMATH_ArcTan((uint32_t)uvria_cBall.posicao.y-j->posicao.y,(uint32_t)j->posicao.x-uvria_cBall.posicao.x);uvria_CPlayer_Trip(j,10,rot);}
    }
    uvria_CBall_Deflect(&uvria_cBall,true);uvria_tGame.tempo_posse=0;uvria_tGame.ultimo=j;uvria_ACT_PassCancel();
    uvria_tGame.id_a=-1;uvria_tGame.id_b=-1;uvria_tGame.tipo=6;
}
/* _Z26COL_PlayerBallCollideEventP7CPlayeriRb @002fb58c
*/
void uvria_COL_PlayerBallCollideEvent(uvria_AtletaColisao_3 *este,int osso,bool *tocou)
{
    const uvria_AnimContato_3 *anim=uvria_CPlayer_GetAnimData(este);
    uvria_AtletaColisao_3 *dono=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];if(!dono->cabeca_presa)dono=0;
    if(uvria_inibe_contato_3(este,anim,osso))return;
    int lado=este->time;if(uvria_tenta_dominar_3(este,osso)||uvria_tGame.tempo_posse<3||uvria_afasta_mesmo_contato_3(este))return;
    este->proxima_acao=osso;uvria_cBall.posicao=uvria_tGame.fim;
    uvria_velocidade_rebate_3(este,anim,dono,tocou);uvria_final_rebate_3(este,lado);
}

UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p,int tamanho);
UVRIA_JOGO(_Z23COL_PlayerBallCollisionP7CPlayer) extern int uvria_COL_PlayerBallCollision(uvria_AtletaColisao_3 *jogador);
UVRIA_JOGO(_ZN5CBall13PointBallTestEP6TPointi) extern int uvria_CBall_PointBallTest(uvria_CBall *este,uvria_TPoint *ponto,int raio);
UVRIA_JOGO(_Z24AIGAME_InCompetitivePlayv) extern bool uvria_AIGAME_InCompetitivePlay(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN7CPlayer11SetSpaceRotEii) extern void uvria_CPlayer_SetSpaceRot(uvria_AtletaColisao_3 *j,int rot,int distancia);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_AtletaColisao_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_AtletaColisao_3 *j,uvria_TPoint3D p);
UVRIA_JOGO(_Z30ACT_PressureJostleStandDisableP7CPlayer) extern void uvria_ACT_PressureJostleStandDisable(uvria_AtletaColisao_3 *j);
UVRIA_JOGO(_Z29ACT_PressureJostleStandEnableP7CPlayerS0_) extern void uvria_ACT_PressureJostleStandEnable(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b);
UVRIA_JOGO(_Z22ACT_PressureJostleMoveP7CPlayerS0_) extern void uvria_ACT_PressureJostleMove(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
static bool uvria_bola_liberada_3(uvria_AtletaColisao_3 *j,int lado,int n)
{
    unsigned estado=j->estado;
    if(estado<=20 && ((1u<<estado)&0x104100))return false;
    if(uvria_tGame.evento==8&&uvria_tGame.tempo<3)return false;
    if((estado==11||estado==7)&&uvria_cBall.posicao.z<0x6000)return false;
    if(j->tipo_acao==10||estado==17||uvria_tGame.fase==3)return false;
    if(j->dist_bola>0x900 && uvria_CBall_PointBallTest(&uvria_cBall,(uvria_TPoint *)&j->posicao,0xc000)!=1)return false;
    const volatile int *lado_original=&uvria_tGame.lado_toque;
    bool ultimo=n==uvria_tGame.numero_toque && lado==*lado_original;
    if((ultimo||uvria_tGame.tempo_posse>12) && (uint32_t)j->tipo_acao-1<7){
        if((int8_t)j->acao_bloqueada>=0||ultimo||j->tipo_acao==7)return false;
    }
    if(estado==16&&j->queda==2&&uvria_cBall.posicao.z<0x2000&&uvria_cBall.rapidez<0x537)return false;
    return uvria_cBall.posicao.z<=(int32_t)((uint32_t)j->posicao.z+0x12000)&&uvria_tGame.tempo_toque>=4;
}
static void uvria_busca_contato_bola_3(void)
{
    bool tocou=false;uvria_TPoint v={uvria_cBall.velocidade.x,uvria_cBall.velocidade.y};uvria_XMATH_Normalize(&v,0x1000);
    for(int t=0;t<2&&!tocou;++t)for(int n=0;n<12&&!tocou;++n){
        uvria_AtletaColisao_3 *j;
        if(n<11)j=uvria_tGame.jogadores[t][n];else{
            if(t==0)continue;j=uvria_tGame.arbitro;
            int x=(int32_t)((uint32_t)uvria_cBall.posicao.x-j->posicao.x)/1024,y=(int32_t)((uint32_t)uvria_cBall.posicao.y-j->posicao.y)/1024;
            j->dist_bola=(uint32_t)x*x+(uint32_t)y*y;j->tempo_bola=(uint32_t)(int)sqrt((double)(float)j->dist_bola)<<10;
        }
        j->inclinacao=0;if(j->muda_acao)j->muda_acao=0;else j->proxima_acao=-1;
        if(j->tempo_bola>0x18000)continue;
        if(j->cabeca_presa)j->proxima_acao=uvria_COL_PlayerBallCollision(j);
        else if(uvria_bola_liberada_3(j,t,n)){int osso=uvria_COL_PlayerBallCollision(j);uvria_COL_PlayerBallCollideEvent(j,osso,&tocou);}
    }
}
static void uvria_limpa_espacos_col_3(void)
{
    for(int i=0;i<uvria_tGame.total_jogadores;++i){
        uvria_AtletaColisao_3 *j=&uvria_tGame.atletas[i];if(j->cansaco)--j->cansaco;
        j->angulo_queda=-1;memset(j->espacos,16,sizeof(j->espacos));j->ajuste_disputa=0x1000000;j->distancia_frente=0x1000000;
    }
}
static int uvria_dif_rot_col_3(int a,int b){return uvria_abs_col_3((int)(((uint32_t)a-b+0x2000)&0x3fff)-0x2000);}
static bool uvria_frente_bola_col_3(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b)
{
    int x=uvria_CPlayer_GetRotPoint_3d(a,uvria_cBall.posicao),y=uvria_CPlayer_GetRotPoint_3d(b,uvria_cBall.posicao);
    return uvria_dif_rot_col_3(x,y)<0x800;
}
static int uvria_pesos_col_3(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b,int *wa,int *wb)
{
    uvria_TPoint pb={b->posicao.x,b->posicao.y};int rot=uvria_CPlayer_GetRotPoint(a,pb);
    bool costas=(uvria_dif_rot_col_3(a->rot,rot)<0x400&&b->cabeca_presa)||(uvria_dif_rot_col_3(b->rot,(uint32_t)rot+0x2000)<0x400&&a->cabeca_presa);
    unsigned x,y;int alcance;
    if(a->time==1-b->time&&b->estado!=7&&a->estado!=7&&uvria_AIGAME_InCompetitivePlay()&&!uvria_NIS_Active(false)&&!costas){
        uvria_ACT_PressureJostleMove(a,b);x=b->cansaco+10;y=a->cansaco+10;alcance=0x6c80;
    }else{
        x=a->atributos[2];y=b->atributos[2];
        if((a->cabeca_presa||(int8_t)a->acao_bloqueada>0)&&uvria_frente_bola_col_3(a,b))y=0;
        if((b->cabeca_presa||(int8_t)b->acao_bloqueada>0)&&uvria_frente_bola_col_3(b,a))x=0;
        if(a->estado==16)x=(unsigned)a->atributos[13]*4;if(b->estado==16)y=(unsigned)b->atributos[13]*4;
        if(uvria_tGame.fase==3&&((a->numero==0)!=(b->numero==0))){if(!b->numero)x=0;if(!a->numero)y=0;}
        if(b->estado==7)y=0;if(a->estado==7)x=0;alcance=0x7000;
        if(!x&&!y){if(a->atributos[2]>b->atributos[2])x=0x200;else y=0x200;}
    }
    *wb=x+y?(int)(x<<10)/(int)(x+y):0x200;*wa=0x400-*wb;return alcance;
}
static int uvria_mul_passo_col_3(int a,int b,int escala){return (int32_t)((uint32_t)a*b)/escala;}
static void uvria_separa_col_3(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b,int wa,int wb,int alcance)
{
    uvria_TPoint d={(uint32_t)a->posicao.x-b->posicao.x,(uint32_t)a->posicao.y-b->posicao.y};
    int q=(uint32_t)d.x*d.x+(uint32_t)d.y*d.y;int r=(int)sqrt((double)(float)q);if(r>=alcance)return;
    uvria_XMATH_Normalize(&d,(uint32_t)alcance-r);
    d.x=(uint32_t)d.x+uvria_XSYS_Random(0x101)-0x80;d.y=(uint32_t)d.y+uvria_XSYS_Random(0x101)-0x80;
    a->posicao.x+=(uint32_t)uvria_mul_passo_col_3(d.x,wa,4096);a->posicao.y+=(uint32_t)uvria_mul_passo_col_3(d.y,wa,4096);
    b->posicao.x-=(uint32_t)uvria_mul_passo_col_3(d.x,wb,4096);b->posicao.y-=(uint32_t)uvria_mul_passo_col_3(d.y,wb,4096);
    int vx=(uint32_t)b->velocidade.x-a->velocidade.x,vy=(uint32_t)b->velocidade.y-a->velocidade.y;
    d=(uvria_TPoint){(uint32_t)b->posicao.x-a->posicao.x,(uint32_t)b->posicao.y-a->posicao.y};uvria_XMATH_Normalize(&d,0x1000);
    int dot=(uint32_t)d.x*vx+(uint32_t)d.y*vy;if((uint32_t)dot+0xfff<0x1fff)return;
    int dx=uvria_mul_passo_col_3(dot/65536,d.x,4096),dy=uvria_mul_passo_col_3(dot/65536,d.y,4096);
    a->velocidade.x+=(uint32_t)uvria_mul_passo_col_3(dx,wa,512);a->velocidade.y+=(uint32_t)uvria_mul_passo_col_3(dy,wa,512);
    b->velocidade.x+=(uint32_t)uvria_mul_passo_col_3(dx,-wb,512);b->velocidade.y+=(uint32_t)uvria_mul_passo_col_3(dy,-wb,512);
}

static void uvria_pares_proximos_3(int i,int k,uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b,uint32_t d,int x,int y)
{
    if(d<a->ajuste_disputa){a->ajuste_disputa=d;uvria_tGame.proximo[0][i]=k-11;}
    if(d<b->ajuste_disputa){b->ajuste_disputa=d;uvria_tGame.proximo[1][k-11]=i;}
    if(d<a->distancia_frente&&(int32_t)((uint32_t)b->posicao.y-a->posicao.y)>0)uvria_tGame.a_frente[0][i]=k%11;
    if(d<b->distancia_frente&&(int32_t)((uint32_t)a->posicao.y-b->posicao.y)<0)uvria_tGame.a_frente[1][k%11]=i;
    int rot=uvria_XMATH_ArcTan(y,0u-(uint32_t)x);uvria_CPlayer_SetSpaceRot(a,rot,d);uvria_CPlayer_SetSpaceRot(b,(uint32_t)rot+0x2000,d);
    if((d>>8)<9){a->angulo_queda=(int16_t)rot;b->angulo_queda=(int16_t)((uint32_t)rot+0x2000);}
}
static bool uvria_estado_impede_3(int n){return (unsigned)n<=15 && ((1u<<n)&0x8a00);}
static void uvria_desliga_choque_3(uvria_AtletaColisao_3 *a,uvria_AtletaColisao_3 *b)
{uvria_ACT_PressureJostleStandDisable(a);uvria_ACT_PressureJostleStandDisable(b);}
static void uvria_verifica_pares_3(int i,bool cinematica)
{
    uvria_AtletaColisao_3 *a=&uvria_tGame.atletas[i];
    if(a->trava_estado){
        for(int k=i+1;k<23;++k){uvria_tGame.distancias[i][k]=0x7fffffff;uvria_tGame.distancias[k][i]=0x7fffffff;}return;
    }
    if(i==22)return;int ax=a->posicao.x>>10,ay=a->posicao.y>>10;
    for(int k=i+1;k<23;++k){
        uvria_AtletaColisao_3 *b=&uvria_tGame.atletas[k];
        if(b->trava_estado){uvria_tGame.distancias[i][k]=0x7fffffff;uvria_tGame.distancias[k][i]=0x7fffffff;continue;}
        int x=ax-(b->posicao.x>>10),y=ay-(b->posicao.y>>10);uint32_t d=(uint32_t)x*x+(uint32_t)y*y;
        uvria_tGame.distancias[i][k]=d;uvria_tGame.distancias[k][i]=d;
        bool rival=i<11&&k>=11&&k<22;
        if(rival)uvria_pares_proximos_3(i,k,a,b,d,x,y);
        if((d>>4)>48){uvria_desliga_choque_3(a,b);continue;}
        if(d>256){const volatile int *tipo_b=&b->estilo_choque;if(a->estilo_choque==4||*tipo_b==4)continue;}
        if(uvria_estado_impede_3(b->estado)||uvria_estado_impede_3(a->estado))continue;
        int wa,wb;int alcance=uvria_pesos_col_3(a,b,&wa,&wb);
        uvria_separa_col_3(a,b,wa,wb,alcance);
        if(!cinematica&&rival){uvria_ACT_PressureJostleStandEnable(a,b);uvria_ACT_PressureJostleStandEnable(b,a);}
        else uvria_desliga_choque_3(a,b);
        break;
    }
}
/* 0x2fc008..0x2fc010: o desvio para sqrt após converter dist_bola, uint32_t, para float só seria tomado se a raiz de um real finito não negativo fosse NaN. */
/* _Z29COL_PlayerAllCollisionProcessv @002fbe54
*/
void uvria_COL_PlayerAllCollisionProcess(void)
{
    uvria_busca_contato_bola_3();uvria_limpa_espacos_col_3();
    bool cinematica=!uvria_AIGAME_InCompetitivePlay()||uvria_NIS_Active(false);
    for(int i=0;i<23;++i)uvria_verifica_pares_3(i,cinematica);
}
