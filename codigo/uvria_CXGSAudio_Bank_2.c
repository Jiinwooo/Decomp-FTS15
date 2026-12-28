/* Callback de carregamento do banco de metadados e buffers.
 * Apenas dados sintéticos no emulador, sem tocar áudio. */
#include "uvria_CXGSFile.h"
typedef struct uvria_BancoAudio_2 uvria_BancoAudio_2;
typedef struct {uint32_t offset,bytes,desconhecido_8;} uvria_InfoPatch_2;
typedef struct {
    uvria_CXGSFile *arquivo;
    uvria_BancoAudio_2 *banco;
    int32_t formato;
    uint8_t canais,desconhecido_d[3];
    int32_t frequencia;
    void *amostras;
    int32_t tamanho,blocos_adpcm;
    uint8_t desconhecido_20[0x28];
    int64_t inicio;
    int32_t tamanho_total,desconhecido_54;
    const uvria_InfoPatch_2 *info;
    uint8_t *dados;
} uvria_PatchBanco_2;
struct uvria_BancoAudio_2 {
    uvria_CXGSFile *arquivo;
    int32_t estado;
    uint32_t total;
    uvria_PatchBanco_2 *patches;
    uvria_InfoPatch_2 *infos;
    uint8_t *dados;
};
typedef struct {
    void *origem,*destino;
    int64_t pedido,posicao;
    uvria_BancoAudio_2 *banco;
    uint8_t folga[4]; int64_t resultado;
} uvria_RetornoBanco_2;
UVRIA_LAYOUT32(uvria_RetornoBanco_2,banco,0x18);
UVRIA_LAYOUT32(uvria_PatchBanco_2,info,0x58);
UVRIA_TAMANHO32(uvria_PatchBanco_2,0x60);
UVRIA_LAYOUT32(uvria_BancoAudio_2,dados,0x14);
UVRIA_TAMANHO_FIXO(uvria_InfoPatch_2,12);
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN15CXGSAudio_Patch18PlatformInitBufferEv) extern void uvria_CXGSAudio_Patch_PlatformInitBuffer(uvria_PatchBanco_2 *);
UVRIA_JOGO(_ZN14CXGSAudio_Bank11DereferenceEv) extern void uvria_CXGSAudio_Bank_Dereference(uvria_BancoAudio_2 *);
/* _ZN14CXGSAudio_Bank17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv @003a2d0c
*/
void uvria_CXGSAudio_Bank_AsyncLoadCallback(void *evento,const uvria_RetornoBanco_2 *retorno,void *contexto)
{
    (void)evento;(void)contexto;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    uvria_BancoAudio_2 *b=retorno->banco;
    if(b->arquivo)b->arquivo->vt->destroi_e_apaga(b->arquivo);
    b->arquivo=NULL;
    if(b->estado==2){
        for(uint32_t i=0;i<b->total;i++){
            uvria_PatchBanco_2 *p=&b->patches[i];
            p->banco=b;p->info=&b->infos[i];
            p->dados=b->dados+b->infos[i].offset;
            p->arquivo=NULL;
            uvria_CXGSAudio_Patch_PlatformInitBuffer(p);
        }
        b->estado=3;
    }
    uvria_CXGSAudio_Bank_Dereference(b);
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}
