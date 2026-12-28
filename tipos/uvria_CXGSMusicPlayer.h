/* Objetos OpenSL usados pelo controle de transporte; sem dados sonoros. */
#ifndef UVRIA_CXGSMUSICPLAYER_H
#define UVRIA_CXGSMUSICPLAYER_H
#include "uvria_CXGSAudio_SoundPlayer.h"
typedef struct uvria_ObjetoSL uvria_ObjetoSL;
typedef struct {
    uint32_t (*realizar)(uvria_ObjetoSL *,uint32_t assincrono); void *retomar,*estado;
    uint32_t (*interface)(uvria_ObjetoSL *,const void *qual,void *saida); void *registrar,*abortar; void (*destruir)(uvria_ObjetoSL *); } uvria_ObjetoSL_vt;
struct uvria_ObjetoSL { const uvria_ObjetoSL_vt *vt; };
typedef struct { int estado; uint8_t desconhecido_04[4]; uvria_ObjetoSL *nativo; uvria_ControleSom *transporte;
    uint8_t desconhecido_10[8 + UVRIA_PONTEIROS(2)]; uvria_ControleSom *volume; } uvria_CXGSMusicPlayer;
UVRIA_LAYOUT32(uvria_CXGSMusicPlayer,nativo,8);
#endif
