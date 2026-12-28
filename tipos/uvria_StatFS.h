/* Dados de arquivo da libc usados na leitura do Android: stat, errno e o começo do FILE. */
#ifndef UVRIA_STATFS_H
#define UVRIA_STATFS_H
#include "uvria_fts15_tipos.h"
#if UINTPTR_MAX == UINT32_MAX
typedef uint32_t uvria_TempoStatFS_2;
#else
typedef uint64_t uvria_TempoStatFS_2;
#endif
/* Layout da ABI stat64 ARM32 e stat ARM64. Ino antigo/padding em 32
 * ocupam juntos um slot de 8 bytes, tal como ino nativo em 64. */
typedef struct {
    uint64_t dispositivo,ino,modo_links,uid_gid,rdev,padding;
    int64_t tamanho;
    uint64_t bloco_padding,blocos;
    uvria_TempoStatFS_2 acesso,acesso_nsec,modificacao,modificacao_nsec,criacao,criacao_nsec;
    uint64_t ino_ou_reserva;
} uvria_StatFS_2;
UVRIA_LAYOUT32(uvria_StatFS_2,tamanho,0x30);
UVRIA_LAYOUT32(uvria_StatFS_2,modificacao,0x50);
UVRIA_TAMANHO32(uvria_StatFS_2,0x68);
#if UINTPTR_MAX == UINT64_MAX
UVRIA_LAYOUT_FIXO(uvria_StatFS_2,modificacao,0x58);
UVRIA_TAMANHO_FIXO(uvria_StatFS_2,0x80);
#endif
typedef struct {int32_t valor;} uvria_ErrnoFS_2;
/* O FILE da bionic: em 64 bits flags e descritor são int, e a parte baixa basta. */
typedef struct {
    uint8_t *cursor;
    int32_t leitura,escrita;
    _Alignas(UINTPTR_MAX==UINT32_MAX?2:4) int16_t flags;
    _Alignas(UINTPTR_MAX==UINT32_MAX?2:4) int16_t descritor;
} uvria_ArquivoMapaC_2;
UVRIA_LAYOUT32(uvria_ArquivoMapaC_2,descritor,0xe);
#endif
