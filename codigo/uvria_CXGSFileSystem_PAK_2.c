#include "uvria_CXGSFileIterator_PAK.h"
#include "uvria_CXGSFile_ZLib.h"
typedef struct {
    const void *vt;
    void *aviso;
    uvria_CXGSFile *hospedeiro;
    uint8_t desconhecido_c[8];
    uint32_t total_arquivos;
    uint8_t desconhecido_18[4];
    uvria_DiretorioPAK *raiz;
    uvria_EntradaPAK *entradas;
    char *nomes;
} uvria_SistemaPacote_2;
typedef struct {
    uvria_CXGSFile base;
    int32_t erro;
    const uvria_EntradaPAK *entrada;
    uint32_t posicao;
    uvria_SistemaPacote_2 *sistema;
    uint8_t folga[4]; uvria_AtributosArquivo atributos;
} uvria_ArquivoPacote_2;
UVRIA_LAYOUT32(uvria_SistemaPacote_2,raiz,0x1c);
UVRIA_LAYOUT32(uvria_SistemaPacote_2,entradas,0x20);
UVRIA_TAMANHO32(uvria_ArquivoPacote_2,0x28);
UVRIA_TAMANHO32(uvria_CXGSFile_ZLib,0x60);
UVRIA_JOGO(_ZTV18CXGSFileSystem_PAK) extern const void *const uvria_vt_CXGSFileSystem_PAK[];
UVRIA_JOGO(_ZTV14CXGSFileSystem) extern const void *const uvria_vt_CXGSFileSystem[];
UVRIA_JOGO(_ZTV12CXGSFile_PAK) extern const void *const uvria_vt_CXGSFile_PAK[];
UVRIA_JOGO(_ZTV20CXGSFileIterator_PAK) extern const void *const uvria_vt_CXGSFileIterator_PAK[];
UVRIA_JOGO(_ZN14CXGSFileSystem10DeregisterEPS_PKc) extern void uvria_CXGSFileSystem_Deregister(uvria_SistemaPacote_2 *,const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem12TidyFilenameEPKcS1_c13EXGSMemHeapIDb) extern char *uvria_CXGSFileSystem_TidyFilename(const char *,const char *,char,int,bool);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN13CXGSFile_ZLibC2EP8CXGSFilej) extern uvria_CXGSFile_ZLib *uvria_CXGSFile_ZLib_cria(uvria_CXGSFile_ZLib *,uvria_CXGSFile *,uint32_t);

static int procura_pasta(const uvria_DiretorioPAK *d,const char *nome)
{
    int i;
    for(i=0;i<d->pastas;i++)if(!strcasecmp(d->diretorios[i].nome,nome))break;
    return i;
}


/* _ZN18CXGSFileSystem_PAK20GetFileIndexInternalEPc @0039fff4
 * Corta o caminho nas barras: o texto recebido é alterado.
 * No dublê, arquivos=0..1 evita estender uma região já referenciada por alias.
 * Prova complementar: 9 caminhos com 9 entradas na mesma tabela, subpastas com
 * 2/3 entradas, texto alterado e índice global comparados nas três máquinas.
*/
int uvria_CXGSFileSystem_PAK_GetFileIndexInternal(uvria_SistemaPacote_2 *este,char *caminho)
{
    if(!este->hospedeiro)return -1;
    const uvria_DiretorioPAK *d=este->raiz;
    for(char *barra;(barra=strchr(caminho,'/'));caminho=barra+1){
        *barra=0;
        int i=procura_pasta(d,caminho);
        if(i==d->pastas)return -1;
        d=&d->diretorios[i];
    }
    for(int i=0;i<d->arquivos;i++)
        if(!strcasecmp(d->entradas[i].nome,caminho))return (int)(&d->entradas[i]-este->entradas);
    return -1;
}

uvria_SistemaPacote_2 *uvria_CXGSFileSystem_PAK_destroi(uvria_SistemaPacote_2 *este)
{
    este->vt=uvria_vt_CXGSFileSystem_PAK+2;
    if(este->hospedeiro)este->hospedeiro->vt->destroi_e_apaga(este->hospedeiro);
    este->hospedeiro=NULL;
    if(este->raiz)uvria_apaga_vetor(este->raiz);
    este->raiz=NULL;
    if(este->entradas)uvria_apaga_vetor(este->entradas);
    este->entradas=NULL;
    if(este->nomes)uvria_apaga_vetor(este->nomes);
    este->nomes=NULL;
    este->vt=uvria_vt_CXGSFileSystem+2;
    uvria_CXGSFileSystem_Deregister(este,NULL);return este;
}

