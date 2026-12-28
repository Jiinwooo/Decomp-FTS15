/* Sistemas de arquivos e despacho de operações para os dispositivos montados. */
#include "uvria_CXGSFile.h"
#include "uvria_fts15_libc.h"

typedef struct uvria_CXGSFileSystem SF;
typedef struct { int64_t tamanho, instante; } Atributos;
typedef struct Arquivo A;
typedef struct {
    void *destrutor;
    void (*apaga)(A *);
    void *ler,*escrever,*posicao,*buscar;
    Atributos *(*atributos)(A *);
    void *fechar;
    bool (*aberto)(A *);
} VtArquivo;
struct Arquivo { const VtArquivo *vt; int32_t erro; };
typedef int (*Aviso)(SF *,int,int,uvria_CXGSFile *,const char *);
typedef struct {
    void *destrutores[2], *nome_absoluto;
    A *(*abrir)(SF *,const char *,unsigned,int);
    void *apagar,*renomear,*copiar,*diretorio,*existe;
    int (*atributos)(SF *,const char *,Atributos *);
} VtSistema;
struct uvria_CXGSFileSystem { const VtSistema *vt; Aviso aviso; };
typedef struct Registro { SF *sistema; char *nome; struct Registro *proximo; } Registro;
UVRIA_TAMANHO32(Registro,12);
UVRIA_LAYOUT32(SF,aviso,4);
UVRIA_JOGO(_ZN14CXGSFileSystem15ms_pFileSystemsE) extern Registro *uvria_sistemas_montados;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcj13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen_flags(const char *, unsigned, int);
/* _ZN14CXGSFileSystem19GetAbsoluteFilenameEPKcPcj @003a0b38 */
bool uvria_CXGSFileSystem_GetAbsoluteFilename(SF *este,const char *origem,char *destino,unsigned capacidade)
{
    (void)este;(void)origem;(void)destino;(void)capacidade; return false;
}

/* _ZN14CXGSFileSystem6RenameEPKcS1_PS_ @003a0b40 */
int uvria_CXGSFileSystem_Rename(SF *este,const char *origem,const char *destino,SF *alvo)
{
    (void)este;(void)origem;(void)destino;(void)alvo; return 20;
}

/* _ZN14CXGSFileSystem4CopyEPKcS1_b @003a0b48 */
int uvria_CXGSFileSystem_Copy(SF *este,const char *origem,const char *destino,bool substituir)
{
    (void)este;(void)origem;(void)destino;(void)substituir; return 20;
}

/* _ZN14CXGSFileSystem8RegisterEPS_PKc @003ada78
*/
void uvria_CXGSFileSystem_Register(SF *sistema,const char *nome)
{
    Registro **local=&uvria_sistemas_montados;
    while (*local) { if (!strcmp((*local)->nome,nome)) { (*local)->sistema=sistema; return; } local=&(*local)->proximo; }
    *local=uvria_novo(sizeof(Registro),0,0); (*local)->sistema=sistema;
    (*local)->nome=uvria_novo_vetor(strlen(nome)+1,0,0); (*local)->proximo=NULL; strcpy((*local)->nome,nome);
}

/* _ZN14CXGSFileSystem14FindFileSystemEPKc @003adc74 */
SF * uvria_CXGSFileSystem_FindFileSystem(const char *caminho)
{
    for (Registro *r=uvria_sistemas_montados;r;r=r->proximo) {
        const char *a=r->nome,*b=caminho;
        while (*a && *a==*b) { ++a; ++b; }
        if (!*a && (!*b || *b==':')) return r->sistema;
    } return NULL;
}

/* _ZN14CXGSFileSystem12GetModeFlagsEPKc @003add00 */
unsigned uvria_CXGSFileSystem_GetModeFlags(const char *modo)
{
    bool atualizar=strchr(modo,'+')!=NULL;
    unsigned flags=strchr(modo,'r') ? (atualizar?3:1) : strchr(modo,'w') ? (atualizar?27:26) : strchr(modo,'a') ? (atualizar?15:14) : 0;
    return strchr(modo,'B') ? flags+32 : flags;
}

