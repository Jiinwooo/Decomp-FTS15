/* Lista circular de vértices; layout nativo e propriedade dos buffers. */
#include "uvria_pontos.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_CXGSTexture.h"
typedef struct uvria_VertexRing_2 uvria_VertexRing_2;
typedef struct { void (*destroi)(uvria_VertexRing_2*); void (*apaga)(uvria_VertexRing_2*); void (*Empty)(uvria_VertexRing_2*); int (*insert)(uvria_VertexRing_2*,uint16_t*,int,const uvria_CXGSMatrix32*); bool (*at_end)(const uvria_VertexRing_2*); uint8_t *(*reserve)(uvria_VertexRing_2*,int); void (*remove)(uvria_VertexRing_2*,int); int (*add)(uvria_VertexRing_2*); } uvria_RingVT;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialVertex_2;
typedef struct {
    const uvria_RingVT *vt;
    int shader_vertice,shader_pixel,primitiva;
    uint32_t formato;
    uvria_CXGSTexture *textura;
    int mistura,opcao;
    uint8_t ativo,desconhecido_21[3];
    int modo_buffer;
    bool dono_dados,dono_material;
    uint8_t desconhecido_2a[2];
    int material,total_trocas;
    uvria_TrocaMaterialVertex_2 *auxiliar;
    int trocas;
    uint32_t buffer;
    bool travado;
    uint8_t desconhecido_41[3];
    int bytes_usados;
    uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo;
    uint8_t *dados,*cursor;
} uvria_VertexList_2;

struct uvria_VertexRing_2 {
    uvria_VertexList_2 base;
    uint8_t *marcadores,*inicio_extra,*fim_extra;
};
UVRIA_TAMANHO32(uvria_VertexList_2,0x64);
UVRIA_LAYOUT32(uvria_VertexRing_2,marcadores,0x64);
UVRIA_LAYOUT32(uvria_VertexRing_2,inicio_extra,0x68);
UVRIA_TAMANHO32(uvria_VertexRing_2,0x70);
UVRIA_JOGO(_ZTV19CXGSVertexList_Ring) extern const void *const uvria_vt_CXGSVertexList_Ring[];
UVRIA_JOGO(_ZTV14CXGSVertexList) extern const void *const uvria_vt_CXGSVertexList[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *,uint16_t);


/* _ZN19CXGSVertexList_RingD1Ev @00386b90
 * Prova Clang suplementar com deleção sintética observa vtable Ring+2 durante
 * descarte dos marcadores e base+2 durante descarte dos dados. O mutante
 * Ring+3, não observável pelo dublê, reprova nessa prova.
*/
uvria_VertexRing_2 *uvria_CXGSVertexList_Ring_destroi(uvria_VertexRing_2 *este)
{
    este->base.vt=(const uvria_RingVT *)(uvria_vt_CXGSVertexList_Ring+2);
    if(este->marcadores)uvria_apaga_vetor(este->marcadores);
    este->base.vt=(const uvria_RingVT *)(uvria_vt_CXGSVertexList+2);
    if(este->base.dono_dados){
        if(este->base.dados)uvria_apaga_vetor(este->base.dados);
        este->base.dados=NULL;
    }
    if(este->base.dono_material)
        uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL,(uint16_t)este->base.material);
    if(este->base.auxiliar){
        uvria_apaga_vetor(este->base.auxiliar);
        este->base.auxiliar=NULL;
    }
    return este;
}

