/* Escrita de pixel em formatos compactos e construção do escritor. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t largura,largura_original,altura,altura_original;float largura_f,altura_f;
    int32_t niveis,formato,formato_paleta,bytes_paleta;
    uint8_t estado,desconhecido_21[3];uint8_t *dados,*paleta;
    uint32_t id,desconhecido_30,desconhecido_34,marcas;int32_t minimo,maximo;
} uvria_TexWriter_2;
typedef struct {
    int formato_primario,formato_secundario;uint8_t desconhecido_08[8 + UVRIA_PONTEIROS(1)];
    uint8_t sem_mips,desconhecido_11,opcao8,opcao4,marcas,opcao2,desconhecido_16[2];int minimo,maximo;
} uvria_OptWriter_2;
typedef struct { const void *const *vt; uvria_TexWriter_2 *textura; } uvria_Writer_2;
UVRIA_TAMANHO32(uvria_TexWriter_2,0x44);
UVRIA_LAYOUT32(uvria_TexWriter_2,formato,0x14);
UVRIA_TAMANHO32(uvria_OptWriter_2,32);
UVRIA_JOGO(_ZTV17CXGSTextureWriter) extern const void *const uvria_vt_CXGSTextureWriter[];
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_TexWriter_2 *,int,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_TexWriter_2 *uvria_CXGSTexture_cria_dimensoes(uvria_TexWriter_2 *,int,int,int,int,int,bool);
UVRIA_JOGO(_ZN11CXGSTexture19ApplyTexLoadOptionsERK18CXGSTexLoadOptions) extern void uvria_CXGSTexture_ApplyTexLoadOptions(uvria_TexWriter_2 *,const uvria_OptWriter_2 *);
/* FUN_003de65c @003ce65c
 * Complemento: 800 casos do formato 1 e cores com todos os canais não
 * nulos, matou o mutante do deslocamento do canal verde (3 para 4).
*/
void uvria_CXGSTextureWriter_pixel(uvria_TexWriter_2 *este,uint32_t cor,int linha,int coluna)
{
    void *p=uvria_CXGSTexture_GetPixel(este,0,linha);
    uint32_t g=(cor>>8)&255,b=cor&255,r=(cor>>16)&255,a=cor>>24;
    uint16_t v;
    switch(este->formato){
        case 0:v=(uint16_t)(((cor>>8)&0xf800u)|((g&0xfc)<<3)|(b>>3));break;
        case 1:v=(uint16_t)(((cor>>8)&0xf800u)|((g&0xf8)<<3)|((b>>2)&0x3e)|(a>>7));break;
        case 2:v=(uint16_t)(((cor>>8)&0xf000u)|((g&0xf0)<<4)|(b&0xf0)|(a>>4));break;
        case 3:((uint32_t *)p)[coluna]=(a<<24)|(b<<16)|(g<<8)|r;return;
        case 12:((uint8_t *)p)[coluna]=(uint8_t)r;return;
        case 13:v=(uint16_t)(r|(a<<8));break;
        default:return;
    }
    ((uint16_t *)p)[coluna]=v;
}
/* _ZN17CXGSTextureWriterC1ERK18CXGSTexLoadOptionsiibb @003ce520
*/
uvria_Writer_2 *uvria_CXGSTextureWriter_cria(uvria_Writer_2 *este,const uvria_OptWriter_2 *op,int largura,int altura,bool simplifica,bool primario)
{
    este->vt=uvria_vt_CXGSTextureWriter+2;
    int formato=primario?op->formato_primario:op->formato_secundario;
    if(!op->opcao8&&!op->opcao4){
        if(formato==3&&simplifica)formato=0;
        if(primario&&(formato==1||formato==2))formato=0;
        else if(!primario&&formato==0)formato=2;
    }
    uvria_TexWriter_2 *t=uvria_novo(sizeof(*t),0,0);
    t=uvria_CXGSTexture_cria_dimensoes(t,largura,altura,op->sem_mips^1,formato,0,false);
    este->textura=t;
    if(t){t->largura_original=(uint16_t)largura;t->altura_original=(uint16_t)altura;}
    uvria_CXGSTexture_ApplyTexLoadOptions(t,op);
    return este;
}
