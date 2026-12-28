/* Escolha de animação e registro do ponto atingido pelo atleta. */
#include "uvria_GA_3.h"
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimGA_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_GrupoGA_3 *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_ZN12CAnimManager21StateInfoGetAnimCountEi) extern int uvria_CAnimManager_StateInfoGetAnimCount(int estado);
UVRIA_JOGO(_ZN12CAnimManager13GetActionTimeEii) extern int uvria_CAnimManager_GetActionTime(int anim,int indice);
UVRIA_JOGO(_ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii) extern void uvria_CPlayer_GetAnimActionPoint(uvria_CPlayer_3 *j,uvria_TPoint *destino,uvria_AnimGA_3 *anim,int rot,int indice);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer_3 *j,int anim);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
static int uvria_abs_ga_3(int n){return n<0?(int)(0u-(unsigned)n):n;}
static void uvria_melhor_defesa_3(uvria_CPlayer_3 *j,uvria_TActionSetup *s,int id,uvria_TPoint p,int altura)
{
    s->rot=j->rot;s->desconhecido_0=id;s->b=0;s->a=uvria_CAnimManager_GetActionTime(id,0);
    s->destino=(uvria_TPoint3D){p.x,p.y,altura};s->velocidade=uvria_g_vZero3;
}
/* _Z22GA_SetAnimGKSaveDirectP7CPlayer8TPoint3DiiP12TActionSetupi @002a04fc
*/
bool uvria_GA_SetAnimGKSaveDirect(uvria_CPlayer_3 *este,uvria_TPoint3D alvo,int tipo,int tempo,uvria_TActionSetup *saida,int flags)
{
    const uvria_GrupoGA_3 *grupo=uvria_CAnimManager_StateInfoGet(16);uvria_TPoint ponto={0,0};
    int n=uvria_CAnimManager_StateInfoGetAnimCount(16),melhor=INT32_MAX,escolha=-1;
    for(int i=0;i<n;i++){
        int id=grupo->indices[i].id_anim;uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[id];
        if((tipo!=-1&&a->tipo!=tipo)||(a->bandeiras&((unsigned)flags>>2)&2))continue;
        int altura=(unsigned)este->escala*a->pontos[0].altura;
        uvria_CPlayer_GetAnimActionPoint(este,&ponto,a,este->rot,0);ponto.x+=(unsigned)este->posicao.x;ponto.y+=(unsigned)este->posicao.y;
        if(uvria_abs_ga_3(ponto.y)>0x1b8000)continue;
        int q=uvria_XMATH_DistanceSq(&ponto,(const uvria_TPoint *)&alvo);
        int erro=(int)(2u*(unsigned)uvria_abs_ga_3((unsigned)alvo.z-altura))/1024;
        if(altura<(int)((unsigned)alvo.z-4096))erro=64;
        int soma=(unsigned)q+(unsigned)erro*erro;
        int custo=(int)((unsigned)(int)sqrt((double)(float)soma)*1024);
        if(custo<melhor){uvria_melhor_defesa_3(este,saida,id,ponto,altura);escolha=id;melhor=custo;}
    }
    if(escolha==-1)return false;if(uvria_CAnimManager_GetActionTime(escolha,0)<(int)((unsigned)tempo-1)){(void)uvria_CAnimManager_GetActionTime(escolha,0);return false;}
    este->estado=16;uvria_CPlayer_SetAnim(este,escolha);return true;
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj *este,int tempo);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_CBallProj *este,uvria_TPoint3D *saida,int tempo);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_CPlayer_3 *este,uvria_TPoint3D p);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer_3 *este,int atributo,int de,int ate,int minimo,int maximo,int valor);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
static int uvria_giro_ga_3(int rot,int base){return uvria_abs_ga_3((int)(((unsigned)rot-base+8192)&16383)-8192);}
static void uvria_avanca_ponto_ga_3(uvria_TPoint *p,uvria_CPlayer_3 *j,int tempo){
    p->x+=(unsigned)j->posicao.x+(unsigned)j->velocidade.x*tempo;
    p->y+=(unsigned)j->posicao.y+(unsigned)j->velocidade.y*tempo;
}
static void uvria_prepara_acao_ga_3(uvria_TActionSetup *s,int id,int tempo,int rot,uvria_TPoint3D destino,uvria_TPoint3D vel){
    s->desconhecido_0=id;s->b=0;s->a=tempo;s->rot=rot;s->destino=destino;s->velocidade=vel;
}
/* _Z18GA_SetAnimFromDeekP7CPlayeriiiP12TActionSetup @002dac44
 * O chamador calcula o ritmo como 856 + 4 * atributo sem sinal.
*/
bool uvria_GA_SetAnimFromDeek(uvria_CPlayer_3 *este,int rot,int tipo,int ritmo,uvria_TActionSetup *saida)
{
    const uvria_GrupoGA_3 *grupo=uvria_CAnimManager_StateInfoGet(este->estado);
    int alcance=uvria_CPlayer_AttributeInterpolate_Internal(este,4,32768,65536,-1,-1,-1);
    int segundo=uvria_CPlayer_AttributeInterpolate_Internal(este,4,32768,65536,-1,-1,-1);
    int n=uvria_CAnimManager_StateInfoGetAnimCount(este->estado);
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,30);
    uvria_TPoint3D alvo;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&alvo,5);
    (void)uvria_CPlayer_GetRotPoint_3d(este,uvria_cBall.posicao);
    if(alcance<segundo)alcance=segundo;int fator=1048576/ritmo,melhor=INT32_MAX,escolha=-1;
    for(int i=0;i<n;i++){
        int id=grupo->indices[i].id_anim,custo=uvria_XSYS_Random(128);
        const uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[id];
        if(uvria_cBall.rapidez_plana){if(a->bandeiras&2)continue;}else if(!(a->bandeiras&2))custo=1024;
        int tempo=(int)((unsigned)uvria_CAnimManager_GetActionTime(id,0)*fator)/1024;
        uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&alvo,tempo);
        if((unsigned)alvo.z-(unsigned)este->escala*a->pontos[0].altura+8192>16384)continue;
        if(tipo!=-1&&a->tipo!=tipo)continue;
        int r=((unsigned)rot-a->rot_corrida)&16383,desvio=uvria_giro_ga_3(r,este->rot);
        if(desvio>1536)continue;
        uvria_TPoint ponto;uvria_CPlayer_GetAnimActionPoint(este,&ponto,(uvria_AnimGA_3 *)a,r,0);
        uvria_avanca_ponto_ga_3(&ponto,este,tempo);custo+=(unsigned)desvio*128;
        int d=uvria_XMATH_Distance(&ponto,(const uvria_TPoint *)&alvo);
        if(custo<melhor&&d<=alcance){uvria_prepara_acao_ga_3(saida,id,tempo,r,alvo,este->velocidade);melhor=custo;escolha=id;}
    }
    if(escolha!=-1){uvria_CPlayer_SetAnim(este,escolha);return true;}
    (void)uvria_CAnimManager_StateInfoGetAnimCount(este->estado);return false;
}

UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimGA_3 *uvria_CPlayer_GetAnimData(uvria_CPlayer_3 *este);
UVRIA_JOGO(_ZN7CPlayer15s_iMaxTendFrameE) extern uvria_TendGA_3 uvria_CPlayer_s_iMaxTendFrame;
/* _Z17GA_SetAnimDribbleP7CPlayeriiiP12TActionSetup @002dc824
*/
bool uvria_GA_SetAnimDribble(uvria_CPlayer_3 *este,int rot,int tipo,int ritmo,uvria_TActionSetup *saida)
{
    const uvria_GrupoGA_3 *grupo=uvria_CAnimManager_StateInfoGet(5);int passo=este->passo;
    if(este->estado==4){
        int x=este->velocidade.x,y=este->velocidade.y;
        int norma=(int)sqrt((double)(float)(int)((unsigned)x*x+(unsigned)y*y));
        int taxa=(int)(2u*norma)/uvria_CPlayer_GetAnimData(este)->velocidade;
        passo=(int)((unsigned)passo*taxa)/128;
    }
    int n=uvria_CAnimManager_StateInfoGetAnimCount(5);uvria_CBallProj_EnsureProj(&uvria_cBallProj,30);
    const uvria_AnimGA_3 *atual=uvria_CPlayer_GetAnimData(este);unsigned quadro=este->quadro;
    if(atual->bandeiras&2048)quadro=(quadro+32768)&65535;
    int limite=uvria_CPlayer_s_iMaxTendFrame.limite_drible,desvio=uvria_giro_ga_3(rot,este->rot),tentativas=1;
    if(tipo!=32){tentativas=4;if(desvio<1024)limite/=2;if(desvio>1536)tipo=8;}
    int fator=1048576/ritmo,melhor=INT32_MAX,escolha=-1,demora=0;
    for(int t=0;t<tentativas;t++){
        int exige=0,veda=0;
        if(este->estado==4&&desvio<5120){
            unsigned fase=quadro+24576;exige=(fase&32768)?256:128;veda=(fase&32768)?128:256;
            if((fase&32767)>24576)continue;
        }
        for(int i=0;i<n;i++){
            int id=grupo->indices[i].id_anim,sorte=uvria_XSYS_Random(32);
            uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[id];
            if(a->tipo!=tipo||(a->bandeiras&exige)!=(unsigned)exige||(a->bandeiras&veda))continue;
            int tempo=(int)((unsigned)uvria_CAnimManager_GetActionTime(id,0)*fator)/1024;
            int instante=(unsigned)t+tempo;uvria_TPoint3D alvo;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&alvo,instante);
            if(uvria_abs_ga_3((unsigned)alvo.z-(unsigned)este->escala*a->pontos[0].altura)>8192)continue;
            int giro=uvria_giro_ga_3((unsigned)rot-a->rot_corrida,este->rot);if(giro>a->limite_giro)continue;
            uvria_TPoint p;uvria_CPlayer_GetAnimActionPoint(este,&p,a,rot,0);uvria_avanca_ponto_ga_3(&p,este,instante);
            int d=uvria_XMATH_Distance(&p,(const uvria_TPoint *)&alvo);if(d/tempo>limite)continue;
            int custo=(unsigned)sorte+(unsigned)giro*16+d;if(custo>=melhor)continue;
            melhor=custo;escolha=id;demora=t;if(saida)uvria_prepara_acao_ga_3(saida,id,tempo,rot,alvo,este->velocidade);
        }
        quadro=(quadro+(unsigned)passo)&65535;
    }
    if(escolha==-1){(void)uvria_CAnimManager_StateInfoGetAnimCount(este->estado);return false;}
    if(demora)return false;este->estado=5;uvria_CPlayer_SetAnim(este,escolha);return true;
}

UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(tGame) extern uvria_JogoGA_3 uvria_tGame;
/* _Z16GA_SetAnimGKSaveP7CPlayer6TPointibbbP12TActionSetupi @0029fee8
 * Defeito da original: fora de qualquer uma das linhas, no primeiro quadro, corrige y para a linha POSITIVA.
 * GetRotPoint usa apenas x e y do ponto. O r3 não é carregado: na entrada já traz rot; não é uma altura.
*/
bool uvria_GA_SetAnimGKSave(uvria_CPlayer_3 *este,uvria_TPoint alvo,int rot,bool mergulho,bool de_pe,bool alto,uvria_TActionSetup *saida,int quadros)
{
    const uvria_GrupoGA_3 *grupo=uvria_CAnimManager_StateInfoGet(16);
    int rumo_bola=uvria_XMATH_ArcTan(0u-uvria_cBall.velocidade.y,uvria_cBall.velocidade.x);
    if(este->tempo_bola>0x78000)return false;
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,20);int n=uvria_CAnimManager_StateInfoGetAnimCount(16);
    int rumo_alvo=uvria_CPlayer_GetRotPoint_3d(este,(uvria_TPoint3D){alvo.x,alvo.y,rot});
    int rumo_atleta=uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-este->posicao.y,(unsigned)este->posicao.x-uvria_cBall.posicao.x);
    int dx=(int)((unsigned)alvo.x-este->posicao.x)/1024,dy=(int)((unsigned)alvo.y-este->posicao.y)/1024;
    (void)sqrtf((float)(int)((unsigned)dx*dx+(unsigned)dy*dy));
    if(quadros<1)return false;
    int lado=(((unsigned)rumo_alvo+8192-rot)&8192)?1:-1,giro=uvria_giro_ga_3(rumo_bola,rumo_atleta);
    int melhor=INT32_MAX,escolha=-1,atraso=0,alcance=uvria_CPlayer_s_iMaxTendFrame.limite_defesa;
    for(int t=0;t<quadros&&atraso==0;t++){
        for(int i=0;i<n&&atraso==0;i++){
            int id=grupo->indices[i].id_anim;uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[id];
            if(!(mergulho&&a->tipo==2)&&!(de_pe&&a->tipo==1))continue;
            for(int k=0;k<a->qtd_pontos;k++){
                if(!alto&&(a->bandeiras&64))continue;
                int tempo=uvria_CAnimManager_GetActionTime(id,k);if(tempo<1)continue;
                uvria_TPoint3D p;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,(unsigned)tempo+t);
                if(uvria_abs_ga_3(p.y)>0x1b8000){if(t)continue;p.y=0x1b8000;}
                int altura=(unsigned)p.z-(unsigned)este->escala*a->pontos[k].altura;
                if(p.z<32768&&(a->bandeiras&2)&&altura>8192)continue;
                if(a->rot_corrida){int sinal=(((a->rot_corrida+8192)&16383)<8192)?-1:1;if(sinal!=lado)continue;}
                int custo=2u*(unsigned)uvria_abs_ga_3(altura);
                if(a->desconhecido_6c&&a->chegada_max!=8192&&((giro<2048&&a->chegada_max>=0)||(giro>2048&&a->chegada_max<0)))custo+=65536u;
                uvria_TPoint ponta;uvria_CPlayer_GetAnimActionPoint(este,&ponta,a,rot,k);uvria_avanca_ponto_ga_3(&ponta,este,t);
                int d=uvria_XMATH_Distance(&ponta,(const uvria_TPoint *)&p);
                if(d>(int)((unsigned)tempo*alcance)&&a->tipo==2)continue;
                custo+=(unsigned)d;if(custo>=melhor)continue;
                saida->desconhecido_0=id;saida->b=k;saida->a=tempo;saida->rot=rot;saida->destino=p;saida->velocidade=uvria_g_vZero3;
                melhor=custo;escolha=id;atraso=t;if(t)break;
            }
        }
    }
    if(escolha==-1||atraso)return false;este->estado=16;uvria_CPlayer_SetAnim(este,escolha);
    este->velocidade.x=este->velocidade.y=0;uvria_tGame.espera_defesa=0;return true;
}
