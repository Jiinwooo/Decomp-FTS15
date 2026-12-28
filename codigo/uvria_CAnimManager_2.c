/* Dados das animações e deslocamento do osso raiz. */
#include "uvria_pontos.h"
typedef struct {int16_t x,y;} uvria_Ponto16Anim_2;
UVRIA_TAMANHO32(uvria_Ponto16Anim_2,4);
typedef struct {
    void *anim,*referencia;
    int8_t estado;
    uint8_t desconhecido_9[4],flags,desconhecido_e[2];
    int32_t tempo;
    uint8_t desconhecido_14[0xc];
    uint16_t quadro;
    uint8_t desconhecido_22[0x54-0x22];
    uvria_Ponto16Anim_2 *raiz;
    uint8_t desconhecido_58[4 + UVRIA_PONTEIROS(1)];
    int16_t quadros,desconhecido_5e,passo;
    uint8_t desconhecido_62[0x1a];
    uvria_Ponto16Anim_2 inicio;
    uint8_t desconhecido_80[4];
} uvria_TAnimDataAM_2;
UVRIA_LAYOUT32(uvria_TAnimDataAM_2,flags,0xd);
UVRIA_LAYOUT32(uvria_TAnimDataAM_2,raiz,0x54);
UVRIA_LAYOUT32(uvria_TAnimDataAM_2,quadros,0x5c);
UVRIA_LAYOUT32(uvria_TAnimDataAM_2,inicio,0x7c);
UVRIA_TAMANHO32(uvria_TAnimDataAM_2,0x84);
typedef struct {uint8_t desconhecido_0[0x102 + UVRIA_PONTEIROS(1)];uint16_t escala;} uvria_JogadorAnim_2;
typedef struct {
    uint16_t flags,total;
    uint8_t desconhecido_4[4];
    int16_t *lista,media;
    uint8_t desconhecido_e[2];
} uvria_EstadoAnim_2;
UVRIA_TAMANHO32(uvria_EstadoAnim_2,0x10);
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_TAnimDataAM_2 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN12CAnimManager9s_bInitedE) extern bool uvria_CAnimManager_s_bInited;
UVRIA_JOGO(_ZN12CAnimManager14s_pAnimEntriesE) extern void *uvria_CAnimManager_s_pAnimEntries;
UVRIA_JOGO(_ZN12CAnimManager12s_tStateListE) extern uvria_EstadoAnim_2 uvria_CAnimManager_s_tStateList[21];
UVRIA_JOGO(_ZN12CAnimManager12s_iAnimCountE) extern int32_t uvria_CAnimManager_s_iAnimCount;
UVRIA_JOGO(_ZN12CAnimManager10s_pS16PoolE) extern int16_t *uvria_CAnimManager_s_pS16Pool;
UVRIA_JOGO(_ZN12CAnimManager13s_iStateFlagsE) extern const int32_t uvria_CAnimManager_s_iStateFlags[21];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CAnimManager10LoadAnimDBEv) extern void uvria_CAnimManager_LoadAnimDB(void);
UVRIA_JOGO(_ZN12CAnimManager12AnimDataFillEi) extern void uvria_CAnimManager_AnimDataFill(int i);

static int32_t soma_anim(int a,int b){return (int32_t)((uint32_t)a+b);}
static int32_t dif_anim(int a,int b){return (int32_t)((uint32_t)a-b);}
static int32_t mult_anim(int a,int b){return (int32_t)((uint32_t)a*b);}
static int interp_anim(int a,int b,int passo,int resto)
{
    return mult_anim(soma_anim(mult_anim(a,passo-resto),mult_anim(b,resto)),0x17d)/(passo*16);
}
static uvria_TPoint amostra_anim(const uvria_TAnimDataAM_2 *a,int fase)
{
    int n=mult_anim(a->quadros,fase)/65536;
    int i=n/a->passo,resto=n-i*a->passo;
    return (uvria_TPoint){interp_anim(a->raiz[i].x,a->raiz[i+1].x,a->passo,resto),interp_anim(a->raiz[i].y,a->raiz[i+1].y,a->passo,resto)};
}

/* _ZN12CAnimManager22GetRootBoneInitialMoveEP6TPointiP7CPlayeri @002b5380
*/
void uvria_CAnimManager_GetRootBoneInitialMove(uvria_TPoint *saida,int animacao,uvria_JogadorAnim_2 *jogador,int rot)
{
    uvria_Ponto16Anim_2 p=uvria_CAnimManager_s_tAnimData[animacao].inicio;
    float a=(float)dif_anim(mult_anim(rot,2),0x400)*3.14159274f*6.103515625e-05f;
    int s=(int)((double)sinf(a)*16384.0)/4,c=(int)((double)cosf(a)*16384.0)/4;
    int x=mult_anim(p.x,jogador->escala)/1024,y=mult_anim(p.y,jogador->escala)/1024;
    saida->x=dif_anim(mult_anim(c,x),mult_anim(s,y))/4096;
    saida->y=soma_anim(mult_anim(c,y),mult_anim(s,x))/4096;
}

