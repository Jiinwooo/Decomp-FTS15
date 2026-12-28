/* O que a original tem e a nossa versão desliga, mas que precisa responder algo diferente de zero, ou é do sistema. */
#include <stdint.h>
#include <stddef.h>
extern int __android_log_print(int nivel, const char *quem, const char *formato, ...);
extern void *uvria_CXGSMem_Allocate_Internal(int32_t monte, uint32_t bytes, uint32_t alinhamento, int32_t modo);
extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);

void *uvria_novo(uint32_t bytes, int32_t monte, int32_t marca) { return uvria_CXGSMem_Allocate_Internal(monte, bytes, 0, 0); }
void *uvria_novo_vetor(uint32_t bytes, int32_t monte, int32_t marca) { return uvria_CXGSMem_Allocate_Internal(monte, bytes, 0, 0); }
void uvria_apaga(void *memoria) { uvria_CXGSMem_Free_Internal(memoria, 0); }
void uvria_apaga_vetor(void *memoria) { uvria_CXGSMem_Free_Internal(memoria, 0); }
void uvria_virtual_pura(void) { __android_log_print(6, "UVRIA", "função virtual sem corpo"); __builtin_trap(); }

int32_t uvria_divisao_inteira(int32_t a, int32_t b) { return b ? a / b : 0; }
int32_t uvria_resto_inteiro(int32_t a, int32_t b) { return b ? a % b : 0; }

/* sem rede: a libcurl responde que não conseguiu conectar */
static const uint8_t versao_curl[256];
const void *uvria_curl_version_info(int32_t v) { return versao_curl; }
const char *uvria_curl_version(void) { return "libcurl/7.30.0"; }
void *uvria_curl_easy_init(void) { return NULL; }
int32_t uvria_curl_easy_perform(void *c) { return 7; }

/* valores que se preparam no primeiro uso; na original a guarda é uma palavra de 32 bits, e só o fio do jogo passa aqui */
int32_t __cxa_guard_acquire(uint32_t *guarda) { return !(*guarda & 1); }
void __cxa_guard_release(uint32_t *guarda) { *guarda = 1; }

/* memória pedida pelas bibliotecas abertas em C++ */
#if __SIZEOF_POINTER__ == 8
void *_Znwm(size_t n) { return uvria_CXGSMem_Allocate_Internal(0, (uint32_t)n, 0, 0); }
void *_Znam(size_t n) { return uvria_CXGSMem_Allocate_Internal(0, (uint32_t)n, 0, 0); }
#else
void *_Znwj(size_t n) { return uvria_CXGSMem_Allocate_Internal(0, n, 0, 0); }
void *_Znaj(size_t n) { return uvria_CXGSMem_Allocate_Internal(0, n, 0, 0); }
#endif
void _ZdlPv(void *p) { uvria_CXGSMem_Free_Internal(p, 0); }
void _ZdaPv(void *p) { uvria_CXGSMem_Free_Internal(p, 0); }

/* na original a strlcpy veio junto da biblioteca; a do Android faz o mesmo */
extern size_t strlcpy(char *destino, const char *origem, size_t cabe);
uint32_t uvria_strlcpy(char *destino, const char *origem, uint32_t cabe) { return (uint32_t)strlcpy(destino, origem, cabe); }

/* todo aparelho que roda a nossa versão tem NEON: ARMv7 responde 1 (com NEON no bit 2) e ARM64 responde 4 */
int32_t uvria_android_getCpuFamily(void) { return sizeof(void *) == 8 ? 4 : 1; }
uint64_t uvria_android_getCpuFeatures(void) { return 7; }

/* compras ficam para depois: a loja do Google responde na hora que não deu (1), senão a janela "Conectando" esperaria para sempre */
typedef void (*uvria_Resposta_da_loja)(int32_t resultado, int32_t produto);
void uvria_GPIAP_Start(uvria_Resposta_da_loja responde) { if (responde) responde(1, 0); }
void uvria_GPIAP_BuyProduct(int32_t produto, uvria_Resposta_da_loja responde) { if (responde) responde(1, produto); }
