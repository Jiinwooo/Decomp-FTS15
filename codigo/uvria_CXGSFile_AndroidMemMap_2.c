#include "uvria_CXGSFile_AndroidMemMap.h"
UVRIA_JOGO(_ZTV22CXGSFile_AndroidMemMap) extern const void *const uvria_vt_CXGSFile_AndroidMemMap[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(munmap) extern int uvria_munmap(void *,uint32_t);
UVRIA_JOGO(fclose) extern int uvria_fclose(void *);
UVRIA_JOGO(_ZN12CXGSFile_ROM5CloseEv) extern bool uvria_CXGSFile_ROM_Close(uvria_CXGSFile_ROM *);
UVRIA_JOGO(_ZN12CXGSFile_ROMD2Ev) extern uvria_CXGSFile_ROM *uvria_CXGSFile_ROM_destroi(uvria_CXGSFile_ROM *);

static bool encerra_mapa(uvria_ArquivoMapa_2 *este)
{
    if(este->dados){
        uvria_munmap(este->mapa,(uint32_t)este->atributos_locais.tamanho);
        este->mapa=NULL;este->dados=NULL;
        uvria_fclose(este->arquivo);
    }
    return uvria_CXGSFile_ROM_Close((uvria_CXGSFile_ROM *)(void *)este);
}

/* _ZN22CXGSFile_AndroidMemMap5CloseEv @003c1724
 * Mantém tamanho de munmap legado (sem acrescentar deslocamento da página). */
bool uvria_CXGSFile_AndroidMemMap_Close(uvria_ArquivoMapa_2 *este)
{
    return encerra_mapa(este);
}

/* _ZN22CXGSFile_AndroidMemMapD1Ev @003c164c */
uvria_ArquivoMapa_2 *uvria_CXGSFile_AndroidMemMap_destroi(uvria_ArquivoMapa_2 *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidMemMap+2);
    encerra_mapa(este);uvria_CXGSFile_ROM_destroi((uvria_CXGSFile_ROM *)(void *)este);
    return este;
}

/* _ZN22CXGSFile_AndroidMemMapD0Ev @003c16b4 */
void uvria_CXGSFile_AndroidMemMap_destroi_e_apaga(uvria_ArquivoMapa_2 *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidMemMap+2);
    encerra_mapa(este);uvria_CXGSFile_ROM_destroi((uvria_CXGSFile_ROM *)(void *)este);
    uvria_apaga(este);
}

UVRIA_JOGO(_ZN12CXGSFile_ROMC1EPKvPK18TXGSFileAttributesbbbb13EXGSMemHeapID) extern uvria_CXGSFile_ROM *uvria_CXGSFile_ROM_cria(uvria_CXGSFile_ROM *,const uint8_t *,uvria_AtributosROM *,bool,bool,bool,bool,int);
UVRIA_JOGO(_ZN14CXGSFileSystem5ErrorE9EXGSErroriP8CXGSFilePKc) extern int uvria_CXGSFileSystem_Error(uvria_FSAndroid *,int,int,uvria_CXGSFile *,const char *);
UVRIA_JOGO(__errno) extern uvria_ErrnoFS_2 *uvria_errno(void);
UVRIA_JOGO(fstat) extern int uvria_fstat(int,uvria_StatFS_2 *dados);
UVRIA_JOGO(sysconf) extern intptr_t uvria_sysconf(int);
UVRIA_JOGO(mmap) extern void *uvria_mmap(void *,size_t,int,int,int,intptr_t);

static int avisa_errno(uvria_FSAndroid *sistema,const char *nome)
{
    int e=uvria_errno()->valor;
    if((uint32_t)e<=1u)return e;
    return uvria_CXGSFileSystem_Error(sistema,e==2?18:e==28?19:14,e,NULL,nome);
}

/* _ZN22CXGSFile_AndroidMemMapC1EP22CXGSFileSystem_AndroidPKcP7__sFILEii13EXGSMemHeapID @003c1408
*/
uvria_ArquivoMapa_2 *uvria_CXGSFile_AndroidMemMap_cria(uvria_ArquivoMapa_2 *este,uvria_FSAndroid *sistema,const char *nome,uvria_ArquivoMapaC_2 *arquivo,int inicio,int tamanho,int heap)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidMemMap+2);
    uvria_CXGSFile_ROM_cria((uvria_CXGSFile_ROM *)(void *)este,NULL,&este->atributos_locais,false,false,false,false,heap);
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidMemMap+2);
    este->arquivo=arquivo;este->mapa=NULL;este->erro=0;
    if(!arquivo){este->erro=18;return este;}
    if(tamanho){
        este->atributos_locais.tamanho=tamanho;
        este->atributos_locais.instante=0;
    }else{
        uvria_StatFS_2 dados;
        while(uvria_fstat(este->arquivo->descritor,&dados)<0){
            este->erro=avisa_errno(sistema,nome);
            if(este->erro){uvria_fclose(este->arquivo);return este;}
        }
        este->atributos_locais.tamanho=dados.tamanho;
        este->atributos_locais.instante=(int64_t)(uint32_t)dados.modificacao;
    }
    int descritor=este->arquivo->descritor;
    int sobra=(int)(uvria_sysconf(40)-1)&inicio;         /* o mapa começa no início de uma página */
    este->mapa=uvria_mmap(NULL,(size_t)((uint32_t)sobra+(uint32_t)este->atributos_locais.tamanho),1,1,descritor,inicio-sobra);
    if((intptr_t)este->mapa==-1){
        este->erro=avisa_errno(sistema,nome);
        uvria_fclose(este->arquivo);
    }else este->dados=(uint8_t *)este->mapa+sobra;
    return este;
}