/* _ZN18CXGSFileSystem_PAK15GetAttributesFSEPKcP18TXGSFileAttributes @003a031c
*/
int uvria_CXGSFileSystem_PAK_GetAttributesFS(uvria_SistemaPacote_2 *este,const char *nome,uvria_AtributosArquivo *saida)
{
    char *a=uvria_CXGSFileSystem_TidyFilename(nome,NULL,'/',0,true);
    char *b=uvria_CXGSFileSystem_TidyFilename(a,NULL,'/',0,true);
    int i=uvria_CXGSFileSystem_PAK_GetFileIndexInternal(este,b);
    if(b)uvria_apaga_vetor(b);
    if(a)uvria_apaga_vetor(a);
    if(i<0)return 18;
    saida->tamanho=este->entradas[i].tamanho;saida->instante=este->entradas[i].instante;
    return 0;
}

uvria_CXGSFile *uvria_CXGSFileSystem_PAK_OpenFileIndex(uvria_SistemaPacote_2 *este,int indice,int heap)
{
    if(!este->hospedeiro||(uint32_t)indice>=este->total_arquivos)return NULL;
    uvria_ArquivoPacote_2 *p=uvria_novo(sizeof *p,heap,0);
    p->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_PAK+2);
    p->sistema=este;p->entrada=este->entradas?&este->entradas[indice]:NULL;
    if(!p->entrada){p->erro=18;p->posicao=0;return &p->base;}
    const uvria_EntradaPAK *e=p->entrada;
    p->atributos.tamanho=(e->marcas&1)?e->comprimido:e->tamanho;
    p->atributos.instante=e->instante;p->erro=0;p->posicao=0;
    if(!(e->marcas&1))return &p->base;
    uvria_CXGSFile_ZLib *z=uvria_CXGSFile_ZLib_cria(uvria_novo(sizeof *z,heap,0),&p->base,e->tamanho);
    if(!z){p->base.vt->destroi_e_apaga(&p->base);return NULL;}
    return &z->base;
}

/* _ZN18CXGSFileSystem_PAK7OpenDirEPKcPP16CXGSFileIterator @003a0114
 * Defeito original: após o último componente, lê p=terminador+1;
 * a prova usa buffers sintéticos com espaço após NUL.
*/
int uvria_CXGSFileSystem_PAK_OpenDir(uvria_SistemaPacote_2 *este,const char *nome,uvria_CXGSFileIterator_PAK **saida)
{
    *saida=NULL;
    if(!este->hospedeiro)return 17;
    char *buf=uvria_CXGSFileSystem_TidyFilename(nome,NULL,'/',0,true);
    uvria_DiretorioPAK *d=este->raiz;
    char *p=buf,*fim=strchr(p,'/');
    if(!fim)fim=p+strlen(p);
    while(*p){
        *fim=0;int i=procura_pasta(d,p);
        if(i==d->pastas){if(buf)uvria_apaga_vetor(buf);return 18;}
        p=fim+1;d=&d->diretorios[i];fim=strchr(p,'/');
        if(!fim)fim=p+strlen(p);
    }
    if(buf)uvria_apaga_vetor(buf);
    uvria_CXGSFileIterator_PAK *it=uvria_novo(sizeof *it,0,0);
    it->vt=uvria_vt_CXGSFileIterator_PAK+2;it->sistema=este;it->diretorio=d;it->indice=0;
    *saida=it;return 0;
}

/* _ZN18CXGSFileSystem_PAK4OpenEPKcj13EXGSMemHeapID @0039fdd0
*/
uvria_CXGSFile *uvria_CXGSFileSystem_PAK_Open(uvria_SistemaPacote_2 *este,const char *nome,uint32_t modo,int heap)
{
    if((modo&~32u)!=1)return NULL;
    char *a=uvria_CXGSFileSystem_TidyFilename(nome,NULL,'/',heap,true);
    char *b=uvria_CXGSFileSystem_TidyFilename(a,NULL,'/',0,true);
    int i=uvria_CXGSFileSystem_PAK_GetFileIndexInternal(este,b);
    if(b)uvria_apaga_vetor(b);
    if(a)uvria_apaga_vetor(a);
    return i>=0?uvria_CXGSFileSystem_PAK_OpenFileIndex(este,i,heap):NULL;
}
