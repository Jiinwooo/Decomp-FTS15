/* Temporada: emails. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

UVRIA_JOGO(_ZN11CCompEmails13GetEmailCountEv) extern int32_t uvria_CCompEmails_GetEmailCount(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN11CCompEmails19GetFirstNewEmailSelEv) extern int32_t uvria_CCompEmails_GetFirstNewEmailSel(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN11CCompEmails12GetEmailInfoEi) extern void * uvria_CCompEmails_GetEmailInfo(uvria_CCompEmails *este, int32_t indice);
UVRIA_JOGO(_ZN11CCompEmails13GetEmailIndexEi) extern int32_t uvria_CCompEmails_GetEmailIndex(uvria_CCompEmails *este, int32_t indice);
UVRIA_JOGO(_ZN11CCompEmails17PlayerOfferExistsEi) extern bool uvria_CCompEmails_PlayerOfferExists(uvria_CCompEmails *este, int32_t jogador);

/* _ZN7CSeason19GetFirstNewEmailSelEv @003342ec */
int32_t uvria_CSeason_GetFirstNewEmailSel(void)
{
    return uvria_CCompEmails_GetFirstNewEmailSel(uvria_temporada->emails);
}

/* _ZN7CSeason13GetEmailCountEv @00334314 */
int32_t uvria_CSeason_GetEmailCount(void)
{
    return uvria_CCompEmails_GetEmailCount(uvria_temporada->emails);
}

/* _ZN7CSeason12GetEmailInfoEi @00334280 */
void * uvria_CSeason_GetEmailInfo(int32_t indice)
{
    return uvria_CCompEmails_GetEmailInfo(uvria_temporada->emails, indice);
}

/* _ZN7CSeason13GetEmailIndexEi @0033433c */
int32_t uvria_CSeason_GetEmailIndex(int32_t indice)
{
    return uvria_CCompEmails_GetEmailIndex(uvria_temporada->emails, indice);
}

/* _ZN7CSeason17PlayerOfferExistsEi @00334398 */
bool uvria_CSeason_PlayerOfferExists(int32_t jogador)
{
    return uvria_CCompEmails_PlayerOfferExists(uvria_temporada->emails, jogador);
}
