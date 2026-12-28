/* Seleção de cobrador das bolas paradas em partida local. */
#include "uvria_CHudCompSetPieceTaker.h"
#include "uvria_CTeamManagement.h"
#include "uvria_pontos.h"
typedef struct {
    uvria_CHudCompSetPieceTaker base;int32_t anterior,selecionado;
} uvria_SelecaoCobrador;
UVRIA_LAYOUT32(uvria_SelecaoCobrador,anterior,0x1c);
UVRIA_LAYOUT32(uvria_SelecaoCobrador,selecionado,0x20);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)], lado, desconhecido_863d[0x8a00-0x863d + UVRIA_PONTEIROS(19)];
    int32_t fase,subfase;uint8_t desconhecido_8a08[0x8a40-0x8a08];int32_t time;
    uint8_t desconhecido_8a44[0x8aac-0x8a44];bool alvo_ativo;
} uvria_JogoCobrador;
UVRIA_LAYOUT32(uvria_JogoCobrador,lado,0x863c);
UVRIA_LAYOUT32(uvria_JogoCobrador,fase,0x8a00);
UVRIA_LAYOUT32(uvria_JogoCobrador,time,0x8a40);
UVRIA_LAYOUT32(uvria_JogoCobrador,alvo_ativo,0x8aac);
typedef struct {uint8_t desconhecido_0[0x6e],situacao;} uvria_FichaCobrador;
typedef struct {uint8_t desconhecido_0[12];int32_t modo;} uvria_PartidaCobrador;
UVRIA_JOGO(tGame) extern uvria_JogoCobrador uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_TPoint uvria_cBall;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_PartidaCobrador uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker18ms_bSelectingTakerE) extern bool uvria_CHudCompSetPieceTaker_ms_bSelectingTaker;
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker19m_iSelectPlayerTimeE) extern int32_t uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z16GFXFADE_IsFadingv) extern bool uvria_GFXFADE_IsFading(void);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int32_t uvria_XMATH_Distance(const uvria_TPoint *,const uvria_TPoint *);
UVRIA_JOGO(_Z17XCTRL_TouchGetPosv) extern uvria_TPoint uvria_XCTRL_TouchGetPos(void);
UVRIA_JOGO(_Z21XCTRL_TouchIsReleasedv) extern bool uvria_XCTRL_TouchIsReleased(void);
UVRIA_JOGO(_Z11XCTRL_Resetv) extern void uvria_XCTRL_Reset(void);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern const uvria_FichaCobrador *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *,int32_t);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(const uvria_CTeamLineup *,int32_t);
UVRIA_JOGO(_ZN10CTeamRoles13SetPlayerRoleE12ETeamManRolei) extern void uvria_CTeamRoles_SetPlayerRole(uvria_CTeamRoles *,int32_t,int32_t);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement *);
UVRIA_JOGO(_Z41LOG_SetPieceGetKickTakerIndexFromPlayModeiii) extern int32_t uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z20TRAINING_InitPenaltyv) extern void uvria_TRAINING_InitPenalty(void);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int32_t);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *);
static bool mostra(int32_t fase,int32_t subfase)
{
    if(uvria_XNET_bAreLinked||uvria_CGameLoop_IsPaused()||uvria_CReplay_Playing()||
        uvria_NIS_Active(false)||uvria_GFXFADE_IsFading())return false;
    if(uvria_tGame.alvo_ativo||subfase!=1||uvria_tGame.time!=uvria_tGame.lado||
        (fase!=4&&fase!=5&&fase!=7))return false;
    if(uvria_CGameLoop_s_eDisplayHelp!=-1)return false;
    if(fase==4&&uvria_XMATH_Distance(&uvria_G_vGoalPos[1-uvria_tGame.time],&uvria_cBall)>0x1b8000)return false;
    return true;
}
static void oculta(uvria_SelecaoCobrador *este,int32_t fase)
{
    uvria_CHudComponent *p=&este->base.peca;
    p->vt->SetState(p,0,-1);
    uvria_CHudCompSetPieceTaker_ms_bSelectingTaker=false;
    este->anterior=-1;
    uvria_CTeamManagement *m=uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado]);
    (void)uvria_CTeamManagement_GetLineup(m);
    (void)uvria_CTeamManagement_GetRoles(m);
    int32_t i=uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(fase,uvria_tGame.time,-1);
    este->anterior=i;este->selecionado=i;
}
static void confirma(uvria_SelecaoCobrador *este,int32_t fase)
{
    uvria_CHudCompSetPieceTaker_ms_bSelectingTaker=false;
    uvria_XCTRL_Reset();
    if(este->selecionado==este->anterior)return;
    int32_t funcao=5;
    if(fase==7)funcao=((uvria_cBall.x<0)==(uvria_cBall.y<0))?3:4;
    else if(fase==5)funcao=1;
    else if(fase==4)funcao=2;
    uvria_CTeamLineup *l=uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado]));
    int32_t id=uvria_CTeamLineup_GetID(l,este->selecionado);
    uvria_CTeamRoles *r=uvria_CTeamManagement_GetRoles(uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado]));
    uvria_CTeamRoles_SetPlayerRole(r,funcao,id);
    uvria_CTeamManagement_Save(uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado]));
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&uvria_TRAINING_GetMode()==4)uvria_TRAINING_InitPenalty();
    else uvria_GL_NewPlayModeState(0);
}
static void toque(uvria_SelecaoCobrador *este,int32_t fase)
{
    uvria_CHudComponent *p=&este->base.peca;
    if(p->estado==0)p->vt->SetState(p,2,-1);
    uvria_TPoint pos=uvria_XCTRL_TouchGetPos();
    if(!uvria_XCTRL_TouchIsReleased())return;
    if(uvria_CHudCompSetPieceTaker_ms_bSelectingTaker){
        float x=(float)pos.x,y=(float)pos.y,esquerda=(float)este->base.x;
        if(x>=esquerda&&x<=esquerda+100.0f){
            for(int32_t i=0;i<11;++i){
                float topo=(float)(int32_t)((uint32_t)este->base.y+(uint32_t)(18*(i+1)));
                if(y>=topo&&y<=topo+18.0f){
                    const uvria_FichaCobrador *f=uvria_CTeam_GetPlayerInfo(&uvria_tGame.times[uvria_tGame.lado],i);
                    if(f->situacao!=2||uvria_CMatchSetup_ms_tInfo.modo==7)este->selecionado=i;
                }
            }
            float topo=(float)(int32_t)((uint32_t)este->base.y+234u);
            if(y>=topo&&y<=topo+18.0f)confirma(este,fase);
        }
    }
    if(pos.x>=este->base.x&&pos.x<=(int32_t)((uint32_t)este->base.x+100u)&&
        pos.y>=este->base.y&&pos.y<=(int32_t)((uint32_t)este->base.y+18u)){
        if(!uvria_CHudCompSetPieceTaker_ms_bSelectingTaker)p->vt->SetState(p,1,200);
        uvria_CHudCompSetPieceTaker_ms_bSelectingTaker=true;
    }
}
/* _ZN21CHudCompSetPieceTaker7ProcessEi @00286454
*/
void uvria_CHudCompSetPieceTaker_Process(uvria_SelecaoCobrador *este,int32_t delta)
{
    (void)delta;
    int32_t fase=uvria_tGame.fase,subfase=uvria_tGame.subfase;
    if(mostra(fase,subfase))toque(este,fase);else oculta(este,fase);
    if(uvria_CHudCompSetPieceTaker_ms_bSelectingTaker)
        uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime=(int32_t)((uint32_t)uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime+1u);
    uvria_CHudComponent_UpdateTransitionState(&este->base.peca);
}
