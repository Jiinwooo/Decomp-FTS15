/* Desmontagem, consulta e abertura de arquivos pelo sistema registrado. */
#include "uvria_CXGSFile_Buffered.h"
#include "uvria_fts15_libc.h"

typedef struct uvria_SistemaFS_2 uvria_SistemaFS_2;
typedef struct uvria_ArquivoFS_2 uvria_ArquivoFS_2;
typedef struct {
    void *destrutor;
    void (*apaga)(uvria_ArquivoFS_2 *);
    void *ler,*escrever,*posicao,*buscar,*atributos,*fechar;
    bool (*aberto)(uvria_ArquivoFS_2 *);
    void *leitura_async,*escrita_async,*fila,*modo;
    const void *(*mapeado)(const uvria_ArquivoFS_2 *);
} uvria_ArquivoFSVT_2;
struct uvria_ArquivoFS_2 {const uvria_ArquivoFSVT_2 *vt;int32_t erro;};
typedef struct {
    void *destrutores[2],*nome_absoluto;
    uvria_ArquivoFS_2 *(*abrir)(uvria_SistemaFS_2 *,const char *,unsigned,int);
    void *apagar,*renomear,*copiar,*diretorio;
    int (*existe)(uvria_SistemaFS_2 *,const char *);
} uvria_SistemaFSVT_2;
struct uvria_SistemaFS_2 {const uvria_SistemaFSVT_2 *vt;};
typedef struct uvria_RegistroFS_2 {
    uvria_SistemaFS_2 *sistema;
    char *nome;
    struct uvria_RegistroFS_2 *proximo;
} uvria_RegistroFS_2;
UVRIA_LAYOUT32(uvria_SistemaFSVT_2,existe,0x20);
UVRIA_LAYOUT32(uvria_ArquivoFSVT_2,mapeado,0x34);
UVRIA_TAMANHO32(uvria_RegistroFS_2,12);
UVRIA_JOGO(_ZN14CXGSFileSystem15ms_pFileSystemsE) extern uvria_RegistroFS_2 *uvria_sistemas_montados;
UVRIA_JOGO(g_pXGSFileSystem) extern uvria_SistemaFS_2 *uvria_g_pXGSFileSystem;
UVRIA_JOGO(g_pAndroidAPKXFileSystem) extern uvria_SistemaFS_2 *uvria_g_pAndroidAPKXFileSystem;
UVRIA_JOGO(dado_00932194) extern char uvria_tidy_fallback[64];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN17CXGSFile_BufferedC2EP8CXGSFilejj13EXGSMemHeapID) extern uvria_CXGSFile_Buffered *uvria_CXGSFile_Buffered_cria(uvria_CXGSFile_Buffered *este,uvria_CXGSFile *origem,unsigned capacidade,unsigned alinhamento,int heap);
UVRIA_TAMANHO32(uvria_CXGSFile_Buffered,0x48);

static uvria_SistemaFS_2 *busca_fs_2(const char *caminho)
{
    if(!strchr(caminho,':'))return uvria_g_pXGSFileSystem;
    for(uvria_RegistroFS_2 *r=uvria_sistemas_montados;r;r=r->proximo){
        const char *a=r->nome,*b=caminho;
        while(*a&&*a==*b){a++;b++;}
        if(!*a&&(!*b||*b==':'))return r->sistema;
    }
    return NULL;
}

/* _ZN14CXGSFileSystem10DeregisterEPS_PKc @003adb28
*/
void uvria_CXGSFileSystem_Deregister(uvria_SistemaFS_2 *este,const char *nome)
{
    uvria_RegistroFS_2 **local=&uvria_sistemas_montados;
    while(*local){
        uvria_RegistroFS_2 *r=*local;
        if(r->sistema!=este||(nome&&strcmp(r->nome,nome))){local=&r->proximo;continue;}
        uvria_RegistroFS_2 *prox=r->proximo;
        if(r->nome){uvria_apaga_vetor(r->nome);r=*local;}
        if(r)uvria_apaga(r);
        *local=prox;
    }
}

