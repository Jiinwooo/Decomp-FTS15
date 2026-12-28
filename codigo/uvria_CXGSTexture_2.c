#include "uvria_fts15_tipos.h"
typedef struct uvria_Textura_2 uvria_Textura_2;
struct uvria_Textura_2 {
    uint16_t largura,largura_original,altura,altura_original;
    float largura_f,altura_f;
    int32_t niveis,formato,formato_paleta,bytes_paleta;
    uint8_t estado,desconhecido_21[3];
    uint8_t *dados,*paleta;
    uint32_t id,desconhecido_30,desconhecido_34,marcas;
    int32_t minimo,maximo;
};
typedef struct {
    uint8_t desconhecido_00[17 + UVRIA_PONTEIROS(1)], preferencia_formato, opcao8, opcao4, marcas, opcao2, desconhecido_16[2];
    int32_t minimo,maximo;
} uvria_OpcoesTex_2;
typedef struct uvria_FormatoTex_2 uvria_FormatoTex_2;
struct uvria_FormatoTex_2 {
    const char *extensao;
    int32_t prioridade;
    uint32_t flags;
    int (*testar)(const void *,int);
    uvria_Textura_2 *(*carregar)(const void *,int,const uvria_OpcoesTex_2 *,bool);
    bool (*salvar)(uvria_Textura_2 *,const char *,int);
    void *desconhecido_18;
    uvria_FormatoTex_2 *proximo;
};
typedef struct uvria_ArquivoTex_2 uvria_ArquivoTex_2;
typedef struct {int64_t tamanho,tempo;} uvria_AtributosTex_2;
typedef struct {
    void *destroi;void (*destroi_e_apaga)(uvria_ArquivoTex_2 *);
    int64_t (*Read)(uvria_ArquivoTex_2 *,void *,int64_t);
    void *escrever,*posicao;
    int64_t (*buscar)(uvria_ArquivoTex_2 *,int64_t,int);
    const uvria_AtributosTex_2 *(*atributos)(uvria_ArquivoTex_2 *);
    void *fechar;bool (*aberto)(uvria_ArquivoTex_2 *);
    void *anteriores[4];
    void *(*mapear)(uvria_ArquivoTex_2 *);
} uvria_ArquivoTexVT_2;
struct uvria_ArquivoTex_2 {const uvria_ArquivoTexVT_2 *vt;};
UVRIA_LAYOUT32(uvria_Textura_2,dados,0x24);
UVRIA_LAYOUT32(uvria_Textura_2,paleta,0x28);
UVRIA_LAYOUT32(uvria_Textura_2,id,0x2c);
UVRIA_LAYOUT32(uvria_Textura_2,marcas,0x38);
UVRIA_TAMANHO32(uvria_Textura_2,0x44);
UVRIA_TAMANHO32(uvria_OpcoesTex_2,32);
UVRIA_LAYOUT32(uvria_FormatoTex_2,proximo,0x1c);
UVRIA_LAYOUT32(uvria_ArquivoTexVT_2,mapear,0x34);
UVRIA_JOGO(_ZN11CXGSTexture16ms_pFileHandlersE) extern uvria_FormatoTex_2 *uvria_formatos_textura;
UVRIA_JOGO(s_uTextureBindings) extern uint32_t uvria_texturas_ligadas[8];
UVRIA_JOGO(glTexParameteri) extern void uvria_glTexParameteri(uint32_t,uint32_t,int32_t);
UVRIA_JOGO(glDeleteTextures) extern void uvria_glDeleteTextures(int,const uint32_t *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Z20GetMaxNumMips_IPhoneiii) extern int uvria_GetMaxNumMips_IPhone(int,int,int);
UVRIA_JOGO(_Z18GetDataSize_IPhoneiii) extern int uvria_GetDataSize_IPhone(int,int,int);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoTex_2 *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);

