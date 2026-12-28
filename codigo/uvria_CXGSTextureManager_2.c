/* Gerenciador de texturas: referências, entradas e recursos de reserva. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t largura,largura_original,altura,altura_original;
    float largura_f,altura_f;
    int32_t niveis,formato,formato_paleta,bytes_paleta;
    uint8_t estado,desconhecido_21[3];
    uint8_t *dados,*paleta;
    uint32_t id,desconhecido_30,desconhecido_34,marcas;
    int32_t minimo,maximo;
} uvria_TexGer_2;
typedef struct {
    int estado;uint32_t referencias;uvria_TexGer_2 *textura;
    bool proprio;uint8_t desconhecido_d[3];
    uint32_t hash;int tipo;char nome[128];
} uvria_EntradaTexGer_2;
typedef struct {
#if UINTPTR_MAX==UINT32_MAX
    uint32_t opaco[1];
#else
    uint32_t opaco[10];
#endif
    char nome[32];
} uvria_MutexTexGer_2;
typedef struct {
    uvria_EntradaTexGer_2 *entradas;int total,capacidade;uint32_t ativos;
    uvria_MutexTexGer_2 mutex;
} uvria_GestorTex_2;
UVRIA_TAMANHO32(uvria_TexGer_2,0x44);
UVRIA_LAYOUT32(uvria_TexGer_2,dados,0x24);
UVRIA_TAMANHO32(uvria_EntradaTexGer_2,0x98);
UVRIA_LAYOUT32(uvria_EntradaTexGer_2,nome,0x18);
UVRIA_LAYOUT32(uvria_GestorTex_2,mutex,0x10);
UVRIA_TAMANHO32(uvria_MutexTexGer_2,36);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_TexGer_2 *uvria_CXGSTexture_destroi(uvria_TexGer_2 *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);

static void libera_tex(uvria_EntradaTexGer_2 *e)
{
    if(e->estado==2&&e->proprio&&e->textura)uvria_apaga(uvria_CXGSTexture_destroi(e->textura));
    e->estado=0;
}
/* _ZN18CXGSTextureManager14ReleaseTextureEib @003a75bc
*/
void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTex_2 *este,int indice,bool forcar)
{
    uvria_XGSMutex_Lock(&este->mutex);
    uvria_EntradaTexGer_2 *e=&este->entradas[indice];
    if(e->estado){
        do{
            if(--e->referencias==0){libera_tex(e);break;}
            if(!forcar){uvria_XGSMutex_Unlock(&este->mutex);return;}
        }while(e->estado);
    }
    --este->ativos;
    uvria_XGSMutex_Unlock(&este->mutex);
}
/* _ZN18CXGSTextureManager10AddTextureEP11CXGSTexture15EXGSTextureTypePKcPib @003a7cd4
 * Complemento: 800 casos de comprimentos variados; dublê nativo verificou
 * cópia de 127 caracteres de uma entrada com 160, terminador no índice 127,
 * mutante -2 rejeitado. Estado 1 trocado por 2 é equivalente no trecho sob
 * mutex antes da escrita final de estado 2; mutante de referências rejeitado.
*/
int uvria_CXGSTextureManager_AddTexture(uvria_GestorTex_2 *este,uvria_TexGer_2 *textura,int tipo,const char *nome,int *saida,bool proprio)
{
    uvria_XGSMutex_Lock(&este->mutex);++este->ativos;
    int i;
    for(i=0;i<este->total;i++)if(!este->entradas[i].estado)break;
    if(i==este->total)++este->total;
    uint32_t hash=nome?uvria_XGSHash(nome):0;
    uvria_EntradaTexGer_2 *e=&este->entradas[i];
    e->estado=1;e->referencias=1;e->textura=NULL;e->hash=hash;e->tipo=tipo;
    strncpy(e->nome,nome?nome:"",sizeof e->nome);e->nome[sizeof e->nome-1]=0;
    e->textura=textura;e->proprio=proprio;e->estado=2;
    if(saida)*saida=0;
    uvria_XGSMutex_Unlock(&este->mutex);
    return i;
}

