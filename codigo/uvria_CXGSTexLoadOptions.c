/* Valores iniciais das opções de carregamento de textura; o padding é preservado. */
#include "uvria_fts15_tipos.h"
typedef struct {
    int32_t formato, filtro; uintptr_t opcao_de_carga; int32_t niveis_descartados;
    uint8_t habilitada,reservar,opcao8,opcao4,marcas,opcao2;
    uint8_t desconhecido_16[2]; int32_t minimo,maximo;
} uvria_CXGSTexLoadOptions;
UVRIA_LAYOUT32(uvria_CXGSTexLoadOptions,niveis_descartados,12);
UVRIA_LAYOUT32(uvria_CXGSTexLoadOptions,minimo,24);
UVRIA_TAMANHO32(uvria_CXGSTexLoadOptions,32);
/* _ZN18CXGSTexLoadOptionsC1Ev @003a4ac8 */
uvria_CXGSTexLoadOptions *uvria_CXGSTexLoadOptions_cria(uvria_CXGSTexLoadOptions *este)
{
    este->formato=0;este->filtro=2;este->opcao_de_carga=0;este->niveis_descartados=0;
    este->habilitada=1;este->reservar=0;este->opcao8=0;este->opcao4=0;este->marcas=0;este->opcao2=0;
    este->minimo=4;este->maximo=1;
    return este;
}
