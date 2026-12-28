/* Leitores do XGM que montam objetos com ponteiros. O arquivo é de 32 bits:
 * a leitura cai no próprio objeto e, onde o ponteiro é maior, os campos são abertos no lugar. */
#include "uvria_XGM_malha.h"
#include "uvria_XGM_anim.h"
#include "uvria_SAT.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);

static bool le(uvria_CXGS_XGMLoader *este,void *destino,int64_t bytes)
{
    return este->arquivo->vt->Read(este->arquivo,destino,bytes)==bytes;
}
static void *novos(uint32_t quantos,uint32_t cada,int32_t marca)
{
    uint64_t bytes=(uint64_t)quantos*cada;
    return uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,marca);
}

typedef struct { uint8_t dados[32]; uint32_t total; uvria_CXGSVector32 *pontos; uint32_t extensao; } uvria_CurvaXGM;
typedef struct { uint8_t dados[32]; uint32_t total,pontos,extensao; } uvria_CurvaDisco;
typedef struct { uint8_t dados[32]; uint32_t total,pontos; } uvria_Curva01Disco;
UVRIA_LAYOUT32(uvria_CurvaXGM,pontos,0x24);
UVRIA_TAMANHO32(uvria_CurvaXGM,0x2c);
UVRIA_TAMANHO_FIXO(uvria_CurvaDisco,0x2c);
/* O lugar do ponteiro fica com o número do arquivo até a lista nascer. */
static void abre_curva(uvria_CurvaXGM *curva)
{
    uint32_t lugar; memcpy(&lugar,(const uint8_t *)curva+offsetof(uvria_CurvaDisco,pontos),sizeof lugar);
    curva->pontos=(void *)(uintptr_t)lugar;
}
/* _ZN14CXGS_XGMLoader19LoadSplineHeader_01EP10TXGSSpline @0038d954
*/
bool uvria_CXGS_XGMLoader_LoadSplineHeader_01(uvria_CXGS_XGMLoader *este,uvria_CurvaXGM *curva)
{
    bool completo=le(este,curva,0x28);
    abre_curva(curva);
    if(!completo)return false;
    curva->pontos=novos(curva->total*3,4,0);
    if(!le(este,curva->pontos,(int32_t)(curva->total*12)))return false;
    curva->extensao=0;
    return true;
}
/* _ZN14CXGS_XGMLoader19LoadSplineHeader_02EP10TXGSSpline @0038f038
*/
bool uvria_CXGS_XGMLoader_LoadSplineHeader_02(uvria_CXGS_XGMLoader *este,uvria_CurvaXGM *curva)
{
    bool completo=le(este,curva,0x2c);
    if(sizeof *curva!=sizeof(uvria_CurvaDisco)){
        uvria_CurvaDisco disco; memcpy(&disco,curva,sizeof disco);
        curva->extensao=disco.extensao;
    }
    abre_curva(curva);
    if(!completo)return false;
    curva->pontos=novos(curva->total*3,4,0);
    return le(este,curva->pontos,curva->total*12);
}

typedef struct { uint8_t ossos[4]; float pesos[4]; uvria_CXGSVector32 outros[3]; } uvria_PesoXGM;
typedef struct { uint32_t desconhecido_00; int32_t bytes; uvria_PesoXGM *pesos; } uvria_PesosXGM;
UVRIA_TAMANHO_FIXO(uvria_PesoXGM,0x38);
UVRIA_LAYOUT32(uvria_PesosXGM,pesos,8);
/* _ZN14CXGS_XGMLoader19LoadBlendWeights_01EP14TBoneBlendInfoi @0038d7e4
*/
bool uvria_CXGS_XGMLoader_LoadBlendWeights_01(uvria_CXGS_XGMLoader *este,uvria_PesosXGM *pesos,int bytes)
{
    pesos->bytes=bytes;
    if(!le(este,&pesos->pesos,4))return false;
    uint32_t quantos=((uint32_t)pesos->bytes-12)/sizeof(uvria_PesoXGM);
    pesos->pesos=novos(quantos,sizeof(uvria_PesoXGM),0x10);
    return le(este,pesos->pesos,quantos*(uint32_t)sizeof(uvria_PesoXGM));
}

