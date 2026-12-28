/* Personagem: leiaute nativo dos modelos, animação e atlas. */
#include "uvria_pontos.h"
extern int strcmp(const char *,const char *);
typedef struct { uint32_t modo; int32_t quantidade; uint32_t offset_indices; } uvria_DesenhoModel_2;
typedef struct { uint16_t marcas,material; int32_t total; uvria_DesenhoModel_2 *desenhos; } uvria_GrupoMaterialModel_2;
typedef struct {
    uint16_t instancia;
    uint8_t desconhecido_02[14];
    uint32_t flags;
    uint8_t desconhecido_14[32];
    void *descritor;
    int32_t total_grupos;
    uvria_GrupoMaterialModel_2 *grupos;
    uint16_t passo,marcas;
    uint32_t id_vbo,id_ibo;
    uvria_CXGSMatrix32 matriz;
    float constantes[4];
    float *vertices;
} uvria_MalhaHW_2;
typedef struct {
    uint8_t desconhecido_00[12];
    uint16_t total_vertices, total_faces,total_submateriais,total_uv;
    uint32_t desconhecido_14,flags;
    uvria_CXGSVector32 *posicoes,*normais;
    void *desconhecido_24,*desconhecido_28; uvria_CXGSVector32x2 *uv; void *tangentes,*desconhecido_34,*cores;
} uvria_MalhaModelo_2;
typedef struct { uint8_t ossos[4]; float pesos[4]; uvria_CXGSVector32 outros[3]; } uvria_PesoVertice_2;
typedef struct { uint8_t desconhecido_00[8]; uvria_PesoVertice_2 *vertices; } uvria_MapaPesos_2;
typedef struct { uint16_t *contagens; uint16_t total,desconhecido_06; } uvria_GrupoMatrizes_2;
typedef struct uvria_AnimHeaderModel_2 uvria_AnimHeaderModel_2;
/* Registros estendidos: ponteiros liberados pelo destrutor original. */
typedef struct { uint8_t desconhecido_00[0x2c]; void *dadosA,*dadosB; uint32_t desconhecido_34; } uvria_ExtA_2;
typedef struct { uint8_t desconhecido_00[0x48]; void *dadosA,*dadosB,*dadosC; uint32_t desconhecido_54; } uvria_ExtB_2;
typedef struct { uint8_t desconhecido_00[0x24]; void *dados; uint32_t desconhecido_28; } uvria_ExtC_2;
typedef struct { uint8_t desconhecido_00[0x28]; void *dadosA,*dadosB; uint32_t desconhecido_30; } uvria_ExtD_2;
/* Markup é o bloco de 8 bytes seguido dos 0x54 bytes lidos do arquivo. */
typedef struct { uint32_t tipo,tamanho; uint8_t conteudo[0x54]; } uvria_MarcacaoModel_2;
UVRIA_TAMANHO32(uvria_ExtA_2,0x38);
UVRIA_TAMANHO32(uvria_ExtB_2,0x58);
UVRIA_TAMANHO32(uvria_ExtC_2,0x2c);
UVRIA_TAMANHO32(uvria_ExtD_2,0x34);
UVRIA_TAMANHO_FIXO(uvria_MarcacaoModel_2,0x5c);
typedef struct {
    void *vt;
    int32_t passo; uint32_t formato;
    uvria_MalhaHW_2 **hw;
    uint8_t desconhecido_10[4];
    uint32_t passes,flags;
    int32_t modo,shader;
    bool compartilhado,instancia;
    uint8_t desconhecido_26[2];
    float tempo;
    uint32_t estado;
    float desconhecido_30;
    int32_t desconhecido_34;
    uvria_AnimHeaderModel_2 **animacoes;
    uvria_CXGSMatrix32 **matrizes;
    float duracao,inverso;
    uint8_t repete,desconhecido_49[3];
    float escala;
    uint32_t desconhecido_50;
    int32_t quadros;
    float quadro;
    uvria_GrupoMatrizes_2 *grupos;
    void **aux60,**aux64;
    bool dono_animacoes;
    uint8_t desconhecido_69[3];
    uvria_MapaPesos_2 *pesos;
    void **aux70;
    void *blend;
    uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)];
    uint16_t total,desconhecido_82,total_aux,desconhecido_86;
    uvria_MalhaModelo_2 **malhas;
    uint8_t desconhecido_8c[4];
    void *aux90,*aux94,*aux98;uvria_MarcacaoModel_2 *aux9c;
    uint8_t desconhecido_a0[12];
    void **auxac;
    uvria_ExtA_2 *auxb0;uvria_ExtB_2 *auxb4;uvria_ExtC_2 *auxb8;uvria_ExtD_2 *auxbc;
    uint32_t contagens[4];
    void *auxd0;
    uint32_t auxd4;
    void *auxd8;
    uint32_t bandeiras;
    float limites[7],escalas[2];
    float vetores[2][4];
    float escalaA, vetorC[4], escalaB, vetorD[4], escalaC, vetorE[4], escalaD;
    float aux164;
    uint32_t aux168;
    void *aux16c;
    uint8_t desconhecido_170[12];
} uvria_Modelo_2;
UVRIA_LAYOUT32(uvria_Modelo_2,hw,0xc);
UVRIA_LAYOUT32(uvria_Modelo_2,matrizes,0x3c);
UVRIA_LAYOUT32(uvria_Modelo_2,grupos,0x5c);
UVRIA_LAYOUT32(uvria_Modelo_2,pesos,0x6c);
UVRIA_LAYOUT32(uvria_Modelo_2,total,0x80);
UVRIA_LAYOUT32(uvria_Modelo_2,malhas,0x88);
UVRIA_LAYOUT32(uvria_Modelo_2,bandeiras,0xdc);
UVRIA_LAYOUT32(uvria_Modelo_2,aux164,0x164);
UVRIA_LAYOUT32(uvria_Modelo_2,aux16c,0x16c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,descritor,0x34);
UVRIA_LAYOUT32(uvria_MalhaHW_2,grupos,0x3c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,matriz,0x4c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,vertices,0x9c);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,normais,0x20);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,uv,0x2c);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,cores,0x38);
UVRIA_TAMANHO_FIXO(uvria_PesoVertice_2,56);
UVRIA_LAYOUT32(uvria_MapaPesos_2,vertices,8);
typedef struct {
    int16_t rot_destino; uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2e - 0x10];
    bool trava; uint8_t desconhecido_2f[0x38-0x2f];
    int32_t animacao,quadro; int16_t espera,passo;
    int32_t anim_mistura,quadro_mistura; uint8_t desconhecido_4c[2]; int16_t espera_mistura,rot_mistura,mistura;
} uvria_PlayerChar_2;
typedef struct {
    void *anim,*referencia; int8_t estado; uint8_t desconhecido_09[4],flags,desconhecido_0e[2];
    int32_t tempo; uint8_t desconhecido_14[8]; int16_t rot_inicial; uint8_t desconhecido_1e[0x54-0x1e];
    void *raiz; uint8_t desconhecido_58[4 + UVRIA_PONTEIROS(1)]; int16_t quadros,desconhecido_5e,passo;
    uint8_t desconhecido_62[0x1a]; int16_t inicio[2]; uint8_t desconhecido_80[4];
} uvria_AnimChar_2;
UVRIA_LAYOUT32(uvria_AnimChar_2,tempo,0x10);
UVRIA_LAYOUT32(uvria_AnimChar_2,rot_inicial,0x1c);
UVRIA_LAYOUT32(uvria_AnimChar_2,quadros,0x5c);
UVRIA_TAMANHO32(uvria_AnimChar_2,0x84);
UVRIA_LAYOUT32(uvria_PlayerChar_2,animacao,0x38);
UVRIA_LAYOUT32(uvria_PlayerChar_2,mistura,0x52);
typedef struct {
    void *modelo;
    uvria_Modelo_2 *partes[15];
    uvria_CXGSVector32x2 *uvs[15];
    int detalhe,detalhe_atual,detalhe_destino;
    int id,equipe,tipo,jogador_id;
    uvria_PlayerChar_2 *jogador;
    int atlas;
    bool goleiro; uint8_t desconhecido_a1[3];
    uint32_t props; uint8_t desconhecido_a8[4];
    float altura;
    int animacao; float fase; int espera; uint32_t desconhecido_bc;
    int anim_mistura; float fase_mistura; int espera_mistura; uint32_t desconhecido_cc;
    float angulo_mistura,peso_mistura;
    uvria_CXGSMatrix32 transformacao;
    uint8_t desconhecido_118[0x9e4-0x118];
    int cache_peso,cache_anim_mistura,cache_anim,cache_fase,cache_x,cache_y;
    uint32_t cache_rot;
    int uniforme; uint8_t desconhecido_a04[12]; int cabelo; uint8_t desconhecido_a14[12];
    int estado_a20,estado_a24,estado_a28,estado_a2c;
} uvria_Char_2;
UVRIA_LAYOUT32(uvria_Char_2,partes,4);
UVRIA_LAYOUT32(uvria_Char_2,uvs,0x40);
UVRIA_LAYOUT32(uvria_Char_2,jogador,0x98);
UVRIA_LAYOUT32(uvria_Char_2,transformacao,0xd8);
UVRIA_LAYOUT32(uvria_Char_2,cache_peso,0x9e4);
UVRIA_LAYOUT32(uvria_Char_2,cabelo,0xa10);
UVRIA_LAYOUT32(uvria_Char_2,estado_a20,0xa20);
typedef struct {float ox,oy,sx,sy;} uvria_UVScaleChar_2;
typedef struct { uint8_t desconhecido_00[16]; int largura,altura; } uvria_EspecChar_2;
typedef struct { uint16_t largura,desconhecido_02,altura; } uvria_TexChar_2;
typedef struct { uint16_t capacidade,usados; } uvria_GerMatChar_2;
typedef struct { void *animacoes[1536]; uint8_t estados[1536]; int tamanhos[3072]; int total,estado; void *arquivo,*sistema; } uvria_BibliotecaChar_2;
UVRIA_TAMANHO32(uvria_BibliotecaChar_2,0x4e10);
typedef struct { float x,y,z,w; } uvria_Vetor4Char_2;
UVRIA_JOGO(_ZN13CGfxCharacter8s_iCountE) extern uint32_t uvria_CGfxCharacter_s_iCount;
UVRIA_JOGO(_ZN13CGfxCharacter15CHAR_MEGA_NUM_XE) extern int uvria_CHAR_MEGA_NUM_X;
UVRIA_JOGO(_ZN13CGfxCharacter15CHAR_MEGA_NUM_YE) extern int uvria_CHAR_MEGA_NUM_Y;
UVRIA_JOGO(_ZN13CGfxCharacter11CHAR_MEGA_WE) extern int uvria_CHAR_MEGA_W;
UVRIA_JOGO(_ZN13CGfxCharacter11CHAR_MEGA_HE) extern int uvria_CHAR_MEGA_H;
UVRIA_JOGO(_ZN13CGfxCharacter12CHAR_ATLAS_WE) extern int uvria_CHAR_ATLAS_W;
UVRIA_JOGO(_ZN13CGfxCharacter12CHAR_ATLAS_HE) extern int uvria_CHAR_ATLAS_H;
UVRIA_JOGO(_ZN13CGfxCharacter20s_fAtlasDiscardAlphaE) extern float uvria_CGfxCharacter_s_fAtlasDiscardAlpha;
UVRIA_JOGO(_ZN13CGfxCharacter12s_pPropModelE) extern uvria_Modelo_2 *uvria_CGfxCharacter_s_pPropModel[12];
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimChar_2 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(XGS_pMtlL) extern uvria_GerMatChar_2 *uvria_XGS_pMtlL;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecChar_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXPLAYER_spBatchBins) extern void *uvria_GFXPLAYER_spBatchBins[6];
UVRIA_JOGO(_ZN13CGfxCharacter10s_pMegaRTTE) extern void *uvria_CGfxCharacter_textura_global;
UVRIA_JOGO(_ZN13CGfxCharacter10s_pAnimLibE) extern uvria_BibliotecaChar_2 *uvria_CGfxCharacter_biblioteca_animacao;
UVRIA_JOGO(_ZN13CGfxCharacter16s_iAtlasMaterialE) extern int uvria_CGfxCharacter_s_iAtlasMaterial;
UVRIA_JOGO(_ZN13CGfxCharacter14s_iKitMaterialE) extern int uvria_CGfxCharacter_s_iKitMaterial;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern const char *uvria_CXGSMaterialManager_GetMaterial(void *,uint16_t);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z17MakeScaleMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32(float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN9CXGSModel16SetPhysiqueVertsEii) extern void uvria_CXGSModel_SetPhysiqueVerts(uvria_Modelo_2 *,int a,int b);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(_Z16PlayerMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_PlayerMaterialCB(const void *,int,void **,void *);
UVRIA_JOGO(_Z16PlayerConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_PlayerConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,void **,void *),void (*)(const void *,const void *,void *,void *),void *,void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_TexChar_2 *uvria_CXGSRenderToTexture_GetTexture(void *);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **,int,int,int,unsigned,int,int);
UVRIA_JOGO(_ZN17CXGSBatchModelBin20SetMaterialConstantsEiPKjPK14CXGSVector32x4) extern void uvria_CXGSBatchModelBin_SetMaterialConstants(void *,int,const uint32_t *,const uvria_Vetor4Char_2 *);
void uvria_CGfxCharacter_SetMegaAtlasDims(int,int,int,int);
UVRIA_JOGO(_ZN13CGfxCharacter17LoadDefaultModelsEv) extern void uvria_CGfxCharacter_LoadDefaultModels(void);
UVRIA_JOGO(_ZN8CAnimLibC1Ev) extern uvria_BibliotecaChar_2 *uvria_CAnimLib_constroi(uvria_BibliotecaChar_2 *);
int uvria_CGfxCharacter_GetUVScale(uvria_Char_2 *,uvria_UVScaleChar_2 *saida,int);

