/* Notificação de término: a interface e a função recebida são somente observadas pelo emulador. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Canal_callback uvria_Canal_callback;
typedef struct { int (*estado)(uvria_Canal_callback *,unsigned); } uvria_VT_canal_callback;
struct uvria_Canal_callback { const uvria_VT_canal_callback *vt; };
typedef struct { int estado;uint8_t desconhecido_4[8];uvria_Canal_callback *canal; } uvria_Ouvinte_callback;
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern volatile uint8_t uvria_CXGSAudio_iniciado;
/* _Z19musicPlayerCallbackPKPK10SLPlayItf_Pvm @003a45ac */
void uvria_musicPlayerCallback(const void *origem,uvria_Ouvinte_callback *ouvinte,uint32_t evento)
{
    (void)origem;(void)evento;
    if(!ouvinte || !uvria_CXGSAudio_iniciado)return;
    if(!uvria_CXGSAudio_iniciado)return;
    if(ouvinte->canal)ouvinte->canal->vt->estado(ouvinte->canal,1);
    ouvinte->estado=3;
}
