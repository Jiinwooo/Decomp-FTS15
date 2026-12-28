/* Câmara da partida e vibração da cena. */
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"
#include "uvria_pontos.h"
typedef struct {
    int32_t modo,distancia,tempo,tempo_aux,velocidade,distancia_transicao;
    uint8_t desconhecido_18[0xc],ignorar,desconhecido_25[3];
    int32_t distancia_cena;
    uvria_TPoint3D posicao,cima,alvo;
    uint8_t desconhecido_50[0x24];
    uvria_TPoint3D tremor;
} uvria_CameraCAM_2;
UVRIA_LAYOUT32(uvria_CameraCAM_2,ignorar,0x24);
UVRIA_LAYOUT32(uvria_CameraCAM_2,posicao,0x2c);
UVRIA_LAYOUT32(uvria_CameraCAM_2,alvo,0x44);
UVRIA_LAYOUT32(uvria_CameraCAM_2,tremor,0x74);
UVRIA_TAMANHO32(uvria_CameraCAM_2,0x80);
typedef struct {uint8_t desconhecido_0[7], equipe, desconhecido_8[0x94-8 + UVRIA_PONTEIROS(1)];} uvria_ControleCAM_2;
typedef struct {
    uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)], time_atual, desconhecido_863d[3];
    uvria_ControleCAM_2 *controle;
    uvria_ControleCAM_2 controles[6];
    uint8_t desconhecido_89bc[0x8f24-0x89bc + UVRIA_PONTEIROS(23)];
    uvria_CameraCAM_2 cameras[4];
} uvria_GameCAM_2;
UVRIA_LAYOUT32(uvria_GameCAM_2,controle,0x8640);
UVRIA_LAYOUT32(uvria_GameCAM_2,controles,0x8644);
UVRIA_LAYOUT32(uvria_GameCAM_2,cameras,0x8f24);
UVRIA_JOGO(tGame) extern uvria_GameCAM_2 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN13CXNetworkGame14ms_iCameraDistE) extern int16_t uvria_CXNetworkGame_ms_iCameraDist[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(CAM_vDebugStartPos) extern uvria_TPoint3D uvria_CAM_vDebugStartPos;
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern bool uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z11CAM_GetModei) extern int uvria_CAM_GetMode(int indice);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z9CAM_Setupii) extern void uvria_CAM_Setup(int modo,int indice);
static int soma_cam(int a,int b){return (int32_t)((uint32_t)a+b);}
static int dif_cam(int a,int b){return (int32_t)((uint32_t)a-b);}
static int div_cam(int a,int b){return b==0?0:a==INT32_MIN && b==-1?INT32_MIN:a/b;}
/* _Z15CAM_UpdateShakeP7TCameraj @002bb15c
*/
void uvria_CAM_UpdateShake(uvria_CameraCAM_2 *este,uint32_t periodo)
{
    int d=(int)periodo,n=(int)((periodo*periodo)>>1);
    este->posicao.x=dif_cam(este->posicao.x,div_cam(este->tremor.x,d));
    este->posicao.y=dif_cam(este->posicao.y,div_cam(este->tremor.y,d));
    este->posicao.z=dif_cam(este->posicao.z,div_cam(este->tremor.z,d));
    este->alvo.x=soma_cam(este->alvo.x,div_cam(este->tremor.x,n));
    este->alvo.y=soma_cam(este->alvo.y,div_cam(este->tremor.y,n));
    este->alvo.z=soma_cam(este->alvo.z,div_cam(este->tremor.z,n));
}

/* _Z10CAM_Updatei @002b9e6c
*/
void uvria_CAM_Update(int indice)
{
    uvria_CameraCAM_2 *c=&uvria_tGame.cameras[indice];
    int anterior=c->modo;
    if(c->ignorar){c->ignorar=0;return;}
    int modo=c->modo;
    if(!uvria_GFXFADE_IsFadingOut() || (modo==13 && !uvria_NIS_Active(false))) {
        modo=uvria_CAM_GetMode(indice);
        c->modo=modo;c->distancia=uvria_XNET_bAreLinked?uvria_CXNetworkGame_ms_iCameraDist[indice]:uvria_MP_cMyProfile.opcoes.desconhecido_3c;
    }
    if(modo!=anterior) {
        c->distancia_transicao=0xa0000;c->velocidade=0x400;
        if(modo==15){c->velocidade=0x800;c->distancia_transicao=0;uvria_CAM_vDebugStartPos=(uvria_TPoint3D){0,0,0x50000};}
        c->tempo=0;c->tempo_aux=0;
    }
    if(!uvria_CGameLoop_IsPaused())c->tempo=soma_cam(c->tempo,1);
    uvria_CAM_Setup(c->modo,indice);
}

/* _Z13CAM_UpdateAllv @002bad08
*/
void uvria_CAM_UpdateAll(void)
{
    uvria_ControleCAM_2 *controle=uvria_tGame.controle;
    uint8_t time=uvria_tGame.time_atual;
    if(uvria_GFXFADE_IsFadingOut())return;
    uvria_tGame.time_atual=time;uvria_tGame.controle=controle;
    for(int i=0;i<uvria_CMatchSetup_ms_tInfo.total_jogadores;i++){
        uvria_tGame.time_atual=uvria_tGame.controles[i].equipe;uvria_tGame.controle=&uvria_tGame.controles[i];
        uvria_CAM_Update(i);
        uvria_tGame.time_atual=time;uvria_tGame.controle=controle;
    }
}
