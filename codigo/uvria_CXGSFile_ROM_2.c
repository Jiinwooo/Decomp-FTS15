/* Posição de leitura e abertura de arquivo ROM sobre memória. */
#include "uvria_CXGSFile_ROM.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(_ZTV12CXGSFile_ROM) extern const void *const uvria_vt_CXGSFile_ROM[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);

/* _ZN12CXGSFile_ROM4SeekExi @003affe4
*/
int64_t uvria_CXGSFile_ROM_Seek(uvria_CXGSFile_ROM *este,int64_t deslocamento,int origem)
{
    if(!este->dados)return 0;
    int64_t p=deslocamento;
    if(origem==2)p=(int64_t)((uint64_t)este->atributos->tamanho-(uint64_t)deslocamento);
    else if(origem!=0)p=(int64_t)((uint64_t)este->posicao+(uint64_t)deslocamento);
    if(p<0||p>este->atributos->tamanho){este->erro=14;return -1;}
    este->posicao=p;
    return p;
}

/* _ZN12CXGSFile_ROMC1EPKvPK18TXGSFileAttributesbbbb13EXGSMemHeapID @003afd04
*/
uvria_CXGSFile_ROM *uvria_CXGSFile_ROM_cria(uvria_CXGSFile_ROM *este,const uint8_t *dados,uvria_AtributosROM *atributos,bool copia_dados,bool copia_atributos,bool dono_dados,bool dono_atributos,int heap)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ROM+2);
    if(copia_dados){
        este->dados=uvria_novo_vetor((uint32_t)atributos->tamanho,heap,0);
        memcpy(este->dados,dados,(uint32_t)atributos->tamanho);
    }else este->dados=(uint8_t *)(void *)dados;
    if(copia_atributos){
        uvria_AtributosROM *a=uvria_novo(sizeof *a,heap,0);
        *a=*atributos;
        este->atributos=a;
    }else este->atributos=atributos;
    este->dono_dados=copia_dados||dono_dados;
    este->dono_atributos=copia_atributos||dono_atributos;
    este->posicao=0;
    if(!este->dados||!este->atributos)este->erro=20;
    return este;
}
