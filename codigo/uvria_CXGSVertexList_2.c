/* Lista gráfica, modos de mapeamento e formatos de vértice. */
#include "uvria_pontos.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_CXGSTexture.h"
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialVertex_2;
typedef struct {
    const void *const *vt;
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
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura;
    int opcao,capacidade;
    uint8_t *dados;
    const void *material_fonte;
    uvria_PreparacaoMaterial preparo;
    int material,total_trocas;
} uvria_VertexInit_2;
typedef struct {
    char nome[64 + UVRIA_PONTEIROS(1)];
    uint32_t hash, tipo;
    uint32_t tipos_texturas[4];
    char nomes_texturas[4][64];
    float brilho,cores[12];
    uint8_t desconhecido_18c[4];
    uint32_t formato;
    uint8_t desconhecido_194[0x24 + UVRIA_PONTEIROS(3)];
} uvria_MaterialVertex_2;
UVRIA_TAMANHO32(uvria_MaterialVertex_2,0x1b8);
UVRIA_LAYOUT32(uvria_MaterialVertex_2,formato,0x190);
UVRIA_LAYOUT32(uvria_VertexList_2,textura,0x14);
UVRIA_LAYOUT32(uvria_VertexList_2,buffer,0x3c);
UVRIA_LAYOUT32(uvria_VertexList_2,desloc_uv,0x48);
UVRIA_LAYOUT32(uvria_VertexList_2,escritos,0x53);
UVRIA_LAYOUT32(uvria_VertexList_2,cursor,0x60);
UVRIA_TAMANHO32(uvria_VertexList_2,0x64);
UVRIA_LAYOUT32(uvria_VertexInit_2,preparo,0x30);
UVRIA_LAYOUT32(uvria_VertexInit_2,material,0x68);
UVRIA_TAMANHO32(uvria_VertexInit_2,0x70);
UVRIA_TAMANHO32(uvria_TrocaMaterialVertex_2,8);
UVRIA_JOGO(_ZTV14CXGSVertexList) extern const void *const uvria_vt_CXGSVertexList[];
UVRIA_JOGO(glBindBuffer) extern void uvria_glBindBuffer(uint32_t,uint32_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t,uint32_t);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int,uvria_CXGSTexture *);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager19SetupMaterialStatesEtj) extern bool uvria_CXGSMaterialManager_SetupMaterialStates(void *,uint16_t,unsigned);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(void *,const uvria_MaterialVertex_2 *,bool,const uvria_PreparacaoMaterial *);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern uvria_MaterialVertex_2 *uvria_CXGSMaterial_cria_de(uvria_MaterialVertex_2 *,const void *);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_MaterialVertex_2 *uvria_CXGSMaterial_destroi(uvria_MaterialVertex_2 *);
UVRIA_JOGO(_Z41XGSGraphics_Android_GetMapBufferSupportedv) extern bool uvria_XGSGraphics_Android_GetMapBufferSupported(void);
UVRIA_JOGO(_Z40XGSGraphics_Android_GetVBOFallbackClientv) extern bool uvria_XGSGraphics_Android_GetVBOFallbackClient(void);
UVRIA_JOGO(_Z31XGSGraphics_CalculateVertexSizeiPiS_) extern int uvria_XGSGraphics_CalculateVertexSize(int,int *,int *);

/* _ZN14CXGSVertexList28Platform_RestoreRenderStatesEv @0038b88c
*/
void uvria_CXGSVertexList_Platform_RestoreRenderStates(uvria_VertexList_2 *este)
{
    if(este->modo_buffer!=3)uvria_glBindBuffer(0x8892,0);
}

/* _ZN14CXGSVertexList26Platform_SetupRenderStatesEi @0038b830
*/
void uvria_CXGSVertexList_Platform_SetupRenderStates(uvria_VertexList_2 *este,int material)
{
    if(este->modo_buffer!=3)uvria_glBindBuffer(0x8892,este->buffer);
    if(material==-1){
        uvria_XGSSetVertexShader(este->shader_vertice,4);
        uvria_XGSSetPixelShader(este->shader_pixel);
        if(este->textura)uvria_XGSSetTexture(0,este->textura);
    }
}

static int32_t bytes_vertices(int passo,int total)
{
    return (int32_t)((uint32_t)passo*(uint32_t)total);
}
static void mistura_vertex(int modo)
{
    switch(modo){
    case 0:uvria_glEnable(0xbe2);uvria_glBlendEquation(0x8006);uvria_glBlendFunc(0x302,0x303);break;
    case 1:uvria_glEnable(0xbe2);uvria_glBlendEquation(0x8006);uvria_glBlendFunc(1,1);break;
    case 2:uvria_glEnable(0xbe2);uvria_glBlendEquation(0x800b);uvria_glBlendFunc(1,1);break;
    case 3:uvria_glDisable(0xbe2);break;
    case 4:uvria_glEnable(0xbe2);uvria_glBlendEquation(0x8006);uvria_glBlendFunc(1,0x303);break;
    case 5:uvria_glEnable(0xbe2);uvria_glBlendEquation(0x8006);uvria_glBlendFunc(0x306,0);break;
    default:break;
    }
}
/* _ZN14CXGSVertexList11SetMaterialEi @003860d4
*/
void uvria_CXGSVertexList_SetMaterial(uvria_VertexList_2 *este,int material)
{
    if(material==-1)material=este->material;
    if(material!=-1)uvria_CXGSMaterialManager_SetupMaterialStates(uvria_XGS_pMtlL,(uint16_t)material,este->mistura==6?UINT32_MAX:~32u);
    mistura_vertex(este->mistura);
}
void uvria_CXGSVertexList_Platform_Initialise(uvria_VertexList_2 *,uvria_VertexInit_2 *);

