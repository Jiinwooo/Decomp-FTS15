/* Partida: posição, estado e atualizações por quadro do jogador. */
#include "uvria_CPlayer_3.h"
#include "uvria_CDataBase.h"

typedef struct { uint8_t d0[12]; uvria_CPlayer_3 *jogador_ativo; int8_t numero; uint8_t d11[0x24],tipo_chute,d36,ativo_chute; int16_t rot_chute; uint8_t d3a[0x3a]; int16_t rot; } uvria_ControleJogador_3;
typedef struct { uint8_t d0,total,d2[2]; uvria_ControleJogador_3 *controles[6]; int32_t individual; } uvria_TimeControle_3;
typedef struct { uint8_t ativo,d1[3]; uvria_TPoint alvo; int32_t dc; int16_t numero; uint8_t d12[10];int32_t tipo;uint8_t d20[8 + UVRIA_PONTEIROS(1)]; } uvria_LadoLoco_3;
typedef struct { uvria_CPlayer_3 *jogadores[11]; } uvria_ElencoJogador_3;
typedef struct { uint8_t d0[0x57],pe,d58[0x1c]; } uvria_PeJogador_3;
typedef struct { uint8_t d0[0x10ec];uvria_PeJogador_3 *pes;uint8_t d10f0[8 + UVRIA_PONTEIROS(2)]; } uvria_PesTime_3;
typedef struct {
    int32_t quadro; uint8_t desconhecido_4[0x10 + UVRIA_PONTEIROS(3)]; uvria_ElencoJogador_3 elenco[2]; uvria_CPlayer_3 *foco_a,*foco_b; uint8_t d74[0x2840-0x74 + UVRIA_PONTEIROS(8)]; uvria_PesTime_3 lados_pes[2]; uint8_t d4a30[0x89bc-0x4a30 + UVRIA_PONTEIROS(40)]; uvria_TimeControle_3 times[2]; uint32_t d89fc; int32_t modo;
    int32_t fase_partida; uint8_t d8a08[0x30]; int32_t tempo_fase; int32_t numero_fase,lado; uint8_t d8a44[12]; int32_t origem_posse;uint8_t d8a54[0x28]; int32_t lado_defesa;uint8_t d8a80[11],bloqueia_loco,d8a8c[0x12],trava_toque,d8a9f[10];int8_t toque_lado,toque_numero;uint8_t d8aab[25]; uvria_TPoint alvo_camera; uint8_t d8acc[0x1c + UVRIA_PONTEIROS(2)], cena_lesao, d8ae9[0x8c3c-0x8ae9]; uvria_CPlayer_3 *pressao[2]; uint8_t d8c44[0x8c68-0x8c44 + UVRIA_PONTEIROS(4)]; int32_t espaco_time[2]; uint8_t d8c70[0x8e88-0x8c70]; uvria_TPoint3D choque_a,choque_b;uint8_t d8ea0[0x28 + UVRIA_PONTEIROS(1)]; int32_t fator_controle;uint8_t d8ecc[8]; uvria_LadoLoco_3 loco[2]; uint8_t d8f24[0x9158-0x8f24]; uvria_CPlayer_3 *goleiro_loco; uint8_t d915c[0x18]; int32_t tempo_posse,etapa_idle; uint8_t d917c[0x18]; int32_t espera_controle;uint8_t d9198[0x10]; uint32_t trocas; int32_t tempo_toque; uint8_t d91b0[0x9430-0x91b0],bloqueio_idle;
} uvria_TGameJogador_3;
UVRIA_LAYOUT32(uvria_TGameJogador_3, modo, 0x8a00);
UVRIA_LAYOUT32(uvria_TGameJogador_3, trocas, 0x91a8);
typedef struct { uvria_TPoint3D posicao; uvria_TPoint3D velocidade,giro; int32_t alcance; uint8_t d28[24]; int32_t marcador; uint8_t d44[0x34]; int32_t referencia_y; } uvria_BolaJogador_3;
typedef struct { uint16_t quadro, rot; int distancia, altura; } uvria_PontoAcao_3;
typedef struct {
    uint8_t iniciais[8 + UVRIA_PONTEIROS(2)], estado; int8_t fim; uint8_t desconhecido_a[2]; uint32_t bandeiras;
    int32_t passo_base; uint32_t quadro_livre; int16_t velocidade;
    int16_t seguinte,rot_inicial,rot_final; uvria_PontoAcao_3 pontos[4];
    int32_t qtd_pontos; int16_t *raiz; int16_t *giros;
    int16_t total_giros,desconhecido_5e,intervalo; int16_t desconhecido_62; uint16_t rot_corrida; uint16_t desconhecido_66;int16_t velocidade_min,velocidade_max,desconhecido_6c,tipo;
    int16_t chegada_min,chegada_max,lado,fase,limite_giro; uint8_t desconhecido_7a[10];
} uvria_AnimJogador_3;
UVRIA_TAMANHO32(uvria_AnimJogador_3,0x84);
UVRIA_LAYOUT32(uvria_AnimJogador_3,tipo,0x6e);
UVRIA_JOGO(tGame) extern uvria_TGameJogador_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaJogador_3 uvria_cBall;
UVRIA_JOGO(_Z18GA_SetAnimFromDeekP7CPlayeriiiP12TActionSetup) extern bool uvria_GA_SetAnimFromDeek(uvria_CPlayer_3 *jogador, int tipo, int rot, int velocidade, uvria_TActionSetup *acao);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_ControleJogador_3 *uvria_GC_GetPlayerControllerFromPlayer(uvria_CPlayer_3 *jogador);
UVRIA_JOGO(_Z14GPA_KickFinishP11TControllerP7CPlayerii) extern void uvria_GPA_KickFinish(uvria_ControleJogador_3 *controle,uvria_CPlayer_3 *jogador,int time,int numero);
int uvria_CPlayer_ActionCheckIsStillValidRange(uvria_CPlayer_3 *jogador,int a,int b,int c);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimJogador_3 *uvria_CPlayer_GetAnimData(uvria_CPlayer_3 *jogador);
bool uvria_CPlayer_Fell(uvria_CPlayer_3 *jogador,int rot,bool direto);
UVRIA_JOGO(_Z16XMATH_Distance3DPK8TPoint3DS1_) extern int uvria_XMATH_Distance3D(const uvria_TPoint3D *a,const uvria_TPoint3D *b);

/* _ZN7CPlayer6SetPosEiii @002f5b3c
*/
void uvria_CPlayer_SetPos(uvria_CPlayer_3 *este,int x,int y,int z)
{
    int dx=(int32_t)((uint32_t)este->posicao.x-(uint32_t)x)/1024;
    int dy=(int32_t)((uint32_t)este->posicao.y-(uint32_t)y)/1024;
    int dz=(int32_t)((uint32_t)este->posicao.z-(uint32_t)z)/1024;
    int32_t quadrado=(int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy+(uint32_t)dz*dz);
    if ((int32_t)sqrt((double)(float)quadrado)>256) {
        este->quadros=0;
        este->mistura=0;
    }
    este->posicao=(uvria_TPoint3D){x,y,z};
    este->destino=(uvria_TPoint){x,y};
}

static int uvria_passo_drible(const uvria_CPlayer_3 *j)
{ return 856 + 4*j->atributos[8]; }

/* _ZN7CPlayer19NewPlayerStateXDeekEiiiP12TActionSetup @003000ac
*/
bool uvria_CPlayer_NewPlayerStateXDeek(uvria_CPlayer_3 *este,int estado,int tipo,int rot,uvria_TActionSetup *acao)
{
    if (!este->trava_estado) {
        int anterior=este->estado;
        este->estado=estado;
        if (!uvria_GA_SetAnimFromDeek(este,tipo,rot,uvria_passo_drible(este),acao)) {
            este->estado=anterior;
            return false;
        }
        este->passo=(int16_t)((uvria_passo_drible(este)*este->passo)/1024);
    }
    ++uvria_tGame.trocas;
    return true;
}

/* _ZN7CPlayer16UpdateActionKickEi @002f8238
*/
void uvria_CPlayer_UpdateActionKick(uvria_CPlayer_3 *este,int tempo)
{
    (void)tempo;
    if (este->acao_bloqueada) return;
    uvria_ControleJogador_3 *controle=uvria_GC_GetPlayerControllerFromPlayer(este);
    if (!controle) controle=uvria_tGame.times[este->time].controles[0];
    if (uvria_CPlayer_ActionCheckIsStillValidRange(este,128,8192,16)==1) {
        uvria_GPA_KickFinish(controle,este,este->time,este->numero);
    } else if (este->angulo_queda!=-1) {
        (void)uvria_CPlayer_GetAnimData(este);
        uvria_CPlayer_Fell(este,(este->angulo_queda+8192)&16383,false);
    }
}

/* _ZN7CPlayer18UpdateActionGKSaveEi @002f7b98
*/
void uvria_CPlayer_UpdateActionGKSave(uvria_CPlayer_3 *este,int tempo)
{
    if (este->acao_bloqueada) return;
    int distancia=uvria_XMATH_Distance3D(&este->ponto_defesa,&uvria_cBall.posicao);
    if ((int32_t)((uint32_t)distancia+tempo)<(int32_t)((uint32_t)uvria_cBall.alcance+4096)) {
        este->proxima_acao=7;
        este->muda_acao=true;
    } else if (uvria_tGame.modo==1) {
        const uvria_AnimJogador_3 *anim=uvria_CPlayer_GetAnimData(este);
        if (este->angulo_queda>=0 && anim->tipo==2 && (anim->bandeiras&2))
            uvria_CPlayer_Fell(este,este->angulo_queda,false);
    }
}

UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimJogador_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN12CAnimManager8GetStateEi) extern int uvria_CAnimManager_GetState(int animacao);
void uvria_CPlayer_SetAnim(uvria_CPlayer_3 *j,int id);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_3 *j,int rot,bool direto);
void uvria_CPlayer_SetAnimFromStateLoco(uvria_CPlayer_3 *j,int a,int b,int ritmo);
void uvria_CPlayer_SetAnimFromStateGen(uvria_CPlayer_3 *j,int a,int b,int ritmo);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_CPlayer_3 *j,int estado,int rot,int c);
UVRIA_JOGO(_ZN7CPlayer11ClearActionEv) extern void uvria_CPlayer_ClearAction(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN9CDataBase18GetPlayerDataStatsE15EPlayerStatType) extern uvria_TPlayerDataStats *uvria_CDataBase_GetPlayerDataStats(int atributo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int de,int ate,int minimo,int maximo);
void uvria_CPlayer_UpdateSprint(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdateUrgency(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdateFace(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer14UpdateMovementEv) extern void uvria_CPlayer_UpdateMovement(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdateAnimation(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdatePosVel(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdateAction(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer9UpdateRotEv) extern void uvria_CPlayer_UpdateRot(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer13UpdateHeadRotEv) extern void uvria_CPlayer_UpdateHeadRot(uvria_CPlayer_3 *j);
void uvria_CPlayer_UpdateDribbleFootTilt(uvria_CPlayer_3 *j);

/* _ZN7CPlayer6UpdateEv @002f5188
*/
void uvria_CPlayer_Update(uvria_CPlayer_3 *este)
{
    if (este->trava_estado) { este->posicao.x=0x3f0000; return; }
    uvria_CPlayer_UpdateSprint(este);
    uvria_CPlayer_UpdateUrgency(este);
    uvria_CPlayer_UpdateFace(este);
    uvria_CPlayer_UpdateMovement(este);
    uvria_CPlayer_UpdateAnimation(este);
    uvria_CPlayer_UpdatePosVel(este);
    uvria_CPlayer_UpdateAction(este);
    uvria_CPlayer_UpdateRot(este);
    este->pos_futura.x=(int32_t)((uint32_t)este->posicao.x+15u*este->velocidade.x);
    este->pos_futura.y=(int32_t)((uint32_t)este->posicao.y+15u*este->velocidade.y);
    uvria_CPlayer_UpdateHeadRot(este);
    uvria_CPlayer_UpdateDribbleFootTilt(este);
    este->face=-1;
    este->rot_destino=-1;
    ++este->quadros;
    este->novo_quadro=0;
}

/* _ZN7CPlayer10GetTrueRotEv @002f9638
*/
uint16_t uvria_CPlayer_GetTrueRot(uvria_CPlayer_3 *este)
{
    const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[este->animacao];
    int rot=este->rot;
    if ((uint32_t)este->quadro+(uint32_t)este->passo >= a->quadro_livre)
        rot+=a->rot_final;
    else if (este->quadro<=este->passo)
        rot+=a->rot_inicial;
    else {
        int q=(int32_t)((uint32_t)a->total_giros*este->quadro)/65536;
        int i=q/a->intervalo, resto=q-i*a->intervalo;
        int media=(a->giros[i]*(a->intervalo-resto)+a->giros[i+1]*resto)/a->intervalo;
        rot+=8*media;
    }
    return (uint16_t)(rot&16383);
}

/* _ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii @002fabe0
*/
void uvria_CPlayer_GetAnimActionPoint(uvria_CPlayer_3 *este,uvria_TPoint *destino,uvria_AnimJogador_3 *anim,int rot,int indice)
{
    const uvria_PontoAcao_3 *p=&anim->pontos[indice];
    float ang=(float)((2u*((uint32_t)p->rot+rot))&0x7ffe)*3.14159274f*0.00006103515625f;
    int raio=(int32_t)((uint32_t)este->escala*(uint32_t)p->distancia)/1024;
    int seno=(int)((double)sinf(ang)*16384.0);
    destino->x=(int32_t)((uint32_t)seno*(uint32_t)raio)/32;
    int cosseno=(int)((double)cosf(ang)*16384.0);
    destino->y=-((int32_t)((uint32_t)cosseno*(uint32_t)raio)/32);
}

/* _ZN7CPlayer12SetNextStateEP9TAnimData @002f9060
*/
void uvria_CPlayer_SetNextState(uvria_CPlayer_3 *este,uvria_AnimJogador_3 *anim)
{
    if (anim->bandeiras&0x8000) {
        int q=0;
        este->estado=anim->seguinte;
        if (este->estado==0 || este->estado==4) {
            if (!este->estado && este->rot_destino!=-1) {este->estado=4; q=8192;}
            uvria_CPlayer_SetAnimFromStateLoco(este,-1,-1,384);
        } else uvria_CPlayer_SetAnimFromStateGen(este,-1,-1,0);
        este->quadro=q;
    } else if (anim->bandeiras&0x4000) {
        const uvria_AnimJogador_3 *atual=&uvria_CAnimManager_s_tAnimData[este->animacao];
        este->estado=uvria_CAnimManager_GetState(atual->seguinte);
        uvria_CPlayer_SetAnim(este,atual->seguinte);
        uvria_CPlayer_SetRot(este,este->rot,false);
    }
}

static int uvria_le_atributo_3(const uvria_CPlayer_3 *j,int atr)
{
    switch(atr) {
    case 1:return j->atributos[1]; case 2:return j->atributos[7]; case 3:return j->atributos[6];
    case 4:return j->atributos[8]; case 5:return j->atributos[10];case 6:return j->atributos[9];
    case 7:return j->atributos[11];case 8:return j->atributos[4];case 9:return j->atributos[3];
    case 10:return j->atributos[5];case 11:return j->atributos[12];case 12:return j->atributos[13];default:return j->atributos[14];}
}

/* _ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii @002f636c
*/
int uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer_3 *este,int atributo,int de,int ate,int minimo,int maximo,int valor)
{
    const uvria_TPlayerDataStats *dados=uvria_CDataBase_GetPlayerDataStats(atributo);
    int atual=0;
    if (minimo==-1||maximo==-1) {
        if ((unsigned)atributo-1u>=13) return de;
        minimo=dados->minimo; maximo=dados->maximo;
        atual=uvria_le_atributo_3(este,atributo);
    }
    return uvria_XMATH_InterpolateClamp(valor==-1?atual:valor,minimo,maximo,de,ate);
}

/* _ZN7CPlayer4FellEib @002fd0f8
*/
bool uvria_CPlayer_Fell(uvria_CPlayer_3 *este,int rot,bool direto)
{
    (void)direto;
    if ((unsigned)este->estado-11u<2 || este->estado==9) return false;
    if (este->estado==13) {
        const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
        if ((a->bandeiras&0x4000) && uvria_CAnimManager_s_tAnimData[a->seguinte].estado==12) return false;
    }
    uvria_CPlayer_NewPlayerStateX(este,11,rot,0);
    este->espera=este->numero ? (int16_t)(uvria_XSYS_Random(uvria_XSYS_Random(900))+30) : 1;
    uvria_CPlayer_SetRot(este,este->rot,false);
    este->velocidade=(uvria_TPoint3D){0,0,-196};
    uvria_CPlayer_ClearAction(este);
    este->posicao.z=0;este->cabeca_presa=0;este->cansaco=0;
    return true;
}

typedef struct {
    uint16_t id; uint8_t d2[0x4d], altura, d50[7], atributos[14], d65[3]; int32_t peso;
} uvria_FichaJogador_3;
UVRIA_LAYOUT_FIXO(uvria_FichaJogador_3,peso,0x68);
typedef struct { uvria_TPoint3D posicao;uint8_t d0c[24]; int32_t forca; } uvria_QuadroBola_3;
typedef struct { uint8_t d0[0xec];int32_t inicio;uvria_QuadroBola_3 trajeto[320]; } uvria_ProjecaoJogador_3;
UVRIA_TAMANHO_FIXO(uvria_ProjecaoJogador_3,0x32f0);
UVRIA_JOGO(cBallProj) extern uvria_ProjecaoJogador_3 uvria_cBallProj;
void uvria_CPlayer_ControlFinish(uvria_CPlayer_3 *este,int rot,int time,int numero);
int uvria_CPlayer_Trip(uvria_CPlayer_3 *este,int tipo,int rot);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer_3 *este,int urgencia);
int uvria_CPlayer_GetCurrentRunSpeed(uvria_CPlayer_3 *este);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_ProjecaoJogador_3 *este,uvria_TPoint3D *ponto,int tempo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
void uvria_CPlayer_UpdateActionSlideTackleX(uvria_CPlayer_3 *este,int tempo);

/* _ZN7CPlayer19UpdateActionControlEi @002f812c
*/
void uvria_CPlayer_UpdateActionControl(uvria_CPlayer_3 *este,int tempo)
{
    (void)tempo;
    if (este->acao_bloqueada) return;
    uvria_ControleJogador_3 *controle=uvria_GC_GetPlayerControllerFromPlayer(este);
    uvria_TimeControle_3 *time=&uvria_tGame.times[este->time];
    if (!controle) controle=time->controles[0];
    for (int i=0;i<time->total;i++)
        if (time->controles[i]->numero==este->numero) { controle=time->controles[i]; break; }
    if (uvria_CPlayer_ActionCheckIsStillValidRange(este,64,8192,16)==1)
        uvria_CPlayer_ControlFinish(este,controle->rot,este->time,este->numero);
    else uvria_CPlayer_Trip(este,0,este->rot_controle);
}
static void uvria_configura_jogador(uvria_CPlayer_3 *j,int time,int numero,uvria_FichaJogador_3 *f,int padrao)
{
    j->time=time; j->numero=numero; j->id=f->id;
    j->atributos[8]=f->atributos[6]; j->peso=f->peso;
    j->atributos[2]=f->atributos[4]; j->atributos[3]=f->atributos[5];
    j->atributos[0]=f->atributos[0];
    j->atributos[7]=(int32_t)((uint32_t)f->peso*f->atributos[2])/37500;
    j->atributos[6]=(int32_t)((uint32_t)f->peso*f->atributos[1])/37500;
    if (f->peso<18375) {j->atributos[6]=padrao;j->atributos[7]=padrao;}
    j->atributos[10]=f->atributos[9];j->atributos[9]=f->atributos[8];
    j->atributos[11]=f->atributos[7];j->atributos[4]=f->atributos[11];j->atributos[5]=f->atributos[10];
    j->atributos[13]=f->atributos[13];j->atributos[12]=f->atributos[12];j->atributos[1]=f->atributos[3];
    j->escala=(f->altura*512u)/91u;
    uvria_CPlayer_SetUrgency(j,2048);
}
/* _ZN7CPlayer11SetupPlayerEiiP11TPlayerInfo @002f6134
*/
void uvria_CPlayer_SetupPlayer(uvria_CPlayer_3 *este,int time,int numero,uvria_FichaJogador_3 *ficha)
{ uvria_configura_jogador(este,time,numero,ficha,50); }
/* _ZN7CPlayer11SetupGoallyEiP11TPlayerInfo @002f602c
*/
void uvria_CPlayer_SetupGoally(uvria_CPlayer_3 *este,int time,uvria_FichaJogador_3 *ficha)
{ uvria_configura_jogador(este,time,0,ficha,80); }

/* _ZN7CPlayer11GetRunSpeedEv @002ff040
*/
int uvria_CPlayer_GetRunSpeed(uvria_CPlayer_3 *este)
{
    const uvria_AnimJogador_3 *anim=uvria_CPlayer_GetAnimData(este); int v;
    if (este->estado==3 || este->estado==15) {
        v=3471;
        if (!este->constante) {
            int fadiga=este->cansaco>>3;
            int ajuste=este->atributos[7]-(fadiga<6?fadiga:6);
            v=uvria_CPlayer_AttributeInterpolate_Internal(este,2,3204,3738,-1,-1,ajuste);
        }
    } else {
        v=uvria_CPlayer_GetCurrentRunSpeed(este);
        if (este->cabeca_presa && (este->tempo_bola>>15)<3)
            v=(int32_t)((uint32_t)v*uvria_CPlayer_AttributeInterpolate_Internal(este,4,940,993,-1,-1,-1))/1024;
        if ((unsigned)este->estado-4u<3 && este->queda==40) return v;
    }
    return (int32_t)((uint32_t)v*anim->velocidade)/52;
}
/* _ZN7CPlayer23UpdateActionSlideTackleEi @002f7400
 * O argumento tempo de SlideTackleX não é lido: a original sobrescreve r1 logo após GetAnimData.
*/
void uvria_CPlayer_UpdateActionSlideTackle(uvria_CPlayer_3 *este,int tempo)
{
    if (uvria_tGame.modo!=1) return;
    if (!este->acao_bloqueada &&
        (int32_t)((uint32_t)tempo+uvria_XMATH_Distance3D(&este->ponto_defesa,&uvria_cBall.posicao))<=8192) {
        este->proxima_acao=13; este->muda_acao=1;
    }
    uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,(int8_t)este->acao_bloqueada);
    if (uvria_XMATH_Distance((const uvria_TPoint *)&p,(const uvria_TPoint *)&este->ponto_defesa)<=32768) {
        este->alvo.x=(int32_t)((uint32_t)este->alvo.x+p.x-este->ponto_defesa.x);
        este->alvo.y=(int32_t)((uint32_t)este->alvo.y+p.y-este->ponto_defesa.y);
        este->ponto_defesa.x=p.x;este->ponto_defesa.y=p.y;
    }
    uvria_CPlayer_UpdateActionSlideTackleX(este,tempo);
    if (!este->acao_bloqueada) {
        este->tipo_acao=16; este->acao_bloqueada=(int32_t)(65536u-este->quadro)/este->passo;
    }
}

UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN7CPlayer11IsSprintingEv) extern bool uvria_CPlayer_IsSprinting(uvria_CPlayer_3 *este);
void uvria_CPlayer_GetRootBoneOfs(uvria_CPlayer_3 *este,uvria_TPoint *saida,const uvria_AnimJogador_3 *anim);
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_CPlayer_3 *este);
UVRIA_JOGO(_ZN12CAnimManager20GetBoneWorldPositionEiP8TPoint3Di) extern void uvria_CAnimManager_GetBoneWorldPosition(int osso,uvria_TPoint3D *p,int escala);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);

/* _ZN7CPlayer12UpdateSprintEv @002f5244
 * O mutante que admite o estado 6 no primeiro limite não muda o resultado: 0x3a não contém o bit 6.
*/
void uvria_CPlayer_UpdateSprint(uvria_CPlayer_3 *este)
{
    if(uvria_NIS_Active(false)) return;
    if(!uvria_CPlayer_IsSprinting(este) && este->urgencia_destino<=2048) {
        if(!este->estado || (uvria_tGame.quadro&1)) ++este->reserva_sprint;
        if(este->reserva_sprint>540) este->reserva_sprint=540;
    } else if(este->reserva_sprint && (unsigned)este->estado<=5 && ((1u<<este->estado)&0x3a))
        --este->reserva_sprint;
    else uvria_CPlayer_SetUrgency(este,2048);
    if(este->estado==4) {
        int rot=((uvria_CPlayer_GetAnimData(este)->rot_corrida+8192)&16383)-8192;
        if((rot< -4096 || rot>4096) && uvria_CPlayer_IsSprinting(este)==1 && este->urgencia_destino>2048)
            uvria_CPlayer_SetUrgency(este,2048);
    }
}

/* _ZN7CPlayer19ActionTendSetupDestE8TPoint3D @002f8940
*/
void uvria_CPlayer_ActionTendSetupDest(uvria_CPlayer_3 *este,uvria_TPoint3D destino)
{
    const uvria_AnimJogador_3 *anim=uvria_CPlayer_GetAnimData(este);
    const uvria_PontoAcao_3 *p=&anim->pontos[este->indice_ponto];
    float ang=(float)((2u*(p->rot+(uint16_t)este->rot_destino))&32766)*3.14159274f*0.00006103515625f;
    int raio=(int32_t)((uint32_t)este->escala*p->distancia)/1024;
    este->ponto_defesa=destino;
    int seno=(int)((double)sinf(ang)*16384.0);
    este->alvo.x=(int32_t)((uint32_t)destino.x-(int32_t)((uint32_t)seno*raio)/32);
    int cosseno=(int)((double)cosf(ang)*16384.0);
    este->alvo.y=(int32_t)((uint32_t)destino.y+(int32_t)((uint32_t)cosseno*raio)/32);
    este->alvo.z=(int32_t)((uint32_t)destino.z-(uint32_t)p->altura*este->escala);
    if(anim->raiz) {uvria_TPoint deslocamento;uvria_CPlayer_GetRootBoneOfs(este,&deslocamento,anim);}
    este->origem=(uvria_TPoint){este->posicao.x,este->posicao.y};
}

/* _ZN7CPlayer18GetCurrentRunSpeedEv @002feefc
*/
int uvria_CPlayer_GetCurrentRunSpeed(uvria_CPlayer_3 *este)
{
    int u=este->urgencia;
    if(este->constante) return u<=2048 ? 801+(u*2670)/2048 : 3471+((u-2048)*667)/2048;
    int perda=este->cansaco>>3, ajuste=este->atributos[7]-(perda<6?perda:6), ini,fim;
    if(u<=2048) {
        ini=uvria_CPlayer_AttributeInterpolate_Internal(este,2,801,801,-1,-1,ajuste);
        fim=uvria_CPlayer_AttributeInterpolate_Internal(este,2,3204,3738,-1,-1,ajuste);
        u=este->urgencia;
    } else {
        ini=uvria_CPlayer_AttributeInterpolate_Internal(este,2,3204,3738,-1,-1,ajuste);
        fim=uvria_CPlayer_AttributeInterpolate_Internal(este,2,3738,4539,-1,-1,ajuste);
        u=este->urgencia-2048;
    }
    return (int32_t)((uint32_t)ini+(int32_t)((uint32_t)u*((uint32_t)fim-ini))/2048);
}

/* _ZN7CPlayer21UpdateDribbleFootTiltEv @002f59dc
*/
void uvria_CPlayer_UpdateDribbleFootTilt(uvria_CPlayer_3 *este)
{
    if(este->cabeca_presa && este->estado==4) {
        if(este->proxima_acao==10) {este->inclinacao=-1280;return;}
        if(este->proxima_acao==13) {este->inclinacao=1280;return;}
        uvria_CAnimManager_ApplyBoneAnimation(este);
        uvria_TPoint3D p;
        const uvria_TPoint *bola=(const uvria_TPoint *)&uvria_cBall.posicao;
        uvria_CAnimManager_GetBoneWorldPosition(24,&p,este->escala);
        if(uvria_XMATH_DistanceSq(bola,(const uvria_TPoint *)&p)<=400) {
            int d=uvria_XMATH_Distance(bola,(const uvria_TPoint *)&p);
            este->inclinacao=uvria_XMATH_InterpolateClamp(d,20480,15360,0,1280);
            return;
        }
        uvria_CAnimManager_GetBoneWorldPosition(8,&p,este->escala);
        if(uvria_XMATH_DistanceSq(bola,(const uvria_TPoint *)&p)<=400) {
            int d=uvria_XMATH_Distance(bola,(const uvria_TPoint *)&p);
            este->inclinacao=(int16_t)(0u-(uint32_t)uvria_XMATH_InterpolateClamp(d,20480,15360,0,1280));
        }
    }
    este->inclinacao/=2;
}

/* _ZN7CPlayer28ActionCheckIsStillValidRangeEiii @002f8738
*/
int uvria_CPlayer_ActionCheckIsStillValidRange(uvria_CPlayer_3 *este,int limite,int altura,int distancia)
{
    const uvria_AnimJogador_3 *anim=uvria_CPlayer_GetAnimData(este);
    const uvria_TPoint *prev=(const uvria_TPoint *)&este->ponto_defesa,*bola=(const uvria_TPoint *)&uvria_cBall.posicao;
    int indice=este->indice_ponto;
    if(uvria_XMATH_DistanceSq(prev,bola)>limite) {uvria_XMATH_DistanceSq(prev,bola);return 0;}
    uvria_TPoint3D alvo=este->alvo;
    if(anim->raiz) {
        int quadro=este->quadro;uvria_TPoint deslocamento;
        uvria_CPlayer_GetRootBoneOfs(este,&deslocamento,anim);
        alvo.x=(int32_t)((uint32_t)alvo.x+deslocamento.x);alvo.y=(int32_t)((uint32_t)alvo.y+deslocamento.y);
        este->quadro=quadro;
    }
    uvria_XMATH_DistanceSq(prev,bola);
    int d=uvria_XMATH_DistanceSq((const uvria_TPoint *)&alvo,(const uvria_TPoint *)&este->posicao);
    uvria_XMATH_DistanceSq((const uvria_TPoint *)&alvo,(const uvria_TPoint *)&este->posicao);
    if(d>distancia) return 0;
    int z=(int32_t)((uint32_t)uvria_cBall.posicao.z-este->posicao.z-(uint32_t)este->escala*anim->pontos[indice].altura);
    return z<=altura && z>(int32_t)(0u-2u*(uint32_t)altura);
}

typedef struct { int16_t id_anim; } uvria_IndiceAnim_3;
typedef struct { uint8_t d0[8]; uvria_IndiceAnim_3 *indices; } uvria_GrupoAnim_3;
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_GrupoAnim_3 *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_ZN12CAnimManager21StateInfoGetAnimCountEi) extern int uvria_CAnimManager_StateInfoGetAnimCount(int estado);
int uvria_CPlayer_ActionTend(uvria_CPlayer_3 *este,int tempo,uvria_TPoint3D *posicao);
UVRIA_JOGO(_ZN7CPlayer30UpdateActionConservativeTackleEi) extern void uvria_CPlayer_UpdateActionConservativeTackle(uvria_CPlayer_3 *este,int tempo);
void uvria_CPlayer_UpdateActionDribble(uvria_CPlayer_3 *este,int tempo);
void uvria_CPlayer_UpdateActionDeek(uvria_CPlayer_3 *este,int tempo);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int numero,bool ativo,int tipo,const char *texto);
int uvria_CPlayer_SetAnimTurn(uvria_CPlayer_3 *este,int rot,int tipo,uvria_TActionSetup *acao);

