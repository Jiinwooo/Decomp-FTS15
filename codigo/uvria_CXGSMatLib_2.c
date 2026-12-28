/* Biblioteca de materiais: seleção de registros, contagem e leitura. */
#include "uvria_CXGSFile.h"
typedef struct uvria_ArquivoMatLib_2 uvria_ArquivoMatLib_2;
typedef struct {
    void *destroi,*apaga;
    int64_t (*Read)(uvria_ArquivoMatLib_2 *,uint32_t *dados,int64_t bytes);
    void *Write,*posicao;
    int64_t (*buscar)(uvria_ArquivoMatLib_2 *,int64_t,int);
} uvria_VTMatLib_2;
struct uvria_ArquivoMatLib_2 { const uvria_VTMatLib_2 *vt; };
typedef struct { int32_t tipo;uint32_t dados[4]; } uvria_RegMatLib_2;
typedef struct { uvria_RegMatLib_2 *itens;int32_t total; } uvria_RegsMatLib_2;
typedef struct uvria_InstMatLib_2 uvria_InstMatLib_2;
typedef struct { uint32_t tipo,flags;const char *nome;int textura;uint32_t parametros; } uvria_TexMatLib_2;
typedef struct {
    const char *nome;uint32_t desconhecido_04;
    uvria_InstMatLib_2 *primeiro;
    int *indices;int total_reg;void *registradores;int *referencias;
    int total_tex;uvria_TexMatLib_2 *texturas;
} uvria_MatLib_2;
struct uvria_InstMatLib_2 {
    uvria_MatLib_2 *material;uvria_InstMatLib_2 *proximo;
    int referencias;uint32_t desconhecido_0c;
    /* Vetor ao final da alocação, uma entrada por programa da biblioteca. */
    int shaders[];
};
UVRIA_TAMANHO_FIXO(uvria_RegMatLib_2,20);
UVRIA_LAYOUT32(uvria_MatLib_2,primeiro,8);
UVRIA_LAYOUT32(uvria_MatLib_2,texturas,0x20);
UVRIA_TAMANHO32(uvria_TexMatLib_2,20);
UVRIA_LAYOUT32(uvria_InstMatLib_2,shaders,0x10);
UVRIA_JOGO(dado_00890588) extern int32_t uvria_MatLib_n_mapas;
UVRIA_JOGO(dado_0089058c) extern int32_t *uvria_MatLib_mapas;
UVRIA_JOGO(dado_0089056c) extern int32_t uvria_MatLib_n_shaders;
UVRIA_JOGO(dado_00890584) extern void *uvria_MatLib_pool;
UVRIA_JOGO(dado_00890560) extern uvria_RegsMatLib_2 uvria_MatLib_registros;
UVRIA_JOGO(dado_00890590) extern char uvria_MatLib_pasta[512];
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_Z13XGSFreeShaderi) extern void uvria_XGSFreeShader(int);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing10DeallocateEPv) extern void uvria_CXGSMemPool_Resizing_Deallocate(void *,void *);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern void *uvria_CXGSMem_Reallocate_Internal(void *,int,uint32_t);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_ZN10CXGSMatLib10LoadMatLibEP8CXGSFileiPPKcPb) extern void uvria_CXGSMatLib_LoadMatLib_arquivo(uvria_CXGSFile *,int,const char **,bool *);