uvria_VertexList_2 *uvria_CXGSVertexList_cria(uvria_VertexList_2 *este,uvria_VertexInit_2 *op)
{
    este->vt=uvria_vt_CXGSVertexList+2;
    este->shader_vertice=este->shader_pixel=-1;
    este->primitiva=op->primitiva;este->formato=0;este->textura=op->textura;este->opcao=op->opcao;este->ativo=1;
    este->modo_buffer=op->modo_buffer;este->dono_dados=este->dono_material=false;
    este->material=op->material;este->total_trocas=op->total_trocas;
    este->travado=false;este->bytes_usados=0;este->atributos=este->escritos=0;este->capacidade=op->capacidade;este->trocas=0;
    este->desloc_uv=este->desloc_cor=este->desloc_normal=este->desloc_posicao=0;
    este->tipo_uv=este->tipo_cor=este->tipo_normal=este->tipo_posicao=0;
    este->auxiliar=NULL;
    if(este->total_trocas>0){
        uint64_t n=(uint64_t)(uint32_t)este->total_trocas*sizeof *este->auxiliar;
        este->auxiliar=uvria_novo_vetor(n>UINT32_MAX?UINT32_MAX:(uint32_t)n,0,0);
    }
    if(op->material_fonte){
        uvria_MaterialVertex_2 m;
        uvria_CXGSMaterial_cria_de(&m,op->material_fonte);
        m.formato|=1;
        if(op->tipo_cor)m.formato|=0x10;
        if(op->tipo_normal)m.formato|=0x1000;
        if(op->tipo_tangente)m.formato|=0x100000;
        if(op->tipo_uv)m.formato|=0x1000100;
        este->formato=m.formato;
        este->material=(int)uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL,&m,true,&op->preparo);
        este->dono_material=true;
        uvria_CXGSMaterial_destroi(&m);
    }
    if(op->modo_buffer!=3&&!uvria_XGSGraphics_Android_GetMapBufferSupported()){
        este->modo_buffer=op->modo_buffer=uvria_XGSGraphics_Android_GetVBOFallbackClient()?3:4;
    }
    uvria_CXGSVertexList_Platform_Initialise(este,op);
    este->passo=uvria_XGSGraphics_CalculateVertexSize((int)este->formato,NULL,NULL);
    uint8_t *dados=op->dados;
    if(!dados&&(uint32_t)op->modo_buffer-3u<2){
        int32_t n=bytes_vertices(este->passo,este->capacidade);
        dados=uvria_novo_vetor(n<0?UINT32_MAX:(uint32_t)n,0,32);
        este->dono_dados=true;
    }
    este->dados=este->cursor=dados;
    este->mistura=6;
    return este;
}

UVRIA_JOGO(glGenBuffers) extern void uvria_glGenBuffers(int,uint32_t *);
UVRIA_JOGO(glBufferData) extern void uvria_glBufferData(uint32_t,intptr_t,const void *,uint32_t);
UVRIA_JOGO(glBufferSubData) extern void uvria_glBufferSubData(uint32_t,intptr_t,intptr_t,const void *);
UVRIA_JOGO(glMapBufferOES) extern uint8_t *uvria_glMapBufferOES(uint32_t,uint32_t);
UVRIA_JOGO(glUnmapBufferOES) extern uint8_t uvria_glUnmapBufferOES(uint32_t);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Z22XGSCreateShaderFromFVFj) extern int uvria_XGSCreateShaderFromFVF(uint32_t);
UVRIA_JOGO(XGSInternalIdentity) extern const uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);