/* _ZN7CPlayer19SetAnimFromStateGenEiii @002f9d74
*/
void uvria_CPlayer_SetAnimFromStateGen(uvria_CPlayer_3 *este,int rot,int tipo,int mascara)
{
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(este->estado);
    unsigned total=uvria_CAnimManager_StateInfoGetAnimCount(este->estado);
    uvria_cBall.marcador=-98;
    if(rot==-2) rot=este->rot;
    int melhor=-1,menor=0x7fffffff;
    for(unsigned i=0;i<total;i++) {
        int id=grupo->indices[i].id_anim; const uvria_AnimJogador_3 *anim=&uvria_CAnimManager_s_tAnimData[id];
        unsigned exigidos=(uint32_t)mascara>>16;
        if((anim->bandeiras&exigidos)!=exigidos || (anim->bandeiras&(uint16_t)mascara)) continue;
        uint32_t pontos=uvria_XSYS_Random(32);
        if(rot>=0) {
            int delta=(int)(((uint32_t)rot+8192-este->rot-anim->rot_corrida)&16383u)-8192;
            pontos+=8u*(delta<0?-delta:delta);
        }
        int dif=(int32_t)((uint32_t)tipo-anim->tipo);
        pontos+=16384u*(dif<0?0u-(unsigned)dif:(unsigned)dif);
        if((int32_t)pontos<menor) { melhor=id;menor=(int32_t)pontos; }
    }
    uvria_CPlayer_SetAnim(este,melhor);
}

/* _ZN7CPlayer12UpdateActionEv @002f648c
*/
void uvria_CPlayer_UpdateAction(uvria_CPlayer_3 *este)
{
    if(!este->tipo_acao) return;
    int tempo=0;
    if(este->acao_bloqueada) {
        uvria_CPlayer_SetRot(este,este->rot_acao,false);
        tempo=uvria_CPlayer_ActionTend(este,(int8_t)este->acao_bloqueada,0);
        --este->acao_bloqueada;
    }
    switch(este->tipo_acao) {
      case 1: case 2: case 3: case 4: case 5: case 6: uvria_CPlayer_UpdateActionKick(este,tempo);break;
      case 7: uvria_CPlayer_UpdateActionControl(este,tempo);break;
      case 8: uvria_CPlayer_UpdateActionConservativeTackle(este,tempo);break;
      case 9: uvria_CPlayer_UpdateActionSlideTackle(este,tempo);break;
      case 10:
        if(este->acao_bloqueada) return;
        uvria_cBall.velocidade=este->chute_vel;uvria_cBall.giro=este->chute_giro;
        uvria_GL_SetTouch(este->time,este->numero,true,5,"gk kick");break;
      case 11: uvria_CPlayer_UpdateActionGKSave(este,tempo);break;
      case 12: case 15: uvria_CPlayer_UpdateActionDribble(este,tempo);break;
      case 14: uvria_CPlayer_UpdateActionDeek(este,tempo);break;
      case 16: uvria_CPlayer_UpdateActionSlideTackleX(este,tempo);break;
      default: este->tipo_acao=0;este->acao_bloqueada=0;break;
    }
    if(!este->acao_bloqueada) este->tipo_acao=0;
}

/* _ZN7CPlayer14GetActionPointEP8TPoint3D @002facc0
*/
void uvria_CPlayer_GetActionPoint(uvria_CPlayer_3 *este,uvria_TPoint3D *saida)
{
    const uvria_AnimJogador_3 *anim=&uvria_CAnimManager_s_tAnimData[este->animacao];
    const uvria_PontoAcao_3 *p=&anim->pontos[0];
    float ang=(float)((2u*(p->rot+este->rot))&32766)*3.14159274f*0.00006103515625f;
    int r=(int32_t)((uint32_t)este->escala*p->distancia)/1024;
    int seno=(int)((double)sinf(ang)*16384.0);
    saida->x=(int32_t)((uint32_t)seno*r)/32;
    int cosseno=(int)((double)cosf(ang)*16384.0);
    saida->y=-((int32_t)((uint32_t)cosseno*r)/32);
    if(anim->raiz&&este->quadro) {
        uvria_TPoint d;uvria_CPlayer_GetRootBoneOfs(este,&d,anim);
        saida->x=(int32_t)((uint32_t)saida->x-d.x);saida->y=(int32_t)((uint32_t)saida->y-d.y);
    }
    saida->z=(int32_t)((uint32_t)este->escala*p->altura);
    saida->x=(int32_t)((uint32_t)saida->x+este->posicao.x);
    saida->y=(int32_t)((uint32_t)saida->y+este->posicao.y);
    saida->z=(int32_t)((uint32_t)saida->z+este->posicao.z);
}

/* _ZN7CPlayer4TurnEib @003019cc
 * SetAnimTurn conserva r0,r1,r2; r3 não é consumido antes da chamada de StateInfoGet.
*/
bool uvria_CPlayer_Turn(uvria_CPlayer_3 *este,int angulo,bool forca)
{
    (void)angulo;
    if(este->estado==6 || (este->cabeca_presa&&!forca) || (uvria_tGame.modo==3&&!este->numero) ||
       (!este->estado&&este->espera_giro<15)) return false;
    int rot=este->rot_destino,tipo;
    if(rot==-1) { rot=este->face;tipo=(!este->estado&&este->queda==6)?0:2; }
    else {
        int32_t q=(int32_t)((uint32_t)este->velocidade.x*este->velocidade.x+
            (uint32_t)este->velocidade.y*este->velocidade.y+(uint32_t)este->velocidade.z*este->velocidade.z);
        int m=(int32_t)sqrt((double)(float)q);
        tipo=este->urgencia_destino<1365?4:(m>1499?8:12);
    }
    if(uvria_CPlayer_SetAnimTurn(este,rot,tipo,0)!=1) return false;
    (void)uvria_CPlayer_GetAnimData(este);uvria_CPlayer_SetRot(este,rot,false);
    este->velocidade.x/=2;este->velocidade.y/=2;
    este->urgencia=(este->urgencia+este->urgencia_destino)/2;
    return true;
}
static int uvria_dist_bloqueio_3(uvria_TPoint p,const uvria_TPoint3D *j)
{
    int x=(int32_t)((uint32_t)p.x-j->x)/256,y=(int32_t)((uint32_t)p.y-j->y)/256;
    return (int32_t)sqrt((double)(float)(int32_t)((uint32_t)x*x+(uint32_t)y*y))/4;
}
/* _ZN7CPlayer15CheckBlockedOffEPS_6TPoint @002ffb4c
*/
bool uvria_CPlayer_CheckBlockedOff(uvria_CPlayer_3 *este,uvria_CPlayer_3 *outro,uvria_TPoint ponto)
{
    int d1=uvria_dist_bloqueio_3(ponto,&outro->posicao),d=uvria_dist_bloqueio_3(ponto,&este->posicao);
    if(d1>=d) return false;
    int x=(int32_t)((uint32_t)este->posicao.x-ponto.x)/1024, y=(int32_t)((uint32_t)este->posicao.y-ponto.y)/1024;
    int ox=(int32_t)((uint32_t)outro->posicao.x-ponto.x)/1024, oy=(int32_t)((uint32_t)outro->posicao.y-ponto.y)/1024;
    int proj=(int32_t)((uint32_t)x*ox+(uint32_t)y*oy)/d;
    int cruz=(int32_t)((uint32_t)x*oy-(uint32_t)y*ox)/d;
    return proj>=-15 && proj<d && (cruz<0?(int32_t)(0u-(uint32_t)cruz):cruz)<16;
}

UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_ControleJogador_3 *controle,bool total);
void uvria_CPlayer_ApplyRootBoneOfs(uvria_CPlayer_3 *este,uvria_AnimJogador_3 *anim,int quadro);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);

/* _ZN7CPlayer21NewPlayerStateDataNISEiiii @002ff9a8
*/
void uvria_CPlayer_NewPlayerStateDataNIS(uvria_CPlayer_3 *este,int tipo,int fase,int mascara,int direcao)
{
    if(este->trava_estado) return;
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(15);
    int n=uvria_CAnimManager_StateInfoGetAnimCount(15);
    if(este->estado==15) {
        const uvria_AnimJogador_3 *atual=&uvria_CAnimManager_s_tAnimData[este->animacao];
        if(atual->tipo==tipo && atual->fase>=fase) return;
    }
    int melhor=0;uint8_t peso=0;
    for(int i=0;i<n;i++) {
        int id=grupo->indices[i].id_anim; const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[id];
        if(a->tipo!=tipo || (fase!=-1&&a->fase!=fase) || (mascara&&!(mascara&a->bandeiras)) ||
           (direcao&&(int16_t)a->rot_corrida!=(int)((direcao&15)*1024))) continue;
        int r=uvria_XSYS_Random(254);
        if((int)peso<=r) {peso=(uint8_t)((uint32_t)r+1u);melhor=grupo->indices[i].id_anim;}
    }
    este->estado=15;uvria_CPlayer_SetAnim(este,melhor);
}

/* _ZN7CPlayer14GetRootBoneOfsEP6TPointP9TAnimData @002f9f60
*/
void uvria_CPlayer_GetRootBoneOfs(uvria_CPlayer_3 *este,uvria_TPoint *saida,const uvria_AnimJogador_3 *anim)
{
    if(!(anim->bandeiras&4096)) {saida->x=saida->y=0;return;}
    int intervalo=anim->intervalo,q=(int32_t)((uint32_t)anim->total_giros*este->quadro)/65536;
    int i=q/intervalo, resto=q-i*intervalo;
    const int16_t *p=&anim->raiz[2*i];
    int tx=(int32_t)(381u*((uint32_t)p[0]*(intervalo-resto)+(uint32_t)p[2]*resto))/(intervalo*16);
    int ty=(int32_t)(381u*((uint32_t)p[1]*(intervalo-resto)+(uint32_t)p[3]*resto))/(intervalo*16);
    float a=(float)(2*(int)este->rot-8192)*3.14159274f*0.00006103515625f;
    int seno=(int)((double)sinf(a)*16384.0)/2,coseno=(int)((double)cosf(a)*16384.0)/2;
    int x=(int32_t)((uint32_t)tx*este->escala)/1024, y=(int32_t)((uint32_t)ty*este->escala)/1024;
    saida->x=(int32_t)((uint32_t)coseno*x-(uint32_t)seno*y)/8192;
    saida->y=(int32_t)((uint32_t)seno*x+(uint32_t)coseno*y)/8192;
}

/* _ZN7CPlayer4TripEii @002fd1ec
*/
int uvria_CPlayer_Trip(uvria_CPlayer_3 *este,int tipo,int rot)
{
    if((unsigned)este->estado<=13) {
        if((1u<<este->estado)&0x1a80u) return 0;
        if(este->estado==13) {
            const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
            if((a->bandeiras&16384) && uvria_CAnimManager_s_tAnimData[a->seguinte].estado==12) return 0;
        }
    }
    este->cansaco=0;este->cabeca_presa=0;
    uvria_CPlayer_NewPlayerStateX(este,7,rot,tipo);
    uvria_CPlayer_SetRot(este,este->rot,false);uvria_CPlayer_ClearAction(este);
    este->velocidade=(uvria_TPoint3D){0,0,0};
    for(int t=0;t<2;t++)
        for(int i=0;i<uvria_tGame.times[t].total;i++) {
            uvria_ControleJogador_3 *controle=uvria_tGame.times[t].controles[i];
            if(controle->jogador_ativo==este) uvria_GC_ControllerZero(controle,false);
        }
    return 1;
}
static bool uvria_serve_anim_3(const uvria_AnimJogador_3 *a,int tipo,int fase,int mascara)
{ return a->tipo==tipo && (fase==-1 || a->fase==fase) && (!mascara || (a->bandeiras&(unsigned)mascara)==(unsigned)mascara); }

/* _ZN7CPlayer18NewPlayerStateDataEiiii @002ff7f8
 * A seleção sorteia um índice entre zero e o número de animações aceitas (exclusivo).
*/
void uvria_CPlayer_NewPlayerStateData(uvria_CPlayer_3 *este,int estado,int tipo,int fase,int mascara)
{
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(estado);
    int n=uvria_CAnimManager_StateInfoGetAnimCount(estado);
    if(este->trava_estado) return;
    if(este->estado==estado) {
        const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[este->animacao];
        if(a->tipo==tipo && a->fase>=fase) return;
    }
    int quantos=0;
    for(int i=0;i<n;i++) if(uvria_serve_anim_3(&uvria_CAnimManager_s_tAnimData[grupo->indices[i].id_anim],tipo,fase,mascara)) ++quantos;
    if(quantos) {
        int sorteio=uvria_XSYS_Random(quantos);
        for(int i=0,ordem=0;;i++) {
            int id=grupo->indices[i].id_anim;
            if(uvria_serve_anim_3(&uvria_CAnimManager_s_tAnimData[id],tipo,fase,mascara) && ordem++==sorteio) {
                este->estado=estado;uvria_CPlayer_SetAnim(este,id);return;
            }
        }
    }
}

/* _ZN7CPlayer7AnimateEi @002f8c08
*/
void uvria_CPlayer_Animate(uvria_CPlayer_3 *este,int velocidade)
{
    int anterior=este->quadro, passo=este->passo;
    uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[este->animacao];
    int dobro=(int32_t)((uint32_t)velocidade*2);
    if(este->estado==4) passo=(int32_t)((uint32_t)(dobro/a->velocidade)*passo)/128;
    este->quadro=(int32_t)((uint32_t)anterior+passo);
    if(a->raiz) uvria_CPlayer_ApplyRootBoneOfs(este,a,anterior);
    if((uint32_t)este->quadro>65535) {
        if(!a->fim) este->quadro&=65535;
        else if(a->fim<0) {este->passo=-este->passo;este->quadro=este->quadro<0?0:65535;}
        else {este->quadro=anterior;uvria_CPlayer_SetNextState(este,a);}
    }
    if(!este->mistura) return;
    este->mistura-=1024;
    a=&uvria_CAnimManager_s_tAnimData[este->anim_mistura];
    passo=este->passo_mistura;
    if(a->estado==4) passo=(int32_t)((uint32_t)(dobro/a->velocidade)*passo)/128;
    este->quadro_mistura=(int32_t)((uint32_t)este->quadro_mistura+passo);
    if((uint32_t)este->quadro_mistura>65535) {
        if(!a->fim) este->quadro_mistura&=65535;
        else if(a->fim<0) {este->passo_mistura=-este->passo_mistura;este->quadro_mistura=este->quadro_mistura<0?0:65535;}
        else este->quadro_mistura=uvria_XMATH_Clamp(este->quadro_mistura,0,65535);
    }
}

UVRIA_JOGO(_ZN12CAnimManager22GetRootBoneInitialMoveEP6TPointiP7CPlayeri) extern void uvria_CAnimManager_GetRootBoneInitialMove(uvria_TPoint *p,int anim,uvria_CPlayer_3 *este,int rot);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer_3 *este,uvria_TPoint p);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
void uvria_CPlayer_GetRootBoneMove(uvria_CPlayer_3 *este,uvria_TPoint *p);

