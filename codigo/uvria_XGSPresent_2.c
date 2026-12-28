#include "uvria_fts15_tipos.h"
typedef struct {
#if UINTPTR_MAX==UINT32_MAX
    int32_t segundos,nanos;
#else
    int64_t segundos,nanos;
#endif
} uvria_TempoQuadro_2;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(g_viewFramebuffer) extern uint32_t uvria_framebuffer_tela;
UVRIA_JOGO(dado_00890808) extern int32_t uvria_tela_largura;
UVRIA_JOGO(dado_0089080c) extern int32_t uvria_tela_altura;
UVRIA_JOGO(dado_00890840) extern uint64_t uvria_intervalo_quadro;
UVRIA_JOGO(dado_00890848) extern uint64_t uvria_ultimo_quadro;
UVRIA_JOGO(glBindFramebuffer) extern void uvria_glBindFramebuffer(uint32_t,uint32_t);
UVRIA_JOGO(glViewport) extern void uvria_glViewport(int,int,int,int);
UVRIA_JOGO(glCheckFramebufferStatus) extern uint32_t uvria_glCheckFramebufferStatus(uint32_t);
UVRIA_JOGO(clock_gettime) extern int uvria_clock_gettime(int,uvria_TempoQuadro_2 *tempo);
UVRIA_JOGO(usleep) extern int uvria_usleep(uint32_t);
UVRIA_JOGO(_ZN8CXGSTime12UpdateTimersEv) extern void uvria_CXGSTime_UpdateTimers(void);
UVRIA_JOGO(_Z16XGS2D_OnFrameEndv) extern void uvria_XGS2D_OnFrameEnd(void);
static uint64_t micros_do_relogio(void)
{
    uvria_TempoQuadro_2 tempo;
    uvria_clock_gettime(1,&tempo);
    /* Defeito original: descarta os segundos, usa apenas tv_nsec. */
    return (uint64_t)(int64_t)(int32_t)tempo.nanos/1000u;
}
/* _Z15XGSPresentSceneb @0039dce4
 * Prova complementar: intervalo 16000, quadro anterior 1000, relógio
 * 14999000/15000000/15001000 ns; 600 iguais, mutante <= reprova.
*/
void uvria_XGSPresentScene(bool finalizar)
{
    if(finalizar){
        uvria_glBindFramebuffer(0x8d40,uvria_framebuffer_tela);
        uvria_glViewport(0,0,uvria_tela_largura,uvria_tela_altura);
        uvria_glCheckFramebufferStatus(0x8d40);
        if(uvria_intervalo_quadro){
            uint64_t agora=micros_do_relogio();
            uint64_t decorrido=agora-uvria_ultimo_quadro;
            if(decorrido<uvria_intervalo_quadro-2000u){
                uvria_usleep((uint32_t)(uvria_intervalo_quadro-decorrido));
                agora=micros_do_relogio();
            }
            uvria_ultimo_quadro=agora;
        }
        uvria_CXGSTime_UpdateTimers();
        uvria_XGS2D_OnFrameEnd();
    }
    uvria_XGS_eGraphicsState=1;
}
