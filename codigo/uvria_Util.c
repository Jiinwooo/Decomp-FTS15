/* Registro dos pacotes de recursos; os serviços de arquivo são externos. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_ObjetoPacote uvria_ObjetoPacote;
typedef struct {void (*destrutor)(uvria_ObjetoPacote *);void (*apagar)(uvria_ObjetoPacote *);} uvria_VTPacote;
struct uvria_ObjetoPacote {const uvria_VTPacote *vt;};
typedef struct {uvria_ObjetoPacote base;void *aviso;uvria_ObjetoPacote *arquivo;uint32_t cabecalho[4];void *indices,*nomes,*dados;} uvria_SistemaPacote;
UVRIA_LAYOUT32(uvria_SistemaPacote,arquivo,8);
UVRIA_LAYOUT32(uvria_SistemaPacote,indices,28);
UVRIA_TAMANHO32(uvria_SistemaPacote,40);
UVRIA_JOGO(g_iPakOpen) extern int uvria_g_iPakOpen[100];
UVRIA_JOGO(g_pPakFileSystem) extern uvria_SistemaPacote *uvria_g_pPakFileSystem[100];
UVRIA_JOGO(g_pPakFile) extern uvria_ObjetoPacote *uvria_g_pPakFile[100];
UVRIA_JOGO(sPakFile) extern const char *uvria_sPakFile[3];
UVRIA_JOGO(_ZN14CXGSFileSystem10DeregisterEPS_PKc) extern void uvria_CXGSFileSystem_Deregister(uvria_SistemaPacote *,const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem8RegisterEPS_PKc) extern void uvria_CXGSFileSystem_Register(uvria_SistemaPacote *,const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ObjetoPacote *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAKC2Ev) extern uvria_SistemaPacote *uvria_CXGSFileSystem_PAK_constroi(uvria_SistemaPacote *);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAK10InitialiseEP8CXGSFile13EXGSMemHeapID) extern int uvria_CXGSFileSystem_PAK_Initialise(uvria_SistemaPacote *,uvria_ObjetoPacote *,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
static void fecha(int id)
{
    uvria_CXGSFileSystem_Deregister(uvria_g_pPakFileSystem[id],NULL);
    uvria_SistemaPacote *s=uvria_g_pPakFileSystem[id];
    if(s)s->base.vt->apagar(&s->base);
    uvria_g_pPakFileSystem[id]=NULL;
    uvria_ObjetoPacote *f=uvria_g_pPakFile[id];
    if(f)f->vt->apagar(f);
    uvria_g_pPakFile[id]=NULL;uvria_g_iPakOpen[id]=0;
}

/* _Z11UtilOpenPakiPKc @00158630
*/
void uvria_UtilOpenPak(int id,const char *prefixo)
{
    for(int i=0;i<100;i++){
        if(i==id){if(uvria_g_iPakOpen[i])return;}
        else if(uvria_g_iPakOpen[i])fecha(i);
    }
    uvria_ObjetoPacote *f=uvria_CXGSFileSystem_fopen(uvria_sPakFile[id],"rb",0);
    uvria_SistemaPacote *s=uvria_CXGSFileSystem_PAK_constroi(uvria_novo(sizeof(uvria_SistemaPacote),0,0));
    uvria_g_pPakFileSystem[id]=s;uvria_CXGSFileSystem_PAK_Initialise(s,f,0);
    uvria_CXGSFileSystem_Register(uvria_g_pPakFileSystem[id],prefixo);uvria_g_iPakOpen[id]=1;
}

/* _Z12UtilClosePaki @001587c8
*/
void uvria_UtilClosePak(int id)
{
    if(uvria_g_iPakOpen[id])fecha(id);
}