/* _ZN7CPlayer10UpdateIdleEv @002fd448
*/
void uvria_CPlayer_UpdateIdle(uvria_CPlayer_3 *este)
{
    if(este->anima_parado) return;
    if(!uvria_tGame.bloqueio_idle && uvria_tGame.etapa_idle>=6 && !este->estado) {
        unsigned tipo=(uint16_t)este->queda;
        if(tipo<=6 && ((1u<<tipo)&0x4c)) este->quadros_parado=0;
        else if(++este->quadros_parado>240) {
            if(!uvria_XSYS_Random(300) && !este->cabeca_presa) uvria_CPlayer_NewPlayerStateX(este,0,-1,11);
            else if(este->queda==1 || este->queda==6) uvria_CPlayer_NewPlayerStateX(este,0,-1,0);
        }
    } else if(este->estado==15 && este->queda==6) ++este->quadros_parado;
    else este->quadros_parado=0;
    if(uvria_tGame.modo==1 && uvria_tGame.fase_partida==1) {
        if(este->estado==15 && este->quadro>30*este->passo) uvria_CPlayer_NewPlayerStateX(este,0,-1,0);
        if(uvria_tGame.tempo_fase>60 && !este->estado && este->queda==2) uvria_CPlayer_NewPlayerStateX(este,0,-1,0);
    }
}
static int uvria_vel_pelo_atributo_3(uvria_CPlayer_3 *j,int de,int ate)
{
    int fadiga=j->cansaco>>3;
    return uvria_CPlayer_AttributeInterpolate_Internal(j,2,de,ate,-1,-1,j->atributos[7]-(fadiga<6?fadiga:6));
}
/* _ZN7CPlayer14SetUrgencyTimeEib @002ff18c
*/
void uvria_CPlayer_SetUrgencyTime(uvria_CPlayer_3 *este,int tempo,bool metade)
{
    int a=801,b=3471,c=4138;
    if(!este->constante) {
        a=uvria_vel_pelo_atributo_3(este,801,801);
        if(!este->constante) {
            b=uvria_vel_pelo_atributo_3(este,3204,3738);
            if(!este->constante) c=uvria_vel_pelo_atributo_3(este,3738,4539);
        }
    }
    if(metade) tempo/=2;
    /* Para tempo um, gravar um ou manter o valor é equivalente. */
    if(tempo>=1) tempo=1;
    int x=(int32_t)((uint32_t)este->destino.x-este->posicao.x)/256,y=(int32_t)((uint32_t)este->destino.y-este->posicao.y)/256;
    int32_t q=(int32_t)((uint32_t)x*x+(uint32_t)y*y);
    int d=(int32_t)((uint32_t)(int32_t)sqrt((double)(float)q)*256)/tempo;
    este->urgencia_destino=d<b?uvria_XMATH_InterpolateClamp(d,a,b,0,2048):uvria_XMATH_InterpolateClamp(d,b,c,2048,4096);
}
static int uvria_delta_angulo_3(int a,int b) {return (int)(((uint32_t)a+8192-b)&16383u)-8192;}
static int uvria_modulo_3(int x) {return x<0?(int32_t)(0u-(uint32_t)x):x;}

/* _ZN7CPlayer11SetAnimTurnEiiP12TActionSetup @003017e4
*/
int uvria_CPlayer_SetAnimTurn(uvria_CPlayer_3 *este,int rot,int tipo,uvria_TActionSetup *acao)
{
    (void)acao;
    int anterior=este->estado, melhor=-1,menor=0x7fffffff;
    este->estado=6;
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(6);
    unsigned n=uvria_CAnimManager_StateInfoGetAnimCount(este->estado);
    for(unsigned i=0;i<n;i++) {
        int id=grupo->indices[i].id_anim;const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[id];
        uint32_t nota=uvria_XSYS_Random(32);
        if(a->tipo!=tipo) continue;
        if(rot>=0) {
            int d=uvria_modulo_3(uvria_delta_angulo_3(rot,(uint32_t)este->rot+a->rot_corrida));
            if(d>2048) continue;
            nota+=128u*d;
        }
        if(tipo==8) {
            uvria_TPoint p;uvria_CAnimManager_GetRootBoneInitialMove(&p,id,este,rot);
            int x=(int32_t)((uint32_t)este->velocidade.x-(int32_t)(5u*(uint32_t)p.x)/4)/256;
            int y=(int32_t)((uint32_t)este->velocidade.y-(int32_t)(5u*(uint32_t)p.y)/4)/256;
            nota+=(uint32_t)x*x+(uint32_t)y*y;
        }
        if((int32_t)nota<menor) {menor=(int32_t)nota;melhor=id;}
    }
    if(melhor<0) {este->estado=anterior;return 0;}
    uvria_CPlayer_SetAnim(este,melhor);return 1;
}

/* _ZN7CPlayer10CheckAvoidEP6TPointii @002feb58
*/
bool uvria_CPlayer_CheckAvoid(uvria_CPlayer_3 *este,uvria_TPoint *ponto,int alcance,int limite)
{
    if((!este->numero&&uvria_tGame.modo==3) || (uint16_t)(este->rot_destino+3)>1) return false;
    const uvria_TPoint *pos=(const uvria_TPoint *)&este->posicao;
    int meta=uvria_XMATH_Distance(pos,&este->destino);
    int obstaculo=uvria_XMATH_Distance(pos,ponto);
    int separacao=uvria_XMATH_Distance(&este->destino,ponto);
    if(obstaculo>alcance && obstaculo>=meta && separacao>alcance) return false;
    int r1=uvria_CPlayer_GetRotPoint(este,este->destino), r2=uvria_CPlayer_GetRotPoint(este,*ponto);
    int delta=uvria_delta_angulo_3(r1,r2);
    int margem=uvria_XMATH_InterpolateClamp(obstaculo/1024,alcance/1024,(int32_t)(3u*(uint32_t)alcance)/1024,6144,0);
    if(margem>limite) margem=limite;
    if(uvria_modulo_3(delta)>=margem) return false;
    int novo=(int32_t)((uint32_t)r2+(delta<0?-margem:margem));
    este->destino=uvria_XMATH_PointProject(*pos,novo,meta);
    este->destino.x=uvria_XMATH_Clamp(este->destino.x,-0x128000,0x128000);
    este->destino.y=uvria_XMATH_Clamp(este->destino.y,-0x1b8000,0x1b8000);
    if(uvria_modulo_3(uvria_delta_angulo_3(novo,este->rot))>2048) {
        if(este->urgencia>2048) este->urgencia=2048;
        if(este->urgencia_destino>2048) este->urgencia_destino=2048;
    }
    return true;
}

/* _ZN7CPlayer7SetAnimEi @002f9168
*/
void uvria_CPlayer_SetAnim(uvria_CPlayer_3 *este,int id)
{
    if(uvria_CAnimManager_s_tAnimData[este->animacao].raiz) {
        uvria_CPlayer_GetRootBoneMove(este,(uvria_TPoint *)&este->velocidade);
        int32_t q=(int32_t)((uint32_t)este->velocidade.x*este->velocidade.x+(uint32_t)este->velocidade.y*este->velocidade.y+
            (uint32_t)este->velocidade.z*este->velocidade.z);
        if(q<0) (void)sqrtf((float)q);
    }
    int rot=este->rot;
    if(este->mistura>4096) {
        rot=uvria_CPlayer_GetTrueRot(este)-este->rot_mistura;
        este->animacao=este->anim_mistura;este->quadro=este->quadro_mistura;este->espera=este->espera_mistura;
        este->rot=rot;este->mistura=0;
    }
    este->rot=uvria_CPlayer_GetTrueRot(este);
    if(este->quadros<2) {este->mistura=0;este->rot_mistura=0;}
    else {
        este->anim_mistura=este->animacao;este->quadro_mistura=este->quadro;
        este->passo_mistura=este->passo;este->espera_mistura=este->espera;
        este->mistura=8192;este->rot_mistura=uvria_delta_angulo_3(este->rot,rot);
    }
    uvria_AnimJogador_3 *anim=&uvria_CAnimManager_s_tAnimData[id];
    este->animacao=id;este->quadro=0;este->queda=anim->tipo;
    if(este->estado==4) este->passo=(uint16_t)((uint32_t)anim->passo_base*(131072u/este->escala)>>7);
    else este->passo=anim->passo_base;
    if((!este->estado || (este->estado==4 && este->quadros<2)) && !anim->fim) este->quadro=uvria_XSYS_Random(65536);
    if(anim->rot_inicial) este->rot=(este->rot-anim->rot_inicial)&16383;
    if(anim->raiz) uvria_CPlayer_ApplyRootBoneOfs(este,anim,-1);
}

void uvria_CPlayer_UpdateTake(uvria_CPlayer_3 *este);
void uvria_CPlayer_UpdateAvoid(uvria_CPlayer_3 *este);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_3 *este);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio,uvria_TPoint *fim,int limite);
UVRIA_JOGO(_Z17ACT_ClearanceInitP11TControllerP7CPlayer8TPoint3D) extern int uvria_ACT_ClearanceInit(uvria_ControleJogador_3 *controle,uvria_CPlayer_3 *este,uvria_TPoint3D ponto);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z24BALL_PathGetNearestPoint6TPointPS_Pi) extern void uvria_BALL_PathGetNearestPoint(uvria_TPoint pos,uvria_TPoint *destino,int *tempo);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_CPlayer_3 *este,uvria_TPoint3D p);
UVRIA_JOGO(_ZN12CAnimManager15s_iStandardWalkE) extern int uvria_CAnimManager_s_iStandardWalk[4];
UVRIA_JOGO(_ZN12CAnimManager17s_iStandardSprintE) extern int uvria_CAnimManager_s_iStandardSprint[3];
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x,float inicio,float fim,float a,float b);
UVRIA_JOGO(_ZN14CPlayerManager13m_eFacingModeE) extern int uvria_CPlayerManager_m_eFacingMode;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_ProjecaoJogador_3 *este,uvria_TPoint *ponto,int tempo);

/* _ZN7CPlayer19UpdateBallReactionsEv @002fd67c
*/
void uvria_CPlayer_UpdateBallReactions(uvria_CPlayer_3 *este)
{
    uvria_CPlayer_UpdateTake(este);uvria_CPlayer_UpdateAvoid(este);
    if(!este->numero || uvria_tGame.modo!=1 || uvria_tGame.fase_partida!=1 || uvria_tGame.etapa_idle<=12 ||
       este->tipo_acao || uvria_tGame.espaco_time[este->time]>=196608 || uvria_modulo_3(este->posicao.y)<=0x1b0000 ||
       (este->tempo_bola>>16)>2 || uvria_PLY_ACT_OK(este)!=1) return;
    uvria_TPoint futuro={(int32_t)((uint32_t)uvria_cBall.posicao.x+60u*uvria_cBall.velocidade.x),
                         (int32_t)((uint32_t)uvria_cBall.posicao.y+60u*uvria_cBall.velocidade.y)};
    if(uvria_modulo_3(futuro.y)<=0x1b8000) return;
    uvria_XMATH_ClipVectorY((const uvria_TPoint *)&uvria_cBall.posicao,&futuro,futuro.y>0?0x1b8000:-0x1b8000);
    if(uvria_modulo_3(futuro.x)>=0x20000) return;
    uvria_TPoint3D p;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,12);
    uvria_ControleJogador_3 controle;
    controle.jogador_ativo=este;controle.tipo_chute=5;controle.ativo_chute=1;controle.rot_chute=este->rot;
    if(uvria_ACT_ClearanceInit(&controle,este,p)==2) este->tipo_acao=5;
    else if(uvria_modulo_3(p.y)>0x1b8000 && uvria_modulo_3((int32_t)((uint32_t)p.x-este->posicao.x))<0x8000) {
        este->estado=13;uvria_CPlayer_SetAnim(este,291);
    }
}
static int uvria_dist_q_3(int x,int y)
{ x/=1024;y/=1024;return (int32_t)((uint32_t)x*x+(uint32_t)y*y); }
static int uvria_rapidez_3(uvria_TPoint3D v)
{ return (int32_t)sqrt((double)(float)(int32_t)((uint32_t)v.x*v.x+(uint32_t)v.y*v.y+(uint32_t)v.z*v.z)); }

/* _ZN7CPlayer13UpdateUrgencyEv @002ff354
*/
void uvria_CPlayer_UpdateUrgency(uvria_CPlayer_3 *este)
{
    if(este->estado==4) {
        if(este->urgencia_destino>2048 && este->urgencia<=2048 && este->rot_destino<=-2) {
            int rot=este->rot;
            int ang=uvria_XMATH_ArcTan((int32_t)((uint32_t)este->posicao.y-este->destino.y),(int32_t)((uint32_t)este->destino.x-este->posicao.x));
            int q=uvria_dist_q_3((int32_t)((uint32_t)este->posicao.x-este->destino.x),(int32_t)((uint32_t)este->posicao.y-este->destino.y));
            if(q<0x24000 && uvria_modulo_3(uvria_delta_angulo_3(rot,ang))>=3414) este->urgencia_destino=2048;
        }
        if(este->estado==4 && (uint16_t)(este->rot_destino+3)<=1) {
            int d=uvria_XMATH_Distance((const uvria_TPoint *)&este->posicao,&este->destino);
            if(d<(int32_t)(16u*(uint32_t)uvria_rapidez_3(este->velocidade))) este->urgencia_destino=0;
        }
    }
    if(este->estado==6 && este->queda==4) este->urgencia=0;
    else if(!este->estado) este->urgencia/=2;
    int u=este->urgencia,alvo=este->urgencia_destino;
    if(u<alvo) {
        int n=uvria_CPlayer_AttributeInterpolate_Internal(este,3,u<2048?45:17,u<2048?68:27,-1,-1,-1);
        alvo=este->urgencia_destino;
        if(este->urgencia<=(int32_t)((uint32_t)alvo-n)) alvo=(int32_t)((uint32_t)este->urgencia+n);
    } else if(u>=alvo+85) alvo=u-85;
    este->urgencia=alvo;
}

/* _ZN7CPlayer11UpdateAvoidEv @002fd918
*/
void uvria_CPlayer_UpdateAvoid(uvria_CPlayer_3 *este)
{
    if(!este->tempo_bola || este->tempo_bola>65536u+16u*(uint32_t)uvria_cBall.alcance ||
       uvria_tGame.modo!=1 || !este->numero || este->cabeca_presa || este->tipo_acao ||
       (uvria_cBall.alcance<=8009 && este->time<=1)) return;
    if(!uvria_PLY_ACT_OK(este) && (este->estado!=6 || ((uint16_t)este->queda|2)!=2)) return;
    uvria_TPoint ponto;int tempo;
    uvria_BALL_PathGetNearestPoint((uvria_TPoint){este->posicao.x,este->posicao.y},&ponto,&tempo);
    if((uint32_t)tempo-8>8) return;
    int indice=(int32_t)((uint32_t)uvria_cBallProj.inicio+tempo)%320;
    if(este->time<=1 && uvria_cBallProj.trajeto[indice].forca<12015) return;
    uvria_TPoint projetado={(int32_t)((uint32_t)este->posicao.x+(uint32_t)tempo*este->velocidade.x),
                            (int32_t)((uint32_t)este->posicao.y+(uint32_t)tempo*este->velocidade.y)};
    if(uvria_XMATH_DistanceSq(&projetado,&ponto)>=1024) return;
    indice=(int32_t)((uint32_t)uvria_cBallProj.inicio+tempo)%320;
    uvria_TPoint3D p=uvria_cBallProj.trajeto[indice].posicao;
    if(p.z>=0x12000) return;
    int rot=uvria_CPlayer_GetRotPoint_3d(este,p);
    uvria_CPlayer_Trip(este,este->time==1-uvria_tGame.lado?30:p.z<0x4000?50:40,rot);
}
static uvria_TPoint uvria_amostra_raiz_3(const uvria_AnimJogador_3 *a,int quadro,int escala)
{
    int intervalo=a->intervalo, q=(int32_t)((uint32_t)a->total_giros*quadro)/65536;
    int i=q/intervalo,resto=q-i*intervalo;const int16_t *p=&a->raiz[2*i];
    int x=(int32_t)(381u*((uint32_t)p[0]*(intervalo-resto)+(uint32_t)p[2]*resto))/(intervalo*16);
    int y=(int32_t)(381u*((uint32_t)p[1]*(intervalo-resto)+(uint32_t)p[3]*resto))/(intervalo*16);
    return (uvria_TPoint){(int32_t)((uint32_t)x*escala)/1024,(int32_t)((uint32_t)y*escala)/1024};
}
/* _ZN7CPlayer16ApplyRootBoneOfsEP9TAnimDatai @002f8dc0
*/
void uvria_CPlayer_ApplyRootBoneOfs(uvria_CPlayer_3 *este,uvria_AnimJogador_3 *anim,int anterior)
{
    int quadro=este->quadro,escala=este->escala;
    uvria_TPoint a=anterior<0?(uvria_TPoint){0,0}:uvria_amostra_raiz_3(anim,anterior,escala);
    uvria_TPoint b=uvria_amostra_raiz_3(anim,quadro>65535?65535:quadro,escala);
    int x=(int32_t)((uint32_t)b.x-a.x),y=(int32_t)((uint32_t)b.y-a.y);
    float ang=(float)(2*(int)este->rot-8192)*3.14159274f*0.00006103515625f;
    int s=(int)((double)sinf(ang)*16384.0)/4,c=(int)((double)cosf(ang)*16384.0)/4;
    este->posicao.x=(int32_t)((uint32_t)este->posicao.x+(int32_t)((uint32_t)c*x-(uint32_t)s*y)/4096);
    este->posicao.y=(int32_t)((uint32_t)este->posicao.y+(int32_t)((uint32_t)c*y+(uint32_t)s*x)/4096);
}
static float uvria_ritmo_anim_3(uvria_CPlayer_3 *j)
{
    int u=j->urgencia;
    uvria_AnimJogador_3 *base=uvria_CAnimManager_s_tAnimData;
    uvria_AnimJogador_3 *a=&base[j->animacao];
    if(u>768 && (u<=1024 || a->rot_corrida)) return 1.0f;
    int id=(int16_t)j->id, de,ate,vel_inicio,vel_fim,modelo;
    if(u<=768) {
        modelo=uvria_CAnimManager_s_iStandardWalk[id%4];
        if(u<=256) return ((float)base[modelo].passo_base/(float)a->passo_base)*2.91666675f;
        de=256;ate=768;vel_inicio=12;vel_fim=35;
    } else {
        modelo=uvria_CAnimManager_s_iStandardSprint[id%3];
        if(u>3072) return ((float)base[modelo].passo_base/(float)a->passo_base)*0.583333313f;
        de=3072;ate=1024;vel_inicio=60;vel_fim=35;
    }
    int ritmo=uvria_XMATH_InterpolateClamp(u,de,ate,vel_inicio,vel_fim);
    float passo=uvria_XMATH_InterpolateClampFloat((float)j->urgencia,(float)de,(float)ate,(float)base[modelo].passo_base,(float)a->passo_base);
    return (35.0f/(float)ritmo)*(passo/(float)a->passo_base);
}
/* _ZN7CPlayer15UpdateAnimationEv @002f9ac4
*/
void uvria_CPlayer_UpdateAnimation(uvria_CPlayer_3 *este)
{
    int v=uvria_CPlayer_GetRunSpeed(este);
    if(este->estado==4) {float ritmo=uvria_ritmo_anim_3(este);este->espera=este->urgencia;v=(int)((float)v*ritmo);}
    uvria_CPlayer_Animate(este,v);
}

