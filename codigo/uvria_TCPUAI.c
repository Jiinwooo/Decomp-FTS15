/* Estado da IA dos onze jogadores e cópia do plano de jogo e da formação. */
#include "uvria_TFormationInfo.h"
typedef struct {
    uint8_t primeiro[33],reservado_21[3],segundo[13],reservado_31[3];
    uint8_t terceiro[33],reservado_55[3],quarto[21],reservado_6d[3],quinto[28];
} uvria_JogoAberto_ia;
typedef struct { uvria_TPoint origem; int32_t zona[5]; uvria_TPoint destino; } uvria_Espaco_ia;
typedef struct {
    uint8_t estado,reservado_01[3]; uvria_TPoint posicoes[11];
    uvria_JogoAberto_ia jogo_aberto; uint8_t jogada[0x48]; uvria_Espaco_ia espacos[11];
    uvria_TFormationInfo formacao; uint8_t final[0x6b];
} uvria_TCPUAI;
UVRIA_LAYOUT32(uvria_TCPUAI,jogo_aberto,0x5c);
UVRIA_LAYOUT32(uvria_TCPUAI,jogada,0xe8);
UVRIA_LAYOUT32(uvria_TCPUAI,espacos,0x130);
UVRIA_LAYOUT32(uvria_TCPUAI,formacao,0x2bc);
UVRIA_LAYOUT32(uvria_TCPUAI,final,0x59c);
UVRIA_TAMANHO32(uvria_TCPUAI,0x608);
UVRIA_JOGO(_ZN14TFormationInfoaSERKS_) extern uvria_TFormationInfo *uvria_TFormationInfo_Atribuir(uvria_TFormationInfo *destino,const uvria_TFormationInfo *origem);
/* _ZN6TCPUAIaSERKS_ @0031ac7c
*/
uvria_TCPUAI *uvria_TCPUAI_Atribuir(uvria_TCPUAI *este,const uvria_TCPUAI *origem)
{
    if(este!=origem) {
        este->estado=origem->estado;
        memcpy(este->posicoes,origem->posicoes,sizeof este->posicoes);
        uvria_JogoAberto_ia *j=&este->jogo_aberto;const uvria_JogoAberto_ia *o=&origem->jogo_aberto;
        memcpy(j->primeiro,o->primeiro,sizeof j->primeiro);memcpy(j->segundo,o->segundo,sizeof j->segundo);
        memcpy(j->terceiro,o->terceiro,sizeof j->terceiro);memcpy(j->quarto,o->quarto,sizeof j->quarto);
        memcpy(j->quinto,o->quinto,sizeof j->quinto);
        memcpy(este->jogada,origem->jogada,sizeof este->jogada);
        memcpy(este->espacos,origem->espacos,sizeof este->espacos);
    }
    uvria_TFormationInfo_Atribuir(&este->formacao,&origem->formacao);
    if(este!=origem)memcpy(este->final,origem->final,sizeof este->final);
    return este;
}
