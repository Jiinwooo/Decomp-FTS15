/* Fila de eventos de narração e identificação de clássicos. */
#include "uvria_fts15_tipos.h"

typedef struct {
    int32_t espera,tipo,a,b;
    bool chute;
    uint8_t desconhecido_11[3];
} uvria_EventoNarracao_2;
UVRIA_TAMANHO32(uvria_EventoNarracao_2,0x14);
typedef struct {
    uint8_t desconhecido_0[0x16e0];
    uvria_EventoNarracao_2 agendados[4];
} uvria_InfoNarracao_2;
UVRIA_LAYOUT32(uvria_InfoNarracao_2,agendados,0x16e0);
UVRIA_JOGO(COMM_tInfo) extern uvria_InfoNarracao_2 uvria_COMM_tInfo;

static void agenda_narracao_2(int espera,int tipo,int a,int b,bool chute)
{
    for(int i=0;i<4;i++) {
        uvria_EventoNarracao_2 *e=&uvria_COMM_tInfo.agendados[i];
        if (e->espera!=0) continue;
        e->espera=espera;
        e->tipo=tipo;
        e->a=a;
        e->b=b;
        e->chute=chute;
        break;
    }
}

/* _Z24COMM_PlayCommentaryDelayi9ECommTypeiib @003655fc
*/
void uvria_COMM_PlayCommentaryDelay(int espera,int tipo,int a,int b,bool chute)
{
    agenda_narracao_2(espera,tipo,a,b,chute);
}

/* _Z23COMM_PlayCommentaryKick9ECommTypeii @003656dc
*/
void uvria_COMM_PlayCommentaryKick(int tipo,int a,int b)
{
    agenda_narracao_2(10,tipo,a,b,true);
}

typedef struct {
    int32_t id;
    int32_t times[8];
} uvria_Classico_2;
UVRIA_TAMANHO32(uvria_Classico_2,0x24);
UVRIA_JOGO(COMM_iDerbyInfo) extern uvria_Classico_2 uvria_COMM_iDerbyInfo[13];

/* _Z19COMM_GetDerbyStringii @00366e64
*/
int uvria_COMM_GetDerbyString(int time_a,int time_b)
{
    for(size_t i=0;i<sizeof(uvria_COMM_iDerbyInfo)/sizeof(uvria_COMM_iDerbyInfo[0]);i++) {
        const uvria_Classico_2 *c=&uvria_COMM_iDerbyInfo[i];
        bool a=false,b=false;
        for(int j=0;j<8;j++) {
            int time=c->times[j];
            if (time==-1) break;
            if (time==time_a) a=true;
            if (time==time_b) b=true;
        }
        if (a && b) return c->id;
    }
    return -1;
}