/* _ZN7CPlayer10UpdateFaceEv @002f5370
*/
void uvria_CPlayer_UpdateFace(uvria_CPlayer_3 *este)
{
    uvria_TPoint alvo;
    if(uvria_CPlayer_IsSprinting(este)!=1 || este->urgencia_destino<=2048) {
        if(este->face!=-1) return;
        if(uvria_CPlayerManager_m_eFacingMode==1 || (uvria_CPlayerManager_m_eFacingMode==2 &&
           (uint16_t)(este->rot_destino+3)<=1 && uvria_dist_q_3((int32_t)((uint32_t)este->destino.x-este->posicao.x),(int32_t)((uint32_t)este->destino.y-este->posicao.y))<0x38400)) {
            if(uvria_NIS_Active(false)) alvo=uvria_tGame.alvo_camera;
            if(!este->numero || este->espera_giro<30) alvo=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
            else {int n=este->espera_giro-30;uvria_TPoint outra;
                uvria_CBallProj_GetTimePos(&uvria_cBallProj,&alvo,n>15?15:n);
                uvria_CBallProj_GetTimePos(&uvria_cBallProj,&outra,este->espera_giro>60?45:este->espera_giro-15);
            }
        } else alvo=este->destino;
        int dx=(int32_t)((uint32_t)alvo.x-este->posicao.x),dy=(int32_t)((uint32_t)alvo.y-este->posicao.y);
        if(uvria_dist_q_3(dx,dy)<=256) {
            alvo=uvria_tGame.alvo_camera;
            if(uvria_dist_q_3((int32_t)((uint32_t)alvo.x-este->posicao.x),(int32_t)((uint32_t)alvo.y-este->posicao.y))<=256) {
                este->face=este->rot;return;
            }
        }
    } else alvo=este->destino;
    este->face=uvria_XMATH_ArcTan((int32_t)((uint32_t)este->posicao.y-alvo.y),(int32_t)((uint32_t)alvo.x-este->posicao.x))&16383;
}

static void uvria_janela_raiz_3(int quadro,int passo,int *inicio,int *fim)
{
    *inicio=(int32_t)((uint32_t)quadro-2u*passo); *fim=(int32_t)((uint32_t)quadro+2u*passo);
    if(*inicio<0) { *fim=(int32_t)((uint32_t)*fim-*inicio); *inicio=0; }
    if(*fim>65536) { *inicio=(int32_t)((uint32_t)*inicio+65536u-*fim); *fim=65536; }
}
static uvria_TPoint uvria_gira_movimento_3(int rot,int x,int y)
{
    float a=(float)(2*rot-8192)*3.14159274f*0.00006103515625f;
    int s=(int)((double)sinf(a)*16384.0)/4,c=(int)((double)cosf(a)*16384.0)/4;
    return (uvria_TPoint){(int32_t)((uint32_t)c*x-(uint32_t)s*y)/4096,(int32_t)((uint32_t)c*y+(uint32_t)s*x)/4096};
}
/* _ZN7CPlayer15GetRootBoneMoveEP6TPoint @002f9368
*/
void uvria_CPlayer_GetRootBoneMove(uvria_CPlayer_3 *este,uvria_TPoint *saida)
{
    const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[este->animacao];
    uvria_TPoint v={este->velocidade.x,este->velocidade.y};
    if(a->bandeiras&4096) {
        int i,f;uvria_janela_raiz_3(este->quadro,a->passo_base,&i,&f);
        uvria_TPoint ini=uvria_amostra_raiz_3(a,i,este->escala),fim=uvria_amostra_raiz_3(a,f,este->escala);
        uvria_TPoint d=uvria_gira_movimento_3(este->rot,(int32_t)((uint32_t)fim.x-ini.x)/4,(int32_t)((uint32_t)fim.y-ini.y)/4);
        v.x=(int32_t)((uint32_t)v.x+d.x);v.y=(int32_t)((uint32_t)v.y+d.y);
    }
    *saida=v;
}

UVRIA_JOGO(_Z16GM_GetPointSpacei6TPoint) extern int uvria_GM_GetPointSpace(int time,uvria_TPoint ponto);
UVRIA_JOGO(_Z15GM_CalcGoalDist6TPointi) extern int uvria_GM_CalcGoalDist(uvria_TPoint ponto,int time);
static unsigned uvria_lado_disputa_3(uvria_CPlayer_3 *j)
{
    if(uvria_NIS_Active(false)||uvria_tGame.modo!=1) return 0;
    int delta=j->angulo_queda==-1?0:uvria_delta_angulo_3(j->rot,(uint16_t)j->angulo_queda);
    if((unsigned)uvria_modulo_3(delta)-3072u<=4096u) return delta<0?256:128;
    if(!j->situacao || j->situacao->tipo!=1) return 0;
    int y=j->posicao.y,dest=j->destino.y,referencia=uvria_cBall.referencia_y;
    int sentido=1-2*j->time;
    uvria_TPoint p=uvria_XMATH_PointProject((uvria_TPoint){j->posicao.x,y},j->rot,327680);
    int espaco=uvria_GM_GetPointSpace(j->time,p);int distancia=uvria_GM_CalcGoalDist(p,1-j->time);
    if((int32_t)((uint32_t)sentido*((uint32_t)dest-y))<1 || (int32_t)((uint32_t)sentido*((uint32_t)dest-referencia))<1 ||
       espaco<2501 || distancia>=uvria_tGame.espaco_time[1-j->time] || j->tempo_bola<=327680) return 0;
    int r=j->rot,ang=uvria_XMATH_ArcTan((int32_t)((uint32_t)j->posicao.y-uvria_cBall.posicao.y),
                                         (int32_t)((uint32_t)uvria_cBall.posicao.x-j->posicao.x));
    return (((uint32_t)r+8192-ang)&8192)?136:264;
}
/* _ZN7CPlayer17UpdateJostlePointEv @002f9724
*/
void uvria_CPlayer_UpdateJostlePoint(uvria_CPlayer_3 *este)
{
    if(!este->numero) return;
    if(este->estado!=4) {
        if(!este->estado && este->queda==5 && este->ajuste_disputa>1024) uvria_CPlayer_SetAnimFromStateLoco(este,-1,-1,0);
        return;
    }
    if(este->queda!=40) return;
    const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[este->animacao];
    if(a->rot_corrida) return;
    unsigned alvo=uvria_lado_disputa_3(este),flags=a->bandeiras;
    if((flags&392)==alvo) return;
    uint32_t quadro=este->quadro;
    if(flags&2048) quadro=(quadro+32768)&65535;
    uvria_CPlayer_SetAnimFromStateLoco(este,40,0,(alvo|(alvo<<16))^392);
    if(uvria_CAnimManager_s_tAnimData[este->animacao].bandeiras&2048) quadro=(quadro+32768)&65535;
    este->quadro=(int32_t)quadro;
}

UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int peso);
static uvria_TPoint uvria_vetor_corrida_3(int rot,int velocidade,int trig_div,int produto_div)
{
    float ang=(float)(int32_t)(2u*(uint32_t)rot)*3.14159274f*0.00006103515625f;
    int s=(int)((double)sinf(ang)*16384.0)/trig_div,c=(int)((double)cosf(ang)*16384.0)/trig_div;
    return (uvria_TPoint){(int32_t)((uint32_t)s*velocidade)/produto_div,(int32_t)((0u-(uint32_t)c)*velocidade)/produto_div};
}
static uvria_TPoint uvria_vel_alvo_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,int velocidade)
{
    if(j->estado==3) {
        int ang=uvria_XMATH_ArcTan((int32_t)((uint32_t)j->posicao.y-j->destino.y),(int32_t)((uint32_t)j->destino.x-j->posicao.x));
        return uvria_vetor_corrida_3(ang,velocidade,16,1024);
    }
    if(!j->estado && !j->mistura) {j->velocidade.x=0;j->velocidade.y=0;return (uvria_TPoint){0,0};}
    int rot=j->rot_destino;
    if(rot==-1) return (uvria_TPoint){0,0};
    if(((uint32_t)j->estado&~1u)==4) {
        if(uvria_CPlayer_IsSprinting(j)==1 && !j->cabeca_presa) {
            int d=uvria_delta_angulo_3((uint16_t)j->rot_destino,j->rot);
            if(uvria_modulo_3(d)>96) j->rot_destino=(j->rot+(d<=0?-96:96))&16383;
        }
        rot=j->rot_destino;
        if(j->estado!=5) {
            int extra=(int16_t)a->rot_corrida;
            if(j->mistura && uvria_CAnimManager_s_tAnimData[j->anim_mistura].estado==4)
                extra=uvria_GM_BlendAngle(extra,(int16_t)uvria_CAnimManager_s_tAnimData[j->anim_mistura].rot_corrida,j->mistura/32);
            rot=(int32_t)((uint32_t)rot+extra);
        }
    }
    return uvria_vetor_corrida_3(rot,velocidade,4,4096);
}
/* _ZN7CPlayer12UpdatePosVelEv @002f5628
*/
void uvria_CPlayer_UpdatePosVel(uvria_CPlayer_3 *este)
{
    const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
    int v=(!(a->bandeiras&8192) || este->quadro<a->pontos[0].quadro)?uvria_CPlayer_GetRunSpeed(este):0;
    if(!este->acao_bloqueada && !este->posicao.z && !este->velocidade.z) {
        uvria_TPoint alvo=uvria_vel_alvo_3(este,a,v);
        este->velocidade.x=(int32_t)(96u*este->velocidade.x+32u*alvo.x)/128;
        este->velocidade.y=(int32_t)(96u*este->velocidade.y+32u*alvo.y)/128;
    }
    este->posicao.x=(int32_t)((uint32_t)este->posicao.x+este->velocidade.x);
    este->posicao.y=(int32_t)((uint32_t)este->posicao.y+este->velocidade.y);
    if(este->velocidade.z || este->posicao.z>0) {
        este->posicao.z=(int32_t)((uint32_t)este->posicao.z+este->velocidade.z);
        este->velocidade.z=(int32_t)((uint32_t)este->velocidade.z-98);
        if(este->posicao.z>=0) return;
    }
    este->posicao.z=0;este->velocidade.z=0;
}

UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_BolaJogador_3 *bola);
UVRIA_JOGO(_Z13GC_DribbleSetiii) extern void uvria_GC_DribbleSet(int time,int numero,int rot);
UVRIA_JOGO(_Z17XMATH_RotatePointP6TPointi) extern uvria_TPoint uvria_XMATH_RotatePoint(const uvria_TPoint *p,int ang);
UVRIA_JOGO(_Z16GPM_DribbleTouchP7CPlayeriP11TController) extern void uvria_GPM_DribbleTouch(uvria_CPlayer_3 *j,int ang,uvria_ControleJogador_3 *controle);
static int uvria_dist_drible_3(uvria_CPlayer_3 *j)
{
    int i=(int32_t)((uint32_t)uvria_cBallProj.inicio+1u)%320;
    uvria_TPoint3D proj=uvria_cBallProj.trajeto[i].posicao;
    const uvria_TPoint *alvo=(const uvria_TPoint *)&j->ponto_defesa;
    int agora=uvria_XMATH_DistanceSq((const uvria_TPoint *)&uvria_cBall.posicao,alvo);
    int z=(int32_t)((uint32_t)uvria_cBall.posicao.z-j->ponto_defesa.z)/1024;
    int futuro=uvria_XMATH_DistanceSq((const uvria_TPoint *)&proj,alvo);
    int zp=(int32_t)((uint32_t)proj.z-j->ponto_defesa.z)/1024;
    agora=(int32_t)((uint32_t)agora+(uint32_t)z*z);futuro=(int32_t)((uint32_t)futuro+(uint32_t)zp*zp);
    return agora<futuro?agora:futuro;
}
static void uvria_toque_drible_3(uvria_CPlayer_3 *j)
{
    int32_t q=(int32_t)((uint32_t)j->velocidade.x*j->velocidade.x+(uint32_t)j->velocidade.y*j->velocidade.y);
    if(q<0) (void)sqrtf((float)q);
    uvria_TPoint local=uvria_XMATH_RotatePoint((const uvria_TPoint *)&j->velocidade,-(int)j->rot);
    uvria_TPoint v=uvria_vetor_corrida_3(j->rot,(int32_t)(0u-(uint32_t)local.y),16,1024);
    j->velocidade.x=v.x;j->velocidade.y=v.y;
    if(j->posicao.z) {j->velocidade.z=-98;j->posicao.z/=2;}
    uvria_GL_SetTouch(j->time,j->numero,true,8,"Dribble1");
    uvria_GPM_DribbleTouch(j,j->rot,0);
}
/* _ZN7CPlayer19UpdateActionDribbleEi @002f82f8
*/
void uvria_CPlayer_UpdateActionDribble(uvria_CPlayer_3 *este,int tempo)
{
    uvria_ControleJogador_3 *controle=uvria_GC_GetPlayerControllerFromPlayer(este);
    if(!controle) controle=uvria_tGame.times[este->time].controles[0];
    if(tempo>8192 || este->acao_bloqueada || uvria_dist_drible_3(este)>112) return;
    if(este->tipo_acao==12) {
        uvria_CBall_Stop(&uvria_cBall);este->velocidade=(uvria_TPoint3D){0,0,0};
        uvria_GL_SetTouch(este->time,este->numero,true,8,"Step on ball");este->cabeca_presa=1;
        uvria_GC_DribbleSet(este->time,este->numero,este->rot);
    } else if(este->tipo_acao==15 && uvria_CPlayer_GetAnimData(este)->qtd_pontos<2) uvria_toque_drible_3(este);
    else {
        bool drible=este->tipo_acao==15;
        uvria_CPlayer_ControlFinish(este,drible?este->rot:controle->rot,este->time,este->numero);
        int escala=drible?32:4;este->velocidade.x/=escala;este->velocidade.y/=escala;
    }
}

