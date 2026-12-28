#include "uvria_CXGSFileSystem_Android.h"
#include "uvria_StatFS.h"
#include "uvria_CXGSFileIterator_Android.h"
#include "uvria_CXGSFileIterator_AndroidZip.h"
typedef struct {
    const char *nome;
    int32_t indice;
    uint32_t crc;
    int32_t instante,tamanho,compactado;
    uint16_t metodo,cifra;
} uvria_ZipStatFS_2;
UVRIA_TAMANHO32(uvria_ZipStatFS_2,0x1c);

UVRIA_JOGO(dado_00932580) extern void *uvria_gerente_ativos;
UVRIA_JOGO(dado_00932588) extern void *uvria_zip_android;
UVRIA_JOGO(_ZN14CXGSFileSystem12TidyFilenameEPKcS1_c13EXGSMemHeapIDb) extern char *uvria_CXGSFileSystem_TidyFilename(const char *,const char *,char,int,bool);
UVRIA_JOGO(_ZN14CXGSFileSystem5ErrorE9EXGSErroriP8CXGSFilePKc) extern int uvria_CXGSFileSystem_Error(uvria_FSAndroid *,int,int,uvria_CXGSFile *,const char *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(AAsset_close) extern void uvria_AAsset_close(void *);
UVRIA_JOGO(AAssetManager_open) extern void *uvria_AAssetManager_open(void *,const char *,int32_t);
UVRIA_JOGO(AAsset_getLength) extern int32_t uvria_AAsset_getLength(void *);
UVRIA_JOGO(rename) extern int uvria_rename(const char *,const char *);
UVRIA_JOGO(remove) extern int uvria_remove(const char *);
UVRIA_JOGO(access) extern int uvria_access(const char *,int);
UVRIA_JOGO(__errno) extern uvria_ErrnoFS_2 *uvria_errno(void);
UVRIA_JOGO(stat) extern int uvria_stat(const char *,uvria_StatFS_2 *dados);
UVRIA_JOGO(zip_name_locate) extern int32_t uvria_zip_name_locate(void *,const char *,int);
UVRIA_JOGO(zip_stat_init) extern void uvria_zip_stat_init(uvria_ZipStatFS_2 *);
UVRIA_JOGO(zip_stat_index) extern int uvria_zip_stat_index(void *,uint32_t,int,uvria_ZipStatFS_2 *);

/* _ZN22CXGSFileSystem_Android10CloseAssetEP6AAsset @003c1d88 */
void uvria_CXGSFileSystem_Android_CloseAsset(uvria_FSAndroid *este,void *asset)
{
    (void)este;uvria_AAsset_close(asset);
}

/* _ZN22CXGSFileSystem_Android4CopyEPKcS1_b @003c1f40
 * Defeito original: ignora sobrescrever; vazamento dos objetos se falha
 * antes do laço. Mantido o contrato original. Único endereço ausente é
 * o canário da pilha após corrupção, inviável em entrada válida.
*/
int uvria_CXGSFileSystem_Android_Copy(uvria_FSAndroid *este,const char *origem,const char *destino,bool sobrescrever)
{
    (void)sobrescrever;
    uvria_CXGSFile *a=este->base.vt->abrir(este,origem,1,0);
    uvria_CXGSFile *b=este->base.vt->abrir(este,destino,2,0);
    if(!b->vt->aberto(b)||!a->vt->aberto(a))return 11;
    uint8_t dados[1024];int erro=0;
    for(;;){
        int64_t n=a->vt->Read(a,dados,sizeof dados);
        if(n<=0)break;
        int64_t m=b->vt->Write(b,dados,n);
        erro=11;
        if(n!=m)break;
        erro=0;
    }
    a->vt->destroi_e_apaga(a);
    if(b)b->vt->destroi_e_apaga(b);
    return erro;
}

/* _ZN22CXGSFileSystem_Android9OpenAssetEPKc @003c1d18 */
void *uvria_CXGSFileSystem_Android_OpenAsset(uvria_FSAndroid *este,const char *nome)
{
    char *caminho=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    void *asset=uvria_AAssetManager_open(uvria_gerente_ativos,caminho,0);
    if(caminho)uvria_apaga_vetor(caminho);
    return asset;
}

/* _ZN22CXGSFileSystem_Android6RenameEPKcS1_P14CXGSFileSystem @003c1ea0
 * A original devolve true em caso de erro de rename. */
bool uvria_CXGSFileSystem_Android_Rename(uvria_FSAndroid *este,const char *origem,const char *destino,uvria_FSAndroid *outro)
{
    char *a=uvria_CXGSFileSystem_TidyFilename(origem,este->raiz,'\\',0,true);
    char *b=uvria_CXGSFileSystem_TidyFilename(destino,(outro?outro:este)->raiz,'\\',0,true);
    int erro=uvria_rename(a,b);
    if(a)uvria_apaga_vetor(a);
    if(b)uvria_apaga_vetor(b);
    return erro!=0;
}

/* _ZN22CXGSFileSystem_Android6DeleteEPKc @003c1df8
*/
uint32_t uvria_CXGSFileSystem_Android_Delete(uvria_FSAndroid *este,const char *nome)
{
    char *caminho=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    uint32_t resultado;
    do{
        if(uvria_remove(caminho)==0){resultado=0;break;}
        resultado=uvria_errno()->valor;
        if(resultado>=2){
            int erro=resultado==2?18:resultado==28?19:14;
            resultado=uvria_CXGSFileSystem_Error(este,erro,(int32_t)resultado,NULL,caminho);
        }
    }while(resultado==0);
    if(caminho)uvria_apaga_vetor(caminho);
    return resultado;
}

/* _ZN22CXGSFileSystem_Android12FileExistsFSEPKc @003c2430
*/
bool uvria_CXGSFileSystem_Android_FileExistsFS(uvria_FSAndroid *este,const char *nome)
{
    char *caminho=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    bool achou;
    if(este->expansao)achou=uvria_zip_name_locate(uvria_zip_android,caminho,1)!=-1;
    else if(este->externo)achou=uvria_access(caminho,0)!=-1;
    else{
        void *asset=uvria_AAssetManager_open(uvria_gerente_ativos,caminho,0);
        achou=asset!=NULL;
        if(asset)uvria_AAsset_close(asset);
    }
    if(caminho)uvria_apaga_vetor(caminho);
    return achou;
}

/* _ZN22CXGSFileSystem_Android15GetAttributesFSEPKcP18TXGSFileAttributes @003c2514
*/
int uvria_CXGSFileSystem_Android_GetAttributesFS(uvria_FSAndroid *este,const char *nome,uvria_AtributosArquivo *saida)
{
    char *caminho=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    int erro=18;
    if(este->expansao){
        int32_t i=uvria_zip_name_locate(uvria_zip_android,caminho,1);
        if(i!=-1){
            uvria_ZipStatFS_2 s;
            uvria_zip_stat_init(&s);
            if(uvria_zip_stat_index(uvria_zip_android,(uint32_t)i,9,&s)==0){
                saida->tamanho=s.tamanho;saida->instante=s.instante;erro=0;
            }
        }
    }else if(este->externo){
        uvria_StatFS_2 s;
        if(uvria_stat(caminho,&s)==0){
            saida->tamanho=s.tamanho;saida->instante=(uint32_t)s.modificacao;erro=0;
        }
    }else{
        void *asset=uvria_AAssetManager_open(uvria_gerente_ativos,caminho,0);
        if(asset){
            saida->tamanho=uvria_AAsset_getLength(asset);saida->instante=0;
            uvria_AAsset_close(asset);erro=0;
        }
    }
    if(caminho)uvria_apaga_vetor(caminho);
    return erro;
}

typedef struct {
    uvria_BaseIteradorAndroid base;
    uvria_FSAndroid *sistema;
    void *diretorio;
    char *raiz,*fim;
    uint8_t desconhecido_14[20];
    const char *nome;
    uint8_t desconhecido_2c[4];
} uvria_IteradorAndroidFS_2;
typedef struct {
    uvria_BaseIteradorZip base;
    uvria_FSAndroid *sistema;
    uint32_t primeira;
    int32_t atual,total;
    char *caminho;
    uint8_t desconhecido_18[16];
    const char *nome;
    uint8_t desconhecido_2c[4];
} uvria_IteradorZipFS_2;
UVRIA_TAMANHO32(uvria_IteradorAndroidFS_2,0x30);
UVRIA_TAMANHO32(uvria_IteradorZipFS_2,0x30);
UVRIA_JOGO(g_pAndroidAPKXFileSystem) extern uvria_FSAndroid *uvria_g_pAndroidAPKXFileSystem;
UVRIA_JOGO(_ZTV27CXGSFileIterator_AndroidZip) extern const void *const uvria_vt_CXGSFileIterator_AndroidZip[];
UVRIA_JOGO(zip_get_num_files) extern int32_t uvria_zip_get_num_files(void *);
UVRIA_JOGO(zip_get_name) extern const char *uvria_zip_get_name(void *,uint32_t,int);
UVRIA_JOGO(AAssetManager_openDir) extern void *uvria_AAssetManager_openDir(void *,const char *);
UVRIA_JOGO(AAssetDir_rewind) extern void uvria_AAssetDir_rewind(void *);
UVRIA_JOGO(AAssetDir_getNextFileName) extern const char *uvria_AAssetDir_getNextFileName(void *);
UVRIA_JOGO(_ZN24CXGSFileIterator_AndroidC1EP22CXGSFileSystem_AndroidP9AAssetDirPc) extern uvria_IteradorAndroidFS_2 *uvria_CXGSFileIterator_Android_cria(uvria_IteradorAndroidFS_2 *,uvria_FSAndroid *,void *,char *);
UVRIA_JOGO(_ZN27CXGSFileIterator_AndroidZip5FirstEv) extern int uvria_CXGSFileIterator_AndroidZip_First(uvria_IteradorZipFS_2 *);

/* _ZN22CXGSFileSystem_Android7OpenDirEPKcPP16CXGSFileIterator @003c20bc
 * Defeitos originais: nome vazio lê antes do buffer; nos caminhos de erro
 * externo e ZIP o buffer absoluto não é liberado.
 * Duas provas complementares necessárias pois new tem tipos distintos:
 * 600 casos asset (57%) e 600 ZIP (59%). Interseção dos endereços ausentes
 * vazia, cobertura combinada 100%; três mutantes do ramo ZIP
 * (heap, início de iteração e primeiro índice) rejeitados adicionalmente.
 * Dicas ZIP: este.expansao=1 este.externo=0
 * ret(uvria_zip_get_num_files)=0..4 ret(uvria_zip_get_name)=texto:abc/f|data/f|other
 * novo=uvria_IteradorZipFS_2,uint8_t.
*/
int uvria_CXGSFileSystem_Android_OpenDir(uvria_FSAndroid *este,const char *nome,void **saida)
{
    char *absoluto=uvria_CXGSFileSystem_TidyFilename(nome,este->raiz,'/',0,true);
    size_t n=strlen(absoluto);
    if(absoluto[n-1]=='/')absoluto[n-1]=0;
    if(este->expansao){
        int total=uvria_zip_get_num_files(uvria_zip_android),primeiro=-1,quantos=0;
        for(int i=0;i<total;i++){
            if(strstr(uvria_zip_get_name(uvria_zip_android,(uint32_t)i,8),absoluto)){
                quantos++;if(primeiro==-1)primeiro=i;
            }
        }
        if(quantos&&primeiro!=-1){
            uvria_IteradorZipFS_2 *it=uvria_novo(sizeof *it,0,0);
            it->nome=NULL;
            it->base.vt=(const uvria_IteradorZipVT *)(uvria_vt_CXGSFileIterator_AndroidZip+2);
            it->sistema=este;it->primeira=primeiro;it->atual=0;it->total=quantos;
            it->caminho=uvria_novo_vetor(strlen(absoluto)+2,0,0);
            strcpy(it->caminho,absoluto);
            *saida=it;return uvria_CXGSFileIterator_AndroidZip_First(it);
        }
        return 11;
    }
    if(este->externo)return 11;
    void *dir=uvria_AAssetManager_openDir(uvria_gerente_ativos,absoluto);
    int erro=0;
    if(!dir)*saida=NULL;
    else{
        uvria_IteradorAndroidFS_2 *it=uvria_novo(sizeof *it,0,0);
        uvria_CXGSFileIterator_Android_cria(it,este,dir,absoluto);
        *saida=it;
        *it->fim=0;
        uvria_AAssetDir_rewind(it->diretorio);
        it->nome=uvria_AAssetDir_getNextFileName(it->diretorio);
        if(!it->nome)erro=18;
    }
    if(absoluto)uvria_apaga_vetor(absoluto);
    if(erro){
        uvria_IteradorAndroidFS_2 *it=*saida;
        if(it)it->base.vt->apaga((uvria_IteradorAndroid *)it);
        if(uvria_g_pAndroidAPKXFileSystem)return uvria_g_pAndroidAPKXFileSystem->base.vt->diretorio(uvria_g_pAndroidAPKXFileSystem,nome,saida);
    }
    return erro;
}

