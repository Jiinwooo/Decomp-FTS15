/* Abertura do banco de sons: catálogo, trocas de ordem dos bytes e carga dos dados. */
#include "uvria_CXGSAudio_Patch.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSAsyncEvent_arquivo.h"
typedef struct uvria_ArquivoBanco_3 uvria_ArquivoBanco_3;
typedef struct {
    uvria_ArquivoBanco_3 *(*destroi)(uvria_ArquivoBanco_3 *);
    void (*destroi_e_apaga)(uvria_ArquivoBanco_3 *);
    int64_t (*Read)(uvria_ArquivoBanco_3 *, void *destino, int64_t bytes);
    void *Write;
    int64_t (*posicao)(uvria_ArquivoBanco_3 *);
    int64_t (*buscar)(uvria_ArquivoBanco_3 *, int64_t onde, int32_t origem);
    const uvria_AtributosArquivo *(*atributos)(uvria_ArquivoBanco_3 *);
    void *fechar, *aberto;
    bool (*ler_depois)(uvria_ArquivoBanco_3 *, void *destino, int64_t onde, int64_t bytes, void *contexto, uvria_CXGSAsyncEvent_arquivo *evento);
} uvria_ArquivoBanco_vt_3;
struct uvria_ArquivoBanco_3 { const uvria_ArquivoBanco_vt_3 *vt; };
typedef struct uvria_BancoAberto_3 uvria_BancoAberto_3;
typedef struct { uint32_t offset, bytes, desconhecido_08; } uvria_InfoSom_3;
typedef struct {
    uvria_ArquivoBanco_3 *arquivo;
    uvria_BancoAberto_3 *banco;
    uint8_t desconhecido_08[0x40 + UVRIA_PONTEIROS(1)];
    int64_t inicio;
    int32_t restantes, desconhecido_54;
    const uvria_InfoSom_3 *info;
    uint8_t *dados;
} uvria_SomBanco_3;
/* O new[] guarda o tamanho e a quantidade antes do primeiro som. */
typedef struct { uint32_t tamanho, total; uvria_SomBanco_3 sons[]; } uvria_ListaSons_3;
struct uvria_BancoAberto_3 {
    uvria_ArquivoBanco_3 *arquivo;
    int32_t estado;
    uint32_t total;
    uvria_SomBanco_3 *sons;
    uvria_InfoSom_3 *infos;
    uint8_t *dados;
    int32_t referencias;
    bool inverte;
};
typedef struct { uint32_t marca, versao, total; } uvria_CabecalhoBanco_3;
typedef struct { void *origem, *destino; int64_t pedido, posicao; uvria_BancoAberto_3 *banco; uint8_t folga[4]; int64_t resultado; } uvria_RetornoBanco_3;
UVRIA_LAYOUT32(uvria_ArquivoBanco_vt_3, ler_depois, 0x24);
UVRIA_LAYOUT32(uvria_SomBanco_3, inicio, 0x48);
UVRIA_LAYOUT32(uvria_SomBanco_3, info, 0x58);
UVRIA_TAMANHO32(uvria_SomBanco_3, 0x60);
UVRIA_LAYOUT32(uvria_BancoAberto_3, inverte, 0x1c);
UVRIA_LAYOUT32(uvria_RetornoBanco_3, banco, 0x18);
UVRIA_JOGO(_Z18EndianSwitchDWordsPii) extern void uvria_EndianSwitchDWords(uint32_t *dados, int32_t quantidade);
UVRIA_JOGO(_Z18EndianSwitchWorkerPvS_PKciPS1_) extern void uvria_EndianSwitchWorker(uvria_InfoSom_3 *dados, uvria_InfoSom_3 *seguinte, const char *formato, int32_t repeticoes, const char **resto);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern uint8_t *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo);
UVRIA_JOGO(_ZN15CXGSAudio_Patch14CreateMetadataEP12CAudioFormatP8CXGSFile) extern void uvria_CXGSAudio_Patch_CreateMetadata(uvria_SomBanco_3 *este, uvria_CAudioFormat_patch *formato, uvria_ArquivoBanco_3 *arquivo);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_cria(uvria_CXGSAsyncEvent_arquivo *este, int32_t tipo, bool automatico, bool sinalizado);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE11AddCallbackEPFvPS1_PKS0_PvES5_) extern void uvria_CXGSAsyncEvent_arquivo_AddCallback(uvria_CXGSAsyncEvent_arquivo *este, void (*funcao)(void *, const uvria_RetornoBanco_3 *, void *), void *contexto);
UVRIA_JOGO(_ZN14CXGSAudio_Bank17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv) extern void uvria_CXGSAudio_Bank_AsyncLoadCallback(void *evento, const uvria_RetornoBanco_3 *retorno, void *contexto);

