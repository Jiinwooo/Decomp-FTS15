/* Quads de brilho, orientação pela câmera e instância do gerenciador. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
typedef struct { uvria_CXGSVector32 cantos[4];uvria_CXGSVertexList *lista;int32_t capacidade,usados; } uvria_GlareManager_2;
UVRIA_TAMANHO32(uvria_GlareManager_2,0x3c);
typedef struct { float r,g,b,a; } uvria_CorGlare_2;
typedef struct { uvria_CXGSVector32 pos;uint32_t cor;float u,v; } uvria_VerticeGlare_2;
UVRIA_TAMANHO_FIXO(uvria_VerticeGlare_2,24);
typedef struct {float v[4];} uvria_ConstGlare_2;
typedef struct {
    uint8_t desconhecido_00[0x1c];uint16_t texturas;char caminho[64];uint8_t desconhecido_5e[0xc0];char nome[64];uint8_t desconhecido_15e[10];
} uvria_MaterialFonteGlare_2;
UVRIA_TAMANHO_FIXO(uvria_MaterialFonteGlare_2,0x168);
typedef struct {
    void *antes,*ctx_antes,*depois,*ctx_depois;
    uintptr_t desconhecido_10;void *material;uvria_OpcoesTextura opcoes;
} uvria_PreparoGlare_2;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialGlare_2;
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
    uvria_TrocaMaterialGlare_2 *auxiliar;
    int trocas;
    uint32_t buffer;
    bool travado;
    uint8_t desconhecido_41[3];
    int bytes_usados;
    uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo;
    uint8_t *dados,*cursor;
} uvria_VertexListGlare_2;
UVRIA_TAMANHO32(uvria_VertexListGlare_2,0x64);
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura;int opcao,capacidade;
    uint8_t *dados;const uvria_MaterialFonteGlare_2 *material_fonte;
    uvria_PreparoGlare_2 preparo;int material,total_trocas;
} uvria_VertexInitGlare_2;
UVRIA_TAMANHO32(uvria_VertexInitGlare_2,0x70);
UVRIA_LAYOUT32(uvria_VertexInitGlare_2,material,0x68);
UVRIA_JOGO(_ZN16CGfxGlareManager13ms_pInstanaceE) extern uvria_GlareManager_2 *uvria_CGfxGlareManager_ms_pInstanace;
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z21MakeZRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeZRotationMatrix32(float);
UVRIA_JOGO(_Z20MatrixMultiply32_4x3R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32_4x3(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_ConstGlare_2 *,unsigned);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_VertexListGlare_2 *uvria_CXGSVertexList_cria(uvria_VertexListGlare_2 *,uvria_VertexInitGlare_2 *);

static unsigned cor_byte(float x)
{
    float y=x*255.0f;
    if(!(y>0))return 0;
    if(y>=255.0f)return 255;
    return (unsigned)y;
}
/* _ZN16CGfxGlareManager8AddGlareEP12CXGSVector32R10CXGSColourfi @0016c384 : retorno void, os dois chamadores em CGfxFloodLights::Render sobrescrevem r0 sem ler o resultado. Provas dirigidas incluem ordem dos seis vértices, UV, saturação e o valor 1/255 que rejeita mutante do limiar de brilho.
*/
void uvria_CGfxGlareManager_AddGlare(uvria_GlareManager_2 *este,const uvria_CXGSVector32 *pos,const uvria_CorGlare_2 *cor,float escala,int tipo)
{
    if(este->usados>=este->capacidade)return;
    uint32_t c=cor_byte(cor->r)|(cor_byte(cor->g)<<8)|(cor_byte(cor->b)<<16)|(cor_byte(cor->a)<<24);
    uvria_VerticeGlare_2 *v=este->lista->vt->ReserveVertex(este->lista,6);
    float u=(float)tipo*0.5f,u2=(float)(int32_t)((uint32_t)tipo+1u)*0.5f;
    static const uint8_t indices[]={2,1,0,2,0,3};
    for(int i=0;i<6;i++){
        unsigned k=indices[i];const uvria_CXGSVector32 *p=&este->cantos[k];
        v[i].pos=(uvria_CXGSVector32){pos->x+p->x*escala,pos->y+p->y*escala,pos->z+p->z*escala};
        v[i].cor=c;v[i].u=(k==1||k==2)?u2:u;v[i].v=(k==0||k==1)?1.0f:0.0f;
    }
    ++este->usados;
}
/* _ZN16CGfxGlareManager6RenderEv @0016c79c
*/
void uvria_CGfxGlareManager_Render(uvria_GlareManager_2 *este)
{
    if(!este->usados)return;
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(0);
    const uvria_ConstGlare_2 c={{1.0f,1.0f,1.0f,1.0f}};
    uvria_XGSSetShaderConstant(0x1c,&c,1);
    este->lista->vt->InsertIntoDisplayList(este->lista,NULL,0,NULL);
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(1);uvria_glDisable(0xbe2);
}
/* _ZN16CGfxGlareManager12PrepareFrameEv @0016c5dc
*/
void uvria_CGfxGlareManager_PrepareFrame(uvria_GlareManager_2 *este)
{
    uvria_CXGSMatrix32 m=uvria_CXGSCamera_s_tViewMatrix;
    float angulo=m.m[0][0]*3.1415927410125732f*0.5f;
    m.m[3][0]=m.m[3][1]=m.m[3][2]=0;
    m=uvria_MakeMatrix32Inverse(&m);
    uvria_CXGSMatrix32 rot=uvria_MakeZRotationMatrix32(angulo),saida;
    uvria_MatrixMultiply32_4x3(&saida,&m,&rot);
    const uvria_CXGSVector32 v[4]={{-0.5f,-0.5f,0},{0.5f,-0.5f,0},{0.5f,0.5f,0},{-0.5f,0.5f,0}};
    for(int i=0;i<4;i++)uvria_VectorMatrixMultiply_4x3(&este->cantos[i],&v[i],&saida);
    este->lista->vt->Empty(este->lista);este->usados=0;
}
/* _ZN16CGfxGlareManager11GetInstanceEv @0016c830 : falta apenas canário 0x16c9c4. Complemento com descritor de construtor tratado como entrada em cópia temporária, 100 casos iguais e mutante de quantidade de texturas rejeitado.
*/
uvria_GlareManager_2 *uvria_CGfxGlareManager_GetInstance(void)
{
    uvria_GlareManager_2 *g=uvria_CGfxGlareManager_ms_pInstanace;
    if(!g){
        g=uvria_novo(sizeof *g,0,0);
        g->lista=NULL;g->capacidade=192;g->usados=0;
        uvria_VertexInitGlare_2 a={0};
        a.primitiva=4;a.tipo_uv=3;a.tipo_cor=4;a.tipo_posicao=2;a.modo_buffer=3;a.opcao=0x3f800000;a.capacidade=1152;
        uvria_CXGSTexLoadOptions_cria(&a.preparo.opcoes);a.material=-1;
        uvria_MaterialFonteGlare_2 material={0};material.texturas=1;
        memcpy(material.nome,"basic_additive",sizeof "basic_additive");
        memcpy(material.caminho,"PKG:Data/models/SpecialFX/Glare1.bmp",sizeof "PKG:Data/models/SpecialFX/Glare1.bmp");
        a.material_fonte=&material;
        g->lista=(uvria_CXGSVertexList *)uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_VertexListGlare_2),0,0),&a);
        uvria_CGfxGlareManager_ms_pInstanace=g;
    }
    return g;
}