static int uvria_loco_parado_3(uvria_CPlayer_3 *j)
{
    if(j->quadros_parado>=241) return uvria_XSYS_Random(2)?0:9;
    if(uvria_tGame.foco_a==j || uvria_tGame.foco_b==j) {
        if(uvria_tGame.bloqueia_loco || uvria_tGame.modo==2 || uvria_NIS_Active(false) || uvria_tGame.modo==17) return 0;
        if(uvria_tGame.lado==j->time) return uvria_tGame.modo==3?3:0;
        return j->dist_bola<0x79000?8:1;
    }
    if(j->time>1) return 0;
    unsigned modo=uvria_tGame.modo;
    if(modo<=7 && ((1u<<modo)&0x94)) {
        if(uvria_tGame.numero_fase==j->numero && uvria_tGame.lado==j->time) return 9;
        return uvria_XSYS_Random(3)?0:9;
    }
    if(modo!=1 || uvria_tGame.fase_partida!=1 || uvria_NIS_Active(false)) return 0;
    if(j->dist_bola<0x40000) return 1;
    const uvria_LadoLoco_3 *l=&uvria_tGame.loco[j->time];
    if(l->ativo && l->numero==j->numero) return 1;
    return j->dist_bola<0x100000?1:0;
}
static int uvria_escolhe_loco_3(uvria_CPlayer_3 *j,int tipo,int rot,int mascara)
{
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(j->estado);
    unsigned n=uvria_CAnimManager_StateInfoGetAnimCount(j->estado);
    int melhor=-1, nota=0x7fffffff;
    if(rot==-1) rot=0;
    for(unsigned i=0;i<n;i++){
        int id=grupo->indices[i].id_anim;
        const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[id];
        if(a->tipo!=tipo) continue;
        uint32_t p=uvria_XSYS_Random(8), exige=(uint32_t)mascara>>16;
        if((exige&a->bandeiras)!=exige) p+=65535;
        if((uint16_t)mascara&a->bandeiras) p+=65535;
        p+=128u*uvria_modulo_3(uvria_delta_angulo_3(rot,a->rot_corrida));
        if((int32_t)p<nota) {nota=(int32_t)p;melhor=id;}
    }
    return melhor;
}
/* _ZN7CPlayer20SetAnimFromStateLocoEiii @002fe768
*/
void uvria_CPlayer_SetAnimFromStateLoco(uvria_CPlayer_3 *este,int tipo,int rot,int mascara)
{
    if(tipo==-1) {
        if(este->estado==4) tipo=40;
        else if(!este->estado) tipo=uvria_loco_parado_3(este);
    }
    if(!este->numero && este->estado==4 && uvria_tGame.goleiro_loco==este) tipo=30;
    int id=uvria_escolhe_loco_3(este,tipo,rot,mascara);
    uvria_CPlayer_SetAnim(este,id);
}


int uvria_CPlayer_SetAnimControl(uvria_CPlayer_3 *j,int rot,int modo,int flags,int passo,uvria_TActionSetup *setup);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_CPlayer_3 *j,uvria_TActionSetup *setup,int tipo);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
static int uvria_bandeiras_dominio_3(uvria_CPlayer_3 *j)
{
    int v=uvria_rapidez_3((uvria_TPoint3D){j->velocidade.x,j->velocidade.y,0});
    int flags=v<1068?16:v>2136?8:0, atributo=j->atributos[8];
    if(atributo>=85) { flags|=4; if(atributo>=90 && ((uvria_tGame.quadro/32)&3)==0) flags|=512; }
    else if(atributo>=75 && ((uvria_tGame.quadro/32)&3)==0) flags|=4;
    return flags;
}
static int uvria_tenta_dominio_3(uvria_CPlayer_3 *j,int rot,int modo,int flags,uvria_TActionSetup *setup)
{ return uvria_CPlayer_SetAnimControl(j,rot,modo,flags,uvria_passo_drible(j),setup); }
/* _ZN7CPlayer15ControlTakeBallEib @00300614
*/
void uvria_CPlayer_ControlTakeBall(uvria_CPlayer_3 *este,int angulo,bool de_primeira)
{
    (void)de_primeira;
    const uvria_CPlayer_3 *dono=uvria_tGame.elenco[uvria_tGame.lado].jogadores[uvria_tGame.numero_fase];
    int atual=uvria_CPlayer_GetTrueRot(este);
    int atributo=uvria_CPlayer_AttributeInterpolate_Internal(este,4,2670,12015,-1,-1,-1);
    int bola=uvria_cBall.alcance,rot=(bola>atributo || angulo==-1 || dono->cabeca_presa)?atual:angulo;
    bool dirige=angulo!=-1 && (bola<=atributo || uvria_modulo_3(uvria_delta_angulo_3(angulo,atual))<1536);
    int flags=uvria_bandeiras_dominio_3(este),modo=dirige?8:0;
    uvria_TActionSetup setup;
    int r=uvria_tenta_dominio_3(este,rot,modo,flags,&setup);
    if(!r) {
        if(este->tempo_bola>=11u*uvria_cBall.alcance && este->espera_giro>7) return;
        if(flags&24) { flags&=~24; r=uvria_tenta_dominio_3(este,rot,modo,flags,&setup); }
        if(!r) r=uvria_tenta_dominio_3(este,rot,dirige?0:8,flags,&setup);
        if(!r) {
            if(bola>atributo) return;
            int idx=(int32_t)((uint32_t)uvria_cBallProj.inicio+10u)%320;
            if(uvria_cBallProj.trajeto[idx].posicao.z<=16384) return;
            rot=este->rot;
            r=uvria_tenta_dominio_3(este,rot,0,flags,&setup);
            if(!r) r=uvria_tenta_dominio_3(este,rot,8,flags,&setup);
        }
    }
    if(r!=1) return;
    const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
    este->passo=uvria_passo_drible(este)*este->passo/1024;
    uvria_CPlayer_ActionTendSetup(este,&setup,7);este->rot_controle=((unsigned)rot+a->rot_corrida)&16383u;
    este->peso_acao=(unsigned)(a->fase+a->lado+1)<3?512:1024;
    uvria_ACT_PassCancel();
}

typedef struct { int16_t tipo,total;uint32_t reservado;int16_t *indices;int16_t tempo_controle,d0e; } uvria_EstadoVideo_3;
UVRIA_JOGO(_ZN12CAnimManager12s_tStateListE) extern uvria_EstadoVideo_3 uvria_CAnimManager_s_tStateList[21];
static bool uvria_pode_tomar_3(uvria_CPlayer_3 *j,int bola)
{
    if(j->time>1 || j->numero>10 || j->novo_quadro || uvria_tGame.modo!=1 || j->tempo_bola>65536u+16u*bola ||
       j->cabeca_presa || j->tipo_acao || uvria_tGame.tempo_toque<15 || uvria_tGame.tempo_posse<6) return false;
    const uvria_CPlayer_3 *d=uvria_tGame.elenco[uvria_tGame.lado].jogadores[uvria_tGame.numero_fase];
    bool dono=d->cabeca_presa!=0;
    const uvria_LadoLoco_3 *l=&uvria_tGame.loco[j->time];
    if(uvria_tGame.tempo_posse<=15 && (l->numero!=j->numero || !l->ativo)) return false;
    if((uvria_tGame.origem_posse>7 || !uvria_tGame.origem_posse) &&
       (uvria_tGame.tempo_posse<11 || (j->time!=uvria_tGame.lado && uvria_tGame.etapa_idle<21))) return false;
    if(dono && (j->time==uvria_tGame.lado || d->dist_bola<576 || (d->dist_bola<1024 && d->dist_bola<j->dist_bola))) return false;
    return true;
}
static bool uvria_longe_do_passe_3(uvria_CPlayer_3 *j,int forca)
{
    const uvria_LadoLoco_3 *l=&uvria_tGame.loco[j->time];
    return l->ativo && l->numero==j->numero && l->tipo==2 && forca>=5341 &&
        uvria_dist_q_3((int32_t)((uint32_t)l->alvo.x-j->posicao.x),(int32_t)((uint32_t)l->alvo.y-j->posicao.y))>4096;
}
static bool uvria_goleiro_fica_3(uvria_CPlayer_3 *j)
{
    if(j->numero) return false;
    if((!j->estado&&j->queda==3) || (j->estado==4&&j->queda==30)) return true;
    return uvria_tGame.lado_defesa!=j->time && uvria_modulo_3(j->posicao.x)<0xb0000 &&
        (int32_t)((2u*j->time-1u)*j->ponto_tomada.y)>0x12c000;
}
/* _ZN7CPlayer10UpdateTakeEv @00300168
*/
void uvria_CPlayer_UpdateTake(uvria_CPlayer_3 *este)
{
    int forca=uvria_cBall.alcance;
    if(!uvria_pode_tomar_3(este,forca)) return;
    int tempo=(1024*(int)uvria_CAnimManager_s_tStateList[1].tempo_controle)/uvria_passo_drible(este);
    int i=(int32_t)((uint32_t)uvria_cBallProj.inicio+tempo)%320;
    if(uvria_cBallProj.trajeto[i].forca>12015 || uvria_longe_do_passe_3(este,forca)) return;
    int ok=uvria_PLY_ACT_OK(este);
    if(!(ok==1 && este->estado!=1 && !este->cabeca_presa) && este->estado!=6) { (void)uvria_PLY_ACT_OK(este);return; }
    uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,tempo);
    if(p.z>98304 || uvria_goleiro_fica_3(este)) return;
    int dx=(int32_t)((uint32_t)este->ponto_tomada.x-este->posicao.x),dy=(int32_t)((uint32_t)este->ponto_tomada.y-este->posicao.y);
    if(uvria_dist_q_3(dx,dy)<=9216 || este->dist_bola<=9216) {
        const uvria_ControleJogador_3 *c=uvria_GC_GetPlayerControllerFromPlayer(este);
        uvria_CPlayer_ControlTakeBall(este,c?c->rot:-1,false);
    }
}

UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN5CBall19SetBallMoveToPosLowEP8TPoint3DS0_S0_i) extern int uvria_CBall_SetBallMoveToPosLow(uvria_BolaJogador_3 *este,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo);
UVRIA_JOGO(_ZN5CBall16SetBallMoveToPosEP8TPoint3DS0_S0_ii) extern int uvria_CBall_SetBallMoveToPos(uvria_BolaJogador_3 *este,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo,int modo);
static int uvria_impulso_finta_3(int velocidade)
{ return (int32_t)((uint32_t)velocidade*(1024u+uvria_XSYS_Random(512)))/1024; }
static void uvria_alvo_finta_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,const uvria_PontoAcao_3 *p,uvria_TPoint3D *alvo)
{
    uvria_CPlayer_GetRootBoneOfs(j,(uvria_TPoint *)alvo,a);
    alvo->x=(int32_t)(0u-alvo->x);alvo->y=(int32_t)(0u-alvo->y);alvo->z=0;
    float ang=(float)((2u*((uint32_t)p->rot+(uint16_t)j->rot_destino))&32766)*3.14159274f*0.00006103515625f;
    int raio=(int32_t)((uint32_t)j->escala*p->distancia)/1024;
    int seno=(int)((double)sinf(ang)*16384.0);
    alvo->x=(int32_t)((uint32_t)alvo->x+(int32_t)((uint32_t)seno*raio)/32);
    int coseno=(int)((double)cosf(ang)*16384.0);
    alvo->y=(int32_t)((uint32_t)alvo->y-(int32_t)((uint32_t)coseno*raio)/32);
    alvo->x=(int32_t)((uint32_t)alvo->x+j->posicao.x);
    alvo->y=(int32_t)((uint32_t)alvo->y+j->posicao.y);
    alvo->z=(int32_t)((uint32_t)alvo->z+(uint32_t)j->escala*p->altura+j->posicao.z);
}
static void uvria_fecha_finta_3(uvria_CPlayer_3 *j)
{
    j->acao_bloqueada=0;j->cabeca_presa=1;
    if(!j->peso_acao) {
        uvria_cBall.velocidade.x=uvria_impulso_finta_3(uvria_cBall.velocidade.x);
        uvria_cBall.velocidade.y=uvria_impulso_finta_3(uvria_cBall.velocidade.y);
        int z=uvria_impulso_finta_3(uvria_cBall.velocidade.z);
        uvria_cBall.velocidade.z=z>1024?z:1024;j->cabeca_presa=0;
        uvria_CPlayer_Trip(j,0,j->rot_controle);
    }
}
/* _ZN7CPlayer16UpdateActionDeekEi @002f7c68
*/
void uvria_CPlayer_UpdateActionDeek(uvria_CPlayer_3 *este,int tempo)
{
    (void)tempo;const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
    if(!este->acao_bloqueada) {
        if(!uvria_CPlayer_ActionCheckIsStillValidRange(este,64,8192,16)) { este->acao_bloqueada=0;return; }
        uvria_GL_SetTouch(este->time,este->numero,true,8,"Deek");
        int i=++este->indice_ponto;
        if(i<a->qtd_pontos) {
            const uvria_PontoAcao_3 *p=&a->pontos[i];
            este->acao_bloqueada=(int32_t)((uint32_t)p->quadro-este->quadro)/este->passo;
            uvria_TPoint3D alvo;uvria_alvo_finta_3(este,a,p,&alvo);
            if(alvo.z<8192 && uvria_cBall.posicao.z<8192)
                uvria_CBall_SetBallMoveToPosLow(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,alvo,(int8_t)este->acao_bloqueada);
            else uvria_CBall_SetBallMoveToPos(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,alvo,(int8_t)este->acao_bloqueada,0);
            if(este->indice_ponto+1<a->qtd_pontos) {
                uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&alvo,(int8_t)este->acao_bloqueada);
                uvria_CPlayer_ActionTendSetupDest(este,alvo);
            } else uvria_fecha_finta_3(este);
            este->velocidade=uvria_g_vZero3;uvria_GL_SetTouch(este->time,este->numero,true,8,"Deek");
        }
    }
    if(!este->peso_acao) return;
    uvria_CPlayer_3 *r=uvria_tGame.pressao[1-este->time];
    if((r->tempo_bola>>15)>=3) return;
    int rot=uvria_XMATH_ArcTan((int32_t)((uint32_t)uvria_cBall.posicao.y-r->posicao.y),(int32_t)((uint32_t)r->posicao.x-uvria_cBall.posicao.x));
    int d=(int)(((uint32_t)rot+8192u-este->rot)&16383)-8192;
    if(d>-4096 && d<4096) {
        r=uvria_tGame.pressao[1-este->time];
        int ang=uvria_CPlayer_GetRotPoint(este,(uvria_TPoint){r->posicao.x,r->posicao.y});uvria_CPlayer_Trip(r,0,ang);
    }
}

UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_ProjecaoJogador_3 *este,int tempo);
UVRIA_JOGO(_ZN9CBallProj13GetTimeHeightEi) extern int uvria_CBallProj_GetTimeHeight(uvria_ProjecaoJogador_3 *este,int tempo);
UVRIA_JOGO(_ZN12CAnimManager13GetActionTimeEii) extern int uvria_CAnimManager_GetActionTime(int animacao,int evento);
UVRIA_JOGO(_ZN12CAnimManager14GetRootBoneOfsEP6TPointiiii) extern void uvria_CAnimManager_GetRootBoneOfs(uvria_TPoint *saida,int id,int quadro,int escala,int rot);
static int uvria_giro_controle_3(int de,int para)
{ return (int)(((uint32_t)para+8192u-de)&16383)-8192; }
typedef struct { int id,atraso,pontos; } uvria_MelhorDominio_3;
typedef struct { int rot,modo,atual,bola,chegada,inverso,limite;uint32_t exige,veta; } uvria_BuscaDominio_3;
static void uvria_avalia_dominio_3(uvria_CPlayer_3 *j,uvria_TActionSetup *s,uvria_BuscaDominio_3 b,int id,int atraso,uvria_MelhorDominio_3 *melhor,uvria_TPoint3D *proj)
{
    int sorteio=uvria_XSYS_Random(128);
    uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[id];
    if((a->bandeiras&b.exige)!=b.exige || (a->bandeiras&b.veta)) return;
    int inf=a->lado;if(inf>b.modo) return;int sup=a->fase;if(sup<b.modo) return;
    int tempo=(int32_t)((uint32_t)uvria_CAnimManager_GetActionTime(id,0)*b.inverso)/1024;
    int total=(int32_t)((uint32_t)tempo+atraso);
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,proj,total);
    int dz=(int32_t)((uint32_t)proj->z-(uint32_t)j->escala*a->pontos[0].altura);
    if((uint32_t)dz+8192u>16384) return;
    int meio=(inf+sup)/2;
    int giro=(int16_t)a->rot_corrida;
    if(uvria_giro_controle_3(0,giro)*uvria_giro_controle_3(b.atual,b.rot)<0) return;
    int alvo=(int32_t)((uint32_t)b.rot-giro);
    int erro=uvria_modulo_3(uvria_giro_controle_3(b.atual,alvo));
    if(erro>a->limite_giro) return;
    uint32_t nota=(uint32_t)sorteio+2048u*atraso+2048u*uvria_modulo_3((int32_t)((uint32_t)b.modo-meio))+uvria_modulo_3(dz)+16u*erro;
    if(b.bola!=-1) {
        int minimo=a->chegada_min;if(b.chegada<minimo) return;
        int maximo=a->chegada_max;if(b.chegada>maximo) return;
        nota+=16u*uvria_modulo_3(b.chegada-(minimo+maximo)/2);
    }
    uvria_TPoint acao,raiz;
    uvria_CPlayer_GetAnimActionPoint(j,&acao,a,b.rot,0);
    uvria_CAnimManager_GetRootBoneOfs(&raiz,id,a->pontos[0].quadro,j->escala,(alvo&16383)-a->rot_inicial);
    acao.x=(int32_t)((uint32_t)j->velocidade.x*total+j->posicao.x-raiz.x+acao.x);
    acao.y=(int32_t)((uint32_t)j->velocidade.y*total+j->posicao.y-raiz.y+acao.y);
    int dist=uvria_XMATH_Distance(&acao,(const uvria_TPoint *)proj);
    if(dist/tempo>b.limite) return;
    nota+=2u*dist;if(a->bandeiras&16) nota=0;
    if((int32_t)nota>=melhor->pontos) return;
    s->desconhecido_0=id;s->b=0;s->a=tempo;s->rot=b.rot;s->destino=*proj;s->velocidade=j->velocidade;
    s->velocidade.x=(int32_t)((uint32_t)s->velocidade.x-raiz.x/tempo);
    s->velocidade.y=(int32_t)((uint32_t)s->velocidade.y-raiz.y/tempo);
    *melhor=(uvria_MelhorDominio_3){id,atraso,(int32_t)nota};
}
/* _ZN7CPlayer14SetAnimControlEiiiiP12TActionSetup @00300a24
*/
int uvria_CPlayer_SetAnimControl(uvria_CPlayer_3 *este,int rot,int modo,int flags,int passo,uvria_TActionSetup *setup)
{
    const uvria_GrupoAnim_3 *grupo=uvria_CAnimManager_StateInfoGet(1);
    int n=uvria_CAnimManager_StateInfoGetAnimCount(1);
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,30);
    int bola=-1;if(uvria_cBall.alcance>2670) bola=uvria_CPlayer_GetRotPoint_3d(este,uvria_cBall.posicao);
    uvria_TPoint3D proj;proj.z=uvria_CBallProj_GetTimeHeight(&uvria_cBallProj,11);
    int limite=uvria_XMATH_InterpolateClamp(proj.z,0,32768,1365,2048);
    int atual=uvria_CPlayer_GetTrueRot(este);if(rot==-1) rot=atual;
    uint32_t f=flags;uvria_BuscaDominio_3 b={rot,modo,atual,bola,uvria_giro_controle_3(atual,bola),1048576/passo,limite,(f>>3)&2,(((f&4)<<1)|((f>>2)&2)|((f&512)<<1))^0x408};
    uvria_MelhorDominio_3 melhor={-1,0,2147483647};
    for(int atraso=0;atraso<4;atraso++) for(int i=0;i<n;i++) uvria_avalia_dominio_3(este,setup,b,grupo->indices[i].id_anim,atraso,&melhor,&proj);
    if(melhor.id==-1){ uvria_CAnimManager_StateInfoGetAnimCount(1);return 0; }
    if(melhor.atraso>0) return -1;
    este->estado=1;uvria_CPlayer_SetAnim(este,melhor.id);return 1;
}

typedef struct {int minimo,maximo;} uvria_LimiteTend_3;
UVRIA_JOGO(_ZN7CPlayer15s_iMaxTendFrameE) extern const uvria_LimiteTend_3 uvria_CPlayer_s_iMaxTendFrame[21];
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *vetor,int escala);
static int uvria_modulo_tend_3(int x,int y,int z,int divisor)
{
    x/=divisor;y/=divisor;z/=divisor;
    int soma=(int32_t)((uint32_t)x*x+(uint32_t)y*y+(uint32_t)z*z);
    return (int32_t)((uint32_t)(int32_t)sqrt((double)(float)soma)*divisor);
}
static int uvria_limite_tend_3(uvria_CPlayer_3 *j)
{
    const uvria_LimiteTend_3 *l=&uvria_CPlayer_s_iMaxTendFrame[j->estado];
    return uvria_XMATH_InterpolateClamp(j->ponto_defesa.z,0,32768,l->minimo,l->maximo);
}
static void uvria_salto_tend_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,int n)
{
    int h=uvria_CBallProj_GetTimeHeight(&uvria_cBallProj,n);
    int dif=(int32_t)((uint32_t)h-(uint32_t)j->escala*a->pontos[j->indice_ponto].altura);
    if(!dif || j->posicao.z || j->velocidade.z) return;
    int t=n-1,queda=(int32_t)(49u*t*t);
    if(queda<dif) {
        int v=(int32_t)(98u*t);if(t) v=(int32_t)((uint32_t)v+(int32_t)((uint32_t)dif-queda)/t);
        j->velocidade.z=v>2048?2048:v;
    }
}
static int uvria_tend_sem_raiz_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,int t)
{
    uvria_salto_tend_3(j,a,t);int espera=t-1;
    int x=(int32_t)((uint32_t)j->alvo.x-j->posicao.x-(uint32_t)j->velocidade.x*espera)/t;
    int y=(int32_t)((uint32_t)j->alvo.y-j->posicao.y-(uint32_t)j->velocidade.y*espera)/t;
    int d=uvria_modulo_tend_3(x,y,0,128),lim=(int32_t)(5u*uvria_limite_tend_3(j))/4;
    if(d>lim) {
        if((int32_t)((uint32_t)d-lim)>16384) return -1;
        x=(int32_t)((uint32_t)lim*x)/d;y=(int32_t)((uint32_t)lim*y)/d;
    }
    j->posicao.x=(int32_t)((uint32_t)j->posicao.x+x);j->posicao.y=(int32_t)((uint32_t)j->posicao.y+y);
    a=uvria_CPlayer_GetAnimData(j);const uvria_PontoAcao_3 *p=&a->pontos[j->indice_ponto];
    int ax=j->alvo.x;float ang=(float)((2u*((uint32_t)p->rot+(uint16_t)j->rot_destino))&32766)*3.14159274f*0.00006103515625f;
    int raio=(int32_t)((uint32_t)j->escala*p->distancia)/1024;
    float sn=sinf(ang);int ay=j->alvo.y;float cs=cosf(ang);
    int sx=(int32_t)((uint32_t)(int)((double)sn*16384.0)*raio)/32;
    int cy=(int32_t)((uint32_t)(int)((double)cs*16384.0)*raio)/32;
    return uvria_modulo_tend_3((int32_t)(0u-sx-ax+j->posicao.x-j->alvo.x+j->ponto_defesa.x),
        (int32_t)((uint32_t)cy-ay+j->posicao.y-j->alvo.y+j->ponto_defesa.y),(int32_t)((uint32_t)j->posicao.z-j->alvo.z),128);
}
static int uvria_tend_raiz_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,int t,int rot)
{
    if((unsigned)j->estado>20 || !(0x112666u&(1u<<j->estado))) { j->alvo=j->posicao;return 0; }
    uvria_TPoint d;j->rot=j->rot_acao;uvria_CPlayer_GetRootBoneOfs(j,&d,a);j->rot=rot;
    int x=(int32_t)((uint32_t)j->posicao.x-d.x), y=(int32_t)((uint32_t)j->posicao.y-d.y);
    int lim=uvria_limite_tend_3(j),vert=2048;
    switch(j->estado) {
    case 9:lim=uvria_CPlayer_AttributeInterpolate_Internal(j,9,512,1024,-1,-1,-1);break;
    case 16:lim=3276;vert=768;break;
    case 10:lim=uvria_CPlayer_AttributeInterpolate_Internal(j,9,1638,2048,-1,-1,-1);break;
    case 20:lim=uvria_CPlayer_AttributeInterpolate_Internal(j,4,2048,4096,-1,-1,-1);
        if(j->anim_mistura!=-1 && uvria_CAnimManager_s_tAnimData[j->anim_mistura].estado==20) lim=16384;break;
    default:lim=(int32_t)((uint32_t)lim*5u)/4;break;
    }
    d.x=(int32_t)((uint32_t)j->alvo.x-x-(uint32_t)j->velocidade.x*(t-1));
    d.y=(int32_t)((uint32_t)j->alvo.y-y-(uint32_t)j->velocidade.y*(t-1));
    int m=uvria_modulo_tend_3(d.x,d.y,0,64)/t;
    uvria_XMATH_Normalize(&d,m<lim?m:lim);
    j->posicao.x=(int32_t)((uint32_t)j->posicao.x+d.x);j->posicao.y=(int32_t)((uint32_t)j->posicao.y+d.y);
    int dz=(int32_t)((uint32_t)j->alvo.z-j->posicao.z)/t;
    int h=(int32_t)((uint32_t)j->posicao.z+(dz<vert?dz:vert));
    j->posicao.z=h<0?0:h;j->velocidade.z=0;
    return uvria_modulo_tend_3((int32_t)((uint32_t)d.x+x-j->alvo.x),(int32_t)((uint32_t)d.y+y-j->alvo.y),(int32_t)((uint32_t)j->posicao.z-j->alvo.z),128);
}
/* _ZN7CPlayer10ActionTendEiP8TPoint3D @002f6640
*/
int uvria_CPlayer_ActionTend(uvria_CPlayer_3 *este,int tempo,uvria_TPoint3D *posicao)
{
    const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
    if(este->tipo_acao==16) return 0;
    if(tempo==1) este->quadro=a->pontos[este->indice_ponto].quadro;
    int rot=este->rot,d=uvria_delta_angulo_3(este->rot_destino,rot);
    if(uvria_modulo_3(d)>(int32_t)((uint32_t)(tempo-4)*128)) {
        if(tempo<=4) rot=(uint16_t)este->rot_destino;
        else rot=(uint16_t)(rot+d/(tempo-4)+(d<=0?128:-128));este->rot=rot;
    }
    if(!(a->bandeiras&4096)) return uvria_tend_sem_raiz_3(este,a,tempo);
    int dist=uvria_tend_raiz_3(este,a,tempo,rot);if(posicao) *posicao=este->ponto_defesa;return dist;
}

typedef struct {
    int rot,rot_inicial,rot_bola,modo,vel,estado,indice_base,inverso,tolerancia,menor_altura,maior_altura,limite;
    uint32_t flags,exige,veta;int time,numero,presa;
    uvria_TPoint movimento;
} uvria_CriterioAcao_3;
typedef struct {int id,atraso,nota,menor_tempo,janelas,vel_atual,vel_escolhida;} uvria_SelecaoAcao_3;
static void uvria_janela_acao_3(uvria_CPlayer_3 *j,uvria_TActionSetup *setup,const uvria_CriterioAcao_3 *c,uvria_SelecaoAcao_3 *s,
    const uvria_AnimJogador_3 *a,int id,int tempo,int rot,int altura,int base,int atraso)
{
    int indice=(int32_t)((uint32_t)c->indice_base+atraso);
    if(indice>(int32_t)((uint32_t)s->menor_tempo+1)) return;
    int t=(int32_t)((uint32_t)tempo+atraso),i=(int32_t)((uint32_t)t+uvria_cBallProj.inicio)%320;
    uvria_TPoint3D proj=uvria_cBallProj.trajeto[i].posicao;
    int dz=(int32_t)((uint32_t)proj.z-altura);
    if((uint32_t)dz+8192u>16384) return;
    const uvria_PontoAcao_3 *p=&a->pontos[0];
    float ang=(float)((2u*((uint32_t)p->rot+rot))&32766)*3.14159274f*0.00006103515625f;
    int raio=(int32_t)((uint32_t)j->escala*p->distancia)/1024;
    int sn=(int)((double)sinf(ang)*16384.0);uvria_TPoint toque,raiz;
    toque.x=(int32_t)((uint32_t)sn*raio)/32;
    int cs=(int)((double)cosf(ang)*16384.0);
    toque.y=-((int32_t)((uint32_t)cs*raio)/32);
    uvria_CAnimManager_GetRootBoneOfs(&raiz,id,p->quadro,j->escala,rot-a->rot_inicial);
    toque.x=(int32_t)((uint32_t)c->movimento.x*t+j->posicao.x+toque.x-raiz.x);
    toque.y=(int32_t)((uint32_t)c->movimento.y*t+j->posicao.y+toque.y-raiz.y);
    int dist=uvria_XMATH_Distance(&toque,(const uvria_TPoint *)&proj);
    uint32_t nota=(uint32_t)base+uvria_modulo_3(dz);
    if(!(c->flags&4096)) {
        s->vel_atual=dist/tempo;if(s->vel_atual>c->limite) return;
        nota+=s->vel_atual;
    }
    if((int32_t)nota<s->nota) {
        if(indice<s->menor_tempo) s->menor_tempo=indice;
        if(setup) {
            setup->rot=rot;setup->desconhecido_0=id;setup->b=0;setup->a=tempo;
            setup->destino=proj;setup->velocidade.z=0;
            setup->velocidade.x=(int32_t)((uint32_t)c->movimento.x-raiz.x/tempo);
            setup->velocidade.y=(int32_t)((uint32_t)c->movimento.y-raiz.y/tempo);
        }
        s->vel_escolhida=s->vel_atual;s->id=id;s->nota=(int32_t)nota;s->atraso=atraso;
    }
    if(s->id>=0 && !s->atraso && s->vel_escolhida<(int32_t)(2u*c->limite)/3) s->janelas=1;
}
static void uvria_avalia_acao_3(uvria_CPlayer_3 *j,uvria_TActionSetup *setup,const uvria_CriterioAcao_3 *c,uvria_SelecaoAcao_3 *s,int id)
{
    uint32_t nota=uvria_XSYS_Random(128);
    const uvria_AnimJogador_3 *a=&uvria_CAnimManager_s_tAnimData[id];
    if((a->bandeiras&c->exige)!=c->exige || (a->bandeiras&c->veta)) return;
    int inf=a->lado;if(inf-c->menor_altura>c->modo) return;
    int sup=a->fase;if((int32_t)((uint32_t)sup+c->maior_altura)<c->modo) return;
    if(c->modo<inf || c->modo>sup) nota+=16384;
    int acao=uvria_CAnimManager_GetActionTime(id,0),giro=(int16_t)a->rot_corrida;
    if(uvria_delta_angulo_3(giro,0)*uvria_delta_angulo_3(c->rot,c->rot_inicial)<0) return;
    int rot=(int32_t)((uint32_t)c->rot-giro),erro=uvria_modulo_3(uvria_delta_angulo_3(rot,j->rot));
    if(erro>a->limite_giro) return;
    int chegada=uvria_delta_angulo_3(c->rot_bola,rot);
    int minimo=a->chegada_min;if(chegada<minimo-c->tolerancia) return;
    int maximo=a->chegada_max;if(chegada>maximo+c->tolerancia) return;
    int altura=(int32_t)((uint32_t)j->escala*a->pontos[0].altura);
    nota+=2048u*uvria_modulo_3((int32_t)((uint32_t)c->modo-(sup+inf)/2))+12u*erro;
    if(!c->presa) nota+=16u*uvria_modulo_3(chegada-(minimo+maximo)/2);
    if((unsigned)c->estado-1>=2 && (a->velocidade_min>c->vel || a->velocidade_max<c->vel)) return;
    uint32_t f=a->bandeiras;
    if(((f&256) && uvria_tGame.lados_pes[c->time].pes[c->numero].pe==1) ||
       ((f&128) && !uvria_tGame.lados_pes[c->time].pes[c->numero].pe)) {
        if(f&2048) return;
        if(c->estado==13) nota+=4096;
    }
    if(f&64) nota+=(c->flags&128)?-10240:10240;
    int tempo=(int32_t)((uint32_t)acao*c->inverso)/1024;
    for(int k=0;k<s->janelas;k++) uvria_janela_acao_3(j,setup,c,s,a,id,tempo,rot&16383,altura,(int32_t)nota,k);
}
/* _ZN7CPlayer22SetAnimFromStateActionEiiiiiiP12TActionSetupii @002fa1f8
 * Fronteira de pontuação: 2147221504 (distância no eixo, reduzida pelo motor) + 127*2048 + 1920 de altura + sorteio 127 = INT_MAX. O primeiro candidato nesse caso não substitui a sentinela.
*/
int uvria_CPlayer_SetAnimFromStateAction(uvria_CPlayer_3 *este,int rot,int velocidade,int modo,int inicio,int flags,int passo,uvria_TActionSetup *setup,int janelas,int limite)
{
    const uvria_GrupoAnim_3 *g=uvria_CAnimManager_StateInfoGet(este->estado);
    int time=este->time,numero=este->numero,n=uvria_CAnimManager_StateInfoGetAnimCount(este->estado);
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,(int32_t)((uint32_t)janelas+30));
    uvria_TPoint3D pr;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&pr,5);
    int bola=uvria_CPlayer_GetRotPoint_3d(este,uvria_cBall.posicao),estado=este->estado;
    int tolerancia=estado==1 || uvria_cBall.alcance>=1280?0:1024;
    int presa=este->cabeca_presa;
    if(limite==-1) {
        pr.z=uvria_CBallProj_GetTimeHeight(&uvria_cBallProj,12);
        const uvria_LimiteTend_3 *l=&uvria_CPlayer_s_iMaxTendFrame[este->estado];
        limite=uvria_XMATH_InterpolateClamp(pr.z,0,32768,l->minimo,l->maximo);
    }
    int e=este->estado,baixo=e==1?16:e==13?2:0,cima=e==1?16:e==13?pr.z/8192:0;
    int atual=este->rot;uvria_TPoint movimento;uvria_CPlayer_GetRootBoneMove(este,&movimento);
    if(rot==-1) rot=atual;
    uint32_t f=flags;
    uvria_CriterioAcao_3 c={rot,atual,bola,modo,velocidade,estado,inicio,1048576/passo,tolerancia,baixo,cima,limite,
      f,((f>>3)&2)|((f>>6)&1),(((f&4)<<1)|((f>>5)&1)|((f&512)<<1)|((f>>2)&66)|((f&2)<<3))^0x418,time,numero,presa,movimento};
    uvria_SelecaoAcao_3 s={-1,-1,2147483647,999,janelas,0,0};
    for(int i=0;i<n;i++) uvria_avalia_acao_3(este,setup,&c,&s,g->indices[i].id_anim);
    if(s.id==-1){uvria_CAnimManager_StateInfoGetAnimCount(este->estado);return 0;}
    if(s.atraso>0) return -1;uvria_CPlayer_SetAnim(este,s.id);return 1;
}

