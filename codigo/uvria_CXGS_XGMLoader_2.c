/* Leitura de versões antigas do XGM: dados de disco de largura fixa,
 * e ponteiros de trilhas/animações nativos na memória. */
#include "uvria_CXGS_XGMLoader.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_XGM_anim.h"
#include "uvria_pontos.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);

/* View tipada do mesmo slot virtual Read, que recebe o registro serializado.
 * O endereço passado à função e o tamanho solicitado são os do arquivo. */
#define UVRIA_LEITOR_REGISTRO(SUFIXO,TIPO) \
typedef struct uvria_Arquivo##SUFIXO##_2 uvria_Arquivo##SUFIXO##_2; \
typedef struct { void *destrutores[2]; int64_t (*Read)(uvria_Arquivo##SUFIXO##_2 *,TIPO *dados,int64_t bytes); void *Write,*posicao; int64_t (*buscar)(uvria_Arquivo##SUFIXO##_2 *,int64_t,int); } uvria_Arquivo##SUFIXO##VT_2; \
struct uvria_Arquivo##SUFIXO##_2 { const uvria_Arquivo##SUFIXO##VT_2 *vt; }; \
typedef struct { uint32_t versao; uvria_Arquivo##SUFIXO##_2 *arquivo; } uvria_Leitor##SUFIXO##_2
UVRIA_LEITOR_REGISTRO(Curto,uint16_t);
typedef struct { uint8_t cabecalho[20],nao_usado[20],detalhe[24],restante[32]; } uvria_ColDisco02_2;
UVRIA_TAMANHO_FIXO(uvria_ColDisco02_2,96);
UVRIA_LEITOR_REGISTRO(Col,uvria_ColDisco02_2);

typedef struct { uint16_t indice; uint8_t posicao,rotacao; uint32_t marcas; } uvria_ChaveXGM_2;
typedef struct { float valores[4]; } uvria_QuatXGM_2;
UVRIA_LEITOR_REGISTRO(Chave,uvria_ChaveXGM_2);
typedef struct {
    uint8_t dados[32]; uint32_t quadros; uint8_t desconhecido_24[8];
    uvria_CXGSVector32 *posicao; uvria_QuatXGM_2 *rotacao; uint32_t extensao;
} uvria_CameraVivaXGM_2;
typedef struct {
    uint8_t dados[32]; uint32_t quadros; uint8_t desconhecido_24[4];
    uvria_CXGSVector32 *posicao; uvria_QuatXGM_2 *rotacao; uint32_t extensao;
} uvria_LuzVivaXGM_2;
UVRIA_LAYOUT32(uvria_CameraVivaXGM_2,posicao,0x2c);
UVRIA_LAYOUT32(uvria_LuzVivaXGM_2,posicao,0x28);

typedef struct {
    uint32_t cores[3];
    int16_t tipos[4],total;
    uint8_t restante[258];
} uvria_DiscoMat03_2;
typedef struct {
    uint32_t cores[3];
    int16_t tipos[4],total;
    uint8_t restante[326];
    uint32_t brilho_extra;
} uvria_DiscoMat05_2;
UVRIA_TAMANHO_FIXO(uvria_DiscoMat03_2,280);
UVRIA_TAMANHO_FIXO(uvria_DiscoMat05_2,352);
typedef struct { uint8_t desconhecido[16]; } uvria_SobraMat04_2;
typedef struct { uint32_t referencia[2]; uvria_DiscoMat05_2 disco; } uvria_MaterialArquivo_2;
UVRIA_TAMANHO_FIXO(uvria_MaterialArquivo_2,360);
UVRIA_LEITOR_REGISTRO(Mat03,uvria_DiscoMat03_2);
UVRIA_LEITOR_REGISTRO(Mat05,uvria_DiscoMat05_2);
typedef struct {
    char nome[64 + UVRIA_PONTEIROS(1)]; uint32_t hash,tipo,tipos_texturas[4]; char nomes_texturas[4][64];
    float brilho,cores[12]; uint8_t desconhecido_18c[4]; uint32_t formato; uint8_t desconhecido_194[0x24 + UVRIA_PONTEIROS(3)];
} uvria_MaterialLido_2;
UVRIA_TAMANHO32(uvria_MaterialLido_2,0x1b8);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern uvria_MaterialLido_2 *uvria_CXGSMaterial_cria_de(uvria_MaterialLido_2 *,const uvria_MaterialArquivo_2 *);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_MaterialLido_2 *uvria_CXGSMaterial_destroi(uvria_MaterialLido_2 *);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(void *,const uvria_MaterialLido_2 *,bool,const uvria_PreparacaoMaterial *);


static bool ler_curto(uvria_LeitorCurto_2 *este,uint16_t *p)
{
    return este->arquivo->vt->Read(este->arquivo,p,2)==2;
}
/* _ZN14CXGS_XGMLoader22LoadStaticStripData_01EPPti @0038e574
*/
int uvria_CXGS_XGMLoader_LoadStaticStripData_01(uvria_LeitorCurto_2 *este,uint16_t **saida,int reserva)
{
    (void)reserva;
    uint16_t id,n;
    if(!ler_curto(este,&id)||!ler_curto(este,&n))return -1;
    *saida=uvria_novo_vetor(8u+2u*n,0,0);
    (*saida)[0]=n;
    return ler_curto(este,*saida+2)?id:-1;
}

static bool le_colisao02(uvria_LeitorCol_2 *este,uvria_XGM_Colisao *colisao)
{
    uvria_ColDisco02_2 disco;
    if(este->arquivo->vt->Read(este->arquivo,&disco,sizeof disco)!=sizeof disco)return false;
    memcpy(colisao->cabecalho,disco.cabecalho,sizeof disco.cabecalho);
    memcpy(colisao->detalhes,disco.detalhe,sizeof disco.detalhe);
    memset(colisao->detalhes+sizeof disco.detalhe,0,sizeof colisao->detalhes-sizeof disco.detalhe);
    return true;
}
/* _ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_02EP10TCollBlock @0038ed28
 * Único caminho omitido: canário de pilha; a leitura de 96 bytes cabe no registro.
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_02(uvria_LeitorCol_2 *este,uvria_XGM_Colisao *colisao)
{
    return le_colisao02(este,colisao);
}
/* _ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_02EP10TCollBlock @0038ee08
 * Único caminho omitido: canário de pilha.
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_02(uvria_LeitorCol_2 *este,uvria_XGM_Colisao *colisao)
{
    return le_colisao02(este,colisao);
}

static void *zera_trilha(uint32_t total,uint32_t dimensoes)
{
    uint32_t elementos=total*dimensoes;
    uint64_t n=(uint64_t)elementos*4u;
    void *p=uvria_novo_vetor(n>UINT32_MAX?UINT32_MAX:(uint32_t)n,0,0);
    memset(p,0,(uint32_t)n);
    return p;
}
static bool le_trilhas(uvria_LeitorChave_2 *este,uvria_ChaveXGM_2 chave,uint32_t total,uvria_CXGSVector32 **posicao,uvria_QuatXGM_2 **rotacao)
{
    uvria_ArquivoChave_2 *a=este->arquivo;
    if(chave.posicao){
        if(!*posicao)*posicao=zera_trilha(total,3);
        if(chave.indice<total){
            if(a->vt->Read(a,(uvria_ChaveXGM_2 *)(void *)(*posicao+chave.indice),12)!=12)return false;
        }else if(a->vt->buscar(a,12,1)<0)return false;
    }
    if(chave.rotacao){
        if(!*rotacao)*rotacao=zera_trilha(total,4);
        if(chave.indice<total)return a->vt->Read(a,(uvria_ChaveXGM_2 *)(void *)(*rotacao+chave.indice),16)==16;
        if(a->vt->buscar(a,16,1)<0)return false;
    }
    return true;
}
/* _ZN14CXGS_XGMLoader18LoadCameraBlock_01EP10TXGSCamera @0038d314
*/
bool uvria_CXGS_XGMLoader_LoadCameraBlock_01(uvria_LeitorChave_2 *este,uvria_CameraVivaXGM_2 *camera)
{
    uvria_ChaveXGM_2 chave;
    if(este->arquivo->vt->Read(este->arquivo,&chave,sizeof chave)!=sizeof chave)return false;
    if(!chave.posicao&&!chave.rotacao)return true;
    return le_trilhas(este,chave,camera->quadros,&camera->posicao,&camera->rotacao);
}
/* _ZN14CXGS_XGMLoader17LoadLightBlock_01EP9TXGSLight @0038e67c
*/
bool uvria_CXGS_XGMLoader_LoadLightBlock_01(uvria_LeitorChave_2 *este,uvria_LuzVivaXGM_2 *luz)
{
    uvria_ChaveXGM_2 chave;
    if(este->arquivo->vt->Read(este->arquivo,&chave,sizeof chave)!=sizeof chave)return false;
    if(!chave.posicao&&!chave.rotacao)return true;
    return le_trilhas(este,chave,luz->quadros,&luz->posicao,&luz->rotacao);
}

static bool le_dados(uvria_CXGS_XGMLoader *este,void *p,int64_t n)
{
    return este->arquivo->vt->Read(este->arquivo,p,n)==n;
}
static uint32_t instala_material(uvria_MaterialArquivo_2 *disco,uint16_t *saida,const uvria_PreparacaoMaterial *op)
{
    uvria_MaterialLido_2 material;
    uvria_CXGSMaterial_cria_de(&material,disco);
    *saida=(uint16_t)uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL,&material,false,op);
    uint32_t resposta=0;
    for(int i=0;i<disco->disco.total;i++){
        /* A antiga rotina percorre shorts consecutivos no registro de disco. */
        uint16_t tipo;
        memcpy(&tipo,(const uint8_t *)&disco->disco+offsetof(uvria_DiscoMat05_2,tipos)+2u*(unsigned)i,2);
        if(tipo==5)resposta=0x10;
    }
    uvria_CXGSMaterial_destroi(&material);
    return resposta;
}
/* _ZN14CXGS_XGMLoader15LoadMaterial_03EPtRK16CXGSMatSetupData @0038e0a0
 * Leitura completa do registro de 280 bytes, sem corromper canário;
 * única instrução não visitada é __stack_chk_fail.
*/
uint32_t uvria_CXGS_XGMLoader_LoadMaterial_03(uvria_LeitorMat03_2 *este,uint16_t *saida,const uvria_PreparacaoMaterial *op)
{
    uvria_MaterialArquivo_2 disco={0};
    if(este->arquivo->vt->Read(este->arquivo,(uvria_DiscoMat03_2 *)(void *)&disco.disco,280)!=280)return UINT32_MAX;
    disco.disco.brilho_extra=0;
    return instala_material(&disco,saida,op);
}
/* _ZN14CXGS_XGMLoader15LoadMaterial_04EPtRK16CXGSMatSetupData @0038eee8 : como a 05, seguida de 16 bytes que ninguém usa
*/
uint32_t uvria_CXGS_XGMLoader_LoadMaterial_04(uvria_CXGS_XGMLoader *este,uint16_t *saida,const uvria_PreparacaoMaterial *op)
{
    uvria_MaterialArquivo_2 disco={0}; uvria_SobraMat04_2 sobra;
    if(!le_dados(este,&disco.disco,sizeof disco.disco)||!le_dados(este,&sobra,sizeof sobra))return UINT32_MAX;
    return instala_material(&disco,saida,op);
}
/* _ZN14CXGS_XGMLoader15LoadMaterial_05EPtRK16CXGSMatSetupData @0038f2c0
 * Única instrução não visitada é __stack_chk_fail.
*/
uint32_t uvria_CXGS_XGMLoader_LoadMaterial_05(uvria_LeitorMat05_2 *este,uint16_t *saida,const uvria_PreparacaoMaterial *op)
{
    uvria_MaterialArquivo_2 disco={0};
    if(este->arquivo->vt->Read(este->arquivo,&disco.disco,352)!=352)return UINT32_MAX;
    return instala_material(&disco,saida,op);
}

/* _ZN14CXGS_XGMLoader20LoadPhysiqueBlock_03EP14TXGSAnimHeaderii @0038e40c
 * Complemento: dados apontam a 3 uvria_AnimSub2_2 nativos, tipo 2,
 * 0..3 ossos, 1..3 índices e chaves. 800 casos adicionais, união 100%.
*/
bool uvria_CXGS_XGMLoader_LoadPhysiqueBlock_03(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 *anim,int bloco,int indice)
{
    (void)bloco;(void)indice;
    if(anim->tipo==2){
        uvria_AnimSub2_2 *dados=anim->dados;
        for(int i=0;i<anim->ossos;i++){
            if(!le_dados(este,dados[i].matrizes,(uint64_t)((uint32_t)dados[i].n3*48u)))return false;
            if(!le_dados(este,dados[i].indices,(uint64_t)((uint32_t)anim->indices*2u)))return false;
        }
        return true;
    }
    uint32_t tamanho=(uint32_t)anim->chaves*(uint32_t)anim->ossos*(anim->tipo==1||anim->tipo==4?48u:64u);
    return le_dados(este,anim->dados,(int32_t)tamanho);
}
/* _ZN14CXGS_XGMLoader16LoadAnimBlock_03EP14TXGSAnimHeaderi @0038e1c8
 * Complementos com ponteiro de dados tipado para cada formato: tipo2
 * 800 casos, tipo3 1600/800 casos e 2400 com tamanhos positivos
 * de 120/144 bytes. União 100%; mutantes dos três laços, retornos de
 * erro e seleção de tipo rejeitados.
*/
int uvria_CXGS_XGMLoader_LoadAnimBlock_03(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 *anim,int bloco)
{
    uint32_t registro;
    if(!le_dados(este,&registro,4))return -1;
    if(anim->tipo==2){
        uvria_AnimSub2_2 *d=anim->dados;
        if(!le_dados(este,d->matrizes,(uint32_t)d->n0*48u))return -1;
        if(!le_dados(este,d->indices,(uint32_t)anim->indices*2u))return -1;
    }else if(anim->tipo==3){
        uvria_AnimSub3_2 *d=anim->dados;
        for(unsigned i=0;i<3;i++){
            if(!le_dados(este,d->trilhas[i],(uint32_t)d->contagens[i]*(i==1?24u:20u)))return -1;
            if(!le_dados(este,d->indices[i],(uint32_t)anim->indices*2u))return -1;
        }
    }else if(!le_dados(este,anim->dados,(uint32_t)anim->chaves*(anim->tipo==1?48u:64u)))return -1;
    return (int32_t)((uint32_t)anim->indices+(uint32_t)bloco);
}
