#ifndef UVRIA_PONTE_IOS
#define UVRIA_PONTE_IOS
#include <stdint.h>
#if defined(__APPLE__) && __has_include("identidade.h")
#include "identidade.h"
#endif
#if defined(__APPLE__) && UVRIA_NORMAL
extern int uvria_largura;
#define LARGURA uvria_largura
enum { ALTURA=720 };
#else
enum { LARGURA=1280, ALTURA=720 };
#endif
int uvria_abrir(const char *recursos, const char *gravar, unsigned tela, int teste);
void uvria_quadro(void);
void uvria_toque(float x, float y, int acao);
void uvria_ativo(int ligado);
void uvria_voltar(void);
void uvria_fechar(void);
void uvria_log(const char *msg, ...) __attribute__((format(printf,1,2)));
void uvria_destino(unsigned framebuffer);
void uvria_video_inicio(void);
void uvria_video_fim(void);
#endif