/* _ZN14CXGSFileSystem13GetModeStringEi @003add9c */
const char * uvria_CXGSFileSystem_GetModeString(int flags)
{
    if ((flags & 3)==3) return flags&4 ? "ab+" : flags&8 ? "wb+" : "rb+";
    if ((flags&3)==2) return flags&4 ? "ab":"wb"; return "rb";
}

/* _ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID @003ae1cc */
uvria_CXGSFile * uvria_CXGSFileSystem_fopen(const char *caminho,const char *modo,int heap)
{
    return uvria_CXGSFileSystem_fopen_flags(caminho,uvria_CXGSFileSystem_GetModeFlags(modo),heap);
}

/* _ZN14CXGSFileSystem5ErrorE9EXGSErroriP8CXGSFilePKc @003ae704 */
int uvria_CXGSFileSystem_Error(SF *este,int erro,int detalhe,uvria_CXGSFile *arquivo,const char *nome)
{
    return este->aviso ? este->aviso(este,erro,detalhe,arquivo,nome) : erro;
}

/* _ZN14CXGSFileSystem16SetErrorCallbackEPF9EXGSErrorPS_S0_iP8CXGSFilePKcE @003ae718 */
void uvria_CXGSFileSystem_SetErrorCallback(SF *este,Aviso aviso)
{
    este->aviso=aviso;
}

/* _ZN14CXGSFileSystem6DeleteEPKc @003ae720 */
int uvria_CXGSFileSystem_Delete(SF *este,const char *nome)
{
    (void)este;(void)nome;return 14;
}

/* _ZN14CXGSFileSystem7OpenDirEPKcPP16CXGSFileIterator @003ae728 */
int uvria_CXGSFileSystem_OpenDir(SF *este,const char *nome,void **iterador)
{
    (void)este;(void)nome;(void)iterador;return 14;
}

/* _ZN14CXGSFileSystem12FileExistsFSEPKc @003ae730 */
bool uvria_CXGSFileSystem_FileExistsFS(SF *este,const char *nome)
{
    Atributos a; return este->vt->atributos(este,nome,&a)==0;
}

/* _ZN14CXGSFileSystem15GetAttributesFSEPKcP18TXGSFileAttributes @003ae760 */
int uvria_CXGSFileSystem_GetAttributesFS(SF *este,const char *nome,Atributos *saida)
{
    A *arq=este->vt->abrir(este,nome,33,0); int erro=18;
    if (arq) {
        if (arq->vt->aberto(arq)) { Atributos *a=arq->vt->atributos(arq); if (a) { *saida=*a; erro=0; } else erro=arq->erro; }
        arq->vt->apaga(arq);
    } return erro;
}

UVRIA_JOGO(_ZTV14CXGSFileSystem) extern const void *const uvria_vt_CXGSFileSystem[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
static void retira_montagens(SF *este){
    este->vt=(const VtSistema *)(uvria_vt_CXGSFileSystem+2);
    Registro **elo=&uvria_sistemas_montados;
    while(*elo){
        Registro *r=*elo;
        if(r->sistema!=este){elo=&r->proximo;continue;}
        Registro *seguinte=r->proximo;
        if(r->nome){uvria_apaga_vetor(r->nome);r=*elo;}
        if(r) uvria_apaga(r);
        *elo=seguinte;
    }
}

/* _ZN14CXGSFileSystemD2Ev @003b171c
*/
SF *uvria_CXGSFileSystem_destroi(SF *este) { retira_montagens(este); return este; }
/* _ZN14CXGSFileSystemD0Ev @003b17b0
*/
void uvria_CXGSFileSystem_destroi_e_apaga(SF *este) { retira_montagens(este); uvria_apaga(este); }

