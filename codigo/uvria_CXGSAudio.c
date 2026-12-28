#include "uvria_CXGSAudio_SoundPlayer.h"
UVRIA_JOGO(_ZN9CXGSAudio12ms_pJobQueueE) extern void *uvria_CXGSAudio_ms_pJobQueue;
UVRIA_JOGO(dado_00891af0) extern uvria_CXGSAudio_SoundPlayer uvria_canais_som[8];
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern void *uvria_CXGSJobQueue_destroi(void *);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CXGSAudio_SoundPlayer *);
UVRIA_JOGO(_ZN9CXGSAudio16PlatformShutdownEv) extern void uvria_CXGSAudio_PlatformShutdown(void);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN9CXGSAudio8ShutdownEv @003a0ccc */
void uvria_CXGSAudio_Shutdown(void)
{
    if(uvria_CXGSAudio_ms_pJobQueue) uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CXGSAudio_ms_pJobQueue));
    uvria_CXGSAudio_ms_pJobQueue=NULL;
    for(unsigned i=0;i<8;i++) uvria_CXGSAudio_SoundPlayer_ReleasePlayer(&uvria_canais_som[i]);
    uvria_CXGSAudio_PlatformShutdown();
}