typedef struct { uint16_t total,raiz; uint32_t nos; } uvria_HierarquiaDisco;
/* _ZN14CXGS_XGMLoader16LoadHierarchy_01EPP19TXGSHierarchyHeader @0038d89c
*/
bool uvria_CXGS_XGMLoader_LoadHierarchy_01(uvria_CXGS_XGMLoader *este,uvria_HierarquiaSAT **saida)
{
    *saida=uvria_novo(sizeof **saida,0,0);
    bool completo=le(este,&(*saida)->total,sizeof(uvria_HierarquiaDisco));
    uvria_HierarquiaDisco disco; memcpy(&disco,&(*saida)->total,sizeof disco);
    (*saida)->nos=(void *)(uintptr_t)disco.nos;
    if(!completo)return false;
    (*saida)->nos=uvria_novo_vetor((*saida)->total*(uint32_t)sizeof(uvria_NoSAT),0,0);
    return le(este,(*saida)->nos,(*saida)->total*(int64_t)sizeof(uvria_NoSAT));
}

typedef struct { uint8_t cabecalho[20],nao_usado[20],detalhe[24]; } uvria_Colisao01Disco;
typedef struct { uint8_t bytes[46]; } uvria_Lido46;
UVRIA_TAMANHO_FIXO(uvria_Colisao01Disco,64);
/* Só 46 dos 64 bytes estão no arquivo; a original copiava o resto sem limpar, aqui ele é zero. */
static bool le_colisao01(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    uvria_Colisao01Disco disco={{0},{0},{0}};
    if(!le(este,&disco,46))return false;
    memcpy(colisao->cabecalho,disco.cabecalho,sizeof disco.cabecalho);
    memset(colisao->detalhes,0,sizeof colisao->detalhes);
    memcpy(colisao->detalhes,disco.detalhe,sizeof disco.detalhe);
    return true;
}
/* _ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_01EP10TCollBlock @0038e858
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return le_colisao01(este,colisao);
}
/* _ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_01EP10TCollBlock @0038e938
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return le_colisao01(este,colisao);
}

typedef struct { uint8_t valor; } uvria_ByteXGM;
static void abre_anim(uvria_AnimXGM_2 *a)
{
    uvria_AnimDisco d; memcpy(&d,a,sizeof d);
    a->tipo=d.tipo; a->chaves=d.chaves; a->indices=d.indices; a->ossos=d.ossos; a->dados=(void *)(uintptr_t)d.dados;
}
static void abre_sub2(uvria_AnimSub2_2 *lista,int quantos)
{
    if(sizeof *lista==sizeof(uvria_AnimSub2Disco))return;
    const uvria_AnimSub2Disco *discos=(const void *)lista;
    for(int i=quantos-1;i>=0;i--){
        uvria_AnimSub2Disco d; memcpy(&d,&discos[i],sizeof d);
        uvria_AnimSub2_2 *s=&lista[i];
        memcpy(s->desconhecido_00,d.desconhecido_00,sizeof d.desconhecido_00);
        s->indices=(void *)(uintptr_t)d.indices; s->n0=d.n0; s->desconhecido_14=d.desconhecido_14; s->desconhecido_18=d.desconhecido_18; s->n3=d.n3;
        memcpy(s->desconhecido_20,d.desconhecido_20,sizeof d.desconhecido_20);
        s->matrizes=(void *)(uintptr_t)d.matrizes;
    }
}
static void abre_sub3(uvria_AnimSub3_2 *s)
{
    uvria_AnimSub3Disco d; memcpy(&d,s,sizeof d);
    for(int i=0;i<4;i++){
        s->indices[i]=(void *)(uintptr_t)d.indices[i]; s->contagens[i]=d.contagens[i]; s->trilhas[i]=(void *)(uintptr_t)d.trilhas[i];
    }
}
static void reserva_sub2(uvria_AnimSub2_2 *s,uint32_t indices)
{
    s->matrizes=novos((uint32_t)s->n3,48,0);
    s->indices=novos(indices,2,0);
}
/* _ZN14CXGS_XGMLoader17LoadAnimHeader_02EPP14TXGSAnimHeader @0038db84
*/
int uvria_CXGS_XGMLoader_LoadAnimHeader_02(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 **saida)
{
    *saida=uvria_novo(sizeof **saida,0,0);
    bool completo=le(este,*saida,sizeof(uvria_AnimDisco));
    abre_anim(*saida);
    if(!completo)return -1;
    uvria_AnimXGM_2 *a=*saida;
    if(a->tipo==2){
        a->dados=uvria_novo(sizeof(uvria_AnimSub2_2),0,0);
        completo=le(este,a->dados,sizeof(uvria_AnimSub2Disco));
        abre_sub2(a->dados,1);
        if(!completo)return -1;
        reserva_sub2(a->dados,(uint32_t)a->indices);
    }else if(a->tipo==3){
        a->dados=uvria_novo(sizeof(uvria_AnimSub3_2),0,0);
        completo=le(este,a->dados,sizeof(uvria_AnimSub3Disco));
        uvria_AnimSub3_2 *s=a->dados;
        abre_sub3(s);
        if(!completo)return -1;
        for(int i=0;i<3;i++)s->trilhas[i]=novos((uint32_t)s->contagens[i],i==1?24:20,0);
        s->trilhas[3]=NULL;
        for(int i=0;i<3;i++)s->indices[i]=novos((uint32_t)a->indices,2,0);
        s->indices[3]=NULL;
    }else a->dados=novos((uint32_t)a->chaves,a->tipo==1?48:64,0);
    return 1;
}

