/* Formato dos quadros gravados e reprodução dos movimentos da partida. */
#include "uvria_CMatchSetup.h"
#include "uvria_CGfxCrowd.h"
#include "uvria_pontos.h"
typedef struct {int32_t x,y,z,w;} uvria_QuatReplay_3;
typedef struct {
    uint16_t anim,quadro;uint8_t espera,d5;uint16_t anim_mistura,quadro_mistura;
    uint8_t espera_mistura,rot_mistura;uint16_t mistura_cabeca;
    int8_t inclinacao;uint8_t rot;int16_t x,y,z;
} uvria_JogadorQuadro_3;
UVRIA_TAMANHO_FIXO(uvria_JogadorQuadro_3,0x16);
typedef struct {
    uvria_JogadorQuadro_3 jogadores[33];int16_t bola_x,bola_y;uint16_t bola_z;
    float publicidade;uvria_AnimacaoTorcida torcida[2];uint8_t d2f8[8];
    uint8_t som,d301,foco,marcacoes;uvria_QuatReplay_3 quat;int d314;uint16_t rede[2];
} uvria_QuadroReplay_3;
UVRIA_LAYOUT_FIXO(uvria_QuadroReplay_3,bola_x,0x2d6);
UVRIA_LAYOUT_FIXO(uvria_QuadroReplay_3,quat,0x304);
UVRIA_TAMANHO_FIXO(uvria_QuadroReplay_3,0x31c);
/* Na memória de gravação os dados compactados de jogadores são um bloco opaco;
 * somente o quadro passado à interpolação interpreta esses registros de 22 bytes. */
