/* Arquivo com dois buffers: ler, gravar, mudar de posição e fechar.
 * Os modos do arquivo de origem: 1 só leitura, 2 só escrita, bit 4 escreve sempre no fim. */
#include "uvria_CXGSFile_Buffered.h"
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t periodo);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN17CXGSFile_Buffered10FillBufferEix) extern bool uvria_CXGSFile_Buffered_FillBuffer(uvria_CXGSFile_Buffered *, int, int64_t);

static inline int64_t mais(int64_t a, int64_t b) { return (int64_t)((uint64_t)a + (uint64_t)b); }
static inline int64_t menos(int64_t a, int64_t b) { return (int64_t)((uint64_t)a - (uint64_t)b); }
static inline bool *sujo(uvria_CXGSFile_Buffered *este, int i) { return (bool *)&este->ocupado[2 + i]; }
static inline bool dentro(const uvria_CXGSFile_Buffered *este, int i, int64_t posicao)
{
    return posicao >= este->inicio[i] && posicao < mais(este->inicio[i], este->capacidade);
}
static inline int64_t recusa(uvria_CXGSFile_Buffered *este)
{
    este->base.vt->fechar(&este->base);
    return -1;
}

static inline void grava_sobra(uvria_CXGSFile_Buffered *este, int i)
{
    if (!*sujo(este, i) || este->origem->vt->buscar(este->origem, este->inicio[i], 0) != este->inicio[i]) return;
    int64_t resto = menos(este->tamanho, este->inicio[i]);
    int64_t escrito = este->origem->vt->Write(este->origem, este->bloco[i], resto < este->capacidade ? resto : este->capacidade);
    resto = menos(este->tamanho, este->inicio[i]);
    if (escrito == (resto < este->capacidade ? resto : este->capacidade)) *sujo(este, i) = false;
}

/* _ZN17CXGSFile_Buffered5CloseEv @003af864
*/
bool uvria_CXGSFile_Buffered_Close(uvria_CXGSFile_Buffered *este)
{
    if (!este->origem) return (!*sujo(este, 0) && !*sujo(este, 1)) || este->erro == 0;
    while (este->ocupado[0] || este->ocupado[1]) uvria_XGSThread_Sleep(10);
    grava_sobra(este, 0);
    grava_sobra(este, 1);
    if (*sujo(este, 0) || *sujo(este, 1)) este->erro = 20;
    else if (este->origem && !este->origem->vt->fechar(este->origem)) este->erro = ((uvria_OrigemBuf *)este->origem)->erro;
    if (este->origem) este->origem->vt->destroi_e_apaga(este->origem);
    este->origem = NULL;
    if (este->bloco[0]) uvria_apaga_vetor(este->bloco[0]);
    if (este->bloco[1]) uvria_apaga_vetor(este->bloco[1]);
    este->bloco[0] = este->bloco[1] = NULL;
    return este->erro == 0;
}

/* _ZN17CXGSFile_Buffered4SeekExi @003af510
*/
int64_t uvria_CXGSFile_Buffered_Seek(uvria_CXGSFile_Buffered *este, int64_t onde, int32_t origem)
{
    if (!este->origem) return -1;
    if (este->erro) return recusa(este);
    int64_t destino = origem == 0 ? onde : origem == 2 ? menos(este->tamanho, onde) : mais(este->posicao, onde);
    if (destino < 0 || (destino > este->tamanho && (este->origem->vt->modo(este->origem) & 3) == 1)
        || (destino != este->posicao && (este->origem->vt->modo(este->origem) & 3) == 2)) {
        este->erro = 14;
        return recusa(este);
    }
    este->posicao = destino;

    int atual = dentro(este, 0, destino) ? 0 : dentro(este, 1, destino) ? 1 : -1;
    if (atual >= 0) {
        /* Já está em um dos blocos: adianta o outro com o que vem depois. */
        int outro = 1 - atual;
        int64_t fim = mais(este->inicio[atual], este->capacidade);
        if (dentro(este, outro, fim) || este->ocupado[outro] || fim >= este->tamanho || *sujo(este, outro)) return destino;
        return uvria_CXGSFile_Buffered_FillBuffer(este, outro, fim) ? este->posicao : -1;
    }
    int64_t bloco = destino & -(int64_t)este->alinhamento;
    if (!este->ocupado[0]) {
        if (!uvria_CXGSFile_Buffered_FillBuffer(este, 0, bloco)) return -1;
        bloco = mais(bloco, este->capacidade);
    }
    if (este->ocupado[1]) return este->posicao;
    return uvria_CXGSFile_Buffered_FillBuffer(este, 1, bloco) ? este->posicao : -1;
}

