/* Decodificação de Ogg Vorbis para o fluxo de som, em trabalho separado. */
#include "uvria_fts15_tipos.h"

/* OggVorbis_File da libvorbisfile: só a biblioteca mexe nele. O tamanho segue a largura do ponteiro. */
typedef struct {
#if UINTPTR_MAX == UINT32_MAX
    _Alignas(8) uint32_t opaco[180];
#else
    uint64_t opaco[118];
#endif
} uvria_OggVorbis_File_3;
UVRIA_TAMANHO32(uvria_OggVorbis_File_3, 0x2d0);
typedef uint32_t (*uvria_OggLe_3)(void *destino, uint32_t tamanho, uint32_t quantos, void *fonte);
typedef struct {
    uvria_OggLe_3 ler;
    int32_t (*posicionar)(void *fonte, int64_t onde, int32_t origem);
    int32_t (*fechar)(void *fonte);
    intptr_t (*posicao)(void *fonte);
} uvria_OvCallbacks_3;
typedef struct { uint8_t desconhecido_0[0xc]; uint8_t canais; uint8_t desconhecido_d[15]; uint32_t bytes_quadro; } uvria_PatchSom_3;
typedef struct { void *desconhecido_0; uvria_PatchSom_3 *patch; } uvria_FluxoOgg_3;
typedef struct {
    bool primeiro;
    char *destino;
    int32_t bytes;
    uvria_FluxoOgg_3 *fluxo;
    uvria_OggVorbis_File_3 ogg;
    int32_t secao;
    uint8_t folga_do_fim[4];
} uvria_TrabalhoOgg_3;
UVRIA_LAYOUT32(uvria_PatchSom_3, bytes_quadro, 0x1c);
UVRIA_LAYOUT32(uvria_TrabalhoOgg_3, ogg, 0x10);
UVRIA_LAYOUT32(uvria_TrabalhoOgg_3, secao, 0x2e0);
typedef struct uvria_JobHTTP uvria_JobHTTP;

UVRIA_JOGO(_ZN9CXGSAudio17OggVorbisReadFuncEPvjjS0_) extern uint32_t uvria_CXGSAudio_OggVorbisReadFunc(void *destino, uint32_t tamanho, uint32_t quantos, void *fonte);
UVRIA_JOGO(ov_open_callbacks) extern int32_t uvria_ov_open_callbacks(void *fonte, uvria_OggVorbis_File_3 *ogg, const char *inicio, intptr_t bytes, uvria_OvCallbacks_3 funcoes);
UVRIA_JOGO(ov_read) extern intptr_t uvria_ov_read(uvria_OggVorbis_File_3 *ogg, char *destino, int32_t bytes, int32_t inverte, int32_t palavra, int32_t com_sinal, int32_t *secao);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler22AsyncLoadCallbackFirstEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv) extern void uvria_CXGSAudio_StreamHandler_AsyncLoadCallbackFirst(void *evento, const void *dados, void *fluxo);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv) extern void uvria_CXGSAudio_StreamHandler_AsyncLoadCallback(void *evento, const void *dados, void *fluxo);
UVRIA_JOGO(_ZN7CXGSJobD2Ev) extern uvria_JobHTTP *uvria_CXGSJob_destroi(uvria_JobHTTP *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN9CXGSAudio18DecodeOggVorbisJobEP7CXGSJobPv @003a1a00
 * Os avisos de conclusão só usam o fluxo; a original deixa lixo nos dois primeiros argumentos.
*/
void uvria_CXGSAudio_DecodeOggVorbisJob(uvria_JobHTTP *trabalho, uvria_TrabalhoOgg_3 *dados)
{
    if (dados->primeiro) {
        uvria_OvCallbacks_3 funcoes = { uvria_CXGSAudio_OggVorbisReadFunc, NULL, NULL, NULL };
        uvria_ov_open_callbacks(dados, &dados->ogg, NULL, 0, funcoes);
        dados->secao = 0;
    }
    char *destino = dados->destino;
    int32_t faltam = dados->bytes;
    const uvria_PatchSom_3 *patch = dados->fluxo->patch;
    int32_t palavra = (int32_t)(patch->bytes_quadro / patch->canais);
    do {
        int32_t lidos = (int32_t)uvria_ov_read(&dados->ogg, destino, faltam, 0, palavra, palavra == 2, &dados->secao);
        if (lidos < 1) {
            if (lidos != 0) memset(dados->destino, 0, (uint32_t)dados->bytes);
            break;
        }
        faltam -= lidos;
        destino += lidos;
    } while (faltam != 0);
    if (dados->primeiro) uvria_CXGSAudio_StreamHandler_AsyncLoadCallbackFirst(NULL, NULL, dados->fluxo);
    else uvria_CXGSAudio_StreamHandler_AsyncLoadCallback(NULL, NULL, dados->fluxo);
    if (trabalho) {
        uvria_CXGSJob_destroi(trabalho);
        uvria_apaga(trabalho);
    }
}
