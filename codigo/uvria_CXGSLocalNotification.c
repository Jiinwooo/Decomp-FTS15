/* Reinicia o serviço Android antes de marcar as notificações como disponíveis. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN21CXGSLocalNotification15ms_bInitialisedE) extern uint8_t uvria_notificacoes_iniciadas;
UVRIA_JOGO(_ZN28CXGSAndroidLocalNotification5ResetEv) extern void uvria_CXGSAndroidLocalNotification_Reset(void);
/* _ZN21CXGSLocalNotification10InitialiseEv @003b25d4 */
void uvria_CXGSLocalNotification_Initialise(void)
{
    uvria_CXGSAndroidLocalNotification_Reset();
    uvria_notificacoes_iniciadas=1;
}
