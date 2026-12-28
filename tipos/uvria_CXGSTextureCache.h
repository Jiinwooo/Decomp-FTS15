/* Entrada de imagem do cache (opções de carregamento embutidas). */
#ifndef UVRIA_CXGSTEXTURECACHE_H
#define UVRIA_CXGSTEXTURECACHE_H
#include "uvria_CXGSTextureManager.h"
typedef struct uvria_ArquivoCache uvria_ArquivoCache;
/* inicio: quando ficou pronta, em ms. marcas: 1 = espera carregar; o bit mais alto = ainda carregando, com o arquivo aberto. */
typedef struct { uvria_CXGSTexture *textura; unsigned id,bytes,inicio,quadro,marcas; uvria_ArquivoCache *arquivo; uvria_OpcoesTextura opcoes; } uvria_ImagemCache;
typedef void (*uvria_PrepararCache)(uvria_CXGSTexture **);
UVRIA_TAMANHO32(uvria_ImagemCache,0x3c);
#endif
