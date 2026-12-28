/* Gravação, restauração e controle de velocidade dos replays FTS15. */
#include "uvria_pontos.h"

typedef struct {
    uint16_t animacao,quadro;
    uint8_t mistura,desconhecido_5;
    uint16_t animacao_sec,quadro_sec;
    uint8_t bloco[4];
    int8_t ritmo;
    uint8_t rot;
    int16_t x,y,z;
} uvria_JogadorFrameReplay_2;
UVRIA_TAMANHO32(uvria_JogadorFrameReplay_2,0x16);
typedef struct {
    uvria_JogadorFrameReplay_2 jogadores[33];
    int16_t bola_x,bola_y;
    uint16_t bola_z;
    uint8_t desconhecido_2dc[0x26],foco,flags;
    uint32_t orientacao[4];
    uint8_t desconhecido_314[8];
} uvria_TReplayFrame_2;
UVRIA_LAYOUT32(uvria_TReplayFrame_2,bola_x,0x2d6);
UVRIA_LAYOUT32(uvria_TReplayFrame_2,flags,0x303);
UVRIA_LAYOUT32(uvria_TReplayFrame_2,orientacao,0x304);
UVRIA_TAMANHO32(uvria_TReplayFrame_2,0x31c);
/* Quadro serializado: a gravação só passa seu endereço ao FillFrame; a cópia percorre todas as palavras. */
typedef struct { uint32_t palavras[0x31c/4]; } uvria_QuadroBrutoReplay_2;
UVRIA_TAMANHO32(uvria_QuadroBrutoReplay_2,0x31c);
typedef struct {
    uvria_QuadroBrutoReplay_2 quadros[240];
    int32_t proximo,anterior;
    uint8_t desconhecido_2ea48[4];
    int32_t total;
    uvria_TPoint posicoes[3];
} uvria_TReplay_2;
UVRIA_LAYOUT32(uvria_TReplay_2,proximo,0x2ea40);
UVRIA_LAYOUT32(uvria_TReplay_2,total,0x2ea4c);
UVRIA_LAYOUT32(uvria_TReplay_2,posicoes,0x2ea50);
UVRIA_TAMANHO32(uvria_TReplay_2,0x2ea68);

typedef struct {
    uint8_t desconhecido_0[4];
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x18];
    int16_t ritmo;
    uint8_t desconhecido_2a[4],fora,desconhecido_2f[9];
    uint32_t animacao,quadro;
    uint16_t mistura,desconhecido_42;
    uint32_t animacao_sec,quadro_sec;
    uint16_t desconhecido_4c,blend,deslocamento,rot_sec;
    uint8_t desconhecido_54[0x174-0x54 + UVRIA_PONTEIROS(1)];
} uvria_JogadorReplay_2;
UVRIA_LAYOUT32(uvria_JogadorReplay_2,fora,0x2e);
UVRIA_LAYOUT32(uvria_JogadorReplay_2,animacao,0x38);
UVRIA_LAYOUT32(uvria_JogadorReplay_2,blend,0x4e);
UVRIA_TAMANHO32(uvria_JogadorReplay_2,0x174);
typedef struct {
    int32_t quadro,total_jogadores;
    uint8_t desconhecido_8[0x4a30-8 + UVRIA_PONTEIROS(41)];
    uvria_JogadorReplay_2 jogadores[33];
    uint8_t desconhecido_7a24[0x8a00-0x7a24 + UVRIA_PONTEIROS(19)];
    int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x30];
    int32_t tempo_cena;
    uint8_t desconhecido_8a3c[0x65],tipo_replay,desconhecido_8aa2,flag_a,flag_b,desconhecido_8aa5,flag_c;
    uint8_t desconhecido_8aa7[0x55 + UVRIA_PONTEIROS(2)], replay_bloqueado, desconhecido_8afd[0x9124-0x8afd + UVRIA_PONTEIROS(9)];
    uvria_TPoint camera;
    uint8_t desconhecido_912c[0x9498-0x912c + UVRIA_PONTEIROS(1)];
    int32_t espera_highlight,highlight;
} uvria_GameReplay_2;
UVRIA_LAYOUT32(uvria_GameReplay_2,jogadores,0x4a30);
UVRIA_LAYOUT32(uvria_GameReplay_2,tipo_replay,0x8aa1);
UVRIA_LAYOUT32(uvria_GameReplay_2,replay_bloqueado,0x8afc);
UVRIA_LAYOUT32(uvria_GameReplay_2,camera,0x9124);
UVRIA_LAYOUT32(uvria_GameReplay_2,espera_highlight,0x9498);
typedef struct {
    uvria_TPoint3D posicao;
    uint8_t desconhecido_c[0x54-0xc];
    uint32_t orientacao[4];
} uvria_BolaReplay_2;
UVRIA_LAYOUT32(uvria_BolaReplay_2,orientacao,0x54);
typedef struct {
    uint8_t ativa,desconhecido_1[7];
    int32_t duracao,inicio,fim,progresso;
    uint8_t marca,desconhecido_19[3];
    int32_t repeticoes;
} uvria_SlowReplay_2;
UVRIA_TAMANHO32(uvria_SlowReplay_2,0x20);

