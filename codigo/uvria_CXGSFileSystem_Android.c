/* Montagens e caminhos no sistema de arquivos Android. */
#include "uvria_CXGSFile_AsyncQueue.h"
#include "uvria_CXGSFile_Android.h"
#include "uvria_CXGSFile_AndroidZip.h"
#include "uvria_CXGSFile_AndroidMemMap.h"
UVRIA_JOGO(_ZTV22CXGSFileSystem_Android) extern const void *const uvria_vt_CXGSFileSystem_Android[];
UVRIA_JOGO(_ZTV14CXGSFileSystem) extern const void *const uvria_vt_CXGSFileSystem[];
UVRIA_JOGO(_ZN14CXGSFileSystem10DeregisterEPS_PKc) extern void uvria_CXGSFileSystem_Deregister(uvria_FSAndroid_base *,const char *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN14CXGSFileSystem12TidyFilenameEPKcS1_c13EXGSMemHeapIDb) extern char *uvria_CXGSFileSystem_TidyFilename(const char *,const char *,char,int,bool);
uvria_CXGSFile *uvria_CXGSFileSystem_Android_Open_Common(uvria_FSAndroid *,const char *,unsigned,int);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android14ms_pAsyncQueueE) extern uvria_FilaFSAndroid *uvria_CXGSFileSystem_Android_fila;
static void encerrar(uvria_FSAndroid *este)
{
    este->base.vt=(const uvria_FSAndroid_vt *)(uvria_vt_CXGSFileSystem_Android+2);
    if(este->raiz) uvria_apaga_vetor(este->raiz);
    este->base.vt=(const uvria_FSAndroid_vt *)(uvria_vt_CXGSFileSystem+2);
    uvria_CXGSFileSystem_Deregister(&este->base,NULL);
}

/* _ZN22CXGSFileSystem_Android19GetAbsoluteFilenameEPKcPcj @003c19c8
*/
bool uvria_CXGSFileSystem_Android_GetAbsoluteFilename(uvria_FSAndroid *este,const char *origem,char *destino,unsigned capacidade)
{
    char *nome=uvria_CXGSFileSystem_TidyFilename(origem,este->raiz,'/',0,true);
    size_t tamanho=strlen(nome); uvria_strlcpy(destino,nome,capacidade);
    if(nome) uvria_apaga_vetor(nome);
    return tamanho<capacidade;
}

/* _ZN22CXGSFileSystem_Android4OpenEPKcj13EXGSMemHeapID @003c1d90 */
uvria_CXGSFile * uvria_CXGSFileSystem_Android_Open(uvria_FSAndroid *este,const char *nome,unsigned flags,int heap)
{
    char *absoluto=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',heap,true);
    uvria_CXGSFile *arquivo=uvria_CXGSFileSystem_Android_Open_Common(este,absoluto,flags,heap);
    if(absoluto) uvria_apaga_vetor(absoluto);
    return arquivo;
}

/* _ZN22CXGSFileSystem_Android8ShutdownEv @003c269c */
void uvria_CXGSFileSystem_Android_Shutdown(void)
{
    if(uvria_CXGSFileSystem_Android_fila){
        uvria_CXGSFileSystem_Android_fila->vt->apaga(uvria_CXGSFileSystem_Android_fila);
        uvria_CXGSFileSystem_Android_fila=NULL;
    }
}

/* _ZN22CXGSFileSystem_AndroidD2Ev @003c18ec */
uvria_FSAndroid * uvria_CXGSFileSystem_Android_destroi(uvria_FSAndroid *este)
{
    encerrar(este); return este;
}

/* _ZN22CXGSFileSystem_AndroidD0Ev @003c1958 */
void uvria_CXGSFileSystem_Android_destroi_e_apaga(uvria_FSAndroid *este)
{
    encerrar(este); uvria_apaga(este);
}