static int le_ossos(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 **saida,int total,uvria_OssoXGM **ossos,int indice,uint32_t cada)
{
    *saida=uvria_novo(sizeof **saida,0,0);
    bool completo=le(este,*saida,sizeof(uvria_AnimDisco));
    abre_anim(*saida);
    if(!completo)return -1;
    if(!*ossos){
        *ossos=novos((uint32_t)total,sizeof **ossos,0);
        memset(*ossos,0,(uint32_t)total*(uint32_t)sizeof **ossos);
    }
    uvria_OssoXGM *osso=&(*ossos)[indice];
    osso->total=(uint16_t)(*saida)->ossos;
    osso->indices=uvria_novo_vetor(osso->total*cada,0,0);
    return le(este,osso->indices,osso->total*(int64_t)cada)?1:-1;
}
static int le_dados_ossos(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 *a,int32_t marca)
{
    if(a->tipo==2){
        uvria_AnimSub2_2 *s=novos((uint32_t)a->ossos,sizeof *s,0);
        a->dados=s;
        bool completo=le(este,s,(int32_t)((uint32_t)a->ossos*(uint32_t)sizeof(uvria_AnimSub2Disco)));
        abre_sub2(s,a->ossos);
        if(!completo)return -1;
        for(int i=0;i<a->ossos;i++)reserva_sub2(&s[i],(uint32_t)a->indices);
    }else{
        bool curta=a->tipo==1||a->tipo==4;
        a->dados=novos((uint32_t)a->chaves*(uint32_t)a->ossos,curta?48:64,curta?0:marca);
    }
    return a->indices;
}
/* _ZN14CXGS_XGMLoader21LoadPhysiqueHeader_02EPP14TXGSAnimHeaderiPP5TBoneii @0038de1c : cada osso tem uma lista de vértices de 16 bits
*/
int uvria_CXGS_XGMLoader_LoadPhysiqueHeader_02(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 **saida,int total,uvria_OssoXGM **ossos,int indice,int versao)
{
    (void)versao;
    return le_ossos(este,saida,total,ossos,indice,2)<0?-1:le_dados_ossos(este,*saida,0);
}
/* _ZN14CXGS_XGMLoader21LoadPhysiqueHeader_03EPP14TXGSAnimHeaderiPP5TBoneii @0038ea88 : a lista tem 4 bytes por vértice
*/
int uvria_CXGS_XGMLoader_LoadPhysiqueHeader_03(uvria_CXGS_XGMLoader *este,uvria_AnimXGM_2 **saida,int total,uvria_OssoXGM **ossos,int indice,int versao)
{
    (void)versao;
    return le_ossos(este,saida,total,ossos,indice,4)<0?-1:le_dados_ossos(este,*saida,0x10);
}