/* Formatos e classes de armazenamento da implementação original. */
static unsigned bits_pixel(int formato)
{
    switch(formato){
        case 0:case 1:case 2:case 6:case 13:case 22:return 16;
        case 4:case 8:case 16:case 17:case 23:case 24:case 252:return 4;
        case 5:case 9:case 10:case 12:case 25:case 26:case 253:return 8;
        case 11:return 24;
        case 14:case 15:return 2;
        default:return 32;
    }
}
static unsigned bits_acesso(int formato)
{
    unsigned bits=bits_pixel(formato);
    return bits==2||bits==24?32:bits;
}
static uint32_t le_pixel(const uint8_t *p,unsigned bytes)
{
    if(bytes==1)return *p;
    if(bytes==2){uint16_t v;memcpy(&v,p,2);return v;}
    uint32_t v;memcpy(&v,p,4);return v;
}
static void grava_pixel(uint8_t *p,uint32_t valor,unsigned bytes)
{
    if(bytes==1){*p=(uint8_t)valor;return;}
    if(bytes==2){uint16_t v=(uint16_t)valor;memcpy(p,&v,2);return;}
    memcpy(p,&valor,4);
}
static void ajusta_dimensoes(uvria_Textura_2 *t)
{
    if(t){t->largura_f=(float)t->largura;t->altura_f=(float)t->altura;}
}
static uvria_Textura_2 *carrega(const void *dados,int bytes,const uvria_OpcoesTex_2 *op,uvria_FormatoTex_2 *formato,bool local)
{
    if(formato){
        if(formato->testar(dados,bytes)!=1)return NULL;
    }else{
        for(formato=uvria_formatos_textura;formato;formato=formato->proximo)
            if(formato->testar(dados,bytes)==1)break;
        if(!formato)return NULL;
    }
    uvria_Textura_2 *t=formato->carregar(dados,bytes,op,local);
    ajusta_dimensoes(t);
    return t;
}