/* _ZN14CXGSAudio_BankC1EP8CXGSFilebb @003a26e0
 * : na carga imediata a original chama AsyncLoadCallback com sobras nos registradores do evento e do contexto, que ela não usa.
*/
uvria_BancoAberto_3 *uvria_CXGSAudio_Bank_cria(uvria_BancoAberto_3 *este, uvria_ArquivoBanco_3 *arquivo, bool em_fluxo, bool assincrono)
{
    este->arquivo = NULL;
    este->estado = 0;
    este->dados = NULL;
    este->referencias = 1;
    uvria_CabecalhoBanco_3 cabecalho;
    arquivo->vt->Read(arquivo, &cabecalho, sizeof cabecalho);
    if (cabecalho.marca != 0x4b4e4258 || cabecalho.versao != 0x20001) {
        arquivo->vt->destroi_e_apaga(arquivo);
        este->estado = 0;
        return este;
    }
    este->total = cabecalho.total;
    este->inverte = cabecalho.total >> 16 != 0;
    if (este->inverte) uvria_EndianSwitchDWords(&este->total, 1);

    uint64_t bytes = (uint64_t)este->total * sizeof(uvria_InfoSom_3);
    este->infos = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    uint32_t total = este->total;
    bytes = (uint64_t)total * sizeof(uvria_SomBanco_3) + sizeof(uvria_ListaSons_3);
    uvria_ListaSons_3 *lista = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    lista->tamanho = sizeof(uvria_SomBanco_3);
    lista->total = total;
    este->sons = lista->sons;
    memset(este->sons, 0, este->total * sizeof *este->sons);
    memset(este->infos, 0, este->total * sizeof *este->infos);
    arquivo->vt->Read(arquivo, este->infos, este->total * (uint32_t)sizeof *este->infos);
    if (este->inverte) uvria_EndianSwitchWorker(este->infos, este->infos + 1, "3i", (int32_t)este->total, NULL);
    este->arquivo = arquivo;

    if (em_fluxo) {
        for (uint32_t i = 0; i < este->total; i++) {
            uvria_SomBanco_3 *som = &este->sons[i];
            som->banco = este;
            som->info = &este->infos[i];
            som->dados = NULL;
            som->arquivo = arquivo;
            int64_t posicao = este->arquivo->vt->posicao(este->arquivo);
            este->arquivo->vt->buscar(este->arquivo, este->sons[i].info->offset, 0);
            uvria_CAudioFormat_patch formato;
            este->arquivo->vt->Read(este->arquivo, &formato, sizeof formato);
            uvria_CXGSAudio_Patch_CreateMetadata(&este->sons[i], &formato, arquivo);
            este->arquivo->vt->buscar(este->arquivo, posicao, 0);
        }
        este->estado = 3;
        return este;
    }

    uint32_t tamanho = (uint32_t)arquivo->vt->atributos(arquivo)->tamanho;
    este->dados = uvria_CXGSMem_Allocate_Internal(0, tamanho, 0, 0);
    este->estado = 2;
    este->referencias++;
    if (assincrono) {
        uvria_CXGSAsyncEvent_arquivo *evento = uvria_novo(sizeof *evento, 0, 0);
        uvria_CXGSAsyncEvent_arquivo_cria(evento, 2, true, false);
        uvria_CXGSAsyncEvent_arquivo_AddCallback(evento, uvria_CXGSAudio_Bank_AsyncLoadCallback, NULL);
        arquivo->vt->ler_depois(arquivo, este->dados, 0, tamanho, este, evento);
    } else {
        uvria_RetornoBanco_3 retorno;
        retorno.banco = este;
        arquivo->vt->buscar(arquivo, 0, 0);
        arquivo->vt->Read(arquivo, este->dados, tamanho);
        uvria_CXGSAudio_Bank_AsyncLoadCallback(NULL, &retorno, NULL);
    }
    return este;
}
