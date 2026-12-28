/* Gerência de materiais e lista livre, com mutex no tamanho nativo. */
#include "uvria_CXGSMaterialManager.h"
typedef struct uvria_MaterialMgr_2 uvria_MaterialMgr_2;
struct uvria_MaterialMgr_2 {
    uvria_MaterialMgr_2 *proximo;
    uint8_t desconhecido_04[60];
    uint32_t ativo;
    uint8_t desconhecido_44[0x198-0x44];
    uintptr_t compartilhado;
    bool recursos;
    uint8_t desconhecido_19d;
    uint16_t texturas[4];
    uint8_t desconhecido_1a6[10];
    uintptr_t estado,desconhecido_1b4;
};
typedef struct {
    uvria_MaterialMgr_2 *memoria,*livre;
    uint32_t tamanho,total;
    int32_t ocupados;
    bool proprio;
} uvria_PoolMgr_2;
typedef unsigned (*uvria_PreparaMgr_2)(uint16_t,uvria_MaterialMgr_2 *,void *);
typedef void (*uvria_RestauraMgr_2)(uint16_t,uvria_MaterialMgr_2 *,void *);
typedef uint16_t (*uvria_TrocaMgr_2)(uint16_t,uvria_MaterialMgr_2 *,void *);
typedef struct { uvria_RestauraMgr_2 antes; void *ctx_antes; uvria_RestauraMgr_2 depois;void *ctx_depois;uintptr_t desconhecido_10;uint32_t *material;uint8_t desconhecido_18[32 + UVRIA_PONTEIROS(1)]; } uvria_PrepMgr_2;
typedef struct { _Alignas(void *) uint8_t bytes[sizeof(void *)==4?36:72]; } uvria_MutexMgr_2;
typedef struct {
    uint16_t capacidade,usados;
    uvria_PoolMgr_2 *pool;
    uvria_MaterialMgr_2 *materiais;
    uvria_PreparaMgr_2 preparar;void *ctx_preparar;
    uvria_RestauraMgr_2 restaurar;void *ctx_restaurar;
    uvria_TrocaMgr_2 trocar;void *ctx_trocar;
    uvria_MutexMgr_2 mutex;
    int32_t atual;
} uvria_GestorMaterial_2;
typedef struct {float v[4];} uvria_ConstMaterial_2;
UVRIA_LAYOUT32(uvria_MaterialMgr_2,ativo,0x40);
UVRIA_LAYOUT32(uvria_MaterialMgr_2,compartilhado,0x198);
UVRIA_LAYOUT32(uvria_MaterialMgr_2,texturas,0x19e);
UVRIA_LAYOUT32(uvria_MaterialMgr_2,estado,0x1b0);
UVRIA_TAMANHO32(uvria_MaterialMgr_2,0x1b8);
UVRIA_TAMANHO32(uvria_PoolMgr_2,0x18);
UVRIA_LAYOUT32(uvria_GestorMaterial_2,mutex,0x24);
UVRIA_LAYOUT32(uvria_GestorMaterial_2,atual,0x48);
UVRIA_LAYOUT32(uvria_PrepMgr_2,material,0x14);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN10CXGSMatLib13ApplyMaterialEPK12CXGSMaterial) extern bool uvria_CXGSMatLib_ApplyMaterial(const uvria_MaterialMgr_2 *);
UVRIA_JOGO(_ZN12CXGSMaterial5ApplyEj) extern void uvria_CXGSMaterial_Apply(uvria_MaterialMgr_2 *,uint32_t);
UVRIA_JOGO(_ZN12CXGSMaterial16ReleaseResourcesEv) extern void uvria_CXGSMaterial_ReleaseResources(uvria_MaterialMgr_2 *);
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_ConstMaterial_2 uvria_g_vMaterialAmbient;
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_ConstMaterial_2 *,unsigned);
UVRIA_JOGO(_Z22XGSSetRenderStateBlocki) extern void uvria_XGSSetRenderStateBlock(int);

/* _ZN19CXGSMaterialManager19SetupMaterialStatesEtj @00399aa8
 * Os quatro componentes da fonte branco são 1, portanto trocar
 * o índice da fonte é equivalente. Cada mutante que troca o
 * índice de destino foi reprovado em ensaio de 800 casos.
*/
bool uvria_CXGSMaterialManager_SetupMaterialStates(uvria_GestorMaterial_2 *este,uint16_t id,uint32_t mascara)
{
    if(id==UINT16_MAX){
        const uvria_ConstMaterial_2 branco={{1,1,1,1}};
        uvria_XGSSetShaderConstant(0x19,&branco,1);
        uvria_g_vMaterialAmbient.v[0]=branco.v[0];
        uvria_g_vMaterialAmbient.v[1]=branco.v[1];
        uvria_g_vMaterialAmbient.v[2]=branco.v[2];
        uvria_XGSSetShaderConstant(0x18,&uvria_g_vMaterialAmbient,1);
        uvria_XGSSetShaderConstant(0x1a,&branco,1);
        uvria_XGSSetRenderStateBlock(3);
        return true;
    }
    uvria_MaterialMgr_2 *m=&este->materiais[id];
    if(este->trocar){
        uint16_t novo=este->trocar(id,m,este->ctx_trocar);
        if(novo!=id){id=novo;m=&este->materiais[id];}
    }
    if(!uvria_CXGSMatLib_ApplyMaterial(m)){
        bool ok=true;
        if(este->preparar){
            mascara &= este->preparar(id,m,este->ctx_preparar);
            ok=(mascara>>31)!=0;
            mascara &= 0x7fffffffu;
        }
        if(mascara)uvria_CXGSMaterial_Apply(m,mascara);
        if(!ok)return false;
    }
    este->atual=id;
    return true;
}

