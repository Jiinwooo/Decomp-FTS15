/* Controlador 2D: buffers nativos de primitivas e material de cada caixa. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_BinBatch_2 uvria_BinBatch_2;
typedef struct {
    uvria_BinBatch_2 *(*destroi)(uvria_BinBatch_2 *);
    void (*apaga)(uvria_BinBatch_2 *);void (*enviar)(uvria_BinBatch_2 *);void (*limpar)(uvria_BinBatch_2 *,bool);
} uvria_VTBatch_2;
typedef struct {
    const uvria_VTBatch_2 *vt;int tipo;bool estado,fechado;uint8_t desconhecido_a[2];
    char *dados;uint32_t capacidade,offset,usados,reservados,passo,formato;int mistura;
} uvria_BaseBatch_2;
struct uvria_BinBatch_2 {uvria_BaseBatch_2 base;void *textura;};
typedef struct { uvria_BinBatch_2 *item; } uvria_PtrBatch_2;
typedef struct { uint32_t indice; } uvria_OrdemBatch_2;
typedef struct {
    char *memoria;
    uvria_PtrBatch_2 *caixas;
    uvria_OrdemBatch_2 *ordem;
    uint16_t na_ordem,linhas,triangulos;uint8_t desconhecido_12[2];
    void *textura;int mistura;bool com_textura;uint8_t desconhecido_1d;
    uint16_t caixa_textura,proxima,total;uint32_t capacidade,passo;bool ativo;uint8_t desconhecido_2d[3];
    uint32_t contador30,contador34,estouros,envios;
} uvria_ControladorBatch_2;
UVRIA_LAYOUT32(uvria_BaseBatch_2,dados,0xc);
UVRIA_LAYOUT32(uvria_BaseBatch_2,mistura,0x28);
UVRIA_TAMANHO32(uvria_BaseBatch_2,0x2c);
UVRIA_LAYOUT32(uvria_BinBatch_2,textura,0x2c);
UVRIA_TAMANHO32(uvria_BinBatch_2,0x30);
UVRIA_LAYOUT32(uvria_ControladorBatch_2,na_ordem,0xc);
UVRIA_LAYOUT32(uvria_ControladorBatch_2,capacidade,0x24);
UVRIA_LAYOUT32(uvria_ControladorBatch_2,envios,0x3c);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN24CXGS2D_UnTexturedLineBinC1EijPcj) extern uvria_BinBatch_2 *uvria_CXGS2D_UnTexturedLineBin_cria(uvria_BaseBatch_2 *,int,uint32_t,char *,uint32_t);
UVRIA_JOGO(_ZN28CXGS2D_UnTexturedTriangleBinC1EijPcj) extern uvria_BinBatch_2 *uvria_CXGS2D_UnTexturedTriangleBin_cria(uvria_BaseBatch_2 *,int,uint32_t,char *,uint32_t);
UVRIA_JOGO(_ZN26CXGS2D_TexturedTriangleBinC1EP11CXGSTextureijPcj) extern uvria_BinBatch_2 *uvria_CXGS2D_TexturedTriangleBin_cria(uvria_BinBatch_2 *,void *,int,uint32_t,char *,uint32_t);
uint32_t uvria_CXGS2D_BatchController_CreateBin(uvria_ControladorBatch_2 *,int,uint32_t,void *,int mistura);

/* _ZN22CXGS2D_BatchControllerD2Ev @00373a58
*/
uvria_ControladorBatch_2 *uvria_CXGS2D_BatchController_destroi(uvria_ControladorBatch_2 *este)
{
    for(uint8_t i=0;i<este->total;i++){
        uvria_BinBatch_2 *b=este->caixas[i].item;
        if(!b)continue;
        int tipo=b->base.tipo;
        if(tipo>=1&&tipo<=3){
            b->base.vt->apaga(b);
            este->caixas[i].item=NULL;
            if(tipo!=2)--este->proxima;
        }
    }
    if(este->caixas)uvria_apaga_vetor(este->caixas);
    este->caixas=NULL;
    if(este->ordem)uvria_apaga_vetor(este->ordem);
    este->ordem=NULL;
    if(este->memoria)uvria_apaga_vetor(este->memoria);
    este->memoria=NULL;
    return este;
}
/* _ZN22CXGS2D_BatchController9CreateBinE12XGS2DBinTypejP11CXGSTexturei @00373c3c
*/
uint32_t uvria_CXGS2D_BatchController_CreateBin(uvria_ControladorBatch_2 *este,int tipo,uint32_t tamanho,void *textura,int mistura)
{
    if((unsigned)este->proxima+1>este->total){
        ++este->estouros;
        for(unsigned i=0;i<este->na_ordem;i++){
            uvria_BinBatch_2 *b=este->caixas[este->ordem[i].indice].item;b->base.vt->enviar(b);
        }
        memset(este->ordem,0xff,este->total*sizeof(*este->ordem));este->na_ordem=0;++este->envios;
        for(unsigned i=0;i<este->total;i++){
            uvria_BinBatch_2 *b=este->caixas[i].item;b->base.vt->limpar(b,false);
        }
        este->proxima=2;este->com_textura=false;este->textura=NULL;este->caixa_textura=0;
    }
    if(tipo==1||tipo==2){
        uvria_BaseBatch_2 *b=uvria_novo(sizeof(*b),0,0);
        uvria_BinBatch_2 *r;
        if(tipo==1)r=uvria_CXGS2D_UnTexturedLineBin_cria(b,mistura,tamanho,este->memoria,este->proxima*este->passo);
        else r=uvria_CXGS2D_UnTexturedTriangleBin_cria(b,mistura,tamanho,este->memoria,este->proxima*este->passo);
        este->caixas[este->proxima].item=r;
    }else if(tipo==3){
        uvria_BinBatch_2 *b=este->caixas[este->proxima].item;b->base.vt->limpar(b,false);
        b->base.mistura=mistura;b->textura=textura;
    }
    unsigned i=este->proxima;
    if(!este->caixas[i].item)return UINT32_MAX;
    ++este->proxima;
    return i;
}
/* _ZN22CXGS2D_BatchController16SetupDefaultBinsEv @00373980
*/
void uvria_CXGS2D_BatchController_SetupDefaultBins(uvria_ControladorBatch_2 *este)
{
    este->memoria=uvria_novo_vetor(este->passo*este->total,0,8);
    este->linhas=(uint16_t)uvria_CXGS2D_BatchController_CreateBin(este,1,este->capacidade,NULL,-1);
    este->triangulos=(uint16_t)uvria_CXGS2D_BatchController_CreateBin(este,2,este->capacidade,NULL,-1);
    for(unsigned i=(unsigned)este->triangulos+1;i<este->total;i++){
        uvria_BinBatch_2 *b=uvria_novo(sizeof(*b),0,0);
        este->caixas[i].item=uvria_CXGS2D_TexturedTriangleBin_cria(b,NULL,-1,este->capacidade,este->memoria,este->passo*i);
    }
}
/* _ZN22CXGS2D_BatchController14SetBatchParamsEP11CXGSTexturei @00373b3c
 * Complemento: 800 casos com caixa_textura=2, textura nula, mistura 1,
 * tipo 3 e caixa aberta. Mutante <3 rejeitado por chamada extra de CreateBin.
*/
uint32_t uvria_CXGS2D_BatchController_SetBatchParams(uvria_ControladorBatch_2 *este,void *textura,int mistura)
{
    if(!textura&&mistura==-1){
        este->com_textura=false;este->caixa_textura=0;este->textura=NULL;este->mistura=-1;
        return UINT32_MAX;
    }
    if(este->caixa_textura<2||este->textura!=textura||este->mistura!=mistura||este->caixas[este->caixa_textura].item->base.fechado){
        int i;
        for(i=0;i<este->proxima;i++){
            uvria_BinBatch_2 *b=este->caixas[i].item;
            if(b->base.tipo==3&&b->textura==textura&&b->base.mistura==mistura&&!b->base.fechado)break;
        }
        if(i==este->proxima)i=(int32_t)uvria_CXGS2D_BatchController_CreateBin(este,3,este->capacidade,textura,mistura);
        if(i<0)return (uint32_t)i;
        este->caixa_textura=(uint16_t)i;este->textura=textura;este->mistura=mistura;
    }
    este->com_textura=true;
    return este->caixa_textura;
}
/* _ZN22CXGS2D_BatchControllerC1Ehj @003738cc
 * O mutante que muda o primeiro zero de na_ordem é equivalente: antes
 * de SetupDefaultBins o mesmo campo é escrito novamente com zero.
*/
uvria_ControladorBatch_2 *uvria_CXGS2D_BatchController_constroi(uvria_ControladorBatch_2 *este,uint8_t total,uint32_t tamanho)
{
    este->textura=NULL;este->caixas=NULL;este->memoria=NULL;este->ordem=NULL;
    este->na_ordem=0;este->mistura=-1;este->com_textura=false;este->caixa_textura=0;este->proxima=0;
    este->total=total;este->capacidade=tamanho;este->ativo=true;este->passo=tamanho;
    este->caixas=uvria_novo_vetor(total*sizeof(uvria_PtrBatch_2),0,0);
    memset(este->caixas,0,total*sizeof(*este->caixas));
    este->ordem=uvria_novo_vetor(total*sizeof(*este->ordem),0,0);
    memset(este->ordem,0xff,total*sizeof(*este->ordem));
    este->na_ordem=0;uvria_CXGS2D_BatchController_SetupDefaultBins(este);
    este->contador30=este->contador34=este->estouros=este->envios=0;
    return este;
}
