/* Interface do tocador e canais de saída. */
#ifndef UVRIA_CXGSAUDIO_SOUNDPLAYER_H
#define UVRIA_CXGSAUDIO_SOUNDPLAYER_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_ControleSom uvria_ControleSom;
typedef struct { int (*definir)(uvria_ControleSom *,int); int (*consultar)(uvria_ControleSom *,unsigned *); } uvria_ControleSom_vt;
struct uvria_ControleSom { const uvria_ControleSom_vt *vt; };
typedef struct uvria_EnvioSom uvria_EnvioSom;
typedef struct { int (*enfileirar)(uvria_EnvioSom *,const void *,unsigned); int (*limpar)(uvria_EnvioSom *); int (*consultar)(uvria_EnvioSom *,unsigned *); } uvria_EnvioSom_vt;
struct uvria_EnvioSom { const uvria_EnvioSom_vt *vt; };
typedef struct { uint8_t ligado,desconhecido_01[3]; void *dono; uint8_t desconhecido_08[4 + UVRIA_PONTEIROS(1)];
    uvria_ControleSom *reproducao; uvria_EnvioSom *fila; uvria_ControleSom *volume; } uvria_CanalSom;
typedef struct { uint8_t desconhecido_00[20 + UVRIA_PONTEIROS(2)]; const void *amostras; unsigned bytes; } uvria_BufferSom;
typedef struct { uint8_t desconhecido_00[4]; float volume; uint8_t desconhecido_08[8]; uvria_BufferSom *buffer;
    uint8_t desconhecido_14[4 + UVRIA_PONTEIROS(1)]; uvria_CanalSom *canal; uint8_t desconhecido_1c[4 + UVRIA_PONTEIROS(1)]; int estado; } uvria_CXGSAudio_SoundPlayer;
UVRIA_LAYOUT32(uvria_CXGSAudio_SoundPlayer,estado,0x20);
UVRIA_LAYOUT32(uvria_CanalSom,volume,0x14);
#endif