/* _ZN13CGfxCharacterD1Ev @0017cc14 */
uvria_Char_2 *uvria_CGfxCharacter_destroi(uvria_Char_2 *este)
{
    for(int grupo=0;grupo<3;grupo++){
        for(int j=0;j<5;j++){
            int i=grupo*5+j;
            este->partes[i]=NULL;
            if(este->uvs[i])uvria_apaga_vetor(este->uvs[i]);
            este->uvs[i]=NULL;
        }
        if(grupo==0)este->estado_a20=-1;
        else if(grupo==1)este->estado_a24=-1;
        else este->estado_a28=-1;
    }
    este->modelo=NULL;
    --uvria_CGfxCharacter_s_iCount;
    return este;
}
static int32_t produto_char(int32_t a,int32_t b){return (int32_t)((uint32_t)a*(uint32_t)b);}
static bool cache_char(uvria_Char_2 *este,uvria_PlayerChar_2 *p)
{
    return este->cache_anim==p->animacao&&este->cache_fase==p->quadro&&este->cache_x==p->posicao.x&&este->cache_y==p->posicao.y&&este->cache_rot==p->rot;
}
/* _ZN13CGfxCharacter15UpdateAnimationEb @0018121c
 * Complemento: 1600 casos de cache coincidente com mistura 0/1024; 13 conjuntos
 * com um campo divergente (200+ casos cada). União dos endereços cobertos: 100%.
*/
int uvria_CGfxCharacter_UpdateAnimation(uvria_Char_2 *este,bool usar)
{
    uvria_PlayerChar_2 *p=este->jogador;
    uvria_AnimChar_2 *a=&uvria_CAnimManager_s_tAnimData[p->animacao];
    este->animacao=p->animacao;este->espera=p->espera;
    if(usar&&p->mistura){
        uvria_AnimChar_2 *b=&uvria_CAnimManager_s_tAnimData[p->anim_mistura];
        int32_t q=(int32_t)((uint32_t)p->quadro+(uint32_t)(produto_char(a->tempo,p->mistura)>>10));
        if(q<0)q=0;else if(q>65535)q=65535;
        este->fase=(float)produto_char(a->quadros,q)/3932160.0f;
        este->anim_mistura=p->anim_mistura;
        este->fase_mistura=(float)produto_char(b->quadros,p->quadro_mistura)/3932160.0f;
        este->espera_mistura=p->espera_mistura;
        este->angulo_mistura=((float)(a->rot_inicial-p->rot_mistura)*2.0f)*3.1415927410125732f*0x1p-14f;
        este->peso_mistura=(float)(0x2000-p->mistura)*0x1p-13f;
        if(este->cache_peso==p->mistura&&este->cache_anim_mistura==p->anim_mistura&&cache_char(este,p))return 0;
        este->cache_peso=p->mistura;este->cache_anim_mistura=p->anim_mistura;
    }else{
        este->fase=(float)produto_char(a->quadros,p->quadro)/3932160.0f;
        este->anim_mistura=-1;
        if(este->cache_peso==0&&cache_char(este,p))return 0;
        este->cache_peso=0;
    }
    este->cache_anim=p->animacao;este->cache_fase=p->quadro;
    este->cache_x=p->posicao.x;este->cache_y=p->posicao.y;este->cache_rot=p->rot;
    return 1;
}
/* _ZN13CGfxCharacter10GetUVScaleEP11TBinUVScalei @001814c8
*/
int uvria_CGfxCharacter_GetUVScale(uvria_Char_2 *este,uvria_UVScaleChar_2 *saida,int material)
{
    const char *nome=uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,(uint16_t)material);
    if(!strcmp(nome,"atlas")||!strcmp(nome,"atlas_a")){
        saida->ox=(float)(este->atlas/uvria_CHAR_MEGA_NUM_Y)/(float)uvria_CHAR_MEGA_NUM_X;
        saida->oy=(float)(este->atlas%uvria_CHAR_MEGA_NUM_Y)/(float)uvria_CHAR_MEGA_NUM_Y;
        saida->sx=1.0f/(float)uvria_CHAR_MEGA_NUM_X;
        saida->sy=1.0f/(float)uvria_CHAR_MEGA_NUM_Y;
    }else if(!strcmp(nome,"hair")){
        saida->ox=(float)(este->cabelo%4)*0.25f;
        saida->oy=(float)(este->cabelo/4)*0.5f;
        saida->sx=0.25f;saida->sy=0.5f;
    }else return 0;
    return 1;
}
/* _ZN13CGfxCharacter12UpdateMatrixEP12CXGSMatrix32 @0017fcc0
*/
void uvria_CGfxCharacter_UpdateMatrix(uvria_Char_2 *este,uvria_CXGSMatrix32 *saida)
{
    uvria_PlayerChar_2 *p=este->jogador;
    if(!p->trava){
        uvria_TPoint3D pos=p->posicao;
        uvria_CXGSMatrix32 rot=uvria_MakeYRotationMatrix32((float)(p->rot*2-8192)*3.1415927410125732f*0x1p-14f);
        uvria_CXGSMatrix32 escala=uvria_MakeScaleMatrix32(este->altura*0.011627197265625f);
        uvria_MatrixMultiply32(saida,&rot,&escala);
        saida->m[3][0]=(float)pos.x*-0x1p-15f;
        saida->m[3][1]=(float)pos.z*0x1p-15f;
        saida->m[3][2]=(float)pos.y*0x1p-15f;
    }
}
/* _ZN13CGfxCharacter9UpdateUVsEPP9CXGSModeliPP3TUV @0018166c
 * Tamanho de new[] satura em UINT32_MAX (UMULL, 0x18172c). Além da prova
 * oficial, dublê nativo de alocação testou 0, 4000000000 e UINT32_MAX bytes,
 * sem alocar esses tamanhos: mutante do divisor 8 por 9 rejeitado.
*/
void uvria_CGfxCharacter_UpdateUVs(uvria_Char_2 *este,uvria_Modelo_2 **modelos,int quantidade,uvria_CXGSVector32x2 **uvs)
{
    for(int i=0;i<quantidade;i++){
        uvria_Modelo_2 *m=modelos[i];
        if(!m)continue;
        if(uvs[i])uvria_apaga_vetor(uvs[i]);
        uint32_t n=0;uvria_UVScaleChar_2 s;
        for(unsigned j=0;j<m->total;j++){
            if(uvria_CGfxCharacter_GetUVScale(este,&s,m->hw[j]->grupos[0].material)==1)
                n+=(uint32_t)m->malhas[j]->total_vertices*m->malhas[j]->total_submateriais;
        }
        uvria_CXGSVector32x2 *destino=uvria_novo_vetor(n>UINT32_MAX/8?UINT32_MAX:n*8,0,0);
        uvs[i]=destino;
        for(unsigned j=0;j<m->total;j++){
            uvria_MalhaModelo_2 *malha=m->malhas[j];
            unsigned verts=malha->total_vertices;
            for(unsigned k=0;k<malha->total_submateriais;k++){
                uvria_CXGSVector32x2 *origem=malha->uv;
                if(uvria_CGfxCharacter_GetUVScale(este,&s,m->hw[j]->grupos[k].material)==1){
                    for(unsigned v=0;v<verts;v++){
                        destino[v].x=s.ox+origem[v].x*s.sx;
                        destino[v].y=s.oy+origem[v].y*s.sy;
                    }
                    destino+=verts;
                }
            }
        }
    }
}
static void skin_char(uvria_Char_2 *este,uvria_Modelo_2 *m)
{
    uvria_CXGSMatrix32 *anterior=*m->matrizes;
    *m->matrizes=&este->transformacao;
    if(m->bandeiras&8){
        float f=este->fase*m->escala,lim=(float)m->quadros;
        uvria_CXGSModel_SetPhysiqueVerts(m,(int)(f>lim?lim:f),-1);
    }
    *m->matrizes=anterior;
}
/* _ZN13CGfxCharacter10SkinModelsEv @00180598
*/
void uvria_CGfxCharacter_SkinModels(uvria_Char_2 *este)
{
    skin_char(este,este->partes[este->detalhe]);
    uvria_Modelo_2 *m=este->partes[5+este->detalhe_atual];
    if(m)skin_char(este,m);
    m=este->partes[10+este->detalhe_destino];
    if(m)skin_char(este,m);
}
/* _ZN13CGfxCharacter16SetMegaAtlasDimsEiiii @0017cff8
*/
void uvria_CGfxCharacter_SetMegaAtlasDims(int largura,int altura,int colunas,int linhas)
{
    if(largura==-1)largura=uvria_GFXSPEC_pSpecification->largura;
    uvria_CHAR_ATLAS_W=largura;
    if(altura==-1)altura=uvria_GFXSPEC_pSpecification->altura;
    if(colunas==-1)colunas=4;
    if(linhas==-1)linhas=8;
    uvria_CHAR_ATLAS_H=altura;
    uvria_CHAR_MEGA_W=produto_char(largura,colunas);uvria_CHAR_MEGA_H=produto_char(altura,linhas);
    uvria_CHAR_MEGA_NUM_X=colunas;uvria_CHAR_MEGA_NUM_Y=linhas;
    if(!uvria_CGfxCharacter_textura_global||
       uvria_CXGSRenderToTexture_GetTexture(uvria_CGfxCharacter_textura_global)->largura!=uvria_CHAR_MEGA_W||
       uvria_CXGSRenderToTexture_GetTexture(uvria_CGfxCharacter_textura_global)->altura!=uvria_CHAR_MEGA_H){
        if(!uvria_CGfxCharacter_textura_global)uvria_CResourceManager_DeleteRenderToTexture(NULL);
        uvria_CResourceManager_CreateRenderToTexture(&uvria_CGfxCharacter_textura_global,0x8033,uvria_CHAR_MEGA_W,uvria_CHAR_MEGA_H,1,-1,1);
    }
    uint32_t slot=0;
    uvria_Vetor4Char_2 dimensoes={(float)uvria_CHAR_MEGA_NUM_X,(float)uvria_CHAR_MEGA_NUM_Y,0,0};
    uvria_CXGSBatchModelBin_SetMaterialConstants(uvria_GFXPLAYER_spBatchBins[4],1,&slot,&dimensoes);
}
static void render_char(uvria_Char_2 *este,uvria_Modelo_2 *m,const uvria_CXGSMatrix32 *mat,bool duplo)
{
    uvria_CXGSMatrix32 *anterior=*m->matrizes;
    *m->matrizes=&este->transformacao;
    float f=este->fase*m->escala,lim=(float)(int32_t)((uint32_t)m->quadros-1u);
    m->quadro=f<lim?f:lim;
    if(duplo)uvria_CGfxCharacter_s_fAtlasDiscardAlpha=1;
    uvria_CXGSModel_Render(m,mat,este->fase);
    if(duplo){
        uvria_CGfxCharacter_s_fAtlasDiscardAlpha=0;
        uvria_CXGSModel_Render(m,mat,este->fase);
    }
    *m->matrizes=anterior;
}
/* _ZN13CGfxCharacter6RenderER12CXGSMatrix32i @00180df0
*/
void uvria_CGfxCharacter_Render(uvria_Char_2 *este,const uvria_CXGSMatrix32 *mat,int passe)
{
    (void)passe;
    uvria_CXGSMatLib_SetCallbacks(uvria_PlayerMaterialCB,uvria_PlayerConstantCB,NULL,este);
    uvria_Modelo_2 *a=este->partes[este->detalhe],*b=este->partes[5+este->detalhe_atual];
    if(a)render_char(este,a,mat,false);
    if(b)render_char(este,b,mat,true);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,este);
}
/* _ZN13CGfxCharacter11RenderPropsER12CXGSMatrix32 @00180fdc
*/
void uvria_CGfxCharacter_RenderProps(uvria_Char_2 *este,const uvria_CXGSMatrix32 *mat)
{
    for(int i=0;i<8;i++){
        if(!(este->props&(1u<<i)))continue;
        int idx=i==7&&este->goleiro?este->detalhe+7:i;
        uvria_CXGSMatLib_SetCallbacks(uvria_PlayerMaterialCB,uvria_PlayerConstantCB,NULL,este);
        uvria_Modelo_2 *m=uvria_CGfxCharacter_s_pPropModel[idx];
        uvria_CXGSMatrix32 *anterior=*m->matrizes;
        *m->matrizes=&este->transformacao;
        skin_char(este,m);
        *m->matrizes=anterior;
        m=uvria_CGfxCharacter_s_pPropModel[idx];
        anterior=*m->matrizes;*m->matrizes=&este->transformacao;
        m->quadro=0;
        uvria_CXGSModel_Render(m,mat,0);
        *m->matrizes=anterior;
        uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,este);
    }
}
/* _ZN13CGfxCharacter4InitEv @0017ce98
*/
void uvria_CGfxCharacter_Init(void)
{
    uvria_CGfxCharacter_SetMegaAtlasDims(-1,-1,-1,-1);
    uvria_CGfxCharacter_LoadDefaultModels();
    if(!uvria_CGfxCharacter_biblioteca_animacao)
        uvria_CGfxCharacter_biblioteca_animacao=uvria_CAnimLib_constroi(uvria_novo(sizeof(uvria_BibliotecaChar_2),0,0));
    for(int i=0;i<uvria_XGS_pMtlL->usados;i++){
        if(!strcmp(uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,(uint16_t)i),"atlas"))uvria_CGfxCharacter_s_iAtlasMaterial=i;
        if(!strcmp(uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,(uint16_t)i),"kit"))uvria_CGfxCharacter_s_iKitMaterial=i;
    }
}
