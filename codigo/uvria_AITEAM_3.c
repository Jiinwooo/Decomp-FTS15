/* IA de equipe: deslocamento e urgência da formação. */
#include "uvria_AITEAM_3.h"
UVRIA_JOGO(tGame) extern uvria_PartidaTatica_3 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_AtletaTatica_3 *j,int rot);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_AtletaTatica_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_AtletaTatica_3 *j,int ritmo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int minimo,int maximo);
static int uvria_sub_tatica_3(int a,int b){return (int32_t)((uint32_t)a-b);}
static int uvria_abs_tatica_3(int x){return x<0?(int32_t)(0u-x):x;}
static int uvria_medida_tatica_3(uvria_TPoint alvo,uvria_TPoint ref)
{
    int x=uvria_sub_tatica_3(alvo.x,ref.x)/4096,y=uvria_sub_tatica_3(alvo.y,ref.y)/1024;
    int q=(int32_t)((uint32_t)x*x+(uint32_t)y*y);return (int)sqrt((double)(float)q);
}
static int uvria_ritmo_tatica_3(uvria_AtletaTatica_3 *j)
{
    uvria_TPoint foco=uvria_tGame.ia[j->time].foco;
    int a=uvria_medida_tatica_3(j->alvo,foco),b=uvria_medida_tatica_3(j->alvo,(uvria_TPoint){j->posicao.x,j->posicao.y});
    int sobra=uvria_sub_tatica_3(0x125555,uvria_abs_tatica_3(foco.y)),janela=sobra<0?0:sobra/4;
    return uvria_XMATH_InterpolateClamp(uvria_sub_tatica_3(b,a),(janela-0xa0000)/1024,(janela+0xa0000)/1024,0,4096);
}
/* _Z27AITEAM_PlayerHoldingProcessP7CPlayeriii @002a3348
*/
void uvria_AITEAM_PlayerHoldingProcess(uvria_AtletaTatica_3 *j,int time,int numero,int modo)
{
    if((j->estado==4 && j->dist<=16384) || ((unsigned)j->estado-3>=2 && j->dist<=65536 && uvria_tGame.formando)){
        uvria_CPlayer_Stop(j,-1);return;
    }
    int sentido=1-2*time,primitivo=j->time;uvria_TPoint destino;destino.y=j->alvo.y;
    if(uvria_CMatchSetup_ms_tInfo.modo!=7 && (int32_t)((uint32_t)destino.y*sentido)>(int32_t)((uint32_t)uvria_tGame.limite[time]*sentido-32768)){
        destino.x=j->posicao.x;destino.y=(uint32_t)uvria_tGame.limite[time]-32768u*sentido;
    }else destino.x=j->alvo.x;
    uvria_CPlayer_SetMoveDest_ponto(j,destino);
    int ritmo=4096;
    if(modo==-1 || uvria_tGame.jogadores[time][numero]->ativo_ia!=1 || (int32_t)((uint32_t)uvria_sub_tatica_3(j->posicao.y,uvria_tGame.ia[primitivo].foco.y)*sentido)<=65536)
        ritmo=uvria_ritmo_tatica_3(j);
    if(ritmo>2048){if(ritmo<2662)ritmo=2048;if(uvria_tGame.fase!=1)ritmo/=2;}
    uvria_CPlayer_SetUrgency(j,ritmo);
}

