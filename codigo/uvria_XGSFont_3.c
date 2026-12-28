/* Começo do módulo de fontes: catálogo vazio e pilha de estilos com o padrão no topo. */
#include "uvria_XGSFont.h"
/* O bloco de 0xc030 bytes guarda o estilo atual e os 1024 da pilha. */
typedef struct { uvria_EstiloFonte estilo; uint32_t desconhecido_20[4]; } uvria_EstiloGuardado_3;
typedef struct { uvria_EstiloGuardado_3 atual, guardados[1024]; } uvria_PilhaEstilos_3;
typedef struct { uvria_Fonte_texto *fonte; } uvria_VagaFonte_3;
UVRIA_TAMANHO32(uvria_EstiloGuardado_3, 0x30);
UVRIA_TAMANHO32(uvria_PilhaEstilos_3, 0xc030);
UVRIA_JOGO(dado_0089051c) extern uvria_EstadoFontes uvria_fontes;
UVRIA_JOGO(dado_006cff94) extern int32_t uvria_shaderFonte;
UVRIA_JOGO(_Z16XGSFont_Shutdownv) extern void uvria_XGSFont_Shutdown(void);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern uvria_PilhaEstilos_3 *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo);

/* _Z12XGSFont_Initi @00392594
 * As duas alocações dividem o mesmo tipo de memória na prova. O catálogo no ARM64 é maior e, com até seis fontes, só alcança campos do primeiro estilo, que por isso já nascem zerados.
*/
void uvria_XGSFont_Init(int32_t quantas)
{
    if (uvria_fontes.inicializado == 1) uvria_XGSFont_Shutdown();
    uvria_fontes.total = (uint16_t)quantas;
    uvria_VagaFonte_3 *vagas = (void *)uvria_CXGSMem_Allocate_Internal(0, (uint32_t)(uint16_t)quantas * (uint32_t)sizeof *vagas, 0, 0);
    uvria_fontes.catalogo = &vagas->fonte;
    memset(uvria_fontes.catalogo, 0, uvria_fontes.total * sizeof *vagas);
    uvria_PilhaEstilos_3 *pilha = uvria_CXGSMem_Allocate_Internal(0, sizeof *pilha, 0, 0);
    uvria_fontes.atual = &pilha->atual.estilo;
    memset(pilha, 0, sizeof *pilha);
    pilha->atual.estilo.cor = UINT32_MAX;
    uvria_fontes.inicializado = 1;
    uvria_EstiloFonte *e = uvria_fontes.atual;
    e->fonte = uvria_fontes.catalogo[0];
    e->alinhamento = 0;
    e->cor = UINT32_MAX;
    e->escala_x = e->escala_y = e->escala_z = 1.0f;
    e->shader = uvria_shaderFonte;
}