/* _ZN14CXGSFileSystem10FileExistsEPKc @003ade48
*/
bool uvria_CXGSFileSystem_FileExists(const char *caminho)
{
    uvria_SistemaFS_2 *s=busca_fs_2(caminho);
    if(!s)return false;
    if(s->vt->existe(s,caminho))return true;
    if(!uvria_g_pAndroidAPKXFileSystem||s!=uvria_g_pXGSFileSystem)return false;
    return uvria_g_pAndroidAPKXFileSystem->vt->existe(uvria_g_pAndroidAPKXFileSystem,caminho)!=0;
}

char *uvria_CXGSFileSystem_TidyFilename(const char *caminho,const char *prefixo,char separador,int heap,bool limitar)
{
    size_t n;
    for(;;){
        n=0;
        while(caminho[n]&&caminho[n]!=':')n++;
        if(!caminho[n])break;
        caminho+=n+1;
    }
    size_t p=prefixo?strlen(prefixo):0;
    char *base=uvria_novo_vetor(n+1+p,heap,0);
    if(!base)base=uvria_tidy_fallback;
    char *dest=base;
    if(prefixo)while(*prefixo)*dest++=*prefixo++;
    char *inicio=dest;
    if(!limitar){
        char *sep=strchr(base,separador);
        if(sep)inicio=sep+1;
    }
    while(*caminho){
        if(*caminho=='/'||*caminho=='\\'){caminho++;continue;}
        if(*caminho=='.'){
            if(caminho[1]=='/'||caminho[1]=='\\'){caminho+=2;continue;}
            if(caminho[1]=='.'&&(caminho[2]=='/'||caminho[2]=='\\')){
                if(dest!=inicio)dest--;
                while(dest!=inicio&&dest[-1]!=separador)dest--;
                caminho+=3;continue;
            }
        }
        while(*caminho){
            unsigned char c=(unsigned char)*caminho++;
            if(c=='/'||c=='\\'){*dest++=separador;break;}
            if(c>='A'&&c<='Z')c+=32;
            *dest++=(char)c;
        }
    }
    *dest=0;
    return base;
}

/* _ZN14CXGSFileSystem5fopenEPKcj13EXGSMemHeapID @003adf84
*/
uvria_CXGSFile *uvria_CXGSFileSystem_fopen_flags(const char *caminho,unsigned flags,int heap)
{
    uvria_SistemaFS_2 *s=busca_fs_2(caminho);
    if(!s)return NULL;
    if((flags&0x23)==2)flags|=3;
    unsigned f=flags&~32u;
    uvria_ArquivoFS_2 *a=s->vt->abrir(s,caminho,f,heap);
    if(uvria_g_pAndroidAPKXFileSystem){
        if(a){
            bool aberto=a->vt->aberto(a);
            if(s==uvria_g_pXGSFileSystem&&!aberto){
                a->vt->apaga(a);
                a=uvria_g_pAndroidAPKXFileSystem->vt->abrir(uvria_g_pAndroidAPKXFileSystem,caminho,f,heap);
            }
        }else if(s==uvria_g_pXGSFileSystem)
            a=uvria_g_pAndroidAPKXFileSystem->vt->abrir(uvria_g_pAndroidAPKXFileSystem,caminho,f,heap);
    }
    if(!a)return NULL;
    bool aberto=a->vt->aberto(a);
    if(!(flags&32u)&&aberto&&!a->vt->mapeado(a)){
        uvria_CXGSFile_Buffered *buf=uvria_novo(sizeof *buf,heap,0);
        buf=uvria_CXGSFile_Buffered_cria(buf,(uvria_CXGSFile *)(void *)a,0x8000,0x1000,heap);
        if(buf)return &buf->base;
    }
    return (uvria_CXGSFile *)(void *)a;
}
