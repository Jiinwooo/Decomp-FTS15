/* Operações imediatas de arquivo; o resultado chega pelo evento assíncrono. */
#include "uvria_CXGSAsyncEvent_arquivo.h"
typedef struct uvria_Arquivo_imediato uvria_Arquivo_imediato;
typedef struct {
    void *destroi, *destroi_e_apaga;
    int64_t (*Read)(uvria_Arquivo_imediato *, void *, int64_t);
    int64_t (*Write)(uvria_Arquivo_imediato *, const void *, int64_t);
    void *posicao;
    int64_t (*buscar)(uvria_Arquivo_imediato *, int64_t, int32_t);
    void *atributos, *fechar;
    bool (*aberto)(uvria_Arquivo_imediato *);
    void *leitura_assincrona, *escrita_assincrona, *fila;
    uint32_t (*modo)(uvria_Arquivo_imediato *);
    void *posicao_mapeada;
} uvria_VtArquivo_imediato;
struct uvria_Arquivo_imediato { const uvria_VtArquivo_imediato *vt; };
UVRIA_LAYOUT32(uvria_VtArquivo_imediato, buscar, 0x14);
UVRIA_LAYOUT32(uvria_VtArquivo_imediato, modo, 0x30);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE8CompleteEPKS0_) extern void uvria_CXGSAsyncEvent_arquivo_Complete(uvria_CXGSAsyncEvent_arquivo *este, const uvria_TXGSFileAsyncEventData *dados);

/* _ZN23CXGSFile_AsyncImmediateD0Ev @003b1858 */
void uvria_CXGSFile_AsyncImmediate_destroi_e_apaga(uvria_FilaArquivo *este)
{
    uvria_apaga(este);
}
static int64_t transfere(uvria_Arquivo_imediato *arquivo, void *buffer, int64_t posicao, int64_t tamanho, bool escrita)
{
    if (!tamanho) return 0;
    if (!escrita || !(arquivo->vt->modo(arquivo) & 4u)) {
        int64_t obtida = arquivo->vt->buscar(arquivo, posicao, 0);
        if (obtida != posicao) return obtida < 0 ? obtida : -1;
    }
    return escrita ? arquivo->vt->Write(arquivo, buffer, tamanho) : arquivo->vt->Read(arquivo, buffer, tamanho);
}
static bool conclui(uvria_Arquivo_imediato *arquivo, void *buffer, int64_t posicao, int64_t tamanho, void *usuario,
                    uvria_CXGSAsyncEvent_arquivo *evento, bool escrita)
{
    if (!arquivo->vt->aberto(arquivo)) return false;
    uvria_TXGSFileAsyncEventData dados;
    dados.arquivo = (uvria_CXGSFile *)arquivo;
    dados.buffer = buffer;
    dados.posicao = posicao;
    dados.tamanho = tamanho;
    dados.usuario = usuario;
    dados.escrita = escrita;
    dados.resultado = transfere(arquivo, buffer, posicao, tamanho, escrita);
    uvria_CXGSAsyncEvent_arquivo_Complete(evento, &dados);
    return true;
}

/* _ZN23CXGSFile_AsyncImmediate9ReadAsyncEP8CXGSFilePvxxS2_P14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003b1508
*/
bool uvria_CXGSFile_AsyncImmediate_ReadAsync(uvria_FilaArquivo *este, uvria_Arquivo_imediato *arquivo, void *buffer, int64_t posicao, int64_t tamanho, void *usuario, uvria_CXGSAsyncEvent_arquivo *evento)
{
    (void)este;
    return conclui(arquivo, buffer, posicao, tamanho, usuario, evento, false);
}

/* _ZN23CXGSFile_AsyncImmediate10WriteAsyncEP8CXGSFilePKvxxPvP14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003b1600
*/
bool uvria_CXGSFile_AsyncImmediate_WriteAsync(uvria_FilaArquivo *este, uvria_Arquivo_imediato *arquivo, const void *buffer, int64_t posicao, int64_t tamanho, void *usuario, uvria_CXGSAsyncEvent_arquivo *evento)
{
    (void)este;
    return conclui(arquivo, (void *)buffer, posicao, tamanho, usuario, evento, true);
}