UVRIA_JOGO(tGame) extern uvria_GameReplay_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaReplay_2 uvria_cBall;
UVRIA_JOGO(_ZN7CReplay12s_pReplayRecE) extern uvria_TReplay_2 *uvria_CReplay_s_pReplayRec;
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_TReplay_2 *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay14s_eReplayStateE) extern int32_t uvria_CReplay_s_eReplayState;
UVRIA_JOGO(_ZN7CReplay17s_iReplayLastTickE) extern int32_t uvria_CReplay_s_iReplayLastTick;
UVRIA_JOGO(_ZN7CReplay21s_bPlayersSetExplicitE) extern bool uvria_CReplay_s_bPlayersSetExplicit;
UVRIA_JOGO(_ZN7CReplay13s_eReplayTypeE) extern int32_t uvria_CReplay_s_eReplayType;
UVRIA_JOGO(_ZN7CReplay18s_tSlowDownSectionE) extern uvria_SlowReplay_2 uvria_CReplay_s_tSlowDownSection;
UVRIA_JOGO(_ZN7CReplay10s_iPlayCurE) extern int32_t uvria_CReplay_s_iPlayCur;
UVRIA_JOGO(_ZN7CReplay15s_pCurrentFrameE) extern uvria_TReplayFrame_2 *uvria_CReplay_s_pCurrentFrame;
UVRIA_JOGO(_ZN7CReplay10s_iControlE) extern int32_t uvria_CReplay_s_iControl;
UVRIA_JOGO(_ZN7CReplay12s_iPlaySpeedE) extern uint8_t uvria_CReplay_s_iPlaySpeed;
UVRIA_JOGO(_ZN7CReplay14s_bReplayFlipXE) extern bool uvria_CReplay_s_bReplayFlipX;
UVRIA_JOGO(_ZN7CReplay14s_bReplayFlipYE) extern bool uvria_CReplay_s_bReplayFlipY;
UVRIA_JOGO(_ZN7CReplay14s_iFocusPlayerE) extern uint8_t uvria_CReplay_s_iFocusPlayer;
UVRIA_JOGO(_ZN7CReplay13s_bReplaySlowE) extern bool uvria_CReplay_s_bReplaySlow;
UVRIA_JOGO(GFXAID_bOffsideLineDraw) extern bool uvria_GFXAID_bOffsideLineDraw;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay10s_oldstateE) extern uvria_TReplayFrame_2 uvria_CReplay_s_oldstate;
UVRIA_JOGO(_ZN7CReplay7s_oviewE) extern uvria_TPoint uvria_CReplay_s_oview;
UVRIA_JOGO(_ZN7CReplay8s_oldposE) extern uvria_TPoint uvria_CReplay_s_oldpos[33];
UVRIA_JOGO(_ZN7CReplay17s_bPlayerExcludedE) extern uint8_t uvria_CReplay_s_bPlayerExcluded[33];
UVRIA_JOGO(_ZN7CReplay15s_bRecordReplayE) extern bool uvria_CReplay_s_bRecordReplay;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_ZN10CHighlight4InitEv) extern void uvria_CHighlight_Init(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int heap,int marca);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_JogadorReplay_2 *jogador,int x,int y,int z);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_JogadorReplay_2 *jogador,int rot,bool ja);
UVRIA_JOGO(_ZN7CPlayer13SetHeadRotRelEib) extern void uvria_CPlayer_SetHeadRotRel(uvria_JogadorReplay_2 *jogador,int rot,bool ja);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern void uvria_GFXFADE_FadeOut(int tipo);
UVRIA_JOGO(_Z20CAM_SetAllViewPointsb) extern void uvria_CAM_SetAllViewPoints(bool a);
UVRIA_JOGO(_ZN10CHighlight5QSaveEi) extern void uvria_CHighlight_QSave(int i);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN7CReplay9FillFrameEP12TReplayFrame) extern void uvria_CReplay_FillFrame(uvria_QuadroBrutoReplay_2 *quadro);
static int abs_rep(int n){return n<0?(int32_t)(0u-(uint32_t)n):n;}
static bool replay_copy(uvria_TReplay_2 *a,uvria_TReplay_2 *b)
{
    return b && (a->total>90 || a->total>b->total);
}
/* _ZN7CReplay10SetInfoPosEi6TPoint @0030258c
*/
void uvria_CReplay_SetInfoPos(int tipo,uvria_TPoint ponto)
{
    if((uint32_t)tipo<=2)uvria_CReplay_s_pReplayRec->posicoes[tipo]=ponto;
}