/* _ZN19CXGSMaterialManager16ReleaseMaterialsEv @00399614
*/
void uvria_CXGSMaterialManager_ReleaseMaterials(uvria_GestorMaterial_2 *este)
{
    uvria_XGSMutex_Lock(&este->mutex);
    for(unsigned i=0;i<este->capacidade;i++){
        uint16_t id=(uint16_t)i;
        if(!este->materiais[i].ativo||id==UINT16_MAX||!este->materiais[id].ativo)continue;
        uvria_CXGSMaterial_ReleaseResources(&este->materiais[id]);
        este->materiais[id].ativo=0;
        uvria_XGSMutex_Lock(&este->mutex);
        uvria_MaterialMgr_2 *m=&este->materiais[id];
        m->proximo=este->pool->livre;
        este->pool->livre=m;
        este->pool->ocupados--;
        este->usados--;
        uvria_XGSMutex_Unlock(&este->mutex);
    }
    uvria_XGSMutex_Unlock(&este->mutex);
}

typedef struct { uint32_t tamanho_do_item,quantos; uvria_MaterialMgr_2 itens[]; } uvria_ListaMgr_2;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN8XGSMutexC1EPKc12EXGSProtocol) extern void *uvria_XGSMutex_cria(void *,const char *,int);
UVRIA_JOGO(_ZN12CXGSMaterialC2Ev) extern uvria_MaterialMgr_2 *uvria_CXGSMaterial_cria(uvria_MaterialMgr_2 *);
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager22IncreaseReferenceCountEi) extern void uvria_CXGSTextureManager_IncreaseReferenceCount(void *,int);
UVRIA_JOGO(_ZN12CXGSMaterial15CreateResourcesERK16CXGSMatSetupDatab) extern uint32_t uvria_CXGSMaterial_CreateResources(uvria_MaterialMgr_2 *,const uvria_PrepMgr_2 *,bool);

/* _ZN19CXGSMaterialManagerC2Et @00399440 : a original também sabe alocar a memória da lista livre, mas aqui ela é sempre a dos próprios materiais
*/
uvria_GestorMaterial_2 *uvria_CXGSMaterialManager_cria(uvria_GestorMaterial_2 *este,uint16_t capacidade)
{
    este->capacidade=capacidade;este->usados=0;
    este->pool=NULL;este->materiais=NULL;
    este->preparar=NULL;este->ctx_preparar=NULL;
    este->restaurar=NULL;este->ctx_restaurar=NULL;
    este->trocar=NULL;este->ctx_trocar=NULL;
    uvria_XGSMutex_cria(&este->mutex,NULL,0);
    este->atual=UINT16_MAX;
    uvria_ListaMgr_2 *lista=uvria_novo_vetor((uint32_t)(sizeof *lista+capacidade*sizeof *lista->itens),0,0);
    lista->tamanho_do_item=sizeof *lista->itens;lista->quantos=capacidade;
    for(unsigned i=0;i<capacidade;i++)uvria_CXGSMaterial_cria(&lista->itens[i]);
    este->materiais=lista->itens;
    memset(lista->itens,0,capacidade*sizeof *lista->itens);
    uvria_PoolMgr_2 *pool=uvria_novo(sizeof *pool,0,0);
    pool->tamanho=sizeof *lista->itens;pool->total=capacidade;pool->ocupados=0;pool->proprio=false;
    pool->memoria=pool->livre=lista->itens;
    for(unsigned i=0;i<capacidade;i++)lista->itens[i].proximo=i+1<capacidade?&lista->itens[i+1]:NULL;
    este->pool=pool;
    return este;
}
/* _ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData @0039970c
*/
uint16_t uvria_CXGSMaterialManager_AddMaterial(uvria_GestorMaterial_2 *este,const uvria_MaterialMgr_2 *modelo,bool carregar,const uvria_PrepMgr_2 *cfg)
{
    uvria_XGSMutex_Lock(&este->mutex);
    uvria_MaterialMgr_2 *m=este->pool->livre;
    if(!m){uvria_XGSMutex_Unlock(&este->mutex);return UINT16_MAX;}
    este->pool->livre=m->proximo;este->pool->ocupados++;
    uint16_t id=(uint16_t)(m-este->materiais);
    memcpy(m,modelo,sizeof *m);
    if(!m->compartilhado)
        for(size_t i=0;i<sizeof m->texturas/sizeof *m->texturas;i++)
            if(m->texturas[i]!=UINT16_MAX)uvria_CXGSTextureManager_IncreaseReferenceCount(uvria_XGS_pTex,m->texturas[i]);
    este->usados++;
    uvria_XGSMutex_Unlock(&este->mutex);
    m->estado=0;
    if(cfg->antes)cfg->antes(id,m,cfg->ctx_antes);
    if(carregar){
        m->recursos=false;
        uint32_t erro=uvria_CXGSMaterial_CreateResources(m,cfg,false);
        if(erro&&cfg->material)*cfg->material=erro;
    }
    if(cfg->depois)cfg->depois(id,m,cfg->ctx_depois);
    return id;
}
