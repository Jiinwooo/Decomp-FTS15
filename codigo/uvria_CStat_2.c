/* Inicialização dos diferentes registros de estatísticas do jogo. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct {int32_t a,b;uint8_t flags[4];uint32_t d;} uvria_StatBloco_2;
UVRIA_TAMANHO_FIXO(uvria_StatBloco_2,16);
typedef struct {
    uvria_StatBloco_2 blocos[4];
    uint32_t desconhecido_248[(0x288-0x248)/4],ultimo;
    uint32_t desconhecido_28c[(0x2c8-0x28c)/4];
} uvria_StatCurto_2;
UVRIA_TAMANHO_FIXO(uvria_StatCurto_2,0xc0);
typedef struct {
    uvria_StatCurto_2 curto;
    uint32_t desconhecido_2c8[(0x448-0x2c8)/4];
} uvria_StatLongo_2;
UVRIA_TAMANHO_FIXO(uvria_StatLongo_2,0x240);
typedef struct {
    uint32_t registros[128];
    int32_t id_a,id_b;
    uvria_StatLongo_2 detalhes;
    int32_t fim_registros;
    uint32_t desconhecido_44c[(0x600-0x44c)/4];
} uvria_StatComum_2;
UVRIA_TAMANHO_FIXO(uvria_StatComum_2,0x600);
typedef struct {
    uvria_StatComum_2 comum;
    uint32_t desconhecido_600[3],fim[4];
    uint8_t tem_fim,desconhecido_61d[3];
    uint32_t desconhecido_620[(0x7c04-0x620)/4];
} uvria_StatDados_2;
UVRIA_TAMANHO_FIXO(uvria_StatDados_2,0x7c04);
typedef struct {uvria_StatDados_2 dados;uint32_t desconhecido_7c04[2];int32_t tipo;} uvria_CStat_2;
UVRIA_LAYOUT32(uvria_CStat_2,tipo,0x7c0c);
UVRIA_LAYOUT32(uvria_CStat_2,dados.comum.detalhes,0x208);
UVRIA_LAYOUT32(uvria_CStat_2,dados.comum.detalhes.curto.ultimo,0x288);
UVRIA_LAYOUT32(uvria_CStat_2,dados.fim,0x60c);
UVRIA_TAMANHO32(uvria_CStat_2,0x7c10);

/* _ZN5CStatC1E9EStatType @0020e26c
*/
uvria_CStat_2 *uvria_CStat_cria_tipo(uvria_CStat_2 *este,int tipo)
{
    este->tipo=tipo;
    uvria_StatComum_2 *s=&este->dados.comum;
    uvria_StatBloco_2 *b=&s->detalhes.curto.blocos[0];
    switch(tipo){
    case 0:
        memset(&este->dados,0,sizeof este->dados);
        break;
    case 1:
        memset(s,0,sizeof *s);
        memset(este->dados.fim,0,sizeof este->dados.fim);
        este->dados.tem_fim=0;
        break;
    case 2:
        memset(s->registros,0,sizeof s->registros);
        s->id_a=s->id_b=-2;
        b->a=b->b=-1;
        b->flags[0]=b->flags[1]=b->flags[2]=0;
        break;
    case 3:
        memset(s->registros,0,sizeof s->registros);
        s->id_a=-2;s->id_b=-1;
        memset(&s->detalhes,0,sizeof s->detalhes);
        s->fim_registros=-1;
        break;
    case 4:
        memset(s->registros,0,sizeof s->registros);
        s->id_a=-2;s->id_b=-1;
        memset(&s->detalhes.curto,0,sizeof s->detalhes.curto);
        break;
    case 5:
        memset(s->registros,0,sizeof s->registros);
        s->id_a=s->id_b=-1;
        b->a=-2;b->b=0;
        break;
    case 7:
        s->registros[0]=0;
        break;
    case 8:
        s->detalhes.curto.ultimo=0;
        memset(s->detalhes.curto.blocos,0,sizeof s->detalhes.curto.blocos);
        memset(s->registros,0,sizeof s->registros);
        break;
    default:break;
    }
    return este;
}