UVRIA_JOGO(dado_00932580) extern void *uvria_gerente_ativos;
UVRIA_JOGO(dado_00932584) extern char *uvria_caminho_expansao;
UVRIA_JOGO(dado_00932588) extern void *uvria_zip_android;
UVRIA_JOGO(dado_0093258c) extern char uvria_dir_externo[1024];
UVRIA_JOGO(g_pAndroidAPKXFileSystem) extern uvria_FSAndroid *uvria_g_pAndroidAPKXFileSystem;
UVRIA_JOGO(zip_open) extern void *uvria_zip_open(const char *,int,int *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
uvria_FSAndroid *uvria_CXGSFileSystem_Android_cria(uvria_FSAndroid *,const char *,const char *);

/* _ZN22CXGSFileSystem_Android22AndroidSetAssetManagerEPv @003c1068 */
void uvria_CXGSFileSystem_Android_AndroidSetAssetManager(void *gerente)
{
    uvria_gerente_ativos=gerente;
}

/* _ZN22CXGSFileSystem_Android26AndroidSetExternalFilesDirEPKc @003c1084 */
void uvria_CXGSFileSystem_Android_AndroidSetExternalFilesDir(const char *dir)
{
    snprintf(uvria_dir_externo,sizeof uvria_dir_externo,"%s/",dir);
}

/* _ZN22CXGSFileSystem_Android23AndroidGetExpansionPathEv @003c10c0 */
const char * uvria_CXGSFileSystem_Android_AndroidGetExpansionPath(void)
{
    return uvria_caminho_expansao;
}

/* _ZN22CXGSFileSystem_Android23AndroidSetExpansionPathEPKc @003c10e0 */
void uvria_CXGSFileSystem_Android_AndroidSetExpansionPath(const char *nome)
{
    uint32_t n=(uint32_t)strlen(nome); uvria_caminho_expansao=uvria_novo_vetor((int32_t)n < -1 ? UINT32_MAX : n+1,0,0); strcpy(uvria_caminho_expansao,nome);
}

/* _ZN22CXGSFileSystem_Android23InitExpansionFilesystemEv @003c1130
*/
void uvria_CXGSFileSystem_Android_InitExpansionFilesystem(void)
{
    if(uvria_caminho_expansao){int erro; uvria_zip_android=uvria_zip_open(uvria_caminho_expansao,0,&erro);
        uvria_g_pAndroidAPKXFileSystem=uvria_CXGSFileSystem_Android_cria(uvria_novo(sizeof(uvria_FSAndroid),0,0),"","APKX");}
}

UVRIA_JOGO(_ZN19CXGSFile_AsyncQueueC2E18EXGSThreadPriority) extern uvria_AsyncQueue *uvria_CXGSFile_AsyncQueue_cria(uvria_AsyncQueue *,int);
UVRIA_JOGO(_ZN14CXGSFileSystem8RegisterEPS_PKc) extern void uvria_CXGSFileSystem_Register(void *,const char *);

typedef struct {char letra;} uvria_LetraFS;      /* só para a prova */

/* _ZN22CXGSFileSystem_AndroidC2EPKcS1_ @003c1764
*/
uvria_FSAndroid *uvria_CXGSFileSystem_Android_cria(uvria_FSAndroid *este,const char *raiz,const char *unidade)
{
    este->base.vt=(const uvria_FSAndroid_vt *)(uvria_vt_CXGSFileSystem_Android+2);
    if(!uvria_CXGSFileSystem_Android_fila)
        uvria_CXGSFileSystem_Android_fila=(uvria_FilaFSAndroid *)(void *)uvria_CXGSFile_AsyncQueue_cria(uvria_novo(sizeof(uvria_AsyncQueue),0,0),8);
    este->base.aviso=NULL;
    if(unidade)uvria_CXGSFileSystem_Register(este,unidade);
    este->externo=este->expansao=0;
    bool externo=strstr(unidade,"DOCS")||strstr(unidade,"SUPPORT");
    const char *origem=externo?uvria_dir_externo:raiz;
    este->raiz=uvria_novo_vetor((uint32_t)strlen(origem)+1u,0,0);
    strcpy(este->raiz,origem);
    if(externo)este->externo=1;
    if(strstr(unidade,"APKX")){este->externo=0;este->expansao=1;}
    return este;
}

typedef struct {
    uvria_CXGSFile base; int erro; bool aberto; uint8_t desconhecido_09[3];
    unsigned modo; int32_t operacao; uvria_FSAndroid *sistema; uvria_AtributosArquivo atributos; void *arquivo;
    uint8_t folga_do_fim[4];
} uvria_ArquivoExterno;
UVRIA_LAYOUT32(uvria_ArquivoExterno,sistema,0x14);
UVRIA_LAYOUT32(uvria_ArquivoExterno,arquivo,0x28);
UVRIA_JOGO(_ZTV16CXGSFile_Android) extern const void *const uvria_vt_CXGSFile_Android[];
UVRIA_JOGO(_ZTV20CXGSFile_AndroidDocs) extern const void *const uvria_vt_CXGSFile_AndroidDocs[];
UVRIA_JOGO(_ZN19CXGSFile_AndroidZipC1EP22CXGSFileSystem_AndroidPKcj13EXGSMemHeapID) extern uvria_CXGSFile_AndroidZip *uvria_CXGSFile_AndroidZip_cria(uvria_CXGSFile_AndroidZip *,uvria_FSAndroid *,const char *,unsigned);
UVRIA_JOGO(_ZN22CXGSFile_AndroidMemMapC1EP22CXGSFileSystem_AndroidPKcP7__sFILEii13EXGSMemHeapID) extern uvria_ArquivoMapa_2 *uvria_CXGSFile_AndroidMemMap_cria(uvria_ArquivoMapa_2 *,uvria_FSAndroid *,const char *,uvria_ArquivoMapaC_2 *,int,int,int);
UVRIA_JOGO(_ZN14CXGSFileSystem13GetModeStringEi) extern const char *uvria_CXGSFileSystem_GetModeString(int);
UVRIA_JOGO(AAssetManager_open) extern void *uvria_AAssetManager_open(void *,const char *,int32_t);
UVRIA_JOGO(AAsset_openFileDescriptor) extern int uvria_AAsset_openFileDescriptor(void *,intptr_t *inicio,intptr_t *bytes);
UVRIA_JOGO(AAsset_getLength) extern int32_t uvria_AAsset_getLength(void *);
UVRIA_JOGO(AAsset_close) extern void uvria_AAsset_close(void *);
UVRIA_JOGO(fopen) extern uvria_ArquivoMapaC_2 *uvria_fopen(const char *,const char *);
UVRIA_JOGO(fdopen) extern uvria_ArquivoMapaC_2 *uvria_fdopen(int,const char *);
UVRIA_JOGO(fstat) extern int uvria_fstat(int,uvria_StatFS_2 *dados);

static uvria_CXGSFile *abre_mapa(uvria_FSAndroid *este,const char *nome,uvria_ArquivoMapaC_2 *f,int inicio,int bytes,int heap)
{
    uvria_ArquivoMapa_2 *a=uvria_novo(sizeof *a,heap,0);
    uvria_CXGSFile_AndroidMemMap_cria(a,este,nome,f,inicio,bytes,heap);
    return &a->base;
}
static uvria_CXGSFile *abre_externo(uvria_FSAndroid *este,const char *nome,unsigned modo,int heap)
{
    uvria_ArquivoExterno *a=uvria_novo(sizeof *a,heap,0);
    a->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidDocs+2);
    a->aberto=false;a->erro=0;a->modo=modo;a->operacao=0;a->sistema=este;
    uvria_ArquivoMapaC_2 *f=uvria_fopen(nome,uvria_CXGSFileSystem_GetModeString((int)modo));
    a->arquivo=f;
    if(!f)return &a->base;
    uvria_StatFS_2 dados;
    uvria_fstat(f->descritor,&dados);
    a->aberto=true;
    a->atributos.tamanho=dados.tamanho;
    a->atributos.instante=(int64_t)(uint32_t)dados.modificacao;
    a->erro=0;
    return &a->base;
}

