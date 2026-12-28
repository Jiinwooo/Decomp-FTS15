/* Cache de modelos e cálculo da esfera delimitadora a partir dos vértices. */
#include "uvria_pontos.h"
#include "uvria_fts15_libc.h"
#include <float.h>
typedef struct {
    uint8_t desconhecido_00[12];uint16_t total_vertices,total_faces,total_submateriais,total_uv;
    uint32_t desconhecido_14,flags;uvria_CXGSVector32 *posicoes,*normais;
    void *indices,*sub,*uv,*tangentes,*desconhecido_34,*cores;
} uvria_MalhaMgr_2;
typedef struct uvria_ModeloMgr_2 uvria_ModeloMgr_2;
typedef struct { void *destroi;void (*destroi_e_apaga)(uvria_ModeloMgr_2 *); } uvria_ModeloVtMgr_2;
struct uvria_ModeloMgr_2 {
    const uvria_ModeloVtMgr_2 *vt;
    int32_t passo; uint32_t formato;
    void **hw;
    uint8_t desconhecido_10[4];
    uint32_t passes,flags;
    int32_t modo,shader;
    bool compartilhado,instancia;
    uint8_t desconhecido_26[2];
    float tempo;
    uint32_t estado;
    float desconhecido_30;
    int32_t desconhecido_34;
    void **animacoes;
    uvria_CXGSMatrix32 **matrizes;
    float duracao,inverso;
    uint8_t repete,desconhecido_49[3];
    float escala;
    uint32_t desconhecido_50;
    int32_t quadros;
    float quadro;
    void *grupos;
    void **aux60,**aux64;
    bool dono_animacoes;
    uint8_t desconhecido_69[3];
    void *pesos;
    void **aux70;
    void *blend;
    uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)];
    uint16_t total,desconhecido_82,total_aux,desconhecido_86;
    uvria_MalhaMgr_2 **malhas;
    uint8_t desconhecido_8c[4];
    void *aux90,*aux94,*aux98;void *aux9c;
    uint8_t desconhecido_a0[12];
    void **auxac;
    void *auxb0;void *auxb4;void *auxb8;void *auxbc;
    uint32_t contagens[4];
    void *auxd0;
    uint32_t auxd4;
    void *auxd8;
    uint32_t bandeiras;
    float desconhecido_e0;uvria_CXGSVector32 minimo,maximo;float escalas[2];
    float vetores[2][4];
    float escalaA, vetorC[4], escalaB, vetorD[4], escalaC, vetorE[4], escalaD;
    float aux164;
    uint32_t aux168;
    void *aux16c;
    uint8_t desconhecido_170[12];
};


typedef struct {int estado,referencias;uvria_ModeloMgr_2 *modelo;uint32_t desconhecido_0c,hash;uint16_t primeiro_material,total_materiais;} uvria_EntradaMgrModelo_2;
typedef struct { _Alignas(void *) uint8_t bytes[sizeof(void *)==4?36:72]; } uvria_MutexMgrModelo_2;
UVRIA_LAYOUT32(uvria_ModeloMgr_2,malhas,0x88);
UVRIA_LAYOUT32(uvria_ModeloMgr_2,minimo,0xe4);
UVRIA_LAYOUT32(uvria_MalhaMgr_2,tangentes,0x30);
UVRIA_TAMANHO32(uvria_EntradaMgrModelo_2,24);
UVRIA_JOGO(_ZN13CModelManager8m_tCacheE) extern uvria_EntradaMgrModelo_2 uvria_CModelManager_m_tCache[1024];
UVRIA_JOGO(_ZN13CModelManager8m_tMutexE) extern uvria_MutexMgrModelo_2 uvria_CModelManager_m_tMutex;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_PK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_ponteiro(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
/* _ZN13CModelManager9FreeModelEP9CXGSModel @001855f8
 * Clang/ASan com cache de exatamente 1024 sem registro correspondente
 * rejeita leitura extra do mutante de limite 1025.
*/
void uvria_CModelManager_FreeModel(uvria_ModeloMgr_2 *este){
    uvria_XGSMutex_Lock(&uvria_CModelManager_m_tMutex);
    for(unsigned i=0;i<este->total;i++){
        uvria_MalhaMgr_2 *m=este->malhas[i];
        if(m->tangentes){uvria_apaga_vetor(m->tangentes);m->tangentes=NULL;}
    }
    for(int i=0;i<1024;i++){
        uvria_EntradaMgrModelo_2 *e=&uvria_CModelManager_m_tCache[i];
        if(e->estado!=2||e->modelo!=este)continue;
        e->referencias=(int)((uint32_t)e->referencias-1u);
        if(!e->referencias){
            if(este)este->vt->destroi_e_apaga(este);
            e->estado=0;
        }
        break;
    }
    uvria_XGSMutex_Unlock(&uvria_CModelManager_m_tMutex);
}
/* _ZN13CModelManager23CalculateBoundingSphereEP9CXGSModelR12CXGSVector32RfS4_PK12CXGSMatrix32 @00185b6c
 * Só falta fallback de sqrtf com NaN, sem geometria válida finita que o acione.
*/
void uvria_CModelManager_CalculateBoundingSphere(uvria_ModeloMgr_2 *este,uvria_CXGSVector32 *centro,float *raio,float *altura,const uvria_CXGSMatrix32 *matriz){
    if(!este->malhas)return;
    *altura=-FLT_MAX;
    uvria_CXGSVector32 min={FLT_MAX,FLT_MAX,FLT_MAX},max={-FLT_MAX,-FLT_MAX,-FLT_MAX};
    for(unsigned i=0;i<este->total;i++){
        const uvria_MalhaMgr_2 *m=este->malhas[i];
        for(unsigned j=0;j<m->total_vertices;j++){
            uvria_CXGSVector32 v=m->posicoes[j];
            if(max.x<v.x)max.x=v.x;
            if(max.y<v.y)max.y=v.y;
            if(max.z<v.z)max.z=v.z;
            if(v.x<min.x)min.x=v.x;
            if(v.y<min.y)min.y=v.y;
            if(v.z<min.z)min.z=v.z;
            if(*altura<v.y)*altura=v.y;
        }
        este->minimo=min;este->maximo=max;
    }
    *centro=(uvria_CXGSVector32){(min.x+max.x)*0.5f,(min.y+max.y)*0.5f,(min.z+max.z)*0.5f};
    if(matriz)uvria_VectorMatrixMultiply_ponteiro(centro,centro,matriz);
    float x=(max.x-min.x)*0.5f,y=(max.y-min.y)*0.5f,z=(max.z-min.z)*0.5f;
    *raio=sqrtf((y*y+x*x)+z*z);
}