/* _ZN7CReplay5ResetEb @00304f30
*/
void uvria_CReplay_Reset(bool limpa)
{
    uvria_TReplay_2 *a=uvria_CReplay_s_pReplayRec,*b=uvria_CReplay_s_pReplayPlay;
    if(a) {
        if(replay_copy(a,b))memcpy(b,a,sizeof *a);
        a->proximo=0;a->anterior=0;a->total=0;
        if(limpa)b->total=0;
        uvria_CReplay_s_eReplayState=0;
    }
    uvria_CReplay_s_iReplayLastTick=uvria_tGame.quadro;uvria_CReplay_s_bPlayersSetExplicit=false;
}

/* _ZN7CReplay22ProcessSlowDownSectionEv @00304560
*/
void uvria_CReplay_ProcessSlowDownSection(void)
{
    uvria_SlowReplay_2 *s=&uvria_CReplay_s_tSlowDownSection;
    if(uvria_CReplay_s_eReplayType!=3 || !s->ativa)return;
    int p=uvria_CReplay_s_iPlayCur;s->progresso=(int32_t)((uint32_t)p-s->inicio);
    if(p<s->inicio || p>s->fim)return;
    int v=(int32_t)((uint32_t)s->progresso*100)/s->duracao;
    if(uvria_CReplay_s_pCurrentFrame->flags&2) {
        uvria_CReplay_s_iControl=2;
        if(!s->marca){s->marca=1;s->repeticoes=1;}
        else {s->marca=1;if(s->repeticoes++>58)uvria_CReplay_s_iControl=1;}
    }
    uvria_CReplay_s_iPlaySpeed=(uint8_t)(v<51?uvria_XMATH_InterpolateClamp(v,0,50,16,1):uvria_XMATH_InterpolateClamp(v,50,100,1,16));
}

/* _ZN7CReplay4InitEv @00304d84
*/
void uvria_CReplay_Init(void)
{
    uvria_CHighlight_Init();
    uvria_TReplay_2 *a=uvria_CReplay_s_pReplayRec,*b=uvria_CReplay_s_pReplayPlay;
    if(!a){a=uvria_novo(sizeof *a,0,0);uvria_CReplay_s_pReplayRec=a;memset(a,0,sizeof *a);}
    if(!b){b=uvria_novo(sizeof *b,0,0);uvria_CReplay_s_pReplayPlay=b;memset(b,0,sizeof *b);}
    if(a){
        if(replay_copy(a,b))memcpy(b,a,sizeof *a);
        a->proximo=0;a->anterior=0;a->total=0;
        uvria_CReplay_s_eReplayState=0;
    }
    uvria_CReplay_s_iReplayLastTick=uvria_tGame.quadro;uvria_CReplay_s_bPlayersSetExplicit=false;
}

