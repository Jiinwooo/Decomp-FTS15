/* Conversão da base de animações para os dados usados pelo jogador. */
#include "uvria_CAnimManager.h"
typedef struct {uint16_t quadro;int16_t x,z,y;} uvria_EntradaPontoAnim_3;
typedef struct {
 uint16_t estado,flags;int16_t divisor,total;int16_t giro_freq,intervalo,bandeiras,tipo,fase,chegada_min,chegada_max,rot_corrida,desc_18,vel_min,vel_max,lim_giro,desc_20;uint8_t final_opcao,d23;
 int16_t *raiz,*giros;uvria_EntradaPontoAnim_3 pontos[4];uint16_t d4c,d4e;int16_t fim,seguinte,giro_inicio,giro_fim,percentual,velocidade;int quadro_livre;uint8_t marca,d61;int16_t id;
} uvria_EntradaAnim_3;
UVRIA_TAMANHO32(uvria_EntradaAnim_3,100);
UVRIA_LAYOUT32(uvria_EntradaAnim_3,pontos,0x2c);
UVRIA_LAYOUT32(uvria_EntradaAnim_3,fim,0x50);
typedef struct {uint16_t quadro,rot;int distancia,altura;} uvria_PontoAnim_3;
typedef struct {
 uint8_t d0[8 + UVRIA_PONTEIROS(2)], estado;int8_t fim;uint8_t d0a[2];unsigned bandeiras;
 int passo,quadro_livre;int16_t velocidade,seguinte,giro_inicio,giro_fim;uvria_PontoAnim_3 pontos[4];int total_pontos;
 int16_t *raiz,*giros;int16_t total,frequencia,intervalo,d62;uint16_t rot_corrida,desc66;int16_t vel_min,vel_max,desc6c,tipo,chegada_min,chegada_max,lado,fase,limite_giro;uint8_t opcao,d7b[9];
} uvria_DadosAnim_3;
UVRIA_TAMANHO32(uvria_DadosAnim_3,0x84);
UVRIA_LAYOUT32(uvria_DadosAnim_3,total,0x5c);
UVRIA_JOGO(_ZN12CAnimManager14s_pAnimEntriesE) extern uvria_EntradaAnim_3 *uvria_CAnimManager_s_pAnimEntries;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_DadosAnim_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_ZN12CAnimManager24SetupRootBoneInitialMoveEP9TAnimData) extern void uvria_CAnimManager_SetupRootBoneInitialMove(uvria_DadosAnim_3 *dados);
static int trunc_anim_3(double x){if(x!=x)return 0;if(x>=2147483647.0)return INT32_MAX;if(x<=-2147483648.0)return INT32_MIN;return (int)x;}
static void ponto_anim_3(uvria_DadosAnim_3 *a,const uvria_EntradaAnim_3 *e,int i){
    const uvria_EntradaPontoAnim_3 *p=&e->pontos[i];uvria_PontoAnim_3 *q=&a->pontos[i];
    q->quadro=0;
    if(!p->quadro){if(i==0){q->rot=0;q->distancia=0;q->altura=0;}return;}
    q->quadro=(uint16_t)((int)((unsigned)p->quadro<<17)/e->total);
    int x=p->x*381/128,y=p->y*381/128;
    int quadrado=(int)((unsigned)x*x+(unsigned)y*y);
    q->distancia=trunc_anim_3(sqrt((double)(float)quadrado))/64;
    q->rot=(uint16_t)((unsigned)uvria_XMATH_ArcTan(y,x)+4096u)&0x3fff;
    q->altura=p->z*381/16384;
    a->total_pontos=i+1;
}
/* _ZN12CAnimManager12AnimDataFillEi @002b47b8
*/
void uvria_CAnimManager_AnimDataFill(int id){
    uvria_DadosAnim_3 *a=&uvria_CAnimManager_s_tAnimData[id];const uvria_EntradaAnim_3 *e=&uvria_CAnimManager_s_pAnimEntries[id];
    a->estado=(uint8_t)e->estado;a->fim=e->fim==1?0:e->fim==2?-1:1;
    a->bandeiras=((e->flags&1u)<<11)|((e->flags&2u)<<9);
    if(e->seguinte<0){a->bandeiras|=0x4000;a->seguinte=(int16_t)~e->seguinte;}
    else {a->bandeiras|=0x8000;a->seguinte=e->seguinte;}
    int passo=65536/(e->divisor*e->total);
    a->passo=(int)((unsigned)passo*(unsigned)e->percentual)/100;
    a->total=e->total;a->frequencia=e->giro_freq;a->intervalo=e->intervalo;a->d62=0;
    a->giro_inicio=(int16_t)((unsigned)e->giro_inicio<<8);a->giro_fim=(int16_t)((unsigned)e->giro_fim<<8);
    a->velocidade=e->velocidade;a->quadro_livre=e->quadro_livre;a->raiz=e->raiz;a->giros=e->giros;
    a->total_pontos=0;
    for(int i=0;i<4;i++)ponto_anim_3(a,e,i);
    a->bandeiras|=(unsigned)e->bandeiras;
    uint16_t rot=(uint16_t)((unsigned)e->rot_corrida<<9);
    if((e->rot_corrida&0x7f)==16)rot=0x1fff;
    a->rot_corrida=rot==0xe000?0x2001:rot&0x3fff;
    a->desc66=e->desc_20;a->chegada_min=(int16_t)((unsigned)e->chegada_min<<9);a->chegada_max=(int16_t)((unsigned)e->chegada_max<<9);
    a->tipo=e->tipo;a->vel_min=(int16_t)((unsigned)e->vel_min<<3);a->vel_max=(int16_t)((unsigned)e->vel_max<<3);a->lado=e->tipo;a->fase=e->fase;
    a->limite_giro=(int16_t)((e->lim_giro&31u)<<9);a->desc6c=e->desc_18;a->opcao=e->final_opcao;
    uvria_CAnimManager_SetupRootBoneInitialMove(a);
}