/* _ZN11CXGSTexture19ApplyTexAddressModeEv @003a53f4
*/
void uvria_CXGSTexture_ApplyTexAddressMode(uvria_Textura_2 *este)
{
    uint32_t w=este->largura,h=este->altura;
    bool pot=!(w&(w-1))&&!(h&(h-1));
    uvria_glTexParameteri(0xde1,0x2802,pot&&!(este->marcas&1)?0x2901:0x812f);
    uvria_glTexParameteri(0xde1,0x2803,pot&&!(este->marcas&2)?0x2901:0x812f);
    este->marcas&=~32u;
}
/* _ZN11CXGSTexture8GetPixelEii @003a85a8
 * Provas complementares: todos os formatos, dimensões 8x8 e pixels
 * interiores; também caminho dados=NULL.
*/
uint8_t *uvria_CXGSTexture_GetPixel(uvria_Textura_2 *este,int x,int y)
{
    if(x<0||y<0||x>=este->largura||y>=este->altura||!este->dados)return NULL;
    unsigned b=bits_pixel(este->formato);
    uint32_t deslocamento=((este->largura*b)>>3)*(uint32_t)y+(b>>3)*(uint32_t)x;
    return este->dados+deslocamento;
}
/* _ZN11CXGSTexture8SaveNameEPKc22EXGSTextureSaveQuality @003a5154
*/
bool uvria_CXGSTexture_SaveName(uvria_Textura_2 *este,const char *nome,int qualidade)
{
    const char *ext=strrchr(nome,'.');
    if(ext)
        for(uvria_FormatoTex_2 *f=uvria_formatos_textura;f;f=f->proximo)
            if(f->salvar&&!strcasecmp(ext,f->extensao))return f->salvar(este,nome,qualidade);
    return uvria_formatos_textura&&uvria_formatos_textura->salvar?uvria_formatos_textura->salvar(este,nome,qualidade):false;
}
/* _ZN11CXGSTexture10LoadBufferEPKviRK18CXGSTexLoadOptionsP23TXGSTexture_FileHandlerb @003a4e28
*/
uvria_Textura_2 *uvria_CXGSTexture_LoadBuffer(const void *dados,int bytes,const uvria_OpcoesTex_2 *op,uvria_FormatoTex_2 *formato,bool local)
{
    return carrega(dados,bytes,op,formato,local);
}
/* _ZN11CXGSTexture9LoadPixelEPhib @003a86d0
*/
uint32_t uvria_CXGSTexture_LoadPixel(uvria_Textura_2 *este,uint8_t *pixel,int indice,bool paleta)
{
    if(!pixel)return 0;
    unsigned b=bits_acesso(este->formato);
    uint32_t v=b==4?(*pixel>>((indice&1)*4))&15u:le_pixel(pixel,b>>3);
    if(paleta&&este->paleta){
        unsigned bytes=este->formato_paleta==3?4:2;
        v=le_pixel(este->paleta+(uint32_t)(v*bytes),bytes);
    }
    return v;
}
/* _ZN11CXGSTexture10StorePixelEPhjib @003a87a4
*/
void uvria_CXGSTexture_StorePixel(uvria_Textura_2 *este,uint8_t *pixel,uint32_t cor,int indice,bool paleta)
{
    if(!pixel)return;
    if(paleta&&este->paleta){
        int passo=este->formato_paleta==3?4:2;
        int offset=0;
        if(passo<este->bytes_paleta){
            do{
                if(le_pixel(este->paleta+offset,passo)==cor)break;
                offset+=passo;
            }while(offset<este->bytes_paleta-passo);
        }
        cor=(uint32_t)(offset/passo);
    }
    unsigned b=bits_acesso(este->formato);
    if(b==4){
        if(indice&1)*pixel=(uint8_t)((*pixel&15u)|(cor<<4));
        else *pixel=(uint8_t)((*pixel&240u)|(cor&15u));
    }else grava_pixel(pixel,cor,b>>3);
    este->estado=1;
}
/* _ZN11CXGSTextureD2Ev @003a837c
*/
uvria_Textura_2 *uvria_CXGSTexture_destroi(uvria_Textura_2 *este)
{
    if(este->dados){uvria_apaga_vetor(este->dados);este->dados=NULL;}
    if(este->paleta){uvria_apaga_vetor(este->paleta);este->paleta=NULL;}
    if(este->id){
        for(size_t i=0;i<sizeof uvria_texturas_ligadas/sizeof *uvria_texturas_ligadas;i++)
            if(uvria_texturas_ligadas[i]==este->id)uvria_texturas_ligadas[i]=0;
        uvria_glDeleteTextures(1,&este->id);
    }
    return este;
}
/* _ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb @003a8260
*/
uvria_Textura_2 *uvria_CXGSTexture_cria_dimensoes(uvria_Textura_2 *este,int largura,int altura,int mips,int formato,int heap,bool local)
{
    (void)heap;(void)local;
    este->largura=este->largura_original=(uint16_t)largura;
    este->altura=este->altura_original=(uint16_t)altura;
    int max=uvria_GetMaxNumMips_IPhone(largura,altura,formato);
    este->niveis=mips==1?1:max;este->formato=formato;
    este->formato_paleta=este->bytes_paleta=0;este->estado=0;
    este->dados=este->paleta=NULL;este->id=este->desconhecido_30=este->desconhecido_34=0;
    este->marcas=0;este->minimo=4;este->maximo=1;
    ajusta_dimensoes(este);
    int n=uvria_GetDataSize_IPhone(este->largura,este->altura,formato);
    este->dados=uvria_novo_vetor(n<0?UINT32_MAX:(uint32_t)n,0,0);
    este->estado=1;
    return este;
}
/* _ZN11CXGSTexture19OpenBestTextureFileEPKcPP23TXGSTexture_FileHandler @003a4c48
 * Prova complementar com ponto seguido de NUL na saída de strlcpy;
 * união de coberturas deixa somente a falha do canário da pilha,
 * inatingível com nomes/extensões válidos que cabem em caminho.
*/
uvria_ArquivoTex_2 *uvria_CXGSTexture_OpenBestTextureFile(const char *nome,uvria_FormatoTex_2 **encontrado)
{
    char caminho[4096];
    *encontrado=NULL;
    uvria_strlcpy(caminho,nome,4096);
    char *ext=strrchr(caminho,'.');
    if(!ext)ext=caminho+strlen(caminho);
    for(uvria_FormatoTex_2 *f=uvria_formatos_textura;f;f=f->proximo){
        strcpy(ext,f->extensao);
        uvria_ArquivoTex_2 *arq=uvria_CXGSFileSystem_fopen(caminho,"rb",0);
        if(arq){
            if(arq->vt->aberto(arq)){*encontrado=f;return arq;}
            arq->vt->destroi_e_apaga(arq);
        }
    }
    return NULL;
}
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcj13EXGSMemHeapID) extern uvria_ArquivoTex_2 *uvria_CXGSFileSystem_fopen_flags(const char *,uint32_t,int);
/* _ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb @003a4f00
*/
uvria_Textura_2 *uvria_CXGSTexture_LoadName(const char *nome,const uvria_OpcoesTex_2 *op,bool melhor,bool local)
{
    if(!nome)return NULL;
    uvria_FormatoTex_2 *formato=NULL;
    uvria_ArquivoTex_2 *arq=melhor?uvria_CXGSTexture_OpenBestTextureFile(nome,&formato):uvria_CXGSFileSystem_fopen_flags(nome,1,0);
    if(!arq)return NULL;
    uvria_Textura_2 *t=NULL;
    int bytes;
    if(arq->vt->aberto(arq)&&(bytes=(int)arq->vt->atributos(arq)->tamanho)>0){
        void *mapa=arq->vt->mapear(arq),*dados=mapa;
        if(!dados){
            dados=uvria_novo_vetor((uint32_t)bytes,0,0);
            if(dados&&arq->vt->Read(arq,dados,bytes)!=bytes){
                arq->vt->destroi_e_apaga(arq);
                uvria_apaga_vetor(dados);
                return NULL;
            }
        }
        if(dados){
            uvria_OpcoesTex_2 minhas=*op;
            if(formato&&(formato->flags&1))minhas.preferencia_formato=1;
            t=carrega(dados,bytes,&minhas,formato,local);
            if(mapa)arq->vt->buscar(arq,bytes,1);
            else uvria_apaga_vetor(dados);
        }
    }
    arq->vt->destroi_e_apaga(arq);
    return t;
}

