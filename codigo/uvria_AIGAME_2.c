/* Estado da posse de bola e reinício de jogada. */
#include "uvria_pontos.h"
typedef struct {
    uint8_t desconhecido_0[0x30];int32_t estado;
    uint8_t desconhecido_34[0x68-0x34],cabeca_presa,desconhecido_69[0xd4-0x69];
    uint32_t distancia_futura;
    uint8_t desconhecido_d8[6];int16_t espera_ia;
} uvria_JogadorAIGAME_2;
UVRIA_LAYOUT32(uvria_JogadorAIGAME_2,espera_ia,0xde);
typedef struct {
    uint8_t desconhecido_0[0x59e];uint16_t estrategia;
    uint8_t desconhecido_5a0[0x68];
} uvria_EstadoAIGAME_2;
UVRIA_TAMANHO32(uvria_EstadoAIGAME_2,0x608);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];uvria_JogadorAIGAME_2 *jogadores[2][11];
    uint8_t desconhecido_6c[0x7a2c-0x6c + UVRIA_PONTEIROS(49)];
    uvria_EstadoAIGAME_2 ia[2];
    uint8_t desconhecido_863c[0x8a00-0x863c + UVRIA_PONTEIROS(19)];
    int32_t fase;
    uint8_t desconhecido_8a04[0x34];
    int32_t tempo,cobrador,time_reinicio;
    uint8_t desconhecido_8a44[0xc];int32_t estado_reinicio;
    uint8_t desconhecido_8a54[0x14];int32_t time_ultimo;
    uint8_t desconhecido_8a6c[0x1c], posse, formando, desconhecido_8a8a[0x8c34-0x8a8a + UVRIA_PONTEIROS(2)];
    int32_t espaco[2];uvria_JogadorAIGAME_2 *proximo[2];
    uint8_t desconhecido_8c44[0x24 + UVRIA_PONTEIROS(4)];int32_t distancia_gol[2];
    uint8_t desconhecido_8c70[0x80];int32_t tempo_bola[2];
    uint8_t desconhecido_8cf8[0x9174-0x8cf8 + UVRIA_PONTEIROS(4)];int32_t tempo_ultimo;
    uint8_t desconhecido_9178[0x4c];int32_t tempo_lateral;
} uvria_GameAIGAME_2;
UVRIA_LAYOUT32(uvria_GameAIGAME_2,ia,0x7a2c);
UVRIA_LAYOUT32(uvria_GameAIGAME_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GameAIGAME_2,estado_reinicio,0x8a50);
UVRIA_LAYOUT32(uvria_GameAIGAME_2,posse,0x8a88);
UVRIA_LAYOUT32(uvria_GameAIGAME_2,tempo_lateral,0x91c4);
typedef struct {uvria_TPoint3D posicao;uint8_t desconhecido_c[4];int32_t velocidade_y;} uvria_BolaAIGAME_2;
UVRIA_JOGO(tGame) extern uvria_GameAIGAME_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaAIGAME_2 uvria_cBall;
static int32_t soma_aig(int a,int b){return (int32_t)((uint32_t)a+b);}
static int32_t mult_aig(int a,int b){return (int32_t)((uint32_t)a*b);}

/* _Z25AIGAME_IsAttackingThrowInv @0029c9ac
*/
bool uvria_AIGAME_IsAttackingThrowIn(void)
{
    if(uvria_tGame.fase==8 && mult_aig(1-2*uvria_tGame.time_reinicio,uvria_cBall.posicao.y)>-0x50000) {
        uvria_tGame.tempo_lateral=0;return true;
    }
    return uvria_tGame.fase==1 && uvria_tGame.tempo_lateral<60;
}

/* _Z23AIGAME_PossessionChangei @0029c80c
*/
void uvria_AIGAME_PossessionChange(int time)
{
    if(uvria_tGame.posse!=2)uvria_tGame.ia[1-uvria_tGame.posse].estrategia&=0x7fff;
    for(int i=0;i<2;i++)for(int j=1;j<11;j++)uvria_tGame.jogadores[i][j]->espera_ia=0;
    uvria_tGame.posse=(uint8_t)time;
}

/* _Z22AIGAME_CheckPossessioniPiS_ @0029c3fc
*/
void uvria_AIGAME_CheckPossession(int time,int *resultado,int *dono)
{
    int atual=uvria_tGame.time_reinicio,adv=1-time;
    if(!uvria_tGame.formando) {
        *resultado=atual==time?-1:0;*dono=atual;return;
    }
    uvria_JogadorAIGAME_2 *c=uvria_tGame.jogadores[atual][uvria_tGame.cobrador];
    bool ativo=c->cabeca_presa && uvria_tGame.proximo[1-atual]->distancia_futura>c->distancia_futura;
    int fase=uvria_tGame.fase;
    if((uint32_t)(fase-2)<2){*resultado=atual==time?-1:0;return;}
    if(fase!=1){*resultado=atual==time?-1:0;if(atual==time)*dono=time;return;}
    if(uvria_tGame.tempo<30)return;
    int espera=uvria_tGame.tempo_ultimo,s=uvria_tGame.estado_reinicio;
    if(espera<15 && s<8 && s!=0)return;
    if(ativo) {
        uint32_t estado=(uint32_t)c->estado-7;
        if(estado>5 || !((0x35u>>estado)&1)){
            *resultado=atual==time?-1:0;*dono=atual;return;
        }
        if(uvria_tGame.posse!=time){*resultado=0;return;}
    } else {
        int ta=uvria_tGame.tempo_bola[adv],tt=uvria_tGame.tempo_bola[time],ultimo=uvria_tGame.time_ultimo;
        int dg=uvria_tGame.distancia_gol[time],da=uvria_tGame.distancia_gol[adv];
        int ea=uvria_tGame.espaco[adv],et=uvria_tGame.espaco[time];
        if(ultimo!=time || espera>179 || ta<31) {
            if((ultimo==adv && espera<180 && tt>30) ||
               (uvria_cBall.posicao.z>0x18000 && mult_aig(soma_aig(uvria_cBall.posicao.y,mult_aig(uvria_cBall.velocidade_y,30)),1-2*time)<0) ||
               (dg<0xf0000 && ea<0x60000)) {
                *resultado=0;return;
            }
            if(ta<91 || da>=0x140000 || et>=0xa0000) {
                if(tt>90 && dg<0x140000 && ea<0xa0000){*resultado=0;return;}
                if(soma_aig(ta,-60)<=tt){if(*resultado==-1)*dono=time;return;}
            }
        }
    }
    *resultado=-1;*dono=time;
}