UVRIA_JOGO(cBall) extern volatile uvria_TPoint3D uvria_cBall;
static void uvria_sobe_pontas_3(uvria_FormacaoTatica_3 *f,int inicio,int numero,int divisor)
{
    int d=uvria_sub_tatica_3(f->linha_meio,f->linha_atras)/divisor;
    f->zonas[inicio].p.y=(uint32_t)f->zonas[inicio].p.y+d;
    f->zonas[inicio+numero-1].p.y=(uint32_t)f->zonas[inicio+numero-1].p.y+d;
}
/* _Z26AITEAM_FormationZoneAdjustii @002a436c
*/
void uvria_AITEAM_FormationZoneAdjust(int time,int modo)
{
    if(uvria_tGame.fase==6 || uvria_tGame.fase==15)return;
    uvria_FormacaoTatica_3 *f=&uvria_tGame.ia[time];if(uvria_tGame.times[time].formacao==20)return;
    int n=f->meias,inicio=f->inicio_meio,sinal=1-2*time;bool avanca=modo==-1;
    if(avanca){
        if(f->defesas>2)uvria_sobe_pontas_3(f,f->inicio_defesa,f->defesas,3);
        if(n>2)uvria_sobe_pontas_3(f,inicio,n,4);
    }
    if(n>3){
        if(!(n&1))avanca=(int32_t)((uint32_t)uvria_cBall.x*sinal)>0;
        int d=(int32_t)((uint32_t)uvria_sub_tatica_3(f->linha_meio,f->linha_atras)*sinal*(avanca?1:-1))/4;
        for(int i=inicio+1;i<inicio+n-2;++i)f->zonas[i].p.y=(uint32_t)f->zonas[i].p.y+d;
    }
    if(f->atacantes>=2){
        int first=f->inicio_ataque+((int32_t)((uint32_t)uvria_cBall.x*sinal)>0);
        for(int i=first;i<f->inicio_ataque+f->atacantes;i+=2)f->zonas[i].p.y=(uint32_t)f->zonas[i].p.y-0x30000u*sinal;
    }
}

UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z15AIGAME_IsCornerv) extern bool uvria_AIGAME_IsCorner(void);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int minimo,int maximo);
static int uvria_largura_base_3(uvria_FormacaoTatica_3 *f,int *centro)
{
    if(uvria_tGame.fase==4){
        int gol=uvria_G_vGoalPos[1-uvria_tGame.lado_reinicio].y;
        return uvria_XMATH_InterpolateClamp(uvria_abs_tatica_3(uvria_sub_tatica_3(f->foco.y,gol))/1024,1600,2560,0x150000,0x1f8000);
    }
    if(uvria_tGame.fase==8){*centro=uvria_tGame.reinicio.x<0?-0xb0000:0xb0000;return 0x1f8000;}
    if(uvria_AIGAME_IsCorner()){*centro=0;return 0x150000;}return 0x2a0000;
}
static uvria_TPoint uvria_extremos_tatica_3(int centro,int largura,int sinal)
{
    int metade=(int32_t)((uint32_t)largura*sinal)/2;
    return (uvria_TPoint){(uint32_t)centro-metade,(uint32_t)centro+metade};
}
/* _Z30AITEAM_FormationWidthCalculateii @002a6b94
*/
void uvria_AITEAM_FormationWidthCalculate(int time,int modo)
{
    uvria_FormacaoTatica_3 *f=&uvria_tGame.ia[time];int sinal=2*time-1,centro=f->foco.x/3;
    int largura=uvria_largura_base_3(f,&centro);
    if(!modo){int y=(int32_t)((uint32_t)f->foco.y*sinal)/1376;largura=(uint32_t)(largura/1024)*uvria_XMATH_InterpolateClamp(y,0,1024,900,700);}
    if(f->estrategia&1)largura=(int32_t)(11u*largura)/10;else if(f->estrategia&2)largura=(int32_t)(9u*largura)/10;
    int defesa=(int32_t)((uint32_t)(f->defesas+4)*largura)/10;
    if(f->defesas>=2){int maximo=modo?0x90000:0x60000;if(defesa/(f->defesas-1)>maximo)defesa=maximo*(f->defesas-1);}
    f->largura[0]=uvria_extremos_tatica_3(centro,defesa,sinal);
    f->largura[1]=uvria_extremos_tatica_3(centro,(int32_t)((uint32_t)(f->meias+4)*largura)/10,sinal);
    f->largura[2]=uvria_extremos_tatica_3(centro/4,(int32_t)((uint32_t)(f->atacantes+4)*largura)/20,sinal);
    for(int i=0;i<3;i++){
        f->largura[i].y=uvria_XMATH_Clamp(f->largura[i].y,-0x120000,0x120000);
        f->largura[i].x=uvria_XMATH_Clamp(f->largura[i].x,-0x120000,0x120000);
    }
}