typedef struct { uint32_t tamanho_do_item,quantos; uvria_EntradaTexGer_2 itens[]; } uvria_ListaTexGer_2;
typedef struct { uint32_t tamanho_do_item,quantos; uvria_EntradaTexGer_2 itens[4]; } uvria_ListaTexGer4_2;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN8XGSMutexC1EPKc12EXGSProtocol) extern void *uvria_XGSMutex_cria(void *,const char *,int);
UVRIA_JOGO(_ZN8XGSMutexD1Ev) extern void *uvria_XGSMutex_destroi(void *);
UVRIA_JOGO(_ZN9XGSThread11SleepThreadEi) extern void uvria_XGSThread_SleepThread(int);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_TexGer_2 *uvria_CXGSTexture_cria_dimensoes(uvria_TexGer_2 *,int,int,int,int,int,bool);
UVRIA_JOGO(_ZNK11CXGSTexture11GetDataSizeEv) extern int uvria_CXGSTexture_GetDataSize(const uvria_TexGer_2 *);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_TexGer_2 *,int);
UVRIA_JOGO(_ZN18CXGSTextureManager23s_iDummyTextureRefCountE) extern int32_t uvria_texturas_reserva_usos;
UVRIA_JOGO(_ZN18CXGSTextureManager16s_pDummyTexturesE) extern uvria_TexGer_2 *uvria_texturas_reserva[3];
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTex_2 *uvria_XGS_pTex;

/* Textura lisa de 1x1; o desenho usa quando a de verdade ainda não chegou. */
static void cria_reserva(int qual,uint32_t cor)
{
    uvria_TexGer_2 *t=uvria_CXGSTexture_cria_dimensoes(uvria_novo(sizeof(uvria_TexGer_2),0,0),1,1,1,3,0,false);
    uvria_texturas_reserva[qual]=t;
    int bytes=uvria_CXGSTexture_GetDataSize(t);
    if(cor==0||cor==UINT32_MAX)memset(t->dados,(int)(cor&255u),(uint32_t)bytes);
    else for(int i=0;i<bytes>>2;i++)memcpy(t->dados+i*4,&cor,4);
    t->estado=1;
    uvria_CXGSTexture_RebuildMipMaps(t,-1);
}
/* _ZN18CXGSTextureManagerC2Ei @003a6f88
*/
uvria_GestorTex_2 *uvria_CXGSTextureManager_cria(uvria_GestorTex_2 *este,int total)
{
    este->entradas=NULL;
    uvria_XGSMutex_cria(&este->mutex,NULL,0);
    if(total){
        uint64_t bytes=(uint64_t)(uint32_t)total*sizeof(uvria_EntradaTexGer_2)+sizeof(uvria_ListaTexGer_2);
        uvria_ListaTexGer_2 *lista=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
        lista->tamanho_do_item=sizeof(uvria_EntradaTexGer_2);lista->quantos=(uint32_t)total;
        for(int i=0;i<total;i++){lista->itens[i].estado=0;lista->itens[i].referencias=0;}
        este->entradas=lista->itens;
    }
    if(!uvria_texturas_reserva_usos){cria_reserva(0,UINT32_MAX);cria_reserva(1,0xff000000u);cria_reserva(2,0);}
    uvria_texturas_reserva_usos++;
    este->total=0;este->capacidade=total;este->ativos=0;
    return este;
}
/* _ZN18CXGSTextureManagerD2Ev @003a71e4
*/
uvria_GestorTex_2 *uvria_CXGSTextureManager_destroi(uvria_GestorTex_2 *este)
{
    uvria_XGSMutex_Lock(&este->mutex);
    if(este->capacidade){
        for(int i=0;i<este->capacidade;i++){
            if(!este->entradas[i].estado)continue;
            while(este->entradas[i].estado==1){
                uvria_XGSMutex_Unlock(&uvria_XGS_pTex->mutex);
                uvria_XGSThread_SleepThread(5);
                uvria_XGSMutex_Lock(&uvria_XGS_pTex->mutex);
            }
            uvria_EntradaTexGer_2 *e=&este->entradas[i];
            if(e->estado){e->referencias=0;libera_tex(e);}
        }
        if(este->entradas)uvria_apaga_vetor(UVRIA_DONO_DE(este->entradas,uvria_ListaTexGer_2,itens));
        if(!--uvria_texturas_reserva_usos)
            for(size_t i=0;i<sizeof uvria_texturas_reserva/sizeof *uvria_texturas_reserva;i++){
                if(uvria_texturas_reserva[i])uvria_apaga(uvria_CXGSTexture_destroi(uvria_texturas_reserva[i]));
                uvria_texturas_reserva[i]=NULL;
            }
        este->capacidade=0;
    }
    uvria_XGSMutex_Unlock(&este->mutex);
    uvria_XGSMutex_destroi(&este->mutex);
    return este;
}
