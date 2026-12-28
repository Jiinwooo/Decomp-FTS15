/* Datas: texto "dia/mês/ano" e instante em segundos. */
#include "uvria_fts15_tipos.h"
#pragma pack(push, 8)                                           /* é do sistema, com o alinhamento dele */
typedef struct {
    int32_t segundo, minuto, hora, dia, mes, ano, da_semana, do_ano, verao;
    intptr_t fuso;
    const char *nome;
} uvria_Calendario;
#pragma pack(pop)
UVRIA_LAYOUT32(uvria_Calendario, fuso, 0x24);
UVRIA_JOGO(gmtime) extern uvria_Calendario *uvria_gmtime(const intptr_t *instante);
UVRIA_JOGO(mktime) extern intptr_t uvria_mktime(uvria_Calendario *calendario);

/* _ZN17CXGSDateTimeUtils14DecodeDateTimeEPKcPiS2_S2_ @003b7218 : sem as duas barras a original cai
*/
void uvria_CXGSDateTimeUtils_DecodeDateTime_texto(const char *data, int32_t *ano, int32_t *mes, int32_t *dia)
{
    const char *barra = strchr(data, '/');
    if (dia) *dia = atoi(data);
    if (!barra) return;
    if (mes) *mes = atoi(barra + 1) - 1;
    barra = strchr(barra + 1, '/');
    if (!barra || !ano) return;
    *ano = atoi(barra + 1);
    if (*ano < 100) *ano += 2000;
}

/* _ZN17CXGSDateTimeUtils14DecodeDateTimeElPiS0_S0_S0_S0_S0_ @003b7304
*/
void uvria_CXGSDateTimeUtils_DecodeDateTime(intptr_t instante, int32_t *ano, int32_t *mes, int32_t *dia, int32_t *da_semana, int32_t *hora, int32_t *minuto)
{
    const uvria_Calendario *c = uvria_gmtime(&instante);
    if (minuto) *minuto = c->minuto;
    if (hora) *hora = c->hora;
    if (dia) *dia = c->dia;
    if (da_semana) *da_semana = c->da_semana;
    if (mes) *mes = c->mes;
    if (ano) *ano = c->ano + 1900;
}

/* _ZN17CXGSDateTimeUtils14EncodeDateTimeEiii @003b7388
*/
int32_t uvria_CXGSDateTimeUtils_EncodeDateTime(int32_t ano, int32_t mes, int32_t dia)
{
    uvria_Calendario c;
    memset(&c, 0, sizeof c);
    c.ano = ano - 1900;
    c.mes = mes;
    c.dia = dia;
    const int32_t local = (int32_t)uvria_mktime(&c);
    return (int32_t)c.fuso + local;
}
