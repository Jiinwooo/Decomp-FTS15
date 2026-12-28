/* Arquivo que mora na memória. */
#include "uvria_CXGSFile_RAM.h"

enum { UVRIA_ERRO_ARQUIVO = 14 };

UVRIA_JOGO(_ZTV12CXGSFile_RAM) extern const void *const uvria_vt_CXGSFile_RAM[];
UVRIA_JOGO(g_tXGSFile_AsyncImmediate) extern void *uvria_g_tXGSFile_AsyncImmediate[1];
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN12CXGSFile_RAMD1Ev @003b016c */
uvria_CXGSFile_RAM *uvria_CXGSFile_RAM_destroi(uvria_CXGSFile_RAM *este)
{
    este->vt = uvria_vt_CXGSFile_RAM + 2;
    este->fechado = 1;
    uvria_CXGSMem_Free_Internal(este->memoria, 0);
    este->memoria = NULL;
    return este;
}

/* _ZN12CXGSFile_RAMD0Ev @003b01b8 */
void uvria_CXGSFile_RAM_destroi_e_apaga(uvria_CXGSFile_RAM *este)
{
    este->vt = uvria_vt_CXGSFile_RAM + 2;
    este->fechado = 1;
    uvria_CXGSMem_Free_Internal(este->memoria, 0);
    uvria_apaga(este);
}

/* _ZN12CXGSFile_RAM4ReadEPvx @003b0200 : este arquivo não lê, só empresta a memória */
int64_t uvria_CXGSFile_RAM_Read(uvria_CXGSFile_RAM *este, void *destino, int64_t bytes)
{
    (void)destino, (void)bytes;
    este->erro = UVRIA_ERRO_ARQUIVO;
    return -1;
}

/* _ZN12CXGSFile_RAM6GetPosEv @003b03b4 */
int64_t uvria_CXGSFile_RAM_GetPos(uvria_CXGSFile_RAM *este)
{
    if (este->fechado) {
        este->erro = UVRIA_ERRO_ARQUIVO;
        return -1;
    }
    return este->posicao;
}

/* _ZN12CXGSFile_RAM4SeekExi @003b03d8 : de 0 = começo, 1 = posição atual, 2 = fim
*/
int64_t uvria_CXGSFile_RAM_Seek(uvria_CXGSFile_RAM *este, int64_t distancia, int32_t de)
{
    int64_t nova = de == 0 ? distancia : de == 2 ? este->tamanho - distancia : este->posicao + distancia;
    if (este->fechado || nova < 0 || nova > este->tamanho) {
        este->erro = UVRIA_ERRO_ARQUIVO;
        return -1;
    }
    este->posicao = nova;
    return nova;
}

/* _ZN12CXGSFile_RAM13GetAttributesEv @003b046c */
int64_t *uvria_CXGSFile_RAM_GetAttributes(uvria_CXGSFile_RAM *este)
{
    return &este->tamanho;
}

/* _ZN12CXGSFile_RAM5CloseEv @003b0474 */
bool uvria_CXGSFile_RAM_Close(uvria_CXGSFile_RAM *este)
{
    este->fechado = 1;
    return true;
}

/* _ZN12CXGSFile_RAM6IsOpenEv @003b0484 */
bool uvria_CXGSFile_RAM_IsOpen(const uvria_CXGSFile_RAM *este)
{
    return !este->fechado;
}

/* _ZN12CXGSFile_RAM15GetAsyncHandlerEv @003b0498 */
void *uvria_CXGSFile_RAM_GetAsyncHandler(void)
{
    return uvria_g_tXGSFile_AsyncImmediate;
}

/* _ZN12CXGSFile_RAM12GetModeFlagsEv @003b04b4 */
int uvria_CXGSFile_RAM_GetModeFlags(void)
{
    return 2;
}