/* FUN_003ace54 @0039ce54
 * Dublê nativo de Read com 33 mapas, segundo vetor de bits preenchido,
 * matou o mutante de stride 33; aumentar bits[256] para 257 é equivalente
 * dentro da capacidade válida original (nenhuma palavra extra é lida).
*/
int uvria_CXGSMatLib_func_003ace54(uvria_ArquivoMatLib_2 *este)
{
    uint32_t bytes,bits[256];
    este->vt->Read(este,&bytes,4);
    uint32_t palavras=(uint32_t)((uvria_MatLib_n_mapas+31)>>5);
    este->vt->Read(este,bits,4*palavras);
    for(uint32_t i=0;i<palavras;i++){
        unsigned n=i!=palavras-1?32:((uint32_t)uvria_MatLib_n_mapas&31);
        for(unsigned b=0;b<n;b++)
            if((bits[i]&(1u<<b))&&uvria_MatLib_mapas[i*32+b]!=-1)return (int32_t)bytes;
    }
    este->vt->buscar(este,(int32_t)bytes,1);
    return 0;
}
/* FUN_003acd0c @0039cd0c
 * Complemento: mesmo prefixo e código, vetor flexível alocado com espaço
 * para quatro shaders, 800 casos, 100% dos endereços do original.
*/
void uvria_CXGSMatLib_func_003acd0c(uvria_InstMatLib_2 *este)
{
    if(este->referencias>1){--este->referencias;return;}
    for(int i=0;i<uvria_MatLib_n_shaders;i++)
        if(este->shaders[i]!=-1)uvria_XGSFreeShader(este->shaders[i]);
    uvria_MatLib_2 *m=este->material;
    uvria_InstMatLib_2 **p=&m->primeiro;
    while(*p&&*p!=este)p=&(*p)->proximo;
    *p=este->proximo;
    uvria_CXGSMemPool_Resizing_Deallocate(uvria_MatLib_pool,este);
    if(!m->primeiro)for(int i=0;i<m->total_tex;i++){
        if(m->texturas[i].textura!=-1){
            uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,m->texturas[i].textura,false);
            m->texturas[i].textura=-1;
        }
    }
}
/* FUN_003ac6cc @0039c6cc
 * Complemento: 252 casos com 1023 registros usados e um sentinela novo.
 * Mutante do limite >1024 reprovado: omitiu Reallocate_Internal.
*/
uint32_t uvria_CXGSMatLib_func_003ac6cc(const uvria_RegMatLib_2 *este)
{
    int n=uvria_MatLib_registros.total;
    int inicio=0,em_uso=0;
    while(inicio+em_uso<n){
        uvria_RegMatLib_2 *r=&uvria_MatLib_registros.itens[inicio+em_uso];
        if(este[em_uso].tipo==-1&&r->tipo==-1)return (uint32_t)inicio;
        int cmp=memcmp(r,&este[em_uso],sizeof(*r));
        ++em_uso;
        if(cmp){inicio+=em_uso;em_uso=0;}
    }
    int quantidade=1;
    while(este[quantidade-1].tipo!=-1)++quantidade;
    if(n==0||((n&1023)+quantidade)>1023){
        uint32_t unidades=(uint32_t)(n+quantidade+1023)/1024u;
        uvria_MatLib_registros.itens=uvria_CXGSMem_Reallocate_Internal(uvria_MatLib_registros.itens,0,unidades*20480u);
        n=uvria_MatLib_registros.total;
    }
    for(int i=0;i<quantidade;i++)uvria_MatLib_registros.itens[n+i]=este[i];
    uvria_MatLib_registros.total=n+quantidade;
    return (uint32_t)n;
}
/* _ZN10CXGSMatLib10LoadMatLibEPKciPS1_S1_Pb @0039a040
*/
void uvria_CXGSMatLib_LoadMatLib(const char *nome,int n,const char **programas,const char *pasta,bool *ativos)
{
    uvria_MatLib_pasta[0]=0;
    if(pasta){strncpy(uvria_MatLib_pasta,pasta,sizeof uvria_MatLib_pasta);uvria_MatLib_pasta[sizeof uvria_MatLib_pasta-1]=0;}
    uvria_CXGSFile *f=uvria_CXGSFileSystem_fopen(nome,"rb",0);
    if(!f)return;
    if(f->vt->aberto(f))uvria_CXGSMatLib_LoadMatLib_arquivo(f,n,programas,ativos);
    f->vt->destroi_e_apaga(f);
}
