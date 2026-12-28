/* Aquisição e redimensionamento das texturas da interface. */
#include "uvria_FTS2D.h"
#include "uvria_CXGSTextureManager.h"
#include "uvria_CTeam.h"
#include "uvria_CFEImages.h"
/* Esta visão inclui o tipo de textura a 0x10, necessário na cópia para outra resolução. */
typedef struct {
    uint16_t largura,pad02,altura;uint8_t reservado06[10];int32_t tipo,formato;uint8_t reservado18[8],estado;
    void *dados;uint8_t reservado28[16 + UVRIA_PONTEIROS(1)];uint32_t marcas;int32_t minimo,maximo;
} uvria_Textura_FETU;
UVRIA_LAYOUT32(uvria_Textura_FETU,tipo,0x10);
UVRIA_LAYOUT32(uvria_Textura_FETU,formato,0x14);
UVRIA_LAYOUT32(uvria_Textura_FETU,dados,0x24);
UVRIA_LAYOUT32(uvria_Textura_FETU,marcas,0x38);
UVRIA_TAMANHO32(uvria_Textura_FETU,0x44);
typedef struct {int32_t estado;uint32_t refs;uvria_Textura_FETU *textura;uint8_t restante[140];} uvria_Entrada_FETU;
UVRIA_TAMANHO32(uvria_Entrada_FETU,0x98);
typedef struct {uvria_Entrada_FETU *entradas;int32_t usados,capacidade;} uvria_Gestor_FETU;
UVRIA_LAYOUT32(uvria_Gestor_FETU,capacidade,8);
UVRIA_JOGO(XGS_pTex) extern uvria_Gestor_FETU *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_Gestor_FETU *gestor,int32_t item,bool imediato);
UVRIA_JOGO(_ZN18CXGSTextureManager10AddTextureEP11CXGSTexture15EXGSTextureTypePKcPib) extern int32_t uvria_CXGSTextureManager_AddTexture(uvria_Gestor_FETU *gestor,uvria_Textura_FETU *tex,int32_t tipo,const char *nome,int32_t *indice,bool carregar);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(dado_006a0c2c) extern const char *uvria_FETU_arquivos_trofeus[64];
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
uvria_Textura_FETU *uvria_FETU_ResizeTexture(uvria_Textura_FETU *origem,int32_t w,int32_t h,bool destruir,bool proximo);
/* _Z22FETU_PreLoadFETexturesv @001d5ac8 */
void uvria_FETU_PreLoadFETextures(void){}
/* _Z19FETU_GetTrophyImageP6TImage13ETournamentID @001d6838
*/
bool uvria_FETU_GetTrophyImage(uvria_Imagem_2d *imagem,int32_t torneio)
{
    if((uint32_t)torneio>=64)return false;
    const char *nome=uvria_FETU_arquivos_trofeus[torneio];
    if(nome)uvria_FETU_GetImage(imagem,nome,false,-1,false,false);
    return nome!=NULL;
}
/* _Z22FETU_GetTeamPrimaryColib @001d6890
*/
uint32_t uvria_FETU_GetTeamPrimaryCol(int32_t time,bool casa)
{
    if(time==-1)return 0;
    return uvria_CDataBase_GetTeamByID(time)->uniformes[casa?0:1].cores[0];
}
/* _Z19FETU_ResizeTextureIRiii @001d792c
*/
void uvria_FETU_ResizeTextureI(int32_t *indice,int32_t w,int32_t h)
{
    if(!indice||!uvria_XGS_pTex||*indice<0||*indice>=uvria_XGS_pTex->capacidade)return;
    uvria_Textura_FETU *tex=uvria_XGS_pTex->entradas[*indice].textura;
    if(!tex||(tex->largura==w&&tex->altura==h))return;
    uvria_Textura_FETU *nova=uvria_FETU_ResizeTexture(tex,w,h,false,false);
    uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,*indice,false);
    *indice=uvria_CXGSTextureManager_AddTexture(uvria_XGS_pTex,nova,0,NULL,NULL,true);
}
UVRIA_JOGO(g_sGamePreLoad) extern const char *uvria_g_sGamePreLoad[4];
UVRIA_JOGO(_ZN9CFEImages11GetInstanceEv) extern uvria_CFEImages *uvria_CFEImages_GetInstance(void);
UVRIA_JOGO(_ZN9CFEImages9LoadAtlasE8TAtlasID) extern void uvria_CFEImages_LoadAtlas(uvria_CFEImages *imagens,int32_t id);
/* _Z24FETU_PreLoadGameTexturesv @001d5acc */
void uvria_FETU_PreLoadGameTextures(void)
{
    uvria_Imagem_2d imagem;
    for(unsigned i=0;i<4;++i)uvria_FETU_GetImage(&imagem,uvria_g_sGamePreLoad[i],false,-1,false,false);
    uvria_CFEImages_LoadAtlas(uvria_CFEImages_GetInstance(),0);uvria_CFEImages_LoadAtlas(uvria_CFEImages_GetInstance(),1);
}
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_Textura_FETU *t,int32_t x,int32_t y);
/* _Z35FETU_ResizeTexture_NearestNeighbourP11CXGSTextureS0_ @001d76b0
*/
void uvria_FETU_ResizeTexture_NearestNeighbour(uvria_Textura_FETU *origem,uvria_Textura_FETU *destino)
{
    int32_t formato=origem->formato;
    const void *leitura=uvria_CXGSTexture_GetPixel(origem,0,0);
    void *escrita=uvria_CXGSTexture_GetPixel(destino,0,0);
    if(!leitura||!escrita||!origem->largura||!origem->altura)return;
    unsigned w=destino->largura,h=destino->altura;
    for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
        size_t de=(size_t)(y*origem->altura/h)*origem->largura+x*origem->largura/w;
        size_t para=(size_t)y*w+x;
        if(formato==2)((uint16_t *)escrita)[para]=((const uint16_t *)leitura)[de];
        else ((uint32_t *)escrita)[para]=((const uint32_t *)leitura)[de];
    }
}
UVRIA_JOGO(dado_00730650) extern int32_t uvria_FETU_quadro_roda;
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleRotP6TImagefffffff) extern void uvria_FTS2D_DrawTexScaleRot(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,float angulo,float px,float py);
/* _Z23FETU_RenderLoadingWheelff @001d7844 */
void uvria_FETU_RenderLoadingWheel(float x,float y)
{
    uvria_Imagem_2d imagem;uvria_FETU_GetImage(&imagem,"PKG:/Data/FE/loading/fe_wheel.png",false,-1,false,false);
    float angulo=(float)(uvria_FETU_quadro_roda/3)*0.785398185f;
    uvria_FTS2D_DrawTexScaleRot(&imagem,x-8,y-(float)(imagem.meia_altura/2),16,16,angulo,-999999.0f,-999999.0f);
    uvria_FETU_quadro_roda=(int32_t)((uint32_t)uvria_FETU_quadro_roda+1u);
}
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_Textura_FETU *uvria_CXGSTexture_cria_dimensoes(uvria_Textura_FETU *t,int32_t w,int32_t h,int32_t tipo,int32_t formato,int32_t heap,bool opcao);
UVRIA_JOGO(_ZN11CXGSTexture13ResetAllFlagsEi) extern void uvria_CXGSTexture_ResetAllFlags(uvria_Textura_FETU *t,int32_t marcas);
UVRIA_JOGO(_Z18FETU_ResizeTextureP11CXGSTextureS0_) extern void uvria_FETU_ResizeTexture_filtrada(uvria_Textura_FETU *origem,uvria_Textura_FETU *destino);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_Textura_FETU *uvria_CXGSTexture_destroi(uvria_Textura_FETU *t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _Z18FETU_ResizeTextureP11CXGSTextureiibb @001d79f4
*/
uvria_Textura_FETU *uvria_FETU_ResizeTexture(uvria_Textura_FETU *origem,int32_t w,int32_t h,bool destruir,bool proximo)
{
    bool iguais=origem->largura==w&&origem->altura==h;
    if(iguais&&destruir)return origem;
    bool vizinho=proximo||iguais||(origem->largura<w&&origem->altura<h);
    uvria_Textura_FETU *nova=uvria_novo(sizeof *nova,0,0);
    uvria_CXGSTexture_cria_dimensoes(nova,w,h,origem->tipo,origem->formato,0,false);
    uvria_CXGSTexture_ResetAllFlags(nova,(int32_t)origem->marcas);
    if(vizinho)uvria_FETU_ResizeTexture_NearestNeighbour(origem,nova);
    else uvria_FETU_ResizeTexture_filtrada(origem,nova);
    if(destruir){uvria_CXGSTexture_destroi(origem);uvria_apaga(origem);}
    return nova;
}