UVRIA_JOGO(_ZN14CXGSVertexList21InsertIntoDisplayListEPtiPK12CXGSMatrix32) extern int uvria_CXGSVertexList_InsertIntoDisplayList(uvria_VertexList_2*,uint16_t*,int,const uvria_CXGSMatrix32*);
UVRIA_JOGO(_ZN14CXGSVertexList17SetupRenderStatesEPK12CXGSMatrix32ib) extern bool uvria_CXGSVertexList_SetupRenderStates(uvria_VertexList_2*,const uvria_CXGSMatrix32*,int,bool);
UVRIA_JOGO(_Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii) extern void uvria_XGSGraphics_DrawVolatileArray(int,int,int,void*,int,void*,int,int);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void*,uint16_t);
UVRIA_JOGO(_ZN14CXGSVertexList28Platform_RestoreRenderStatesEv) extern void uvria_CXGSVertexList_Platform_RestoreRenderStates(uvria_VertexList_2*);
static bool estado_valido(uvria_VertexRing_2 *este){
    if(!este->base.dados||!este->base.cursor||este->base.passo<=0||este->base.capacidade<=0||!este->marcadores)return false;
    uint64_t bytes=(uint64_t)(uint32_t)este->base.passo*(uint32_t)este->base.capacidade;
    uintptr_t d=(uintptr_t)este->base.dados,c=(uintptr_t)este->base.cursor;
    return c>=d && bytes<=INT32_MAX && (uint64_t)(c-d)<=bytes && (c-d)%(uint32_t)este->base.passo==0;
}
static bool compacta(uvria_VertexRing_2 *este){
 int cap=este->base.capacidade, i=cap;
 if(cap<=0){return false;}
 while(--i>0 && !este->marcadores[i]){}
 if(i==0){este->base.vt->Empty(este);return false;}
 uint8_t *origem=este->base.dados+este->base.passo*(i+1);
 int restantes=cap-i-1;
 if(restantes){memmove(este->base.dados,origem,este->base.passo*restantes);memset(este->marcadores,0,restantes);}
 uint8_t *cursor=este->base.dados+este->base.passo*restantes;
 este->base.cursor=cursor;este->inicio_extra=cursor;este->fim_extra=origem;
 return true;
}
/* A original lê marcadores[capacidade] antes de testar o fim. O construtor
 * aloca exatamente capacidade bytes e esse valor terminal não altera o ramo,
 * portanto teste o fim antes da leitura; mantenha as demais etapas. */
static void ajusta(uvria_VertexRing_2 *este){
 int i=(este->base.cursor-este->base.dados)/este->base.passo;
 if(!este->marcadores[i]){
   while(i<este->base.capacidade && (++i==este->base.capacidade || !este->marcadores[i])){}
   if(i==este->base.capacidade){este->inicio_extra=NULL;este->fim_extra=NULL;}
   else este->inicio_extra=este->base.dados+este->base.passo*(i+1);
 }else este->marcadores[i]=0;
}
/* _ZN19CXGSVertexList_Ring15AddElementStartEv @00386dac
*/
int uvria_CXGSVertexList_Ring_AddElementStart(uvria_VertexRing_2 *este){
 if(este->base.escritos)return 1;
 if(!estado_valido(este))return 1;
 if((este->base.cursor-este->base.dados)/este->base.passo==este->base.capacidade&&!compacta(este))return 1;
 ajusta(este);
 uint8_t *fim=este->base.cursor+este->base.passo;
 este->fim_extra=(uintptr_t)fim>(uintptr_t)este->fim_extra?fim:este->fim_extra;
 return 1;
}
/* _ZN19CXGSVertexList_Ring13ReserveVertexEi @00387020
*/
uint8_t *uvria_CXGSVertexList_Ring_ReserveVertex(uvria_VertexRing_2 *este,int n){
 if(!estado_valido(este)||n<0||n>este->base.capacidade)return NULL;
 if((este->base.cursor-este->base.dados)/este->base.passo > este->base.capacidade-n && !compacta(este))return este->base.cursor;
 int livres=este->base.capacidade-(int)((este->base.cursor-este->base.dados)/este->base.passo);
 if(n>livres)return NULL;
 if(!livres)return este->base.cursor;
 ajusta(este);
 uint8_t *inicio=este->base.cursor,*fim=inicio+este->base.passo*n;
 este->fim_extra=(uintptr_t)fim>(uintptr_t)este->fim_extra?fim:este->fim_extra;
 este->base.cursor=fim;return inicio;
}
/* _ZN19CXGSVertexList_Ring21InsertIntoDisplayListEPtiPK12CXGSMatrix32 @00386ca0
*/
int uvria_CXGSVertexList_Ring_InsertIntoDisplayList(uvria_VertexRing_2 *este,uint16_t *indices,int quantidade,const uvria_CXGSMatrix32 *matriz){
 (void)quantidade;
 int r=uvria_CXGSVertexList_InsertIntoDisplayList(&este->base,NULL,0,NULL);
 if(!este->fim_extra||!este->inicio_extra||!este->base.passo)return r;
 int n=(este->fim_extra-este->inicio_extra)/este->base.passo;
 if(n<1)return r;
 if((r!=1||este->base.material!=-1)&&!uvria_CXGSVertexList_SetupRenderStates(&este->base,matriz,-1,true))return r;
 uvria_XGSGraphics_DrawVolatileArray(este->base.primitiva,este->base.formato|(indices?0x10010000:0x10000000),n,NULL,n,este->inicio_extra,este->base.passo,-1);
 if(este->base.material!=-1)uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL,(uint16_t)este->base.material);
 uvria_CXGSVertexList_Platform_RestoreRenderStates(&este->base);return 1;
}