typedef struct __attribute__((packed,aligned(4))) {
    uint64_t jogadores_compactados[90];uint32_t fim_compactado;uint16_t ultimo_z;
    int16_t bola_x,bola_y;uint16_t bola_z;float publicidade;uvria_AnimacaoTorcida torcida[2];uint8_t d2f8[8];
    uint8_t som,d301,foco,marcacoes;uvria_QuatReplay_3 quat;int d314;uint16_t rede[2];
} uvria_QuadroGravado_3;
UVRIA_LAYOUT_FIXO(uvria_QuadroGravado_3,bola_x,0x2d6);
UVRIA_LAYOUT_FIXO(uvria_QuadroGravado_3,marcacoes,0x303);
UVRIA_TAMANHO_FIXO(uvria_QuadroGravado_3,0x31c);
typedef struct {
    uvria_QuadroGravado_3 quadros[240];int gravado,inicio,quadro_atual,total;uint8_t d2ea50[0x18];
} uvria_DadosReplay_3;
UVRIA_LAYOUT_FIXO(uvria_DadosReplay_3,gravado,0x2ea40);
UVRIA_TAMANHO_FIXO(uvria_DadosReplay_3,0x2ea68);
typedef struct {
    int16_t rot_destino;uint16_t rot;uvria_TPoint3D posicao;uint8_t d10[0x10];
    int16_t cabeca_rel;uint8_t d22[6];int16_t inclinacao;uint8_t d2a[4],excluido,d2f[9];
    int animacao,quadro;int16_t espera,passo;int anim_mistura,quadro_mistura;
    int16_t passo_mistura,espera_mistura,rot_mistura,mistura;uint8_t d54[0x144-0x54 + UVRIA_PONTEIROS(1)];
    int rede;uint8_t d148[0x174-0x148];
} uvria_JogadorReplay_3;
UVRIA_LAYOUT32(uvria_JogadorReplay_3,rede,0x144);
UVRIA_TAMANHO32(uvria_JogadorReplay_3,0x174);
typedef struct {uint16_t id;uint8_t d2[0x6c],situacao,d6f[5];} uvria_FichaReplay_3;
UVRIA_TAMANHO_FIXO(uvria_FichaReplay_3,0x74);
typedef struct {int id;uint32_t dados[0x10ec/4-1];uvria_FichaReplay_3 *jogadores;void *d10f0,*tecnico;} uvria_TimeReplay_3;
typedef struct {uint8_t d0[6],indice,d7[5];uvria_JogadorReplay_3 *jogador;uint8_t d10[0x91-0x10],pulou,d92[2];} uvria_ControleReplay_3;
UVRIA_TAMANHO32(uvria_ControleReplay_3,0x94);
typedef struct {uint8_t d0[12];int alvo;uint8_t d10[4];int distancia;uint8_t d18[0x80-0x18];} uvria_CameraReplay_3;
typedef struct {
    int quadro,quantidade;uvria_JogadorReplay_3 *inscritos[35];
    uvria_FichaReplay_3 fichas[2][32];uint8_t d1d94[0x2840-0x1d94];
    uvria_TimeReplay_3 times[2];uvria_JogadorReplay_3 jogadores[33];uint8_t d7a24[0x8640-0x7a24];
    uvria_ControleReplay_3 *controle,controles[6];uint8_t d89bc[0x8a00-0x89bc + UVRIA_PONTEIROS(12)];
    int fase,etapa,tipo_lance;uint8_t d8a0c[0x14];int tempo_lance;uint8_t d8a24[0x18];
    int foco_numero,foco_time;uint8_t d8a44[0x47];uint8_t rede_replay;
    uint8_t d8a8c[0x1f];bool lados_invertidos;uint8_t d8aac[8];uint8_t gols[2],d8ab6[8];bool fade;
    uint8_t d8abf[0x8f24-0x8abf + UVRIA_PONTEIROS(11)];uvria_CameraReplay_3 cameras[4];uvria_TPoint velhas_cameras[4];
    int ultimas_cameras[4];uint8_t d9154[0x9178-0x9154 + UVRIA_PONTEIROS(1)];int limite_lance;
    uint8_t d917c[0x91dc-0x917c];int estadio;uint8_t d91e0[0x24];uint8_t clima,d9205[6],dia,d920c[4],lado_impedimento,d9211[0x932c-0x9211];int linha_impedimento[2];
} uvria_TGameReplay_3;
UVRIA_LAYOUT32(uvria_TGameReplay_3,times,0x2840);
UVRIA_LAYOUT32(uvria_TGameReplay_3,jogadores,0x4a30);
UVRIA_LAYOUT32(uvria_TGameReplay_3,foco_numero,0x8a3c);
UVRIA_LAYOUT32(uvria_TGameReplay_3,cameras,0x8f24);
UVRIA_LAYOUT32(uvria_TGameReplay_3,velhas_cameras,0x9124);
UVRIA_LAYOUT32(uvria_TGameReplay_3,estadio,0x91dc);
typedef struct {
    uvria_TPoint3D posicao,velocidade;uint8_t d18[12];int rapidez_plana;uint8_t d28[0x54-0x28];uvria_QuatReplay_3 quat;
    uint8_t d64[0x20];uvria_TPoint3D anterior;uint8_t d90[0xe4-0x90];
} uvria_BolaReplay_3;
UVRIA_TAMANHO_FIXO(uvria_BolaReplay_3,0xe4);
UVRIA_JOGO(tGame) extern uvria_TGameReplay_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaReplay_3 uvria_cBall;
UVRIA_JOGO(_ZN7CReplay12s_pReplayRecE) extern uvria_DadosReplay_3 *uvria_CReplay_s_pReplayRec;
UVRIA_JOGO(_ZN7CReplay14s_iReplayFlagsE) extern uint8_t uvria_CReplay_s_iReplayFlags;
UVRIA_JOGO(_ZN11CGfxAdboard13GetAnimOffsetEv) extern float uvria_CGfxAdboard_GetAnimOffset(void);
UVRIA_JOGO(_ZN9CGfxCrowd11GetAnimInfoEi) extern uvria_AnimacaoTorcida *uvria_CGfxCrowd_GetAnimInfo(int tipo);
UVRIA_JOGO(_Z25SNDGAME_GetSfxBeingPlayedv) extern int uvria_SNDGAME_GetSfxBeingPlayed(void);
UVRIA_JOGO(_Z21GFXNET_ReplayStoreNeti) extern void uvria_GFXNET_ReplayStoreNet(int quadro);
static void grava_jogador_3(uvria_JogadorQuadro_3 *q,const uvria_JogadorReplay_3 *j){
    q->x=(int16_t)(j->posicao.x/256);q->y=(int16_t)(j->posicao.y/256);q->z=(int16_t)(j->posicao.z/256);
    q->quadro=(q->quadro&0xf800)|((j->quadro/32)&0x7ff);
    q->anim=(q->anim&0xf800)|(j->animacao&0x7ff);
    q->espera=(uint8_t)(j->espera/32);
    q->anim_mistura=(q->anim_mistura&0xf800)|(j->anim_mistura&0x7ff);
    q->quadro_mistura=(q->quadro_mistura&0xf800)|((j->quadro_mistura/32)&0x7ff);
    q->espera_mistura=(uint8_t)(j->espera_mistura/32);
    q->rot_mistura=(uint8_t)(j->rot_mistura/64);
    q->mistura_cabeca=(q->mistura_cabeca&0xf000)|(((uint16_t)j->mistura>>10)&15)|((uint8_t)(j->cabeca_rel/64)<<4);
    q->rot=(uint8_t)(j->rot>>6);q->inclinacao=(int8_t)(j->inclinacao/4);
}
/* _ZN7CReplay9FillFrameEP12TReplayFrame @00302280
*/
void uvria_CReplay_FillFrame(uvria_QuadroReplay_3 *q){
    for(int i=0;i<uvria_tGame.quantidade;i++)grava_jogador_3(&q->jogadores[i],&uvria_tGame.jogadores[i]);
    q->bola_x=(int16_t)(uvria_cBall.posicao.x/256);q->bola_y=(int16_t)(uvria_cBall.posicao.y/256);
    q->bola_z=uvria_cBall.posicao.z<0?0:(uint16_t)(uvria_cBall.posicao.z/256);
    q->rede[0]=(uint16_t)uvria_tGame.inscritos[1]->rede;q->rede[1]=(uint16_t)uvria_tGame.inscritos[2]->rede;
    q->foco=(uint8_t)(uvria_tGame.foco_numero+(unsigned)uvria_tGame.foco_time*11);
    q->quat=uvria_cBall.quat;q->publicidade=uvria_CGfxAdboard_GetAnimOffset();
    q->torcida[0]=*uvria_CGfxCrowd_GetAnimInfo(0);q->torcida[1]=*uvria_CGfxCrowd_GetAnimInfo(1);
    q->som=(q->som&0xc0)|(uvria_SNDGAME_GetSfxBeingPlayed()&0x3f);
    q->marcacoes=uvria_CReplay_s_iReplayFlags;uvria_CReplay_s_iReplayFlags=0;
    uvria_GFXNET_ReplayStoreNet(uvria_CReplay_s_pReplayRec->gravado);
}
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_DadosReplay_3 *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay14s_bReplayFlipXE) extern bool uvria_CReplay_s_bReplayFlipX;
UVRIA_JOGO(_ZN7CReplay14s_bReplayFlipYE) extern bool uvria_CReplay_s_bReplayFlipY;
UVRIA_JOGO(_Z12GFXNET_Resetv) extern void uvria_GFXNET_Reset(void);
UVRIA_JOGO(_Z13GFXNET_Updatev) extern void uvria_GFXNET_Update(void);
UVRIA_JOGO(_ZN5CBall15CheckBallInGoalEv) extern void uvria_CBall_CheckBallInGoal(uvria_BolaReplay_3 *bola);
static int inicio_replay_3(const uvria_DadosReplay_3 *dados){return (int)((uint32_t)dados->gravado+240u-(uint32_t)dados->total)%240;}