/* _ZN14CXGSVertexList17SetupRenderStatesEPK12CXGSMatrix32ib @00385f24
*/
bool uvria_CXGSVertexList_SetupRenderStates(uvria_VertexList_2 *este,const uvria_CXGSMatrix32 *matriz,int material,bool usar_matriz)
{
    if(usar_matriz)uvria_XGSMatrix_SetWorldMatrix(matriz?matriz:&uvria_XGSInternalIdentity);
    if(material==-1)material=este->material;
    if(material!=-1&&!uvria_CXGSMaterialManager_SetupMaterialStates(uvria_XGS_pMtlL,(uint16_t)material,este->mistura==6?UINT32_MAX:~32u))return false;
    mistura_vertex(este->mistura);
    uvria_CXGSVertexList_Platform_SetupRenderStates(este,material);
    return true;
}
/* _ZN14CXGSVertexList4LockEv @0038b350
*/
void uvria_CXGSVertexList_Lock(uvria_VertexList_2 *este)
{
    if(este->modo_buffer==3)return;
    if(este->modo_buffer!=4&&este->dados){uvria_apaga_vetor(este->dados);este->dono_dados=false;}
    este->travado=true;
    if(este->modo_buffer==4)este->cursor=este->dados+este->bytes_usados;
    uvria_glBindBuffer(0x8892,este->buffer);
    if(este->modo_buffer==4){uvria_glBufferData(0x8892,bytes_vertices(este->passo,este->capacidade),NULL,0x88e8);return;}
    este->dados=uvria_glMapBufferOES(0x8892,0x88b9);
    este->cursor=este->dados+este->bytes_usados;
}
/* Fecha a escrita; em modo_buffer 4 os dados ficam na memória, nos outros o mapa do driver acaba. */
static bool fecha_escrita(uvria_VertexList_2 *este)
{
    bool copia=este->modo_buffer==4;
    if(!copia){uvria_glUnmapBufferOES(0x8892);uvria_glBindBuffer(0x8892,0);}
    este->travado=false;
    este->bytes_usados=(int)(este->cursor-este->dados);
    if(!copia)este->dados=NULL;
    return copia;
}
/* _ZN14CXGSVertexList6UnlockEv @0038b3fc
*/
void uvria_CXGSVertexList_Unlock_todos(uvria_VertexList_2 *este)
{
    if(este->modo_buffer==3||!fecha_escrita(este))return;
    uvria_glBufferData(0x8892,bytes_vertices(este->passo,este->capacidade),este->dados,0x88e8);
    uvria_glBindBuffer(0x8892,0);
}
/* _ZN14CXGSVertexList6UnlockEi @0038b48c
*/
void uvria_CXGSVertexList_Unlock(uvria_VertexList_2 *este,int total)
{
    if(este->modo_buffer==3||!fecha_escrita(este))return;
    uvria_glBufferSubData(0x8892,0,bytes_vertices(este->passo,total),este->dados);
    uvria_glBindBuffer(0x8892,0);
}
/* _ZN14CXGSVertexList19Platform_InitialiseER25CXGSVertexList_InitParams @0038b0c4
*/
void uvria_CXGSVertexList_Platform_Initialise(uvria_VertexList_2 *este,uvria_VertexInit_2 *op)
{
    static const uint8_t bytes_posicao[2]={4,8},bytes_normal[4]={0,4,8,12};
    static const uint16_t formato_normal[4]={0,0x3000,0x2000,0x1000};
    uint8_t passo=12;
    este->tipo_posicao=(uint8_t)op->tipo_posicao;
    if(op->tipo_posicao==0||op->tipo_posicao==1){este->formato|=op->tipo_posicao?2u:3u;passo=bytes_posicao[op->tipo_posicao];}
    else este->formato|=1u;
    este->atributos|=8;este->desloc_posicao=0;

    este->tipo_normal=(uint8_t)op->tipo_normal;
    if(op->tipo_normal>=1&&op->tipo_normal<=3){
        este->formato|=formato_normal[op->tipo_normal];este->atributos|=4;
        este->desloc_normal=passo;passo=(uint8_t)(passo+bytes_normal[op->tipo_normal]);
    }
    este->tipo_cor=(uint8_t)op->tipo_cor;
    if(op->tipo_cor>=1&&op->tipo_cor<=4){
        este->formato|=0x10;este->atributos|=2;
        este->desloc_cor=passo;passo=(uint8_t)(passo+4);
    }
    este->tipo_uv=(uint8_t)op->tipo_uv;
    if(op->tipo_uv>=1&&op->tipo_uv<=3){
        bool inteiro=op->tipo_uv==3;
        este->formato|=inteiro?0x1000100u:0x1000200u;este->atributos|=1;
        este->desloc_uv=passo;passo=(uint8_t)(passo+(inteiro?8:4));
    }
    este->tipo_tangente=(uint8_t)op->tipo_tangente;
    if(op->tipo_tangente==1){
        este->formato|=0x100000;este->atributos|=16;
        este->desloc_tangente=passo;passo=(uint8_t)(passo+12);
    }
    if(este->material==-1)este->shader_vertice=este->shader_pixel=uvria_XGSCreateShaderFromFVF(este->formato);
    if(op->modo_buffer!=0&&op->modo_buffer!=1&&op->modo_buffer!=2&&op->modo_buffer!=4)return;
    uvria_glGenBuffers(1,&este->buffer);
    uvria_glBindBuffer(0x8892,este->buffer);
    uvria_glBufferData(0x8892,bytes_vertices(passo,este->capacidade),NULL,op->modo_buffer?0x88e8:0x88e4);
    uvria_glBindBuffer(0x8892,0);
    uvria_glFlush();
}
