/* Interpretação do formato do patch e conversão de blocos ADPCM. */
#include "uvria_CXGSAudio_Patch.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
typedef struct { uint8_t bytes[36 + UVRIA_PONTEIROS(9)]; } uvria_Mutex_patch;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uvria_Mutex_patch uvria_CXGSAudio_mutex;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Mutex_patch *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Mutex_patch *mutex);

void uvria_CXGSAudio_Patch_ExtractMetadata(uvria_CXGSAudio_Patch *);
void uvria_CXGSAudio_Patch_DecodificaBloco(const uvria_PreditoresPatch *, const uint8_t *,
                                            int16_t *, int32_t);

/* _ZN15CXGSAudio_Patch18PlatformInitBufferEv @003a3000 : defeito da original: o decodificador recebe o deslocamento do bloco a partir de zero, não um endereço dentro do buffer.
 * 0x3a311c–0x3a3178: o primeiro bloco exige ler o endereço zero. Não existe execução válida do laço na original sem mapear a página nula.
*/
void uvria_CXGSAudio_Patch_PlatformInitBuffer(uvria_CXGSAudio_Patch *este)
{
    uvria_CXGSAudio_Patch_ExtractMetadata(este);
    uvria_XGSMutex_Lock(&uvria_CXGSAudio_mutex);
    if (este->meta.tipo == 4) {
        uvria_PreditoresPatch cfg;
        cfg.canais = este->meta.canais;
        cfg.bytes_bloco = este->meta.bytes_bloco;
        cfg.amostras_bloco = este->amostras_bloco;
        cfg.n_coeficientes = este->n_coeficientes;
        for (uint32_t i = 0; i < cfg.n_coeficientes; ++i) cfg.coef[i] = este->coef[i];
        uint32_t bytes = este->meta.bytes;
        uint32_t total = (bytes / cfg.bytes_bloco) * cfg.amostras_bloco + (bytes % cfg.bytes_bloco) * 2u - 8u;
        int16_t *saida = uvria_novo_vetor(total > UINT32_MAX / 2u ? UINT32_MAX : total * 2u, 0, 0);
        int32_t cauda = (int32_t)total < 2000 ? (int32_t)total : 2000;
        memset(&saida[total - (uint32_t)cauda], 0, (uint32_t)cauda * 2u);
        int32_t restam = (int32_t)(total - cfg.amostras_bloco);
        int32_t n = (int32_t)cfg.amostras_bloco;
        uint32_t desloc = 0, escrito = 0;
        while (restam > 0) {
            uvria_CXGSAudio_Patch_DecodificaBloco(&cfg, (const uint8_t *)(uintptr_t)desloc, &saida[escrito], n);
            escrito += cfg.amostras_bloco;
            desloc += cfg.bytes_bloco;
            restam -= n;
            n = restam / (int32_t)cfg.amostras_bloco != 0 ? (int32_t)cfg.amostras_bloco : restam % (int32_t)cfg.amostras_bloco;
        }
        if (este->meta.tipo == 4) {
            uvria_CXGSMem_Free_Internal(este->buffer, 0);
            este->buffer = (uvria_BufferPatch *)saida;
            este->meta.amostras = saida;
            este->meta.bytes = total * 2u;
        }
    }
    uvria_XGSMutex_Unlock(&uvria_CXGSAudio_mutex);
}

static uint32_t formato_pcm(const uvria_CAudioFormat_patch *fmt)
{
    if (fmt->canais < 1 || fmt->canais > 2 ||
        fmt->alinhamento != (fmt->bits >> 3) * fmt->canais ||
        fmt->bytes_segundo != fmt->frequencia * fmt->alinhamento)
        return 0;
    return fmt->bits == 16 ? 1u : fmt->bits == 8 ? 2u : 0u;
}

static void prepara_pcm(uvria_CXGSAudio_Patch *este, const uvria_CAudioFormat_patch *fmt, uint32_t tipo)
{
    este->meta.tipo = tipo;
    este->meta.canais = (uint8_t)fmt->canais;
    este->meta.frequencia = fmt->frequencia;
    este->meta.bytes_bloco = 0;
    este->meta.bytes = este->info->tamanho - sizeof *fmt;
    este->meta.amostras = &este->buffer->inicio;
}
static void prepara_adpcm(uvria_CXGSAudio_Patch *este, const uvria_CAudioFormat_patch *fmt)
{
    este->meta.tipo = 4;
    este->meta.canais = (uint8_t)fmt->canais;
    este->meta.frequencia = fmt->frequencia;
    este->meta.bytes_bloco = fmt->alinhamento;
    este->meta.bytes = este->info->tamanho - 22u;
}