UVRIA_JOGO(s_iActiveTexture) extern int32_t uvria_unidade_ativa;
UVRIA_JOGO(glActiveTexture) extern void uvria_glActiveTexture(uint32_t);
UVRIA_JOGO(glBindTexture) extern void uvria_glBindTexture(uint32_t,uint32_t);
UVRIA_JOGO(glGetFloatv) extern void uvria_glGetFloatv(uint32_t,float *);
UVRIA_JOGO(glTexParameterf) extern void uvria_glTexParameterf(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z43XGSGraphics_Android_GetAnisotropicSupportedv) extern uint8_t uvria_XGSGraphics_Android_GetAnisotropicSupported(void);
UVRIA_JOGO(_Z21RebuildMipMaps_IPhoneP11CXGSTexture20EXGSTex_MipGenFilter) extern void uvria_RebuildMipMaps_IPhone(uvria_Textura_2 *,int);
UVRIA_JOGO(_ZN11CXGSTexture13ResetAllFlagsEi) extern void uvria_CXGSTexture_ResetAllFlags(uvria_Textura_2 *,int);
void uvria_CXGSTexture_ApplyTexAddressMode(uvria_Textura_2 *este);

/* _Z13XGSSetTextureiP11CXGSTexture @003a8904 : põe a textura na unidade e aplica filtro e repetição que mudaram
*/
void uvria_XGSSetTexture(int unidade,uvria_Textura_2 *textura)
{
    enum { TEXTURA_2D=0xde1,UNIDADE_0=0x84c0,FILTRO_MAIOR=0x2800,FILTRO_MENOR=0x2801,PONTO=0x2600,LINEAR=0x2601 };
    if(!textura)return;
    if(textura->estado)uvria_RebuildMipMaps_IPhone(textura,-1);
    uint32_t id=textura->id;
    if(uvria_texturas_ligadas[unidade]!=id){
        uvria_glActiveTexture((uint32_t)unidade+UNIDADE_0);
        uvria_glBindTexture(TEXTURA_2D,id);
        uvria_texturas_ligadas[unidade]=id;
    }
    if(textura->marcas&0x10){
        uvria_glActiveTexture((uint32_t)unidade+UNIDADE_0);
        bool mips=textura->minimo>=2&&textura->minimo<=6&&textura->niveis>1;
        int filtro=PONTO;
        switch(textura->minimo){
            case 1:filtro=LINEAR;break;
            case 2:if(mips)filtro=0x2700;break;
            case 3:if(mips)filtro=0x2702;break;
            case 4:filtro=mips?0x2701:LINEAR;break;
            case 5:case 6:filtro=mips?0x2703:LINEAR;break;
        }
        uvria_glTexParameteri(TEXTURA_2D,FILTRO_MENOR,filtro);
        if(textura->minimo==6&&uvria_XGSGraphics_Android_GetAnisotropicSupported()==1&&textura->niveis>1){
            float maxima=1;
            uvria_glGetFloatv(0x84ff,&maxima);
            uvria_glTexParameterf(TEXTURA_2D,0x84fe,maxima);
        }
        uvria_glTexParameteri(TEXTURA_2D,FILTRO_MAIOR,textura->maximo==1?LINEAR:PONTO);
        uvria_CXGSTexture_ResetAllFlags(textura,(int)(textura->marcas&~0x10u));
    }
    if(textura->marcas&0x20){
        if(uvria_unidade_ativa!=unidade){uvria_glActiveTexture((uint32_t)unidade+UNIDADE_0);uvria_unidade_ativa=unidade;}
        uvria_CXGSTexture_ApplyTexAddressMode(textura);
    }
}