void uvria_CReplay_RecreateNet(uvria_DadosReplay_3 *dados){
    uvria_BolaReplay_3 anterior=uvria_cBall;
    uvria_GFXNET_Reset();
    dados->inicio=inicio_replay_3(uvria_CReplay_s_pReplayPlay);
    uvria_tGame.rede_replay=0;uvria_tGame.fase=1;uvria_tGame.etapa=1;
    if(dados->total>0){
        uvria_QuadroGravado_3 *q=&dados->quadros[dados->inicio];
        uvria_cBall.posicao=(uvria_TPoint3D){q->bola_x*256,q->bola_y*256,q->bola_z*256};
        for(int i=0;i<dados->total;i++){
            int indice=(int)((uint32_t)i+(uint32_t)dados->inicio)%240;
            q=&dados->quadros[indice];
            int sx=uvria_CReplay_s_bReplayFlipX?-1:1,sy=uvria_CReplay_s_bReplayFlipY?-1:1;
            uvria_TPoint3D nova={sx*q->bola_x*256,sy*q->bola_y*256,q->bola_z*256};
            uvria_cBall.velocidade=(uvria_TPoint3D){
                (int)((uint32_t)(nova.x-(uint32_t)uvria_cBall.posicao.x)*(unsigned)sx),
                (int)((uint32_t)(nova.y-(uint32_t)uvria_cBall.posicao.y)*(unsigned)sy),
                (int)((uint32_t)nova.z-(uint32_t)uvria_cBall.posicao.z)};
            uvria_cBall.anterior=uvria_cBall.posicao;uvria_cBall.posicao=nova;
            uvria_CBall_CheckBallInGoal(&uvria_cBall);uvria_GFXNET_Update();uvria_GFXNET_Update();uvria_GFXNET_ReplayStoreNet(indice);
        }
    }
    uvria_cBall=anterior;
}
UVRIA_JOGO(_ZN7CReplay13s_eReplayTypeE) extern int uvria_CReplay_s_eReplayType;
UVRIA_JOGO(_ZN7CReplay14s_eReplayStateE) extern int uvria_CReplay_s_eReplayState;
UVRIA_JOGO(_ZN7CReplay13s_eReplayViewE) extern int uvria_CReplay_s_eReplayView;
UVRIA_JOGO(_ZN7CReplay8s_oldposE) extern uvria_TPoint uvria_CReplay_s_oldpos[33];
UVRIA_JOGO(_ZN7CReplay10s_oldstateE) extern uvria_QuadroReplay_3 uvria_CReplay_s_oldstate;
UVRIA_JOGO(_ZN7CReplay10s_iPlayCurE) extern int uvria_CReplay_s_iPlayCur;
UVRIA_JOGO(_ZN7CReplay16s_iReplayPlayLenE) extern int uvria_CReplay_s_iReplayPlayLen;
UVRIA_JOGO(_ZN7CReplay11s_iFrameAbsE) extern int uvria_CReplay_s_iFrameAbs;
UVRIA_JOGO(_ZN7CReplay10s_iControlE) extern int uvria_CReplay_s_iControl;
UVRIA_JOGO(_ZN7CReplay14s_iLastControlE) extern int uvria_CReplay_s_iLastControl;
UVRIA_JOGO(_ZN10CHighlight15s_bInHighlightsE) extern bool uvria_CHighlight_s_bInHighlights;
void uvria_CReplay_SetType(int tipo);
typedef struct {bool ativo;uint8_t d1[3];int marcas,comprimento,inicio,fim,d14;bool passado;uint8_t d19[3];int atual;} uvria_IntervaloReplay_3;
UVRIA_JOGO(_ZN7CReplay18s_tSlowDownSectionE) extern uvria_IntervaloReplay_3 uvria_CReplay_s_tSlowDownSection;
/* _ZN7CReplay14InitFirstFrameEP6TPointPi @00302664
 * Cobertura parcial: 302728/2c é a via de autoatribuição em velhas_cameras.
 * A única chamada no ARM15 é CReplay::Play em 303378, com o endereço do
 * global separado s_oview; ele nunca é um elemento da câmera embutida em tGame.
 * Prova complementar de 1000 casos (tipo 3, fase 1, marcas 240 zeros/2/4):
 * início n>0 -> n>1 reprovou caso 543; fim >240 -> >241 reprovou caso 152.
 * Mudar 50 para 51 somente na comparação do fim é equivalente no limite 240.
*/
void uvria_CReplay_InitFirstFrame(uvria_TPoint *pos,const int *duracao){
    (void)duracao;
    if(uvria_CReplay_s_eReplayType!=6)for(int i=0;i<4;i++)uvria_tGame.ultimas_cameras[i]=-1;
    unsigned controle=uvria_tGame.controle->indice;
    if(pos!=&uvria_tGame.velhas_cameras[controle])*pos=uvria_tGame.velhas_cameras[controle];
    for(int i=0;i<33;i++)
        uvria_CReplay_s_oldpos[i]=(uvria_TPoint){uvria_tGame.jogadores[i].posicao.x,uvria_tGame.jogadores[i].posicao.y};
    uvria_CReplay_FillFrame(&uvria_CReplay_s_oldstate);
    if(uvria_CReplay_s_pReplayPlay->total<30&&uvria_CReplay_s_pReplayRec->total<30){uvria_CReplay_s_eReplayState=0;return;}
    uvria_CReplay_s_pReplayPlay->inicio=inicio_replay_3(uvria_CReplay_s_pReplayPlay);
    uvria_CReplay_s_iPlayCur=uvria_CReplay_s_pReplayPlay->inicio;uvria_CReplay_s_iReplayPlayLen=uvria_CReplay_s_pReplayPlay->total;
    uvria_CReplay_s_iFrameAbs=0;uvria_CReplay_s_pReplayPlay->quadro_atual=0;
    uvria_CReplay_s_iControl=1;uvria_CReplay_s_iLastControl=1;
    if(uvria_CHighlight_s_bInHighlights)uvria_CReplay_SetType(1);
    int tipo=uvria_CReplay_s_eReplayType;
    if(uvria_CReplay_s_eReplayView==7&&tipo!=6){
        uvria_CameraReplay_3 *cam=&uvria_tGame.cameras[uvria_tGame.controle->indice];
        cam->alvo=0;cam->distancia=0xa0000;
    }
    if((unsigned)tipo-3<3){
        bool ativo=false;
        uvria_IntervaloReplay_3 *s=&uvria_CReplay_s_tSlowDownSection;
        for(int i=0;i<240;i++){
            if(uvria_tGame.fase!=7){
                unsigned marcas=uvria_CReplay_s_pReplayPlay->quadros[i].marcacoes;
                if(marcas&6){
                    int n=i-25;s->marcas=marcas;s->comprimento=50;s->inicio=n>0?n:0;s->fim=n+50>240?240:n+50;ativo=true;
                }
            }
        }
        s->ativo=ativo;s->passado=false;s->atual=0;
    }
}
typedef struct {
    uint8_t d0[0xc];int modo,tipo;uint8_t d14[0x90-0x14];uint32_t opcoes[0xfdc/4];
    int configuracao[6],clima;uint8_t d1088[4];int bola,outro;
    uint8_t d1094[0x14];int publico;uint8_t d10ac[0xc];void *tecnicos[4];int uniformes[2];uint8_t d10d0[0x10f8-0x10d0];int total_controles;
} uvria_ConfigReplay_3;
UVRIA_LAYOUT32(uvria_ConfigReplay_3,uniformes,0x10c8);
typedef struct {
    int versao,d4,ids_time[2];uvria_TimeReplay_3 times[2];uvria_FichaReplay_3 fichas[2][11];
    uint32_t ids[2][11];int uniformes[2],gols[2],estadio;
    uint8_t modo,tipo,d2c66,clima,d2c68,clima_jogo,d2c6a[2];uint32_t situacoes;
    uint8_t dia,d2c71,bola,outro,torneio,numero_times,rodada,rodadas,d2c78[12];
    uint32_t opcoes[0xfdc/4];int configuracao[6],publico;
} uvria_InfoReplay_3;
UVRIA_LAYOUT32(uvria_InfoReplay_3,ids,0x2bf8);
UVRIA_LAYOUT32(uvria_InfoReplay_3,opcoes,0x2c84);
UVRIA_TAMANHO32(uvria_InfoReplay_3,0x3c7c);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_ConfigReplay_3 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
typedef struct uvria_TorneioReplay_3 uvria_TorneioReplay_3;
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern uvria_TorneioReplay_3 *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int uvria_CTournament_GetID(uvria_TorneioReplay_3 *torneio);
UVRIA_JOGO(_ZN11CTournament19GetCurRoundNumTeamsEv) extern int uvria_CTournament_GetCurRoundNumTeams(uvria_TorneioReplay_3 *torneio);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int uvria_CTournament_GetCurRound(uvria_TorneioReplay_3 *torneio);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int uvria_CTournament_GetNumRounds(uvria_TorneioReplay_3 *torneio);
UVRIA_JOGO(FE_eMode) extern int uvria_FE_eMode;
static void dados_times_replay_3(uvria_InfoReplay_3 *info){
    for(int t=0;t<2;t++)info->ids_time[t]=uvria_tGame.times[t].id;
    for(int t=0;t<2;t++)info->times[t]=uvria_tGame.times[t];
    for(int t=0;t<2;t++)memcpy(info->fichas[t],uvria_tGame.fichas[t],sizeof(info->fichas[t]));
    for(int t=0;t<2;t++)for(int i=0;i<11;i++){
        const uvria_FichaReplay_3 *f=&uvria_tGame.times[t].jogadores[i];
        info->ids[t][i]=f->id;
        if(f->situacao==2)info->situacoes|=1u<<(t*11+i);
    }
}
/* _ZN7CReplay7SetInfoEP11TReplayInfo @0030586c
 * As regiões opacas copiadas integralmente são palavras de 32 bits, sem interpretação dos bytes.
*/
void uvria_CReplay_SetInfo(uvria_InfoReplay_3 *info){
    memset(info,0,sizeof(*info));info->versao=2000;
    const uvria_ConfigReplay_3 *cfg=&uvria_CMatchSetup_ms_tInfo;
    info->modo=(uint8_t)cfg->modo;info->tipo=(uint8_t)cfg->tipo;
    if(uvria_CMatchSetup_IsAnyTournMode()){
        uvria_TorneioReplay_3 *t=uvria_CSeason_GetActiveTournament();
        info->torneio=uvria_FE_eMode==4?254:(uint8_t)uvria_CTournament_GetID(t);
        info->numero_times=(uint8_t)uvria_CTournament_GetCurRoundNumTeams(t);
        info->rodada=(uint8_t)uvria_CTournament_GetCurRound(t);
        info->rodadas=(uint8_t)uvria_CTournament_GetNumRounds(t);
    }else{info->torneio=255;info->numero_times=2;info->rodada=1;info->rodadas=1;}
    dados_times_replay_3(info);
    info->gols[0]=uvria_tGame.gols[0];info->gols[1]=uvria_tGame.gols[1];
    info->uniformes[0]=cfg->uniformes[uvria_tGame.lados_invertidos?1:0];
    info->uniformes[1]=cfg->uniformes[uvria_tGame.lados_invertidos?0:1];
    info->clima=(uint8_t)cfg->clima;memcpy(info->configuracao,cfg->configuracao,sizeof(info->configuracao));
    info->estadio=uvria_tGame.estadio<0?0:uvria_tGame.estadio;
    info->clima_jogo=uvria_tGame.clima;info->dia=uvria_tGame.dia;
    info->bola=(uint8_t)cfg->bola;info->outro=(uint8_t)cfg->outro;
    memcpy(info->opcoes,cfg->opcoes,sizeof info->opcoes);
    memcpy(info->configuracao,cfg->configuracao,sizeof info->configuracao);info->publico=cfg->publico;
}
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int peso);
UVRIA_JOGO(_ZN7CPlayer14SetRotExplicitEi) extern void uvria_CPlayer_SetRotExplicit(uvria_JogadorReplay_3 *j,int angulo);
UVRIA_JOGO(_ZN7CPlayer13SetHeadRotRelEib) extern void uvria_CPlayer_SetHeadRotRel(uvria_JogadorReplay_3 *j,int rotacao,bool imediato);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_JogadorReplay_3 *j,int rotacao,bool imediato);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_JogadorReplay_3 *j,int x,int y,int z);
UVRIA_JOGO(_Z15XMATH_QuatBlendP5TQuatS0_S0_i) extern void uvria_XMATH_QuatBlend(uvria_QuatReplay_3 *destino,const uvria_QuatReplay_3 *a,const uvria_QuatReplay_3 *b,int peso);
UVRIA_JOGO(_ZN5CBall9CalcSpeedEv) extern void uvria_CBall_CalcSpeed(uvria_BolaReplay_3 *bola);
UVRIA_JOGO(_ZN7CReplay14s_iFocusPlayerE) extern uint8_t uvria_CReplay_s_iFocusPlayer;
static int div_replay_3(int a,int b){return a/b;}
static int interp_replay_3(int a,int b,int pa,int pb,int total,unsigned escala){
    return div_replay_3((int)(((uint32_t)a*(uint32_t)pa+(uint32_t)b*(uint32_t)pb)*escala),total);
}
static unsigned rot_replay_3(unsigned r){
    r*=64;
    if(uvria_CReplay_s_bReplayFlipY)r=(8192u-r)&0x3fc0;
    if(uvria_CReplay_s_bReplayFlipX)r=(-r)&0x3fc0;
    return r;
}
static void mistura_jogador_3(uvria_JogadorReplay_3 *j,const uvria_JogadorQuadro_3 *q){
    j->anim_mistura=q->anim_mistura&0x7ff;
    j->quadro_mistura=(q->quadro_mistura&0x7ff)<<5;
    j->espera_mistura=(int16_t)((unsigned)q->espera_mistura<<5);
    j->rot_mistura=(int16_t)((int8_t)q->rot_mistura*64);
}
static void copia_jogador_replay_3(uvria_JogadorReplay_3 *j,const uvria_JogadorQuadro_3 *q){
    j->animacao=q->anim&0x7ff;
    j->quadro=(q->quadro&0x7ff)<<5;
    j->espera=(int16_t)((unsigned)q->espera<<5);
    mistura_jogador_3(j,q);
}
static void mistura_quadros_jogador_3(uvria_JogadorReplay_3 *j,const uvria_JogadorQuadro_3 *a,const uvria_JogadorQuadro_3 *b,int pa,int pb,int total,int peso_cabeca){
    unsigned ra=rot_replay_3(a->rot),rb=rot_replay_3(b->rot);
    if((a->anim&0x7ff)==(b->anim&0x7ff)){
        j->animacao=a->anim&0x7ff;
        int peso=div_replay_3((int)((unsigned)pb<<8),total);
        j->quadro=(int)((uint32_t)uvria_GM_BlendAngle((a->quadro&0x7ff)<<3,(b->quadro&0x7ff)<<3,peso)<<2);
        if(!((a->mistura_cabeca|b->mistura_cabeca)&15)){
            j->espera=(int16_t)interp_replay_3(a->espera,b->espera,pa,pb,total,32);
            j->mistura=0;
        }else{
            j->espera=(int16_t)((unsigned)b->espera<<5);
            j->mistura=(int16_t)interp_replay_3(a->mistura_cabeca&15,b->mistura_cabeca&15,pa,pb,total,1024);
            j->anim_mistura=a->anim_mistura&0x7ff;
            j->quadro_mistura=(int)((uint32_t)uvria_GM_BlendAngle((a->quadro_mistura&0x7ff)<<3,(b->quadro_mistura&0x7ff)<<3,peso)<<2);
            j->espera_mistura=(int16_t)((unsigned)a->espera_mistura<<5);
            j->rot_mistura=(int16_t)((int8_t)a->rot_mistura*64);
        }
        uvria_CPlayer_SetRotExplicit(j,uvria_GM_BlendAngle(ra,rb,peso));
    }else if((a->anim&0x7ff)==(b->anim_mistura&0x7ff)){
        copia_jogador_replay_3(j,b);
        j->mistura=(int16_t)interp_replay_3(8,b->mistura_cabeca&15,pa,pb,total,1024);
        uvria_CPlayer_SetRotExplicit(j,rb);
    }else{
        copia_jogador_replay_3(j,a);j->mistura=(int16_t)((a->mistura_cabeca&15)<<10);
        uvria_CPlayer_SetRotExplicit(j,ra);
    }
    int cabeca=uvria_GM_BlendAngle((a->mistura_cabeca>>4&255)<<6,(b->mistura_cabeca>>4&255)<<6,peso_cabeca);
    uvria_CPlayer_SetHeadRotRel(j,cabeca,true);
    j->inclinacao=(int16_t)interp_replay_3(a->inclinacao,b->inclinacao,pa,pb,total,4);
    uvria_CPlayer_SetRot(j,j->rot,false);
    int x=interp_replay_3(a->x,b->x,pa,pb,total,256),y=interp_replay_3(a->y,b->y,pa,pb,total,256);
    if(uvria_CReplay_s_bReplayFlipX)x=(int)(-(uint32_t)x);
    if(uvria_CReplay_s_bReplayFlipY)y=(int)(-(uint32_t)y);
    uvria_CPlayer_SetPos(j,x,y,j->posicao.z);
    j->posicao.z=interp_replay_3(a->z,b->z,pa,pb,total,256);
}
/* _ZN7CReplay15ApplyFrameBlendEP12TReplayFrameS1_ii @00303d94
 * Mutantes 256->257 na velocidade temporária não aparecem no resultado
 * do dublê CalcSpeed, e a velocidade é restaurada. ARM 304454/68/84 usa lsl #8.
*/
void uvria_CReplay_ApplyFrameBlend(uvria_QuadroReplay_3 *este,uvria_QuadroReplay_3 *seguinte,int peso,int total){
    int restante=total-peso;
    if(uvria_tGame.quantidade>0){
        int pc=div_replay_3((int)((unsigned)peso<<8),total/2);
        for(int i=0;i<uvria_tGame.quantidade;i++)
            mistura_quadros_jogador_3(&uvria_tGame.jogadores[i],&este->jogadores[i],&seguinte->jogadores[i],restante,peso,total,pc);
    }
    uvria_cBall.posicao.x=interp_replay_3(este->bola_x,seguinte->bola_x,restante,peso,total,256);
    if(uvria_CReplay_s_bReplayFlipX)uvria_cBall.posicao.x=(int)(-((uint32_t)uvria_cBall.posicao.x));
    uvria_cBall.posicao.y=interp_replay_3(este->bola_y,seguinte->bola_y,restante,peso,total,256);
    if(uvria_CReplay_s_bReplayFlipY)uvria_cBall.posicao.y=(int)(-((uint32_t)uvria_cBall.posicao.y));
    uvria_cBall.posicao.z=interp_replay_3(este->bola_z,seguinte->bola_z,restante,peso,total,256);
    uvria_CReplay_s_iFocusPlayer=seguinte->foco;
    uvria_XMATH_QuatBlend(&uvria_cBall.quat,&este->quat,&seguinte->quat,div_replay_3((int)((unsigned)peso<<12),total));
    if(este!=seguinte){
        uvria_TPoint3D vel=uvria_cBall.velocidade;
        uvria_cBall.velocidade=(uvria_TPoint3D){(seguinte->bola_x-este->bola_x)*256,(seguinte->bola_y-este->bola_y)*256,((int)seguinte->bola_z-este->bola_z)*256};
        uvria_CBall_CalcSpeed(&uvria_cBall);
        uvria_cBall.velocidade=vel;
    }
    for(int i=0;i<2;i++)
        uvria_tGame.inscritos[i+1]->rede=interp_replay_3(este->rede[i],seguinte->rede[i],restante,peso,total,1);
}
UVRIA_JOGO(_ZN7CReplay17s_bAutoReplayDoneE) extern bool uvria_CReplay_s_bAutoReplayDone;
UVRIA_JOGO(GFXAID_bOffsideLineDraw) extern bool uvria_GFXAID_bOffsideLineDraw;
UVRIA_JOGO(_Z13SNDGAME_Pauseb) extern void uvria_SNDGAME_Pause(bool narracao);
UVRIA_JOGO(_Z15GFXFADE_FadeOut9EFadeType) extern void uvria_GFXFADE_FadeOut(int tipo);
UVRIA_JOGO(_ZN9CGameLoop16GameMessageClearEv) extern void uvria_CGameLoop_GameMessageClear(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z14COMM_IsPlayingv) extern bool uvria_COMM_IsPlaying(void);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int prioridade,int jogador,bool urgente);
static void vista_replay_3(int modo){uvria_CReplay_s_eReplayView=uvria_CHighlight_s_bInHighlights?7:modo;}
static void narracao_replay_3(void){
    uvria_CReplay_s_bAutoReplayDone=true;
    if(!uvria_COMM_IsPlaying()&&uvria_XSYS_Random(100)<50)uvria_COMM_PlayCommentary(32,64,-1,false);
}