/* _ZN15CXGSAudio_Patch14CreateMetadataEP12CAudioFormatP8CXGSFile @003a2b10
*/
void uvria_CXGSAudio_Patch_CreateMetadata(uvria_CXGSAudio_Patch *este, uvria_CAudioFormat_patch *fmt, uvria_Arquivo_patch *arquivo)
{
    memset(&este->meta, 0, sizeof este->meta);
    switch (fmt->codec) {
    case 0xfff0:
        este->meta.tipo = 10;
        este->meta.canais = (uint8_t)fmt->canais;
        este->meta.frequencia = fmt->frequencia;
        este->arquivo->vt->Read(este->arquivo, &este->meta.bytes, 4);
        este->meta.bytes_bloco = fmt->alinhamento;
        este->posicao = arquivo->vt->Tell(arquivo);
        este->bytes_restantes = este->info->tamanho - 20u;
        este->desconhecido_54 = 0;
        return;
    case 1: {
        uint32_t tipo = formato_pcm(fmt);
        if (!tipo) break;
        prepara_pcm(este, fmt, tipo);
        este->posicao = arquivo->vt->Tell(arquivo);
        return;
    }
    case 2:
        prepara_adpcm(este, fmt);
        este->arquivo->vt->Read(este->arquivo, &este->bytes_extra, 2);
        este->arquivo->vt->Read(este->arquivo, &este->amostras_bloco, 4);
        este->arquivo->vt->Read(este->arquivo, este->coef, (int64_t)este->n_coeficientes * 4);
        este->posicao = arquivo->vt->Tell(arquivo);
        return;
    }
    este->meta.tipo = 0;
    uvria_apaga(fmt);
}

/* _ZN15CXGSAudio_Patch15ExtractMetadataEv @003a31dc
*/
void uvria_CXGSAudio_Patch_ExtractMetadata(uvria_CXGSAudio_Patch *este)
{
    memset(&este->meta, 0, sizeof este->meta);
    if (!este->buffer) return;
    uvria_CAudioFormat_patch *fmt = uvria_novo(sizeof *fmt, 0, 0);
    *fmt = este->buffer->formato;
    if (fmt->codec == 1) {
        uint32_t tipo = formato_pcm(fmt);
        if (tipo) prepara_pcm(este, fmt, tipo);
    } else if (fmt->codec == 2) {
        prepara_adpcm(este, fmt);
        este->meta.amostras = &este->buffer->inicio;
        este->bytes_extra = este->buffer->inicio;
        este->amostras_bloco = este->buffer->amostras_bloco;
        este->n_coeficientes = este->buffer->n_coeficientes;
    }
    uvria_apaga(fmt);
}

static int16_t le_s16(const uint8_t *b) { return (int16_t)((uint16_t)b[0] | ((uint16_t)b[1] << 8)); }

static int16_t reconstroi_amostra(const uvria_ParCoefPatch *p, unsigned nibble, uint16_t *passo, int16_t atual, int16_t anterior)
{
    static const int32_t fatores[16] = {230,230,230,230,307,409,512,614,768,614,512,409,307,230,230,230};
    int32_t proj = (int32_t)((uint32_t)((int32_t)p->primeiro * atual) + (uint32_t)((int32_t)p->segundo * anterior));
    int32_t delta = (int32_t)nibble - ((nibble & 8u) ? 16 : 0);
    int32_t amostra = proj / 256 + (int32_t)*passo * delta;
    int32_t ganho = fatores[nibble] * *passo;
    *passo = ganho < 4096 ? 16 : (uint16_t)(ganho / 256);
    return amostra < -32768 ? -32768 : amostra > 32767 ? 32767 : (int16_t)amostra;
}

/* FUN_003b3358 @003a3358 : a rotina grava o par inicial mesmo quando o pedido tem menos de duas amostras.
*/
void uvria_CXGSAudio_Patch_DecodificaBloco(const uvria_PreditoresPatch *cfg, const uint8_t *bytes, int16_t *saida, int32_t quantidade)
{
    const uvria_ParCoefPatch *p = &cfg->coef[bytes[0]];
    uint16_t passo = (uint16_t)le_s16(&bytes[1]);
    int16_t atual = le_s16(&bytes[3]), anterior = le_s16(&bytes[5]);
    saida[0] = anterior;
    saida[1] = atual;
    for (int32_t i = 2; i < quantidade; i += 2) {
        unsigned compactado = bytes[7 + (i - 2) / 2];
        anterior = reconstroi_amostra(p, compactado >> 4, &passo, atual, anterior);
        atual = reconstroi_amostra(p, compactado & 15u, &passo, anterior, atual);
        saida[i] = anterior;
        saida[i + 1] = atual;
    }
}
