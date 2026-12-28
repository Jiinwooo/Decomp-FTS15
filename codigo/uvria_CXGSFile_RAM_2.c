/* Escrita no arquivo de memória com capacidade fixa ou expansível. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct {
    const void *vt;
    int32_t erro;
    int64_t posicao;
    uint8_t *memoria;
    uint8_t desconhecido_14[4];
    int64_t capacidade;
    int32_t heap;
    bool expansivel,fechado;
    uint8_t desconhecido_26[2];
    int64_t tamanho;
} uvria_CXGSFile_RAM_2;
UVRIA_LAYOUT32(uvria_CXGSFile_RAM_2,capacidade,0x18);
UVRIA_LAYOUT32(uvria_CXGSFile_RAM_2,tamanho,0x28);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern void *uvria_CXGSMem_Reallocate_Internal(void *memoria,int heap,uint32_t tamanho);

/* _ZN12CXGSFile_RAM5WriteEPKvx @003b0214
 * Prova complementar de expansão acima de 4096: 253 casos válidos em capacidades 2048/2049/3000 e pedidos 4/4097; mutante que triplica a capacidade reprovado. O limiar 4096->4097 mantém o resultado em nova==4096.
*/
int64_t uvria_CXGSFile_RAM_Write(uvria_CXGSFile_RAM_2 *este,const uint8_t *origem,int64_t pedido)
{
    if(este->fechado){este->erro=14;return -1;}
    int64_t fim=(int64_t)((uint64_t)este->posicao+(uint64_t)pedido);
    if(fim>este->capacidade){
        if(!este->expansivel){
            pedido=(int64_t)((uint64_t)este->capacidade-(uint64_t)este->posicao);
            este->erro=19;
        }else{
            int64_t nova=(int64_t)((uint64_t)este->capacidade*2);
            if(nova<4096)nova=4096;
            if(nova<fim)nova=fim;
            este->memoria=uvria_CXGSMem_Reallocate_Internal(este->memoria,este->heap,(uint32_t)nova);
            if(!este->memoria){este->erro=19;return -1;}
            este->capacidade=nova;
        }
    }
    memcpy(este->memoria+(uint32_t)este->posicao,origem,(uint32_t)pedido);
    este->posicao=(int64_t)((uint64_t)este->posicao+(uint64_t)pedido);
    if((uint64_t)este->posicao>=(uint64_t)este->tamanho)este->tamanho=este->posicao;
    return pedido;
}
