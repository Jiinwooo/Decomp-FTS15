/* Estado e dificuldade da IA das duas equipes. */
#include "uvria_CPlayer.h"
typedef struct {uint8_t dados[12];uvria_CPlayer *jogador;uint8_t camisa;} uvria_Control_cpu;
typedef struct {uint8_t dados[24 + UVRIA_PONTEIROS(5)];uvria_Control_cpu *controle;uint8_t resto[4];} uvria_Tecla_cpu;
typedef struct {int valores[16];} uvria_Dificuldade_cpu;
typedef struct {uint8_t ativo,desc[0x5a4 - 1];uvria_Dificuldade_cpu dificuldade;uint8_t fim[0x608 - 0x5e4];} uvria_Equipe_cpu;
UVRIA_TAMANHO32(uvria_Equipe_cpu,0x608);
typedef struct {uint8_t desc[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer *elenco[2][11];uint8_t desc_6c[0x7a2c - 0x6c + UVRIA_PONTEIROS(49)];uvria_Equipe_cpu cpu[2];uint8_t desc_863c[0x89bc - 0x863c + UVRIA_PONTEIROS(7)];uvria_Tecla_cpu times[2];} uvria_Jogo_cpu;
UVRIA_LAYOUT32(uvria_Jogo_cpu,times,0x89bc);
UVRIA_JOGO(tGame) extern uvria_Jogo_cpu uvria_tGame;
UVRIA_JOGO(CPUAI_iLevelRange) extern const int uvria_CPUAI_iLevelRange[4][2];
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_Control_cpu *c,bool total);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int n,int ni,int nf,int vi,int vf);
UVRIA_JOGO(_Z19GDIFF_SetDifficultyP16TCPUAIDifficultyi) extern void uvria_GDIFF_SetDifficulty(uvria_Dificuldade_cpu *d,int nivel);
/* _Z15CPUAI_SetActiveib @002b2944
*/
void uvria_CPUAI_SetActive(int time,bool ativo)
{
    if(!ativo&&uvria_tGame.times[time].controle){uvria_GC_ControllerZero(uvria_tGame.times[time].controle,true);uvria_tGame.times[time].controle->camisa=0;
        uvria_tGame.times[time].controle->jogador=uvria_tGame.elenco[time][0];}
    uvria_tGame.cpu[time].ativo=ativo;
}
/* _Z19CPUAI_SetDifficultyiii @002b2d6c
*/
void uvria_CPUAI_SetDifficulty(int time,int categoria,int nivel)
{
    int v=uvria_XMATH_InterpolateClamp(nivel,0,100,uvria_CPUAI_iLevelRange[categoria][0],uvria_CPUAI_iLevelRange[categoria][1]);uvria_GDIFF_SetDifficulty(&uvria_tGame.cpu[time].dificuldade,v);
}
/* _Z14CPUAI_IsActivei @002b30d4
*/
unsigned uvria_CPUAI_IsActive(int time)
{
    return uvria_tGame.cpu[time].ativo;
}