void uvria_CReplay_SetType(int tipo){
    unsigned t=(unsigned)tipo;
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&t-7>1&&t!=1)return;
    if(t==1)uvria_SNDGAME_Pause(true);
    if(!uvria_CReplay_s_pReplayRec->total&&!uvria_CReplay_s_pReplayPlay->total){if(t!=1)uvria_CReplay_s_bAutoReplayDone=true;return;}
    uvria_GFXAID_bOffsideLineDraw=false;
    if((t>6||((1u<<t)&0x43)==0)&&uvria_tGame.fade)uvria_GFXFADE_FadeOut(1);
    int n=uvria_CReplay_s_pReplayRec->total;
    if(n>89||uvria_CReplay_s_pReplayPlay->total<n)*uvria_CReplay_s_pReplayPlay=*uvria_CReplay_s_pReplayRec;
    uvria_CReplay_s_eReplayState=1;uvria_CReplay_s_eReplayType=tipo;
    uvria_CGameLoop_GameMessageClear();
    switch(uvria_CReplay_s_eReplayType){
    case 0:uvria_CReplay_s_eReplayState=3;break;
    case 1:uvria_CReplay_s_eReplayView=7;uvria_GFXAID_bOffsideLineDraw=false;break;
    case 2:
        vista_replay_3(8);
        if(uvria_CReplay_s_pReplayPlay->total>75)uvria_CReplay_s_pReplayPlay->total=75;
        uvria_CReplay_s_bAutoReplayDone=true;break;
    case 3:vista_replay_3(9);uvria_GFXAID_bOffsideLineDraw=true;uvria_CReplay_s_bAutoReplayDone=true;break;
    case 4:{int r=uvria_XSYS_Random(300);vista_replay_3(r<100?4:r<200?1:2);narracao_replay_3();break;}
    case 5:
        if((uvria_tGame.tipo_lance==4||uvria_tGame.tipo_lance==5)&&uvria_tGame.tempo_lance<=uvria_tGame.limite_lance)
            vista_replay_3(uvria_tGame.tipo_lance==5?6:5);
        else{int r=uvria_XSYS_Random(300);vista_replay_3(r<100?0:r<200?1:2);}
        narracao_replay_3();break;
    case 6:uvria_CReplay_s_eReplayView=7;break;
    case 7:uvria_CReplay_s_eReplayView=uvria_XSYS_Random(7);if(uvria_CHighlight_s_bInHighlights)uvria_CReplay_s_eReplayView=7;break;
    case 8:vista_replay_3(3);break;
    default:break;
    }
}
UVRIA_JOGO(_ZN7CReplay7s_oviewE) extern uvria_TPoint uvria_CReplay_s_oview;
UVRIA_JOGO(_ZN7CReplay21s_bSkipToActualReplayE) extern bool uvria_CReplay_pula_para_replay;
UVRIA_JOGO(_ZN7CReplay13s_bBackToGameE) extern bool uvria_CReplay_s_bBackToGame;
UVRIA_JOGO(_ZN7CReplay15s_pCurrentFrameE) extern uvria_QuadroGravado_3 *uvria_CReplay_s_pCurrentFrame;
UVRIA_JOGO(_ZN7CReplay13s_bReplaySlowE) extern bool uvria_CReplay_s_bReplaySlow;
UVRIA_JOGO(_ZN7CReplay17s_bPlayerExcludedE) extern uint8_t uvria_CReplay_s_bPlayerExcluded[33];
UVRIA_JOGO(_ZN7CReplay12s_iPlaySpeedE) extern uint8_t uvria_CReplay_s_iPlaySpeed;
UVRIA_JOGO(_ZN7CReplay14s_bReplaySoundE) extern bool uvria_CReplay_s_bReplaySound;
UVRIA_JOGO(_ZN7CReplay16s_bRecordingXVIDE) extern bool uvria_CReplay_s_bRecordingXVID;
UVRIA_JOGO(MR_eReplayUploadMode) extern int uvria_MR_eReplayUploadMode;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z27GC_ResetTouchInitialPressesv) extern void uvria_GC_ResetTouchInitialPresses(void);
UVRIA_JOGO(_ZN9CGameLoop5PauseEi10EPauseTypeb) extern void uvria_CGameLoop_Pause(int indice,int tipo,bool forca);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_Z28GFXNET_ReplayRestoreNetBlendiii) extern void uvria_GFXNET_ReplayRestoreNetBlend(int quadro,int decorrido,int total);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito,bool prolonga);
UVRIA_JOGO(_Z13CAM_UpdateAllv) extern void uvria_CAM_UpdateAll(void);
UVRIA_JOGO(_ZN7CReplay22ProcessSlowDownSectionEv) extern void uvria_CReplay_ProcessSlowDownSection(void);
UVRIA_JOGO(_ZN7CReplay8ShutdownEv) extern void uvria_CReplay_Shutdown(void);
UVRIA_JOGO(_Z15SYSIGM_ShutDownv) extern void uvria_SYSIGM_ShutDown(void);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool sim);
UVRIA_JOGO(_Z14SNDGAME_Resumev) extern void uvria_SNDGAME_Resume(void);
static void quadro_atual_replay_3(void){
    uvria_DadosReplay_3 *r=uvria_CReplay_s_pReplayPlay;
    uint32_t v=(uint32_t)r->inicio+(uint32_t)(r->quadro_atual/32);
    int inv=(int)~v;if(inv<=-240)inv=-240;
    uint32_t u=v+(uint32_t)inv+240;
    int indice=(int)(v-(u/240)*240);
    uvria_CReplay_s_iPlayCur=indice;
    uvria_CReplay_s_pCurrentFrame=&r->quadros[indice];
    int seguinte=indice,sub=r->quadro_atual%32;
    if((int)((uint32_t)r->quadro_atual+32)<(int)((uint32_t)r->total*32-32))seguinte=(int)((uint32_t)indice+1)%240;
    uvria_CReplay_ApplyFrameBlend((uvria_QuadroReplay_3 *)(void *)uvria_CReplay_s_pCurrentFrame,(uvria_QuadroReplay_3 *)(void *)&r->quadros[seguinte],sub,32);
    uvria_GFXNET_ReplayRestoreNetBlend(uvria_CReplay_s_iPlayCur,sub,32);
    if(sub==0&&uvria_CReplay_s_iControl==1&&!uvria_CReplay_s_bReplaySlow){
        unsigned som=uvria_CReplay_s_pCurrentFrame->som&63;
        if(som)uvria_SNDGAME_PlaySFX(som,true);
        som=uvria_CReplay_s_pCurrentFrame->d301&63;
        if(som)uvria_SNDGAME_PlaySFX(som,true);
    }
}
static void inicio_jogadores_replay_3(void){
    for(int i=0;i<33;i++){
        uvria_JogadorReplay_3 *j=&uvria_tGame.jogadores[i];
        if(j->posicao.x>0x2a0000){uvria_CReplay_s_bPlayerExcluded[i]=1;j->excluido=1;}
        else{uvria_CReplay_s_bPlayerExcluded[i]=j->excluido;j->excluido=0;}
    }
}
static void cam_replay_3(uvria_TPoint anterior){
    int x=(int)((uint32_t)uvria_cBall.posicao.x-(uint32_t)anterior.x)/16;
    int y=(int)((uint32_t)uvria_cBall.posicao.y-(uint32_t)anterior.y)/16;
    double d=sqrt((double)(float)(int)((uint32_t)x*x+(uint32_t)y*y));
    /* A conversão VCVT da original retorna zero para NaN. */
    uvria_cBall.rapidez_plana=(int)((uint32_t)(d!=d?0:(int)d)<<4);
    int alvo=uvria_tGame.ultimas_cameras[0];
    if(alvo<0)uvria_tGame.velhas_cameras[0]=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    else{uvria_JogadorReplay_3 *j=uvria_tGame.inscritos[3+alvo];uvria_tGame.velhas_cameras[0]=(uvria_TPoint){j->posicao.x,j->posicao.y};}
    uvria_CAM_UpdateAll();
}
static bool comando_fim_replay_3(void){
    if((unsigned)uvria_CReplay_s_eReplayType-2>=4)return false;
    for(int i=0;i<uvria_CMatchSetup_ms_tInfo.total_controles;i++)if(uvria_tGame.controles[i].pulou)return true;
    return false;
}
static int limite_replay_3(int atraso){return (int)((unsigned)uvria_CReplay_s_iReplayPlayLen*32u-(unsigned)atraso);}
static void avanca_replay_3(int *velho,int passo,bool pula){
    int *quadro=&uvria_CReplay_s_pReplayPlay->quadro_atual;
    if(uvria_CReplay_s_iControl==5){*quadro=0;*velho=0;}
    else if(pula||uvria_CReplay_s_iControl==6){*quadro=limite_replay_3(64);*velho=*quadro;}
    else if(uvria_CReplay_s_iControl==1||uvria_CReplay_s_iControl==4){
        int n=(int)((unsigned)*quadro+(uvria_CReplay_s_iControl==1?uvria_CReplay_s_iPlaySpeed:(unsigned)passo));
        int fim=limite_replay_3(64);*quadro=n<fim?n:fim;
    }else if(uvria_CReplay_s_iControl==3){int n=(int)((unsigned)*quadro-(unsigned)passo);*quadro=n<passo?passo:n;}
}
static void para_replay_3(void){
    uvria_DadosReplay_3 *r=uvria_CReplay_s_pReplayPlay;
    uvria_CReplay_s_iControl=2;r->quadro_atual=limite_replay_3(32);
    uvria_CReplay_s_iPlayCur=(int)((unsigned)r->inicio+(unsigned)(r->quadro_atual/32));
}
static void fim_replay_3(void){
    if(uvria_CReplay_s_eReplayType<2||uvria_CReplay_s_eReplayType==7||(uvria_CReplay_s_eReplayType==8&&!uvria_MR_bReplayViewer)){para_replay_3();return;}
    if(uvria_CReplay_s_eReplayType==6){
        if(uvria_CReplay_s_bRecordingXVID){
            uvria_CReplay_s_bRecordingXVID=false;uvria_MR_eReplayUploadMode=8;uvria_CReplay_s_eReplayState=3;
            uvria_CReplay_Shutdown();uvria_SYSIGM_ShutDown();uvria_CGameLoop_SetToFinish(true);
        }
    }else if(uvria_CReplay_s_eReplayType==5||uvria_CReplay_s_eReplayType==8){
        if(!uvria_XNET_bAreLinked)uvria_CReplay_pula_para_replay=true;
        else uvria_CReplay_s_eReplayState=3;
    }else{uvria_CReplay_s_eReplayState=3;uvria_SNDGAME_Resume();}
}
/* _ZN7CReplay4PlayEv @00303338
 * A original passa r1=deslocamento da GOT na chamada InitFirstFrame; a rotina
 * não lê esse segundo parâmetro (confirmado no ARM). O outro argumento é s_oview.
 * A declaração const do argumento morto também evita escrita fictícia do dublê.
 * A prova integral e a rodada de estragos não tiveram sobreviventes em Play.
*/
void uvria_CReplay_Play(void){
    if(!uvria_CReplay_s_eReplayState)return;
    bool primeiro=uvria_CReplay_s_eReplayState==1;
    if(primeiro){uvria_CReplay_InitFirstFrame(&uvria_CReplay_s_oview,NULL);uvria_CReplay_s_eReplayState=2;uvria_GC_ResetTouchInitialPresses();}
    if(uvria_CReplay_pula_para_replay){
        uvria_CGameLoop_Pause(-1,0,true);uvria_CReplay_pula_para_replay=false;uvria_CReplay_s_bBackToGame=true;uvria_CReplay_s_pReplayPlay->quadro_atual=0;
    }
    uvria_SNDFE_Music_Pause();
    uvria_TPoint anterior={uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    int velho=uvria_CReplay_s_pReplayPlay->quadro_atual;
    quadro_atual_replay_3();
    if(primeiro)inicio_jogadores_replay_3();
    cam_replay_3(anterior);
    uvria_CReplay_s_iPlaySpeed=uvria_CReplay_s_bReplaySlow?4:16;
    uvria_CReplay_ProcessSlowDownSection();uvria_CReplay_s_bReplaySound=false;
    if(uvria_CReplay_s_eReplayType==3&&(uint32_t)uvria_CReplay_s_pCurrentFrame->d314-(uint32_t)uvria_tGame.linha_impedimento[uvria_tGame.lado_impedimento]<8)uvria_CReplay_s_iPlaySpeed=4;
    int passo=uvria_CReplay_s_iLastControl==2?4:uvria_CReplay_s_iPlaySpeed*2;
    avanca_replay_3(&velho,passo,comando_fim_replay_3());
    uvria_DadosReplay_3 *r=uvria_CReplay_s_pReplayPlay;
    uvria_CReplay_s_iPlayCur=(int)((unsigned)r->inicio+(unsigned)(r->quadro_atual/32));
    uvria_CReplay_s_iFrameAbs=(int)((unsigned)uvria_CReplay_s_iPlayCur-(unsigned)r->inicio);
    if(r->quadro_atual>=limite_replay_3(uvria_CReplay_s_eReplayType==1?32:64))fim_replay_3();
    uvria_CReplay_s_iPlaySpeed=(uint8_t)((unsigned)uvria_CReplay_s_pReplayPlay->quadro_atual-(unsigned)velho);
    if(uvria_CReplay_s_iPlayCur>=240)uvria_CReplay_s_iPlayCur-=240;
    else if(uvria_CReplay_s_iPlayCur<0)uvria_CReplay_s_iPlayCur+=240;
    if(uvria_CReplay_s_eReplayState==3)uvria_CReplay_Shutdown();
}