/* O arquivo inteiro num bloco só, com folga para os ponteiros maiores dos trechos (um a cada 12 bytes, no máximo). */
static uvria_MalhaXGM *nova_malha(int bytes)
{
    if(bytes>=0&&sizeof(uvria_MalhaXGM)!=sizeof(uvria_MalhaDisco))
        bytes+=(int)(sizeof(uvria_MalhaXGM)-sizeof(uvria_MalhaDisco))+bytes/(int)sizeof(uvria_TrechoDisco)*(int)(sizeof(uvria_TrechoXGM)-sizeof(uvria_TrechoDisco));
    return uvria_novo_vetor(bytes<0?UINT32_MAX:(uint32_t)bytes,0,0x20);
}
/* Cabeçalho do arquivo -> nativo; os ponteiros ainda guardam a distância. */
static void abre_cabecalho(uvria_MalhaXGM *malha,bool extras)
{
    uvria_MalhaDisco d; memcpy(&d,malha,sizeof d);
    malha->posicoes=(void *)(uintptr_t)d.lugares[0]; malha->normais=(void *)(uintptr_t)d.lugares[1];
    malha->indices=(void *)(uintptr_t)d.lugares[2]; malha->trechos=(void *)(uintptr_t)d.lugares[3];
    malha->uv=(void *)(uintptr_t)d.lugares[4]; malha->tangentes=(void *)(uintptr_t)d.lugares[5];
    malha->faces=(void *)(uintptr_t)d.lugares[6]; malha->cores=(void *)(uintptr_t)d.lugares[7];
    if(extras)memcpy(malha->extras,d.extras,sizeof d.extras);
}
/* Os trechos crescem onde o ponteiro é maior, e o que vem depois deles anda junto. */
static uint32_t cresce_trechos(uint8_t *base,uint32_t bytes,uint32_t trechos,uint32_t total)
{
    uint32_t cresceu=total*(uint32_t)(sizeof(uvria_TrechoXGM)-sizeof(uvria_TrechoDisco));
    if(!trechos||!cresceu)return 0;
    uint8_t *lista=base+trechos;
    uint32_t fim=trechos+total*(uint32_t)sizeof(uvria_TrechoDisco);
    memmove(base+fim+cresceu,base+fim,bytes-fim);
    for(uint32_t i=total;i--;){
        uvria_TrechoDisco d; memcpy(&d,lista+i*sizeof d,sizeof d);
        uvria_TrechoXGM novo={NULL,d.total,d.faces,d.inicio};
        memcpy(lista+i*sizeof novo,&novo,sizeof novo);
    }
    return cresceu;
}
typedef struct { uint8_t *base; uint32_t trechos,cresceu; } uvria_LugaresXGM;
static void *endereco(uvria_LugaresXGM *l,const void *distancia)
{
    uint32_t onde=(uint32_t)(uintptr_t)distancia;
    return l->base+onde+(l->trechos&&onde>l->trechos?l->cresceu:0);
}
static void *endereco_se(uvria_LugaresXGM *l,const void *distancia){return distancia?endereco(l,distancia):NULL;}
/* Troca cada distância, contada do começo do arquivo, pelo endereço. */
static void liga_malha(uvria_MalhaXGM *malha,uint32_t bytes,uint32_t cabecalho)
{
    uvria_LugaresXGM l={(uint8_t *)(malha+1)-cabecalho,(uint32_t)(uintptr_t)malha->trechos,0};
    l.cresceu=cresce_trechos(l.base,bytes,l.trechos,malha->total_trechos);
    malha->posicoes=endereco(&l,malha->posicoes);
    malha->normais=endereco_se(&l,malha->normais);
    malha->faces=endereco(&l,malha->faces);
    if(malha->trechos){
        malha->trechos=(void *)(l.base+l.trechos);
        uint16_t *materiais=(void *)(malha->trechos+malha->total_trechos);
        for(int i=0;i<malha->total_trechos;i++){malha->trechos[i].materiais=materiais;materiais+=malha->trechos[i].total;}
    }
    malha->indices=endereco_se(&l,malha->indices);
    malha->uv=endereco_se(&l,malha->uv);
    malha->tangentes=endereco_se(&l,malha->tangentes);
    malha->cores=endereco_se(&l,malha->cores);
}

