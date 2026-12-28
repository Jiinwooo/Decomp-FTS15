/* Acesso ao estado da carreira: avisos. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

/* _ZN7CSeason14GetMonthlyInfoEv @0033bc4c */
uvria_CSeasonMonthlyInfo * uvria_CSeason_GetMonthlyInfo(void)
{
    return &uvria_temporada->resumo_mensal;
}

/* _ZN7CSeason13GetCurMessageEv @0033bcf4 */
int32_t uvria_CSeason_GetCurMessage(void)
{
    return uvria_temporada->mensagem_atual;
}

/* _ZN7CSeason30GetAwardedEndOfSeasonCreditsXPEv @0033bd64 */
int32_t uvria_CSeason_GetAwardedEndOfSeasonCreditsXP(void)
{
    return uvria_temporada->entregou_premio;
}

/* _ZN7CSeason30SetAwardedEndOfSeasonCreditsXPEb @0033bd88 */
void uvria_CSeason_SetAwardedEndOfSeasonCreditsXP(bool valor)
{
    uvria_temporada->entregou_premio = valor;
}

/* _ZN7CSeason24GetShownSeasonObjectivesEv @0033c0d4 */
int32_t uvria_CSeason_GetShownSeasonObjectives(void)
{
    return uvria_temporada->mostrou_objetivos;
}

/* _ZN7CSeason24SetShownSeasonObjectivesEb @0033c0f8 */
void uvria_CSeason_SetShownSeasonObjectives(bool valor)
{
    uvria_temporada->mostrou_objetivos = valor;
}

/* _ZN7CSeason19GetShownFirstEmailsEv @0033c11c */
int32_t uvria_CSeason_GetShownFirstEmails(void)
{
    return uvria_temporada->mostrou_emails;
}

/* _ZN7CSeason19SetShownFirstEmailsEb @0033c140 */
void uvria_CSeason_SetShownFirstEmails(bool valor)
{
    uvria_temporada->mostrou_emails = valor;
}


/* _ZN7CSeason10IncMessageEv @0033bcc0 */
void uvria_CSeason_IncMessage(void)
{
    uvria_temporada->mensagem_atual = uvria_temporada->mensagem_atual > 2 ? 0 : uvria_temporada->mensagem_atual + 1;
}