UVRIA_JOGO(_Z17XMATH_Normalize2D8TPoint3Di) extern uvria_TPoint3D uvria_XMATH_Normalize2D(uvria_TPoint3D origem,int tamanho);
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador);
static uvria_TPoint uvria_vetor_controle_3(const uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a)
{
    const uvria_PontoAcao_3 *p=&a->pontos[1];int raio=(int32_t)((uint32_t)j->escala*p->distancia)/1024;
    float ang=(float)((2u*(p->rot+j->rot))&32766)*3.14159274f*0.00006103515625f;
    int sn=(int)((double)sinf(ang)*16384.0),cs=(int)((double)cosf(ang)*16384.0);
    return (uvria_TPoint){(int32_t)((uint32_t)sn*raio)/32,-((int32_t)((uint32_t)cs*raio)/32)};
}
static void uvria_empurra_controle_3(uvria_TPoint *p,int rot,int modulo)
{
    float ang=(float)(rot*2)*3.14159274f*0.00006103515625f;
    int sn=(int)((double)sinf(ang)*16384.0);
    p->x=(int32_t)((uint32_t)p->x+(int32_t)((uint32_t)sn*modulo)/16384);
    int cs=(int)((double)cosf(ang)*16384.0);
    p->y=(int32_t)((uint32_t)p->y+(int32_t)((uint32_t)cs*(0u-modulo))/16384);
}
static int uvria_final_em_passe_3(uvria_CPlayer_3 *j,const uvria_AnimJogador_3 *a,int ang,int rot)
{
    int lim=6144;
    if(ang!=-1 && uvria_modulo_3(uvria_delta_angulo_3(ang,rot))<1024) lim=uvria_CPlayer_IsSprinting(j)?16384:8192;
    int fator=uvria_XMATH_InterpolateClamp(j->atributos[8],50,99,125,75);
    int minimo=(int32_t)((uint32_t)fator*lim)/100,modulo=uvria_modulo_tend_3(j->velocidade.x,j->velocidade.y,j->velocidade.z,1);
    uvria_TPoint raiz,toque;uvria_CPlayer_GetRootBoneOfs(j,&raiz,a);if(modulo<minimo) modulo=minimo;
    int altura=4096;
    if(!a->pontos[1].quadro) {
        int q=j->quadro;j->quadro=65536;uvria_CPlayer_GetRootBoneOfs(j,&toque,a);j->quadro=q;uvria_empurra_controle_3(&toque,rot,modulo);
    } else {
        toque=uvria_vetor_controle_3(j,a);if(ang!=-1) uvria_empurra_controle_3(&toque,rot,modulo);
        int h=(int32_t)((uint32_t)j->escala*a->pontos[1].altura);if(h>4096) altura=h;
    }
    int t=(int32_t)(65536u-j->quadro)/j->passo;if(t<14) t=14;
    j->velocidade.x/=4;j->velocidade.y/=4;j->velocidade.z/=4;
    uvria_TPoint3D p={(int32_t)((uint32_t)toque.x-raiz.x+j->posicao.x+(int32_t)((uint32_t)j->velocidade.x*t)/2),
        (int32_t)((uint32_t)toque.y-raiz.y+j->posicao.y+(int32_t)((uint32_t)j->velocidade.y*t)/2),altura};
    int f=uvria_cBall.posicao.z<16384 && altura<16384 ?
        uvria_CBall_SetBallMoveToPosLow(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,p,t):
        uvria_CBall_SetBallMoveToPos(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,p,t,0);
    int ajuste=uvria_XMATH_InterpolateClamp(uvria_cBall.alcance,8010,12015,0,1024);
    ajuste=uvria_XMATH_InterpolateClamp(j->atributos[8],99,50,0,(int32_t)((uint32_t)ajuste*3204u)/1024);
    return (int32_t)(((uint32_t)ajuste+f)*uvria_tGame.fator_controle)/1024;
}
/* _ZN7CPlayer13ControlFinishEiii @00300fa0
 * Trocar o limite 21 por 22 é equivalente: o bit 21 não pertence à máscara 0x100022.
*/
void uvria_CPlayer_ControlFinish(uvria_CPlayer_3 *este,int angulo,int time,int numero)
{
    const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);if(a->bandeiras&16) return;
    int e=este->estado;bool passe=(unsigned)e<21 && ((1u<<e)&0x100022);
    int rot,modulo;
    if(passe) {
        rot=este->rot_destino;modulo=uvria_final_em_passe_3(este,a,angulo,rot);
        uvria_cBall.velocidade=uvria_XMATH_Normalize2D(uvria_cBall.velocidade,modulo);
    } else {
        uvria_CPlayer_SetRot(este,este->rot&16383,false);rot=este->rot;
        uvria_TPoint raiz;uvria_CPlayer_GetRootBoneOfs(este,&raiz,a);
        uvria_TPoint toque=uvria_vetor_controle_3(este,a);int h=uvria_cBall.posicao.z/2;
        uvria_TPoint3D alvo={(int32_t)((uint32_t)toque.x-raiz.x+este->posicao.x),(int32_t)((uint32_t)toque.y-raiz.y+este->posicao.y),h>4096?h:4096};
        int t=(int32_t)(65536u-este->quadro)/este->passo;
        int f=uvria_CBall_SetBallMoveToPosLow(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,alvo,t);
        modulo=(int32_t)((uint32_t)uvria_tGame.fator_controle*f)/1024;
        uvria_cBall.velocidade=uvria_XMATH_Normalize2D(uvria_cBall.velocidade,modulo);uvria_CBallProj_EnsureProj(&uvria_cBallProj,t);
    }
    int minz=passe?-490:-1024;if(uvria_cBall.velocidade.z<minz) uvria_cBall.velocidade.z=minz;
    uvria_cBall.giro=(uvria_TPoint3D){0,0,0};este->posicao.z/=2;
    uvria_GL_SetTouch(time,numero,true,8,"Control 1");este->cabeca_presa=1;
    uvria_GC_DribbleSet(este->time,este->numero,rot);uvria_tGame.espera_controle=0;
    if(passe) uvria_GC_SelectPlayerEnsurePlayerControlled(este->time,este->numero);
}

UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_BolaJogador_3 *bola,int x,int y,int z);
UVRIA_JOGO(_Z22X_PLAYEROPPONENTDISTSQiii) extern int uvria_X_PLAYEROPPONENTDISTSQ(int time,int camisa,int adversario);
UVRIA_JOGO(_Z31COL_DetectPlayerOnPlayerContactP7CPlayerS0_iiib) extern int uvria_COL_DetectPlayerOnPlayerContact(uvria_CPlayer_3 *a,uvria_CPlayer_3 *b,int n,int adversario,int time,bool dono);
UVRIA_JOGO(_Z16LOG_FoulEvaluateRbP7CPlayerS1_) extern void uvria_LOG_FoulEvaluate(bool *falta,uvria_CPlayer_3 *a,uvria_CPlayer_3 *b);
UVRIA_JOGO(_Z16ACT_GetImpactRotP7CPlayerS0_) extern int uvria_ACT_GetImpactRot(uvria_CPlayer_3 *a,uvria_CPlayer_3 *b);
UVRIA_JOGO(_ZN7CPlayer4FellE8TPoint3DS0_b) extern void uvria_CPlayer_Fell_pontos(uvria_CPlayer_3 *este,uvria_TPoint3D ate,uvria_TPoint3D de,bool grave);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int som,bool repetir);
UVRIA_JOGO(_Z24GL_InjuryIsPlayerInjuredi) extern int uvria_GL_InjuryIsPlayerInjured(int time);
UVRIA_JOGO(_Z28GL_InjuryCanPlayerGetInjuredii) extern bool uvria_GL_InjuryCanPlayerGetInjured(int time,int camisa);
UVRIA_JOGO(_Z22GL_InjuryReduceFitnessP11TPlayerInfoP7CPlayer) extern int uvria_GL_InjuryReduceFitness(uvria_PeJogador_3 *ficha,uvria_CPlayer_3 *jogador);
UVRIA_JOGO(_ZN9CGameLoop19PlayerObjectsUpdateEv) extern void uvria_CGameLoop_PlayerObjectsUpdate(void);
typedef struct {uint8_t opaco;} uvria_CenaLesao_3;
UVRIA_JOGO(_Z25NISCallback_InjuryProcessP9CNISScenei) extern void uvria_NISCallback_InjuryProcess(uvria_CenaLesao_3 *cena,int motivo);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo,void (*inicio)(int),void (*processa)(uvria_CenaLesao_3 *,int),int indice,bool a,bool b);
static bool uvria_dono_carrinho_3(const uvria_CPlayer_3 *j)
{ return (j->time==uvria_tGame.lado && j->numero==uvria_tGame.numero_fase) || (j->time==uvria_tGame.toque_lado && j->numero==uvria_tGame.toque_numero); }
static void uvria_contato_carrinho_3(uvria_CPlayer_3 *j,uvria_CPlayer_3 *r,int numero,bool dono)
{
    if(uvria_XSYS_Random((int)r->atributos[8]-50)>20) {uvria_CPlayer_Trip(r,20,r->rot);return;}
    if(dono) {
        uvria_CPlayer_SetRot(r,r->rot,false);
        uvria_CPlayer_Fell_pontos(r,uvria_tGame.choque_b,uvria_tGame.choque_a,false);
        uvria_SNDGAME_PlaySFX(33,false);return;
    }
    bool falta;uvria_LOG_FoulEvaluate(&falta,j,r);
    int ferido=falta?0:uvria_GL_InjuryIsPlayerInjured(r->time);
    bool pode=uvria_GL_InjuryCanPlayerGetInjured(r->time,numero);
    bool grave=ferido==1 && pode && r->estado!=11 && !uvria_tGame.cena_lesao;
    uvria_CPlayer_Fell_pontos(r,uvria_tGame.choque_b,uvria_tGame.choque_a,grave);
    uvria_SNDGAME_PlaySFX(33,false);
    if(grave) {
        uvria_GL_InjuryReduceFitness(&uvria_tGame.lados_pes[r->time].pes[r->numero],r);
        uvria_CGameLoop_PlayerObjectsUpdate();
        uvria_NIS_Start(4,0,uvria_NISCallback_InjuryProcess,0,false,false);uvria_tGame.cena_lesao=1;
    }
}
/* _ZN7CPlayer24UpdateActionSlideTackleXEi @002f6db0
*/
void uvria_CPlayer_UpdateActionSlideTackleX(uvria_CPlayer_3 *este,int tempo)
{
    (void)tempo;const uvria_AnimJogador_3 *a=uvria_CPlayer_GetAnimData(este);
    if(uvria_tGame.modo!=1) return;
    int outro=1-este->time;uvria_CPlayer_3 *r=uvria_tGame.times[outro].controles[0]->jogador_ativo;
    int n=r->numero;
    if(este->proxima_acao!=-1 && !este->peso_acao) {
        uvria_GL_SetTouch(este->time,este->numero,true,11,"Slide tackle");
        uvria_tGame.trava_toque=0;if(uvria_tGame.tempo_toque>30) uvria_tGame.tempo_toque=0;
        uvria_tGame.toque_lado=este->time;uvria_tGame.toque_numero=este->numero;
        este->peso_acao=1;uvria_tGame.etapa_idle=0;
        uvria_CBall_SetVel(&uvria_cBall,este->chute_vel.x,este->chute_vel.y,este->chute_vel.z);
    }
    bool dono=uvria_dono_carrinho_3(este);int dist=uvria_X_PLAYEROPPONENTDISTSQ(este->time,este->numero,n);
    if(dist>4096) {
        for(int i=0;i<11;i++) {int d=uvria_X_PLAYEROPPONENTDISTSQ(este->time,este->numero,i);if(d<dist){dist=d;n=i;}}
        r=uvria_tGame.elenco[outro].jogadores[n];
    }
    if(uvria_tGame.modo!=1) return;
    bool contato=false,quase=false;
    if(a->estado==9 && r->estado!=11) {
        contato=uvria_COL_DetectPlayerOnPlayerContact(este,r,este->numero,n,este->time,dono)!=-1;
        quase=!contato && dono && r->tempo_bola<32768;
    }
    if(r->estado==11 || r->estado==9 || (r->estado==7 && r->queda==20)) return;
    if(contato) uvria_contato_carrinho_3(este,r,n,dono);
    else if(quase) {int rot=uvria_ACT_GetImpactRot(este,r);if(uvria_CPlayer_Trip(r,0,rot)==1) uvria_SNDGAME_PlaySFX(34,false);}
}