UVRIA_JOGO(_ZN7CPlayer11IsSprintingEv) extern bool uvria_CPlayer_IsSprinting(uvria_AtletaTatica_3 *j);
/* _Z27AITEAM_PlayerRunningProcessP7CPlayerii @002a3820
*/
void uvria_AITEAM_PlayerRunningProcess(uvria_AtletaTatica_3 *j,int numero,int time)
{
    (void)numero;int sentido=1-2*time;uvria_TPoint destino=j->alvo;
    if(uvria_tGame.pressao[time]->posse || uvria_tGame.fase!=1){
        int linha=uvria_tGame.limite[time],virada=(int32_t)((uint32_t)linha*sentido);
        if((int32_t)((uint32_t)j->posicao.y*sentido)>(int32_t)((uint32_t)virada+65536) && (int32_t)((uint32_t)destino.y*sentido)>virada)
            destino.y=(uint32_t)linha+65536u*sentido;
    }
    uvria_CPlayer_SetMoveDest_ponto(j,destino);
    int centro=uvria_medida_tatica_3(j->alvo,uvria_tGame.ia[j->time].foco);
    int dist=uvria_medida_tatica_3(j->alvo,(uvria_TPoint){j->posicao.x,j->posicao.y});
    uvria_CPlayer_SetUrgency(j,uvria_XMATH_InterpolateClamp(uvria_sub_tatica_3(dist,centro),-1120,160,0,4096));
    if(uvria_CPlayer_IsSprinting(j) && uvria_tGame.pressao[time]->posse && (int32_t)((uint32_t)j->posicao.y*sentido)>(int32_t)((uint32_t)uvria_tGame.limite[time]*sentido-131072))
        uvria_CPlayer_SetUrgency(j,4096);
    if((uint32_t)j->dist<32768)for(int i=0;i<4;i++){
        uvria_CorridaTatica_3 *c=&uvria_tGame.ia[time].corridas[i];
        if(c->tempo && c->p.x==j->alvo.x && c->tempo>=31 && c->p.y==j->alvo.y)c->tempo=30;
    }
}

/* _Z39AITEAM_FormationDynamicResetZoneIndexesi @002a70b4
*/
void uvria_AITEAM_FormationDynamicResetZoneIndexes(int time)
{
    uvria_FormacaoTatica_3 *f=&uvria_tGame.ia[time];int zona=0;
    for(int jogador=0;jogador<11;++jogador){
        if(f->ativos[jogador]){f->jogador_de_zona[zona]=jogador;f->zona_de_jogador[jogador]=zona++;}
        else f->zona_de_jogador[jogador]=-1;
    }
}