/* Deixa a posição dentro de um dos blocos e devolve qual; -1 se a carga falhou. *outro sai apontando para o seguinte. */
static inline int bloco_atual(uvria_CXGSFile_Buffered *este, int *outro)
{
    for (;;) {
        int i = *outro;
        *outro = i ^ 1;
        if (dentro(este, i, este->posicao)) return i;
        if (dentro(este, *outro, este->posicao)) continue;
        uint8_t ocupado = este->ocupado[i];
        while (ocupado && este->ocupado[*outro]) {
            uvria_XGSThread_Sleep(1);
            ocupado = este->ocupado[i];
        }
        if (!uvria_CXGSFile_Buffered_FillBuffer(este, ocupado ? *outro : i, este->posicao)) return -1;
    }
}

/* Já manda carregar o outro bloco com o que vem depois deste. */
static inline bool adianta(uvria_CXGSFile_Buffered *este, int outro, int64_t fim)
{
    if (fim >= este->tamanho || este->ocupado[outro] || dentro(este, outro, fim) || *sujo(este, outro)) return true;
    return uvria_CXGSFile_Buffered_FillBuffer(este, outro, fim);
}

/* _ZN17CXGSFile_Buffered5WriteEPKvx @003af0b0
*/
int64_t uvria_CXGSFile_Buffered_Write(uvria_CXGSFile_Buffered *este, const uint8_t *dados, int64_t bytes)
{
    if (!este->origem) return -1;
    if ((este->origem->vt->modo(este->origem) & 3) == 1) {
        este->erro = 14;
        return recusa(este);
    }
    if (este->erro) return recusa(este);
    if (este->origem->vt->modo(este->origem) & 4) {
        int64_t fim = este->base.vt->buscar(&este->base, 0, 2);
        if (fim < 0) return fim;
    }
    int64_t total = 0;
    int outro = 0;
    while (bytes > 0) {
        int i = bloco_atual(este, &outro);
        if (i < 0) return -1;
        int64_t deslocamento = menos(este->posicao, este->inicio[i]), parte = menos(este->capacidade, deslocamento);
        if (bytes <= parte) parte = bytes;
        if (!adianta(este, outro, mais(este->inicio[i], este->capacidade))) return -1;
        while (este->ocupado[i]) uvria_XGSThread_Sleep(1);
        memcpy(este->bloco[i] + (uint32_t)deslocamento, dados, (uint32_t)parte);
        *sujo(este, i) = true;
        este->posicao = mais(este->posicao, parte);
        este->tamanho = este->tamanho > este->posicao ? este->tamanho : este->posicao;
        dados += (uint32_t)parte;
        bytes = menos(bytes, parte);
        total = mais(total, parte);
    }
    return total;
}

/* _ZN17CXGSFile_Buffered4ReadEPvx @003aec4c
*/
int64_t uvria_CXGSFile_Buffered_Read(uvria_CXGSFile_Buffered *este, uint8_t *destino, int64_t bytes)
{
    if (!este->origem) return -1;
    if ((este->origem->vt->modo(este->origem) & 3) == 2) {
        este->erro = 14;
        return recusa(este);
    }
    if (este->erro) return recusa(este);
    if (este->posicao >= este->tamanho) return 0;
    int64_t total = 0;
    int outro = 0;
    while (bytes > 0) {
        int i = bloco_atual(este, &outro);
        if (i < 0) return -1;
        int64_t fim = mais(este->inicio[i], este->capacidade);
        int64_t parte = menos(fim > este->tamanho ? este->tamanho : fim, este->posicao);
        if (bytes <= parte) parte = bytes;
        if (parte == 0) break;
        if (!adianta(este, outro, fim)) return -1;
        while (este->ocupado[i]) uvria_XGSThread_Sleep(1);
        memcpy(destino, este->bloco[i] + (uint32_t)menos(este->posicao, este->inicio[i]), (uint32_t)parte);
        este->posicao = mais(este->posicao, parte);
        destino += (uint32_t)parte;
        bytes = menos(bytes, parte);
        total = mais(total, parte);
    }
    return total;
}