typedef struct { uint32_t desconhecido_08; uint16_t total_vertices,total_faces,total_trechos,total_uv; uint32_t desconhecido_14,flags,posicoes,normais,indices,trechos,uv,tangentes,faces,cores; } uvria_Cabecalho02Lido;
typedef struct { uint8_t antes[32]; uvria_TrechoDisco lista[3]; uint8_t resto[124]; } uvria_Resto02Lido;
typedef struct { uint32_t desconhecido_08; uint16_t total_vertices,total_faces,total_trechos,total_uv; uint32_t desconhecido_14,flags,posicoes,normais,indices,trechos,uv,tangentes,faces,cores,extras[6]; uvria_Resto02Lido dados; } uvria_Modelo03Lido;
typedef struct { uvria_MalhaXGM malha; uint8_t antes[32]; uvria_TrechoXGM lista[3]; uint8_t resto[]; } uvria_ModeloTeste;
typedef struct { uvria_MalhaXGM malha; uint8_t resto[]; } uvria_ModeloCru;

/* _ZN14CXGS_XGMLoader12LoadModel_03EiPP9TXGSModel @0038f3e4
*/
bool uvria_CXGS_XGMLoader_LoadModel_03(uvria_CXGS_XGMLoader *este,int bytes,uvria_MalhaXGM **saida)
{
    uvria_MalhaXGM *malha=nova_malha(bytes);
    *saida=malha;
    malha->bytes=(uint32_t)bytes;
    bool completo=le(este,&malha->desconhecido_08,bytes-8);
    if(sizeof *malha!=sizeof(uvria_MalhaDisco)&&bytes>(int)sizeof(uvria_MalhaDisco))
        memmove(malha+1,(uint8_t *)malha+sizeof(uvria_MalhaDisco),(uint32_t)bytes-sizeof(uvria_MalhaDisco));
    abre_cabecalho(malha,true);
    if(!completo)return false;
    liga_malha(malha,(uint32_t)bytes,0x54);
    return true;
}
/* _ZN14CXGS_XGMLoader12LoadModel_02EiPP9TXGSModel @0038da08 : cabeçalho antigo, sem os 24 bytes extras
*/
bool uvria_CXGS_XGMLoader_LoadModel_02(uvria_CXGS_XGMLoader *este,int bytes,uvria_MalhaXGM **saida)
{
    uvria_MalhaXGM *malha=nova_malha(bytes+24);
    *saida=malha;
    malha->bytes=(uint32_t)bytes+24;
    bool completo=le(este,&malha->desconhecido_08,0x34);
    abre_cabecalho(malha,false);
    if(!completo)return false;
    memset(malha->extras,0,sizeof malha->extras);
    if(!le(este,malha+1,bytes-0x3c))return false;
    liga_malha(malha,(uint32_t)bytes,0x3c);
    return true;
}