UVRIA_JOGO(_Z26GAI_FORMATION_NUMSTATICDEFi) extern int uvria_GAI_FORMATION_NUMSTATICDEF(int time);
UVRIA_JOGO(_Z26GAI_FORMATION_NUMSTATICMIDi) extern int uvria_GAI_FORMATION_NUMSTATICMID(int time);
UVRIA_JOGO(_Z26GAI_FORMATION_NUMSTATICFORi) extern int uvria_GAI_FORMATION_NUMSTATICFOR(int time);
UVRIA_JOGO(_Z25GAI_FORMATION_ISSTATICDEFii) extern bool uvria_GAI_FORMATION_ISSTATICDEF(int time,int numero);
UVRIA_JOGO(_Z25GAI_FORMATION_ISSTATICMIDii) extern bool uvria_GAI_FORMATION_ISSTATICMID(int time,int numero);
UVRIA_JOGO(_Z25GAI_FORMATION_ISSTATICFORii) extern bool uvria_GAI_FORMATION_ISSTATICFOR(int time,int numero);
UVRIA_JOGO(_Z26AIGAME_IsDangerousSetPiecev) extern bool uvria_AIGAME_IsDangerousSetPiece(void);
UVRIA_JOGO(_Z25AIGAME_IsAttackingThrowInv) extern bool uvria_AIGAME_IsAttackingThrowIn(void);
static void uvria_inicio_linhas_3(uvria_FormacaoTatica_3 *f)
{
    f->inicio_defesa=1;
    f->inicio_meio=1+f->defesas;
    f->inicio_ataque=1+f->defesas+f->meias;
}
static void uvria_reorganiza_bola_parada_3(uvria_FormacaoTatica_3 *f,int modo)
{
    int n=f->defesas+f->meias+f->atacantes;
    if(modo==0){f->defesas=n*6/10;f->atacantes=n>9?n-9:0;}
    else {f->atacantes=n/2;int restam=n-f->atacantes;f->defesas=restam<2?restam:2;}
    f->meias=n-f->defesas-f->atacantes;
}
/* _Z26AITEAM_FormationDynamicSetii @002a7538
*/
void uvria_AITEAM_FormationDynamicSet(int time,int modo)
{
    uvria_FormacaoTatica_3 *f=&uvria_tGame.ia[time];
    int def=uvria_GAI_FORMATION_NUMSTATICDEF(time);
    int mid=uvria_GAI_FORMATION_NUMSTATICMID(time);
    int atk=uvria_GAI_FORMATION_NUMSTATICFOR(time);
    int foco=f->foco.y;
    f->total_evitar=0;f->defesas=def;f->meias=mid;f->atacantes=atk;
    for(int i=0;i<11;++i) f->ativos[i]=1;
    f->total_zonas=11;uvria_inicio_linhas_3(f);
    for(int i=1;i<=10;++i){
        if(!uvria_tGame.jogadores[time][i]->fora) continue;
        f->zona_de_jogador[i]=-1;
        if(uvria_GAI_FORMATION_ISSTATICDEF(time,i)==1)--f->defesas;
        else if(uvria_GAI_FORMATION_ISSTATICMID(time,i)==1)--f->meias;
        else if(uvria_GAI_FORMATION_ISSTATICFOR(time,i)==1)--f->atacantes;
        f->ativos[i]=0;--f->total_zonas;
    }
    if(uvria_AIGAME_IsDangerousSetPiece()==1) uvria_reorganiza_bola_parada_3(f,modo);
    else if(uvria_AIGAME_IsAttackingThrowIn()==1){
        if(modo==-1){
            if(f->defesas){--f->defesas;++f->atacantes;}
            if(f->meias){--f->meias;++f->atacantes;}
        }else{
            if(f->atacantes){--f->atacantes;++f->meias;}
            if(f->meias){--f->atacantes;++f->meias;}
        }
    }else{
        int y=(int32_t)((uint32_t)foco*(1-2*time));
        if(modo==-1 && (f->estrategia&8)){
            --f->defesas;if(y>0x92aaa)++f->atacantes;else ++f->meias;
        }else if(modo==0 && (f->estrategia&4)){
            --f->atacantes;if(y< -0x92aaa)++f->defesas;else ++f->meias;
        }
    }
    uvria_inicio_linhas_3(f);
}

UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_AtletaTatica_3 *j,uvria_TPoint p);
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int peso);
UVRIA_JOGO(_Z28GU_GetPlayerForwardBestSpaceP7CPlayeriiPs) extern int uvria_GU_GetPlayerForwardBestSpace(uvria_AtletaTatica_3 *j,int rot,int primeiro,int16_t *direcao);
static int uvria_mul_tatica_3(int a,int b){return (int32_t)((uint32_t)a*b);}
static int uvria_erro_angular_3(int a,int b){return ((a+8192u-b)&16383)-8192;}
static int uvria_raiz_tatica_3(int n){return (int)sqrt((double)(float)n);}
static void uvria_projeta_espaco_3(uvria_EspacoTatico_3 *e,uvria_AtletaTatica_3 *j,int16_t rot)
{
    int raio=e->livre<0xc8000?e->livre/3+0x20000:0x62aaa;
    int maximo=j->alcance/2+0x20000;
    if(raio>maximo)raio=maximo;
    if(raio<0x20000)raio=0x20000;
    float ang=(float)(2*(int)rot)*3.14159274f*0.00006103515625f;
    int x=(int)((double)sinf(ang)*16384.0)/16;
    int y=-(int)((double)cosf(ang)*16384.0)/16;
    e->alvo.x=(uint32_t)j->posicao.x+uvria_mul_tatica_3(x,raio)/1024;
    e->alvo.y=(uint32_t)j->posicao.y+uvria_mul_tatica_3(y,raio)/1024;
    int perto=(int)sqrt((double)(float)j->distancia2);
    e->perto=(uint32_t)perto<<10;
    unsigned t=(uint32_t)j->alcance>>14;if(t>20)t=20;
    e->previsao.x=j->posicao.x+t*j->velocidade.x;e->previsao.y=j->posicao.y+t*j->velocidade.y;
    e->apoio=uvria_XMATH_InterpolateClamp(perto,32,320,0,4096);
}
static void uvria_pesa_espaco_3(uvria_EspacoTatico_3 *e,uvria_AtletaTatica_3 *j,int time,int para_gol,int16_t rot)
{
    int s=1-2*time;
    int dif=uvria_mul_tatica_3(uvria_sub_tatica_3(j->posicao.y,uvria_cBall.y),s);
    int v=uvria_XMATH_InterpolateClamp(dif/1024,0,480,0,4096);
    e->apoio=(int32_t)((uint32_t)e->apoio*3+v)/4;
    e->peso=uvria_XMATH_InterpolateClamp(e->livre/1024,64,480,0,4096);
    int dx=uvria_sub_tatica_3(uvria_G_vGoalPos[1-time].x,j->posicao.x)/256;
    int dy=uvria_sub_tatica_3(uvria_G_vGoalPos[1-time].y,j->posicao.y)/256;
    int d=uvria_raiz_tatica_3((uint32_t)dx*dx+(uint32_t)dy*dy)/4;
    int a=uvria_XMATH_InterpolateClamp(d,3200,320,0,4096);
    int b=uvria_XMATH_InterpolateClamp(e->perto/1024,0,320,0,4096);
    v=(int32_t)((uint32_t)a+b+2u*e->peso)/4;e->peso=v;
    b=uvria_XMATH_InterpolateClamp(d,640,0,0,4096);if(b>v)e->peso=v=b;
    int delta=uvria_abs_tatica_3(uvria_erro_angular_3(j->rot,rot));
    if(delta>4096)e->peso=v=uvria_mul_tatica_3(v,20480-delta)/16384;
    delta=uvria_abs_tatica_3(uvria_erro_angular_3(para_gol,time?0:8192));
    if(delta>3072)e->peso=v=uvria_mul_tatica_3(v,4096-delta)/1024;
    if(uvria_mul_tatica_3(j->posicao.y,s)>uvria_mul_tatica_3(uvria_tGame.limite[time],s) && j!=uvria_tGame.excluido[time])e->peso=v/2;
}
/* _Z24AITEAM_EvaluateSpaceInfoi @002a27a8
 * A raiz do campo quadrado distancia2 recebe uint32_t em 0x2a2ae4; seu caminho de NaN em 0x2a2afc..0x2a2b04 é impossível.
*/
void uvria_AITEAM_EvaluateSpaceInfo(int time)
{
    int s=1-2*time;
    for(int i=0;i<11;++i){
        uvria_AtletaTatica_3 *j=uvria_tGame.jogadores[time][i];uvria_EspacoTatico_3 *e=&uvria_tGame.ia[time].espaco[i];
        int para=uvria_CPlayer_GetRotPoint(j,(uvria_TPoint){0,s*0x1b0000});
        if(j->fora || uvria_abs_tatica_3(j->posicao.x)>0x124000 || uvria_abs_tatica_3(j->posicao.y)>0x1b4000){
            e->livre=0;e->rot=para;e->perto=0;e->apoio=0;e->peso=0;continue;
        }
        int k=uvria_XMATH_InterpolateClamp(j->posicao.y,s*0x128000,s*0x1b8000,0,256);
        int16_t rot=uvria_GM_BlendAngle(time?0:8192,(int16_t)para,k);
        int n=uvria_GU_GetPlayerForwardBestSpace(j,rot,1,&rot);
        e->livre=(uint32_t)uvria_raiz_tatica_3(n)<<10;e->rot=rot;
        int delta=uvria_erro_angular_3(j->rot,rot);
        if(uvria_abs_tatica_3(delta)>4096){
            e->rot=rot=j->rot+(delta>0?-4096:4096);
            n=uvria_GU_GetPlayerForwardBestSpace(j,rot,0,&rot);e->livre=(uint32_t)uvria_raiz_tatica_3(n)<<9;
        }
        uvria_projeta_espaco_3(e,j,rot);
        uvria_pesa_espaco_3(e,j,time,para,rot);
    }
}

