/* Atualização do exercício em andamento e dos jogadores envolvidos. */
#include "uvria_pontos.h"
typedef struct {
    uint8_t desconhecido_0[4];
    uvria_TPoint posicao;
    uint8_t desconhecido_c[0x58-0xc];
    uvria_TPoint destino;
    uint8_t desconhecido_60[0xd8-0x60];
    int32_t estado_ia;
    uint8_t desconhecido_dc[2];
    int16_t espera_ia;
    uint8_t desconhecido_e0[4];
    int32_t espera_destino;
    uvria_TPoint destino_ia;
} uvria_JogadorEX_2;
UVRIA_LAYOUT32(uvria_JogadorEX_2,estado_ia,0xd8);
UVRIA_LAYOUT32(uvria_JogadorEX_2,destino_ia,0xe8);
typedef struct {
    uint8_t desconhecido_0[0x30];
    int32_t casa,fora;
    uint8_t desconhecido_38[0x100-0x38 + UVRIA_PONTEIROS(1)];
    void (*processa)(void);
} uvria_ExercicioEX_2;
UVRIA_LAYOUT32(uvria_ExercicioEX_2,processa,0x100);
typedef struct {
    uint8_t desconhecido_0[8];
    uvria_ExercicioEX_2 *exercicio;
    uint8_t desconhecido_c[0x2e - 0xc];
    uint16_t cobrador;
    uint8_t desconhecido_30[4];
} uvria_InfoEX_2;
UVRIA_LAYOUT32(uvria_InfoEX_2,cobrador,0x2e);
UVRIA_TAMANHO32(uvria_InfoEX_2,0x34);
typedef struct {
    uint8_t desconhecido_0[0x68];
    uint8_t ativa;
    uint8_t desconhecido_69[0x80-0x69];
} uvria_CameraEX_2;
UVRIA_TAMANHO32(uvria_CameraEX_2,0x80);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorEX_2 *jogadores[2][11];
    uint8_t desconhecido_6c[0x8a3c-0x6c + UVRIA_PONTEIROS(68)];
    int32_t cobrador,time_reinicio;
    uint8_t desconhecido_8a44[0x8f24-0x8a44 + UVRIA_PONTEIROS(11)];
    uvria_CameraEX_2 cameras[4];
    uint8_t desconhecido_9124[0x9174-0x9124 + UVRIA_PONTEIROS(1)];
    int32_t bloqueio_toque;
} uvria_GameEX_2;
UVRIA_LAYOUT32(uvria_GameEX_2,jogadores[1],0x40);
UVRIA_LAYOUT32(uvria_GameEX_2,cobrador,0x8a3c);
UVRIA_LAYOUT32(uvria_GameEX_2,cameras[0].ativa,0x8f8c);
UVRIA_LAYOUT32(uvria_GameEX_2,bloqueio_toque,0x9174);
UVRIA_JOGO(EX_tInfo) extern uvria_InfoEX_2 uvria_EX_tInfo;
UVRIA_JOGO(tGame) extern uvria_GameEX_2 uvria_tGame;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern void *uvria_GC_PlayerIsControlled(int time,int jogador);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_JogadorEX_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_JogadorEX_2 *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_JogadorEX_2 *jogador,int urgencia);
UVRIA_JOGO(_Z18GFXFADE_IsFadedOutv) extern bool uvria_GFXFADE_IsFadedOut(void);
static void para_exercicio(uvria_JogadorEX_2 *j)
{
    uvria_CPlayer_SetMoveDest_ponto(j,j->posicao);
    j->estado_ia=4;
    j->espera_destino=180;
    j->espera_ia=30;
    j->destino_ia=j->destino;
    uvria_CPlayer_SetUrgency(j,0x800);
}

/* _Z24EX_ProcessInProgressCorev @0031beb4
*/
void uvria_EX_ProcessInProgressCore(void)
{
    for(int i=0;i<uvria_EX_tInfo.exercicio->casa;i++){
        uvria_JogadorEX_2 *j=uvria_tGame.jogadores[0][i+1];
        if(!uvria_GC_PlayerIsControlled(0,i+1)&&uvria_PLY_RUN_OK(j)==1)para_exercicio(j);
    }
    for(int i=0;i<uvria_EX_tInfo.exercicio->fora;i++){
        uvria_JogadorEX_2 *j=uvria_tGame.jogadores[1][i+1];
        if(uvria_PLY_RUN_OK(j)==1)para_exercicio(j);
    }
    if(uvria_EX_tInfo.exercicio->processa)uvria_EX_tInfo.exercicio->processa();
    if(uvria_tGame.bloqueio_toque==1&&uvria_tGame.time_reinicio==0)
        uvria_EX_tInfo.cobrador=(uint16_t)uvria_tGame.cobrador;
    if(uvria_GFXFADE_IsFadedOut())uvria_tGame.cameras[uvria_XNET_iLinkNumber].ativa=0;
}
