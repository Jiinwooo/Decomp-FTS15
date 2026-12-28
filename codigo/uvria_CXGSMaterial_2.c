/* Material gráfico: conversão do registro de arquivo e vida das texturas. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct {
    uint32_t cabecalho[2],cores[3];
    uint16_t tipos[4];int16_t total;
    char nomes[4][64],nome[64];
    uint8_t desconhecido_15e[6];uint32_t flags;
} uvria_FonteMaterial_2;
typedef struct {
    char nome[64 + UVRIA_PONTEIROS(1)];uint32_t hash;int total;uint32_t tipos[4];
    char nomes[4][64];uint32_t flags;float cores[3][4];
    bool desconhecido_18c,desconhecido_18d;uint8_t desconhecido_18e[2];uint32_t formato;
    bool normal,especular,outro;uint8_t desconhecido_197;
    void (*callback)(int,uint16_t);bool recursos;uint8_t desconhecido_19d;uint16_t texturas[4];
    uint8_t desconhecido_1a6[2];int shader_vertice,shader_pixel;uintptr_t estado,desconhecido_1b4;
} uvria_MaterialReal_2;
typedef struct {
    uint16_t largura;uint8_t desconhecido_02[2];
    uint16_t altura;uint8_t desconhecido_06[14];
    int formato;uint8_t desconhecido_18[8];uint8_t estado;
    uint32_t *pixels;uint8_t desconhecido_28[16];uint32_t marcas;int minimo,maximo;
} uvria_TexAlpha_2;
typedef struct { int estado;uint32_t referencias;uvria_TexAlpha_2 *textura;uint8_t desconhecido_0c[140]; } uvria_EntradaAlpha_2;
typedef struct { uvria_EntradaAlpha_2 *entradas;int desconhecido_04,total; } uvria_GestorAlpha_2;
UVRIA_TAMANHO_FIXO(uvria_FonteMaterial_2,360);
UVRIA_LAYOUT_FIXO(uvria_FonteMaterial_2,flags,0x164);
UVRIA_LAYOUT32(uvria_MaterialReal_2,callback,0x198);
UVRIA_LAYOUT32(uvria_MaterialReal_2,texturas,0x19e);
UVRIA_TAMANHO32(uvria_MaterialReal_2,0x1b8);
UVRIA_LAYOUT32(uvria_TexAlpha_2,pixels,0x24);
UVRIA_TAMANHO32(uvria_EntradaAlpha_2,0x98);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorAlpha_2 *uvria_XGS_pTex;
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_ZN10CXGSMatLib14DetachMaterialEP12CXGSMaterial) extern void uvria_CXGSMatLib_DetachMaterial(uvria_MaterialReal_2 *);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
/* _ZN12CXGSMaterial12FixAlphaFlagEv @0039935c
 * Prova complementar: 200 casos com pixel 0xff000000 e flags 0/1;
 * mutantes alfa opaco 256 e máscara 5 reprovados.
*/
void uvria_CXGSMaterial_FixAlphaFlag(uvria_MaterialReal_2 *este){
    if(este->flags&4)return;
    unsigned id=este->texturas[0];
    if(id==UINT16_MAX||uvria_XGS_pTex->total<=(int)id)return;
    uvria_TexAlpha_2 *t=uvria_XGS_pTex->entradas[id].textura;
    if(!t)return;
    if(t->formato==3){
        if(t->pixels){
            int32_t total=(int32_t)((uint32_t)t->largura*t->altura);
            if(!total)return;
            int32_t i=0;
            do{
                uint32_t a=t->pixels[i]>>24;
                if(a&&a!=255){este->flags|=4;return;}
                ++i;
            }while(i<total);
            return;
        }
    }else if(t->formato!=2&&t->formato!=15&&t->formato!=17)return;
    este->flags|=4;
}
/* _ZN12CXGSMaterialC2EPK9TMaterial @00397f5c
*/
uvria_MaterialReal_2 *uvria_CXGSMaterial_cria_de(uvria_MaterialReal_2 *este,const uvria_FonteMaterial_2 *fonte){
    este->total=fonte->total;este->flags=fonte->flags;
    este->desconhecido_18c=este->desconhecido_18d=false;
    este->callback=NULL;este->recursos=false;
    este->normal=este->especular=este->outro=false;este->formato=0;
    este->shader_vertice=este->shader_pixel=-1;
    este->estado=este->desconhecido_1b4=0;
    for(int i=0;i<3;i++){
        uint32_t c=fonte->cores[i];
        este->cores[i][0]=(float)((c>>16)&255u)/255.0f;
        este->cores[i][1]=(float)((c>>8)&255u)/255.0f;
        este->cores[i][2]=(float)(c&255u)/255.0f;
        este->cores[i][3]=(float)(c>>24)/255.0f;
    }
    este->cores[2][3]=(float)(fonte->cores[2]>>24)/2.55f;
    strncpy(este->nome,fonte->nome,sizeof este->nome);
    este->nome[63]='\0';
    este->hash=uvria_XGSHash(este->nome);
    for(int i=0;i<4;i++){
        este->tipos[i]=fonte->tipos[i];
        strcpy(este->nomes[i],fonte->nomes[i]);
        este->texturas[i]=UINT16_MAX;
    }
    return este;
}
/* _ZN12CXGSMaterial16ReleaseResourcesEv @00398ea4
 * Prova Clang suplementar: descarte sintético ativa callback após a
 * primeira textura. Mantém os demais IDs; mutante sem rechecagem falha.
*/
void uvria_CXGSMaterial_ReleaseResources(uvria_MaterialReal_2 *este){
    uvria_CXGSMatLib_DetachMaterial(este);
    if(!este->recursos||este->callback)return;
    for(int i=0;i<4;i++){
        if(este->texturas[i]!=UINT16_MAX&&!este->callback){
            uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,este->texturas[i],false);
            este->texturas[i]=UINT16_MAX;
        }
    }
    este->recursos=false;
}
