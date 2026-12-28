/* Controle automático e dificuldade dos times. */
#include "uvria_CMatchSetup.h"

typedef struct {
    uint8_t desconhecido_0[8], comando, desconhecido_9[3];
    void *referencia;
    uint8_t acionado,desconhecido_11[0x37-0x11];
    uint8_t espera_a,desconhecido_38[5],espera_b,desconhecido_3e[5],espera_c,desconhecido_44[5],espera_d;
} uvria_TController_CPUAI_2;
UVRIA_LAYOUT32(uvria_TController_CPUAI_2,espera_a,0x37);
UVRIA_LAYOUT32(uvria_TController_CPUAI_2,espera_d,0x49);
typedef struct {
    uint8_t automatico,desconhecido_1[3];
    uvria_TController_CPUAI_2 *lista[6]; int32_t individual;
} uvria_Controles_CPUAI_2;
UVRIA_TAMANHO32(uvria_Controles_CPUAI_2,0x20);
typedef struct { void *referencia, *outros[10]; } uvria_Config_CPUAI_2;
UVRIA_TAMANHO32(uvria_Config_CPUAI_2,0x2c);
typedef struct {
    uint8_t desconhecido_0[8];
    int32_t gols;
    uint8_t desconhecido_c[0x10f8-0xc + UVRIA_PONTEIROS(3)];
} uvria_Time_CPUAI_2;
UVRIA_TAMANHO32(uvria_Time_CPUAI_2,0x10f8);
typedef struct {
    uint8_t desconhecido_0[0x5c];
    int32_t ajuste;
    uint8_t desconhecido_60[4];
} uvria_Dificuldade_CPUAI_2;
typedef struct {
    uint8_t ativo,desconhecido_1[0x5b];
    uint8_t estado_a[0x8c],desconhecido_e8[0x2bc-0xe8];
    uint8_t estado_b[0x2e6],desconhecido_5a2[2];
    uvria_Dificuldade_CPUAI_2 dificuldade;
} uvria_Estado_CPUAI_2;
UVRIA_LAYOUT32(uvria_Estado_CPUAI_2,estado_a,0x5c);
UVRIA_LAYOUT32(uvria_Estado_CPUAI_2,estado_b,0x2bc);
UVRIA_LAYOUT32(uvria_Estado_CPUAI_2,dificuldade,0x5a4);
UVRIA_TAMANHO32(uvria_Estado_CPUAI_2,0x608);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_Config_CPUAI_2 config[2];
    uint8_t desconhecido_6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];
    uvria_Time_CPUAI_2 times[2];
    uint8_t desconhecido_4a30[0x7a2c-0x4a30 + UVRIA_PONTEIROS(33)];
    uvria_Estado_CPUAI_2 ia[2];
    uint8_t desconhecido_863c[0x89bc-0x863c + UVRIA_PONTEIROS(7)];
    uvria_Controles_CPUAI_2 controles[2];
    uint8_t desconhecido_89fc[4];
    int32_t modo;
    uint8_t desconhecido_8a04[0x8ab4-0x8a04];
    uint8_t nivel_time[2];
    uint8_t desconhecido_8ab6[0x9204-0x8ab6 + UVRIA_PONTEIROS(12)];
    uint8_t considera_nivel;
    uint8_t desconhecido_9205[0x9430-0x9205];
    uint8_t libera_comando;
} uvria_Game_CPUAI_2;
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,times[0].gols,0x2848);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,ia[0].dificuldade.ajuste,0x802c);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,controles[0].lista[5],0x89d4);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,modo,0x8a00);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,nivel_time,0x8ab4);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,considera_nivel,0x9204);
UVRIA_LAYOUT32(uvria_Game_CPUAI_2,libera_comando,0x9430);
UVRIA_JOGO(tGame) extern uvria_Game_CPUAI_2 uvria_tGame;
UVRIA_JOGO(CPUAI_iLevelRange) extern int32_t uvria_CPUAI_iLevelRange[8];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_TController_CPUAI_2 *controle,bool limpa);
UVRIA_JOGO(_Z19GDIFF_SetDifficultyP16TCPUAIDifficultyi) extern void uvria_GDIFF_SetDifficulty(uvria_Dificuldade_CPUAI_2 *este,int nivel);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);

/* _Z23CPUAI_ControllerProcessi @002b29e4
*/
void uvria_CPUAI_ControllerProcess(int time)
{
    uvria_TController_CPUAI_2 *c=uvria_tGame.controles[time].lista[5];
    if (c->espera_a) { c->espera_a--; return; }
    if (c->espera_b) { c->espera_b--; return; }
    if (c->espera_c) { c->espera_c--; return; }
    if (c->espera_d) { c->espera_d--; return; }
    if (uvria_tGame.modo!=1 || uvria_tGame.libera_comando) c->comando=0;
    uvria_GC_ControllerZero(c,true);
}

/* _Z22CPUAI_UpdateDifficultyi @002b2b6c
*/
void uvria_CPUAI_UpdateDifficulty(int time)
{
    uvria_Estado_CPUAI_2 *ia=&uvria_tGame.ia[time];
    if (!uvria_tGame.controles[time].automatico) {
        int nivel=uvria_XMATH_InterpolateClamp(50,0,100,uvria_CPUAI_iLevelRange[6],uvria_CPUAI_iLevelRange[7]);
        uvria_GDIFF_SetDifficulty(&ia->dificuldade,nivel);
        uvria_TController_CPUAI_2 *c=uvria_tGame.controles[time].lista[5];
        if (c) {
            uvria_GC_ControllerZero(c,true);
            c->acionado=0;
            c->referencia=uvria_tGame.config[time].referencia;
        }
        ia->ativo=0;
    } else {
        int saldo=(int32_t)((uint32_t)uvria_tGame.times[time].gols-uvria_tGame.times[1-time].gols);
        if (saldo>0) saldo=saldo>5?saldo-5:0;
        else saldo=saldo<-5?saldo+5:0;
        int nivel=uvria_CMatchSetup_ms_tInfo.dificuldade;
        if (uvria_CMatchSetup_ms_tInfo.ajusta_dificuldade)
            nivel=(int32_t)((uint32_t)nivel+(uint32_t)saldo*8+ia->dificuldade.ajuste);
        uvria_GDIFF_SetDifficulty(&ia->dificuldade,nivel);
    }
}

/* _Z10CPUAI_Initv @002b2ef4
*/
void uvria_CPUAI_Init(void)
{
    for(int time=0;time<2;time++) {
        uvria_Estado_CPUAI_2 *ia=&uvria_tGame.ia[time];
        if (uvria_tGame.controles[time].automatico && uvria_tGame.considera_nivel) {
            int a=uvria_tGame.nivel_time[time],b=uvria_tGame.nivel_time[1-time];
            if (a>=b+2) ia->dificuldade.ajuste=-12;
            if (b>=a+2) ia->dificuldade.ajuste=12;
        }
        uvria_CPUAI_UpdateDifficulty(time);
        memset(ia->estado_a,0,sizeof ia->estado_a);
        memset(ia->estado_b,0,sizeof ia->estado_b);
    }
}