/* _ZN22CXGSFileSystem_Android11Open_CommonEPKcj13EXGSMemHeapID @003c1a3c
 * Defeito original: arquivo externo que não abre volta com erro 0 (só aberto fica falso).
*/
uvria_CXGSFile *uvria_CXGSFileSystem_Android_Open_Common(uvria_FSAndroid *este,const char *nome,unsigned modo,int heap)
{
    if(este->expansao){
        uvria_CXGSFile_AndroidZip *z=uvria_novo(sizeof *z,heap,0);
        uvria_CXGSFile_AndroidZip_cria(z,este,nome,modo);
        return &z->base;
    }
    if(este->externo){
        if((modo&3u)==1)return abre_mapa(este,nome,uvria_fopen(nome,"rb"),0,0,heap);
        return abre_externo(este,nome,modo,heap);
    }
    char *caminho=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    void *asset=uvria_AAssetManager_open(uvria_gerente_ativos,caminho,0);
    if(caminho)uvria_apaga_vetor(caminho);
    if(asset){
        /* sem compressão no APK: mapeia o trecho direto do pacote */
        intptr_t inicio,bytes;
        int fd=uvria_AAsset_openFileDescriptor(asset,&inicio,&bytes);
        uvria_ArquivoMapaC_2 *f=fd>=0?uvria_fdopen(fd,"rb"):NULL;
        if(f){
            uvria_AAsset_close(asset);
            return abre_mapa(este,nome,f,(int)inicio,(int)bytes,heap);
        }
    }
    uvria_ArquivoAsset *a=uvria_novo(sizeof *a,heap,0);
    a->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_Android+2);
    a->asset=asset;a->aberto=false;a->erro=0;a->sistema=este;a->modo=modo;
    if(asset){
        a->aberto=true;
        a->atributos.tamanho=uvria_AAsset_getLength(asset);
        a->atributos.instante=0;
    }else a->erro=18;
    return &a->base;
}