typedef struct {uint8_t n[11];} uvria_MascaraCorrida_3;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z27AIGAME_AllowAIPlayerProcessP7CPlayer) extern bool uvria_AIGAME_AllowAIPlayerProcess(uvria_AtletaTatica_3 *j);
UVRIA_JOGO(_Z27AITEAM_RunGetAggressiveDestiP6TPoint) extern bool uvria_AITEAM_RunGetAggressiveDest(int time,uvria_TPoint *destino);
UVRIA_JOGO(_Z22AITEAM_RunGetSpaceDestiP6TPoint) extern bool uvria_AITEAM_RunGetSpaceDest(int time,uvria_TPoint *destino);
UVRIA_JOGO(_Z26GM_GetPlayerNearestPointFXi6TPointPbiiii) extern int uvria_GM_GetPlayerNearestPointFX(int time,uvria_TPoint p,const uvria_MascaraCorrida_3 *excluidos,int perto,int longe,int mult_x,int mult_y);
UVRIA_JOGO(_ZN7CPlayer18GetAverageRunSpeedEv) extern int uvria_CPlayer_GetAverageRunSpeed(uvria_AtletaTatica_3 *j);
UVRIA_JOGO(_Z23AITEAM_FormationZoneAddi6TPointiiii) extern void uvria_AITEAM_FormationZoneAdd(int time,uvria_TPoint ponto,int tipo,int minimo,int maximo,int jogador);
static int uvria_duracao_corrida_3(uvria_TPoint p,uvria_AtletaTatica_3 *j)
{
    int dx=uvria_sub_tatica_3(p.x,j->posicao.x)/256,dy=uvria_sub_tatica_3(p.y,j->posicao.y)/256;
    int d=(uint32_t)uvria_raiz_tatica_3((uint32_t)dx*dx+(uint32_t)dy*dy)<<8;
    int v=uvria_CPlayer_GetAverageRunSpeed(j);
    return (int16_t)((v?d/v:0)+30);
}
static void uvria_abre_corrida_3(int time,uvria_CorridaTatica_3 *c,uvria_MascaraCorrida_3 *todos,uvria_MascaraCorrida_3 *ataque,int sorte)
{
    int estilo=uvria_tGame.times[time].estilo;
    todos->n[0]=ataque->n[0]=1;
    for(int n=1;n<=10;++n)if(!uvria_AIGAME_AllowAIPlayerProcess(uvria_tGame.jogadores[time][n]))
        todos->n[n]=ataque->n[n]=1;
    uvria_TPoint p;int ag=(int32_t)(100u-sorte)<estilo && uvria_AITEAM_RunGetAggressiveDest(time,&p);
    if(!ag && !uvria_AITEAM_RunGetSpaceDest(time,&p))return;
    int n=uvria_GM_GetPlayerNearestPointFX(time,p,ag?ataque:todos,0,0x7fffffff,1,1);
    if(n<0)return;
    c->p=p;
    if(ag){
        c->tempo=uvria_duracao_corrida_3(p,uvria_tGame.jogadores[time][n]);
        c->tempo=uvria_XMATH_Clamp(c->tempo,60,360);
    }else c->tempo=210;
    c->numero=n;c->tipo=ag;
}
static void uvria_aplica_corrida_3(int time,int sentido,uvria_CorridaTatica_3 *c)
{
    if(!c->tempo)return;
    if(c->tempo<30){
        uvria_AtletaTatica_3 *j=uvria_tGame.jogadores[time][c->numero];
        c->p=(uvria_TPoint){j->posicao.x,j->posicao.y};
    }else{
        int linha=uvria_tGame.linha_corrida[1-time];
        if((uint32_t)uvria_mul_tatica_3(uvria_sub_tatica_3(c->p.y,linha),sentido)+0x27fff <0x1ffffu){
            c->p.y=(uint32_t)linha+(uint32_t)uvria_XSYS_Random(0x50000)*sentido;
            c->tempo=uvria_duracao_corrida_3(c->p,uvria_tGame.jogadores[time][c->numero]);
            c->tempo=uvria_XMATH_Clamp(c->tempo,60,360);
        }
    }
    uvria_AITEAM_FormationZoneAdd(time,c->p,1,c->tipo,130,c->numero);
}
/* _Z17AITEAM_RunProcessi @002a8e3c
 * A igualdade em 0x2a97f8 exigiria que uma das quatro corridas de tGame estivesse na pilha do chamador; o ramo exclusivo a partir de 0x2a99b8 não existe numa partida.
*/
void uvria_AITEAM_RunProcess(int time)
{
    if(uvria_CMatchSetup_ms_tInfo.modo==7 || uvria_CMatchSetup_ms_tInfo.modo==12)return;
    uvria_CorridaTatica_3 *corridas=uvria_tGame.ia[time].corridas;
    unsigned fase=uvria_tGame.fase;
    if((fase<16 && (0x80f0u>>fase&1u)) || !uvria_tGame.formando || uvria_tGame.lado_reinicio!=time){
        for(int i=0;i<4;++i){corridas[i].tempo=0;corridas[i].numero=-1;}return;
    }
    /* Mutação equivalente: iniciar o primeiro byte com 1 não muda a chamada; o goleiro é sempre excluído antes da primeira consulta às máscaras. */
    uvria_MascaraCorrida_3 todos={{0}},ataque={{0}};
    uvria_CorridaTatica_3 *vaga=NULL;
    for(int i=0;i<4;++i){uvria_CorridaTatica_3 *c=&corridas[i];
        if(!c->tempo){vaga=c;continue;}
        if(--c->tempo==0){c->numero=-1;vaga=c;continue;}
        int n=c->numero;
        if(uvria_tGame.jogadores[time][n]->posse)c->tempo=0;
        todos.n[n]=1;if(c->tipo==1)ataque.n[n]=1;
    }
    int sorte=uvria_XSYS_Random(101);sorte=uvria_XSYS_Random(sorte);
    if(vaga)uvria_abre_corrida_3(time,vaga,&todos,&ataque,sorte);
    for(int i=0;i<4;++i)uvria_aplica_corrida_3(time,time?-1:1,&corridas[i]);
}