/* _ZN7CReplay10ApplyFrameEP12TReplayFrame @00304b18
*/
void uvria_CReplay_ApplyFrame(uvria_TReplayFrame_2 *quadro)
{
    for(int i=0;i<uvria_tGame.total_jogadores;i++){
        uvria_JogadorReplay_2 *j=&uvria_tGame.jogadores[i];
        const uvria_JogadorFrameReplay_2 *p=&quadro->jogadores[i];
        int x=p->x*(uvria_CReplay_s_bReplayFlipX?-256:256);
        int y=p->y*(uvria_CReplay_s_bReplayFlipY?-256:256);
        uvria_CPlayer_SetPos(j,x,y,j->posicao.z);
        j->posicao.z=p->z*256;j->animacao=p->animacao&0x7ff;j->quadro=(p->quadro&0x7ff)*32;
        j->mistura=p->mistura*32;j->animacao_sec=p->animacao_sec&0x7ff;j->quadro_sec=(p->quadro_sec&0x7ff)*32;
        uint32_t b=(uint32_t)p->bloco[0]|((uint32_t)p->bloco[1]<<8)|((uint32_t)p->bloco[2]<<16)|((uint32_t)p->bloco[3]<<24);
        j->blend=(b<<5)&0x1fe0;j->deslocamento=(uint16_t)((int8_t)p->bloco[1]*64);j->rot_sec=(b>>6)&0x3c00;
        int rot=p->rot*64;
        if(uvria_CReplay_s_bReplayFlipY)rot=(0x2000-rot)&0x3fc0;
        if(uvria_CReplay_s_bReplayFlipX)rot=(-rot)&0x3fc0;
        uvria_CPlayer_SetRot(j,rot,true);
        uvria_CPlayer_SetHeadRotRel(j,(b>>14)&0x3fc0,true);
        j->ritmo=p->ritmo*4;
    }
    uvria_cBall.posicao.x=quadro->bola_x*(uvria_CReplay_s_bReplayFlipX?-256:256);
    uvria_cBall.posicao.y=quadro->bola_y*(uvria_CReplay_s_bReplayFlipY?-256:256);
    uvria_cBall.posicao.z=quadro->bola_z*256;
    uvria_CReplay_s_iFocusPlayer=quadro->foco;
    memcpy(uvria_cBall.orientacao,quadro->orientacao,sizeof uvria_cBall.orientacao);
}

/* _ZN7CReplay8ShutdownEv @0030476c
 * A posição da câmera no tGame e s_oview são objetos globais distintos; o caminho de autoatribuição não ocorre.
*/
void uvria_CReplay_Shutdown(void)
{
    uvria_CReplay_s_bReplaySlow=false;uvria_GFXAID_bOffsideLineDraw=false;
    if(uvria_CReplay_s_pReplayPlay && uvria_CReplay_s_eReplayState) {
        uvria_GFXFADE_FadeOut(uvria_MR_bReplayViewer);
        uvria_CReplay_ApplyFrame(&uvria_CReplay_s_oldstate);
        uvria_tGame.camera=uvria_CReplay_s_oview;
        for(int i=0;i<33;i++) {
            uvria_JogadorReplay_2 *j=&uvria_tGame.jogadores[i];
            uvria_CPlayer_SetPos(j,uvria_CReplay_s_oldpos[i].x,uvria_CReplay_s_oldpos[i].y,j->posicao.z);
            j->fora=uvria_CReplay_s_bPlayerExcluded[i];
        }
        uvria_CReplay_s_bReplaySlow=false;uvria_CReplay_s_eReplayState=3;
        uvria_tGame.flag_a=0;uvria_tGame.flag_b=0;uvria_tGame.flag_c=0;
        if(uvria_CReplay_s_eReplayType!=1)uvria_tGame.tipo_replay=255;
        uvria_CAM_SetAllViewPoints(true);
    }
    uvria_CReplay_s_eReplayState=0;
}

/* _ZN7CReplay11RecordFrameEv @00301f84
*/
void uvria_CReplay_RecordFrame(void)
{
    if(uvria_CReplay_s_pReplayPlay && uvria_CReplay_s_eReplayState)return;
    if(uvria_tGame.espera_highlight && --uvria_tGame.espera_highlight==0)uvria_CHighlight_QSave(uvria_tGame.highlight);
    if(!uvria_CReplay_s_bRecordReplay)return;
    if(!uvria_NIS_Active(true)) {
        int fase=uvria_tGame.fase,s=uvria_tGame.subfase;
        if((fase!=8||s!=1)&&uvria_tGame.replay_bloqueado){uvria_CReplay_s_iReplayLastTick=uvria_tGame.quadro;return;}
        if(s!=2&&(fase==7||(fase&~1)==4))return;
        if((uint32_t)(fase-9)<2 && (s!=0 || uvria_tGame.tempo_cena>60))return;
    }
    if(abs_rep(uvria_cBall.posicao.x)>0x168000 || abs_rep(uvria_cBall.posicao.y)>0x1f8000 || (uvria_tGame.quadro&1))return;
    uvria_CReplay_s_iReplayLastTick=uvria_tGame.quadro;
    uvria_TReplay_2 *a=uvria_CReplay_s_pReplayRec;
    uvria_CReplay_FillFrame(&a->quadros[a->proximo]);
    a->proximo=(a->proximo+1)%240;
    if(a->total<240)a->total++;
}
