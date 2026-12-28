/* Métodos do arquivo somente leitura sobre memória já carregada. */
#include "uvria_CXGSFile_ROM.h"
UVRIA_JOGO(_ZTV12CXGSFile_ROM) extern const void *const uvria_vt_CXGSFile_ROM[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(g_tXGSFile_AsyncImmediate) extern void *uvria_g_tXGSFile_AsyncImmediate[1];
static void fechar(uvria_CXGSFile_ROM *este,bool apaga)
{
    if(este->dono_dados && este->dados){ uvria_apaga_vetor(este->dados); este->dados=NULL; }
    if(este->dono_atributos && este->atributos){ uvria_apaga(este->atributos); if(!apaga) este->atributos=NULL; }
}

/* _ZN12CXGSFile_ROM5CloseEv @003afec8 */
bool uvria_CXGSFile_ROM_Close(uvria_CXGSFile_ROM *este)
{
    fechar(este,false); return true;
}

/* _ZN12CXGSFile_ROM4ReadEPvx @003aff18
*/
int64_t uvria_CXGSFile_ROM_Read(uvria_CXGSFile_ROM *este,uint8_t *destino,int64_t pedido)
{
    if(!este->dados) return 0;
    int64_t restante=este->atributos->tamanho-este->posicao;
    int64_t ler=restante<pedido ? restante : pedido;
    memcpy(destino,este->dados+(uint32_t)este->posicao,(uint32_t)ler);
    este->posicao+=ler; return ler;
}

/* _ZN12CXGSFile_ROM5WriteEPKvx @003affb4 */
int64_t uvria_CXGSFile_ROM_Write(uvria_CXGSFile_ROM *este,const void *origem,int64_t bytes)
{
    (void)origem; (void)bytes; este->erro=14; return -1;
}

/* _ZN12CXGSFile_ROM6GetPosEv @003affc8 */
int64_t uvria_CXGSFile_ROM_GetPos(uvria_CXGSFile_ROM *este)
{
    return este->dados ? este->posicao : 0;
}

/* _ZN12CXGSFile_ROM6IsOpenEv @003b0090 */
bool uvria_CXGSFile_ROM_IsOpen(uvria_CXGSFile_ROM *este)
{
    return este->dados!=NULL;
}

/* _ZN12CXGSFile_ROM13GetAttributesEv @003b00a0 */
uvria_AtributosROM * uvria_CXGSFile_ROM_GetAttributes(uvria_CXGSFile_ROM *este)
{
    return este->atributos;
}

/* _ZN12CXGSFile_ROM15GetAsyncHandlerEv @003b00b0 */
void * uvria_CXGSFile_ROM_GetAsyncHandler(uvria_CXGSFile_ROM *este)
{
    (void)este; return uvria_g_tXGSFile_AsyncImmediate;
}

/* _ZN12CXGSFile_ROM12GetModeFlagsEv @003b00cc */
int uvria_CXGSFile_ROM_GetModeFlags(uvria_CXGSFile_ROM *este)
{
    (void)este; return 1;
}

/* _ZNK12CXGSFile_ROM18GetMemoryMappedPosEv @003b1848
*/
const uint8_t * uvria_CXGSFile_ROM_GetMemoryMappedPos(const uvria_CXGSFile_ROM *este)
{
    return este->dados+(uint32_t)este->posicao;
}

/* _ZN12CXGSFile_ROMD2Ev @003afdec */
uvria_CXGSFile_ROM *uvria_CXGSFile_ROM_destroi(uvria_CXGSFile_ROM *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ROM+2);
    fechar(este,false); return este;
}

/* _ZN12CXGSFile_ROMD0Ev @003afe5c */
void uvria_CXGSFile_ROM_destroi_e_apaga(uvria_CXGSFile_ROM *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ROM+2);
    fechar(este,true); uvria_apaga(este);
}

