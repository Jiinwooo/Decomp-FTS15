/* Consulta o progresso existente dos dados de expansão. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(dado_006cd88c) extern uint8_t uvria_requer_expansao;
UVRIA_JOGO(dado_006cd890) extern int uvria_progresso_expansao;
/* _Z31ProjectApp_GetExpansionRequiredv @00372504 */
uint8_t uvria_ProjectApp_GetExpansionRequired(void)
{
    return uvria_requer_expansao;
}
/* _Z42ProjectApp_GetExpansionDownloadingProgressv @00372520 */
int uvria_ProjectApp_GetExpansionDownloadingProgress(void)
{
    return uvria_progresso_expansao;
}