/* _ZN12CAnimManager24SetupRootBoneInitialMoveEP9TAnimData @002b4eec
*/
void uvria_CAnimManager_SetupRootBoneInitialMove(uvria_TAnimDataAM_2 *este)
{
    int x=0,y=0;
    if(este->flags&16) {
        int f=mult_anim(este->tempo,2),a=f>=65536?65535:f;
        int b=f>=65536?dif_anim(65536,f):0;
        if(b>=65536)b=65535;
        uvria_TPoint p=amostra_anim(este,a),q=amostra_anim(este,b);
        x=dif_anim(p.x,q.x);y=dif_anim(p.y,q.y);
    }
    este->inicio.x=(int16_t)x;este->inicio.y=(int16_t)y;
}

/* _ZN12CAnimManager14GetRootBoneOfsEP6TPointiiii @002b54a0
*/
void uvria_CAnimManager_GetRootBoneOfs(uvria_TPoint *saida,int animacao,int fase,int escala,int rot)
{
    const uvria_TAnimDataAM_2 *a=&uvria_CAnimManager_s_tAnimData[animacao];
    int x=0,y=0;
    if(a->flags&16) {
        uvria_TPoint p=amostra_anim(a,fase);
        float ang=(float)dif_anim(mult_anim(rot,2),0x2000)*3.14159274f*6.103515625e-05f;
        int s=(int)((double)sinf(ang)*16384.0)/2,c=(int)((double)cosf(ang)*16384.0)/2;
        p.x=mult_anim(p.x,escala)/1024;p.y=mult_anim(p.y,escala)/1024;
        x=dif_anim(mult_anim(c,p.x),mult_anim(s,p.y))/8192;
        y=soma_anim(mult_anim(c,p.y),mult_anim(s,p.x))/8192;
    }
    saida->x=x;saida->y=y;
}

/* _ZN12CAnimManager16UnloadAnimationsEv @002b4250
*/
void uvria_CAnimManager_UnloadAnimations(void)
{
    if(!uvria_CAnimManager_s_bInited)return;
    if(uvria_CAnimManager_s_pAnimEntries){uvria_apaga_vetor(uvria_CAnimManager_s_pAnimEntries);uvria_CAnimManager_s_pAnimEntries=0;}
    for(int i=0;i<21;i++){
        uvria_EstadoAnim_2 *e=&uvria_CAnimManager_s_tStateList[i];
        if(e->lista)uvria_apaga_vetor(e->lista);
        e->lista=0;
    }
    if(uvria_CAnimManager_s_bInited) {
        for(int i=0;i<uvria_CAnimManager_s_iAnimCount;i++) {
            uvria_TAnimDataAM_2 *a=&uvria_CAnimManager_s_tAnimData[i];
            if(a->anim){a->referencia=0;a->anim=0;}
        }
        if(uvria_CAnimManager_s_pS16Pool)uvria_apaga_vetor(uvria_CAnimManager_s_pS16Pool);
        uvria_CAnimManager_s_pS16Pool=0;
    }
    if(uvria_CAnimManager_s_tAnimData)uvria_apaga_vetor(uvria_CAnimManager_s_tAnimData);
    uvria_CAnimManager_s_tAnimData=0;uvria_CAnimManager_s_bInited=false;
}

/* _ZN12CAnimManager17StateInfoListFillEPFvvE @002b4548
*/
void uvria_CAnimManager_StateInfoListFill(void (*callback)(void))
{
    (void)callback;
    for(int i=0;i<21;i++){
        uvria_EstadoAnim_2 *e=&uvria_CAnimManager_s_tStateList[i];
        e->flags=(uint16_t)uvria_CAnimManager_s_iStateFlags[i];
        if(uvria_CAnimManager_s_iAnimCount<1){e->media=0;e->total=0;continue;}
        int total=0;
        for(int j=0;j<uvria_CAnimManager_s_iAnimCount;j++) if(uvria_CAnimManager_s_tAnimData[j].estado==i)total++;
        if(total && !e->lista)e->lista=uvria_novo_vetor((uint32_t)total*2,0,0);
        e->media=0;total=0;
        for(int j=0;j<uvria_CAnimManager_s_iAnimCount;j++) {
            uvria_TAnimDataAM_2 *a=&uvria_CAnimManager_s_tAnimData[j];
            if(a->estado==i){
                e->lista[total++]=(int16_t)j;
                e->media=(int16_t)(e->media+(soma_anim(a->quadro,a->tempo/2)/a->tempo));
            }
        }
        e->total=(uint16_t)total;if(total)e->media=(int16_t)(e->media/total);
    }
}

/* _ZN12CAnimManager14InitAnimationsEv @002b5114
 * StateInfoListFill não usa callback no ARM original; o registro r0 é sobrescrito no início.
*/
void uvria_CAnimManager_InitAnimations(void)
{
    if(uvria_CAnimManager_s_bInited)return;
    uvria_CAnimManager_LoadAnimDB();
    if(!uvria_CAnimManager_s_tAnimData) {
        uint64_t n=(uint64_t)(uint32_t)uvria_CAnimManager_s_iAnimCount*sizeof(uvria_TAnimDataAM_2);
        uvria_CAnimManager_s_tAnimData=uvria_novo_vetor(n>UINT32_MAX?UINT32_MAX:(uint32_t)n,0,0);
    }
    for(int i=0;i<uvria_CAnimManager_s_iAnimCount;i++)uvria_CAnimManager_AnimDataFill(i);
    uvria_CAnimManager_StateInfoListFill(0);
    if(uvria_CAnimManager_s_pAnimEntries){uvria_apaga_vetor(uvria_CAnimManager_s_pAnimEntries);uvria_CAnimManager_s_pAnimEntries=0;}
    uvria_CAnimManager_s_bInited=true;
}