#include "uvria_CBallProj.h"
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_CBallProj *este,uvria_TPoint *ponto,int tempo);
static void uvria_foco_fase_3(int time,int fase,int lado,uvria_TPoint *foco)
{
    int s=1-2*time,r=1-2*lado;
    switch(fase){
    case 2: foco->x=uvria_tGame.reinicio.x;foco->y=s*0x78000-r*0x28000;break;
    case 3: foco->x=uvria_tGame.reinicio.x;foco->y=s*0xa0000-r*0x50000;break;
    case 4:{
        int x=uvria_cBall.x;foco->x=uvria_tGame.barreira?(x>0?0x30000:-0x30000):x;
        foco->y=(uint32_t)uvria_cBall.y+r*0x50000;
        foco->y=(uint32_t)uvria_XMATH_Clamp(uvria_mul_tatica_3(foco->y,r),0,0x128000)*r;break;
    }
    case 5:*foco=(uvria_TPoint){0,r*0x1b8000};break;
    case 7:*foco=(uvria_TPoint){uvria_cBall.x>0?0x20000:-0x20000,r*0x1a8000};break;
    case 8:*foco=uvria_tGame.reinicio;foco->y=(uint32_t)foco->y+(lado==time?r*0x28000:-r*0x28000);break;
    case 6:case 9:case 10:case 15:*foco=(uvria_TPoint){0,0};break;
    default:{int t=uvria_tGame.tempo_projecao[time];uvria_CBallProj_GetTimePos(&uvria_cBallProj,foco,t>=320?60:t);break;}
    }
}
/* _Z29AITEAM_FormationSetFocalPointi @002a51d4
 * O endereço do foco na estrutura de uma das duas equipes nunca coincide com o campo de reinício: em 0x2a55f4 as bases são idênticas, os deslocamentos são distintos.
*/
uvria_TPoint uvria_AITEAM_FormationSetFocalPoint(int time)
{
    uvria_FormacaoTatica_3 *f=&uvria_tGame.ia[time];
    int fase=uvria_tGame.fase,lado=uvria_tGame.lado_reinicio;
    if(uvria_tGame.formando){
        if(fase==1 && ((uvria_tGame.tempo_posse<15 && uvria_tGame.evento!=0 && uvria_tGame.evento<8) || uvria_tGame.paralisada))return f->foco;
        if(lado==1-time && uvria_tGame.tempo_disputa<=f->tempo_foco/16)return f->foco;
        if(fase==1 && uvria_tGame.quadros_reinicio<30)fase=uvria_tGame.fase_anterior;
    }
    uvria_foco_fase_3(time,fase,lado,&f->foco);
    return f->foco;
}
