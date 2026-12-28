/* Consulta de dia da semana. */
#include "uvria_CSeasonSchedule.h"

/* _Z14GetDayFromDate9CDateInfo @00349030
 * A prova principal usa CDateInfo por valor. Prova complementar sem marcação usa adaptador temporário (ARM32 passa dia, dia_semana, mes e ano em r0-r3) que chama o corpo C por valor: 600 casos, cobertura 100%, incluindo séculos. Reprovou mutantes do módulo 1000 e dos critérios de ano bissexto.
*/
int uvria_GetDayFromDate(uvria_CDateInfo data)
{
    static const int32_t meses[]={0,3,3,6,1,4,6,2,5,0,3,5};
    int ano=data.ano%1000;
    bool bissexto=(ano%100!=0 && ano%4==0) || ano%400==0;
    int soma=(int32_t)((uint32_t)data.dia+meses[data.mes]+ano+ano/4+(data.mes<2 && bissexto?5:6));
    return soma%7;
}


/* Geometria das faces de uma malha; lista de triângulos e faixas triangulares. */
typedef struct { uint16_t v[3]; } uvria_FaceGet_2;
typedef struct { uint16_t *faixa;uint16_t total_faixa,total_faces;uint32_t inicio; } uvria_GrupoGet_2;
typedef struct {
    uint32_t desconhecido_00,bytes,desconhecido_08;
    uint16_t total_vertices,total_faces,total_grupos,total_uv;
    uint32_t desconhecido_14,flags;
    void *posicoes,*normais;uvria_FaceGet_2 *faces;uvria_GrupoGet_2 *grupos;
} uvria_MalhaGet_2;
UVRIA_TAMANHO_FIXO(uvria_FaceGet_2,6);
UVRIA_TAMANHO32(uvria_GrupoGet_2,12);
UVRIA_LAYOUT32(uvria_MalhaGet_2,faces,0x24);
UVRIA_LAYOUT32(uvria_MalhaGet_2,grupos,0x28);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int heap,int marca);

