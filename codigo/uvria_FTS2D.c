/* Desenho 2D do jogo: seleciona a textura e encaminha posição, cores, rotação e pivô. */
#include "uvria_FTS2D.h"
static const float pivo_padrao=-999999.0f;
UVRIA_JOGO(_Z14XGS2D_DrawRectffffjfff) extern void uvria_XGS2D_DrawRect(float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
UVRIA_JOGO(_Z15XGS2D_DrawRect4ffffjjjjfff) extern void uvria_XGS2D_DrawRect4(float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float angulo,float px,float py);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
UVRIA_JOGO(_Z23XGS2D_DrawTexturedRect4ffffjjjjfff) extern void uvria_XGS2D_DrawTexturedRect4(float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float angulo,float px,float py);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *textura,uint16_t modo);
UVRIA_JOGO(_Z16XGS2D_SetTextureP16CXGSTextureAtlastt) extern void uvria_XGS2D_SetTexture_atlas(uvria_Atlas_2d *atlas,uint16_t regiao,uint16_t modo);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTextureP16CXGS2D_TextureUVt) extern void uvria_XGS2D_SetTexture_uv(uvria_CXGSTexture *textura,const uvria_Recorte_2d *uv,uint16_t modo);
UVRIA_JOGO(_Z16XGS2D_SetTextureP16CXGSTextureAtlastP16CXGS2D_TextureUVt) extern void uvria_XGS2D_SetTexture_recorte_atlas(uvria_Atlas_2d *atlas,uint16_t regiao,const uvria_Recorte_2d *uv,uint16_t modo);
static void seleciona_imagem(const uvria_Imagem_2d *imagem)
{
    if(imagem){
        if(imagem->usa_atlas)uvria_XGS2D_SetTexture_atlas(imagem->atlas,imagem->regiao,1);
        else uvria_XGS2D_SetTexture(imagem->textura,0);
    }
}
/* _Z17FTS2D_DrawRectColffffj @001cfe28 */
void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor)
{uvria_XGS2D_DrawRect(x,y,w,h,cor,0,pivo_padrao,pivo_padrao);}
/* _Z17FTS2D_DrawRectColffffjjjj @001cfe58 */
void uvria_FTS2D_DrawRectCol_quatro(float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{uvria_XGS2D_DrawRect4(x,y,w,h,a,b,c,d,0,pivo_padrao,pivo_padrao);}
/* _Z13FTS2D_DrawTexP6TImageff @001cfefc
*/
void uvria_FTS2D_DrawTex(const uvria_Imagem_2d *imagem,float x,float y)
{
    if(!imagem)return;
    seleciona_imagem(imagem);
    uvria_XGS2D_DrawTexturedRect(x,y,(float)imagem->meia_largura,(float)imagem->meia_altura,UINT32_MAX,0,pivo_padrao,pivo_padrao);
}
/* _Z18FTS2D_DrawTexScaleP11CXGSTextureffff @001cffc0 */
void uvria_FTS2D_DrawTexScale(uvria_CXGSTexture *textura,float x,float y,float w,float h)
{
    uvria_XGS2D_SetTexture(textura,0);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,UINT32_MAX,0,pivo_padrao,pivo_padrao);
}
/* _Z18FTS2D_DrawTexScaleP6TImageffff @001d0014 */
void uvria_FTS2D_DrawTexScale_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h)
{
    seleciona_imagem(imagem);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,UINT32_MAX,0,pivo_padrao,pivo_padrao);
}
/* _Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj @001d0190 */
void uvria_FTS2D_DrawTexScaleCol(uvria_CXGSTexture *textura,float x,float y,float w,float h,uint32_t cor)
{
    uvria_XGS2D_SetTexture(textura,0);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,cor,0,pivo_padrao,pivo_padrao);
}
/* _Z21FTS2D_DrawTexScaleColP6TImageffffj @001d01e4 */
void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor)
{
    seleciona_imagem(imagem);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,cor,0,pivo_padrao,pivo_padrao);
}
/* _Z22FTS2D_DrawTexScaleCropP11CXGSTextureffffffff @001d0274 */
void uvria_FTS2D_DrawTexScaleCrop(uvria_CXGSTexture *textura,float x,float y,float w,float h,float u1,float v1,float u2,float v2)
{
    uvria_Recorte_2d uv={u1,v1,u2,v2};uvria_XGS2D_SetTexture_uv(textura,&uv,0);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,UINT32_MAX,0,pivo_padrao,pivo_padrao);
}
/* _Z21FTS2D_DrawTexScaleRotP6TImagefffffff @001d0424 */
void uvria_FTS2D_DrawTexScaleRot(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,float angulo,float px,float py)
{
    seleciona_imagem(imagem);uvria_XGS2D_DrawTexturedRect(x,y,w,h,UINT32_MAX,angulo,px,py);
}
/* _Z24FTS2D_DrawTexScaleColRotP6TImageffffjjjjfff @001d0850 */
void uvria_FTS2D_DrawTexScaleColRot_quatro(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float angulo,float px,float py)
{
    seleciona_imagem(imagem);uvria_XGS2D_DrawTexturedRect4(x,y,w,h,a,b,c,d,angulo,px,py);
}
/* _Z24FTS2D_DrawTexScaleColRotP11CXGSTextureffffjfff @001d08e4 */
void uvria_FTS2D_DrawTexScaleColRot(uvria_CXGSTexture *textura,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py)
{
    uvria_XGS2D_SetTexture(textura,0);uvria_XGS2D_DrawTexturedRect(x,y,w,h,cor,angulo,px,py);
}
/* _Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff @001d093c */
void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py)
{
    seleciona_imagem(imagem);uvria_XGS2D_DrawTexturedRect(x,y,w,h,cor,angulo,px,py);
}
UVRIA_JOGO(_Z17XGS2D_DrawLineColffffj) extern void uvria_XGS2D_DrawLineCol(float x,float y,float x2,float y2,uint32_t cor);
UVRIA_JOGO(_Z22XGS2D_DrawUnfilledRectffffjfff) extern void uvria_XGS2D_DrawUnfilledRect(float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
/* _Z17FTS2D_DrawLineColffffjb @001d0a7c : a plataforma ignora a última opção. */
void uvria_FTS2D_DrawLineCol(float x,float y,float x2,float y2,uint32_t cor,bool opcao)
{(void)opcao;uvria_XGS2D_DrawLineCol(x,y,x2,y2,cor);}
/* _Z22FTS2D_DrawUnfilledRectffffjfff @001d0a80 */
void uvria_FTS2D_DrawUnfilledRect(float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py)
{uvria_XGS2D_DrawUnfilledRect(x,y,w,h,cor,angulo,px,py);}
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z18XGS2D_SetMatLibMtli) extern void uvria_XGS2D_SetMatLibMtl(int32_t material);
static void muda_material(int32_t material)
{uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();uvria_XGS2D_SetMatLibMtl(material);}
/* _Z17FTS2D_SetBlendMati @001d1284 */
void uvria_FTS2D_SetBlendMat(int32_t material){muda_material(material);}
UVRIA_JOGO(FTS2D_iMaterialAdditive) extern int32_t uvria_FTS2D_iMaterialAdditive;
UVRIA_JOGO(FTS2D_iMaterialSubtractive) extern int32_t uvria_FTS2D_iMaterialSubtractive;
UVRIA_JOGO(FTS2D_iMaterialBlur) extern int32_t uvria_FTS2D_iMaterialBlur;
UVRIA_JOGO(FTS2D_iMaterialCopy) extern int32_t uvria_FTS2D_iMaterialCopy;
UVRIA_JOGO(FTS2D_iMaterialAlpha) extern int32_t uvria_FTS2D_iMaterialAlpha;
/* _Z22FTS2D_SetBlendAdditivev @001d12a0 */
void uvria_FTS2D_SetBlendAdditive(void){muda_material(uvria_FTS2D_iMaterialAdditive);}
/* _Z25FTS2D_SetBlendSubtractivev @001d12d4 */
void uvria_FTS2D_SetBlendSubtractive(void){muda_material(uvria_FTS2D_iMaterialSubtractive);}
/* _Z18FTS2D_SetBlendBlurv @001d1308 */
void uvria_FTS2D_SetBlendBlur(void){muda_material(uvria_FTS2D_iMaterialBlur);}
/* _Z18FTS2D_SetBlendCopyv @001d133c */
void uvria_FTS2D_SetBlendCopy(void){muda_material(uvria_FTS2D_iMaterialCopy);}
/* _Z22FTS2D_SetBlendModulatev @001d1370 */
void uvria_FTS2D_SetBlendModulate(void){muda_material(uvria_FTS2D_iMaterialAlpha);}
static void seleciona_recorte(const uvria_Imagem_2d *imagem,const uvria_Recorte_2d *uv)
{
    if(imagem->usa_atlas)uvria_XGS2D_SetTexture_recorte_atlas(imagem->atlas,imagem->regiao,uv,1);
    else uvria_XGS2D_SetTexture_uv(imagem->textura,uv,0);
}
/* _Z25FTS2D_DrawTexScaleColCropP6TImageffffjffff @001d0650
*/
void uvria_FTS2D_DrawTexScaleColCrop(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float u1,float v1,float u2,float v2)
{
    if(!imagem)return;
    uvria_Recorte_2d uv={u1,v1,u2,v2};seleciona_recorte(imagem,&uv);
    uvria_XGS2D_DrawTexturedRect(x,y,w,h,cor,0,pivo_padrao,pivo_padrao);
}
/* _Z25FTS2D_DrawTexScaleColCropP6TImageffffjjjjffff @001d078c
*/
void uvria_FTS2D_DrawTexScaleColCrop_quatro(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float u1,float v1,float u2,float v2)
{
    if(!imagem)return;
    uvria_Recorte_2d uv={u1,v1,u2,v2};seleciona_recorte(imagem,&uv);
    uvria_XGS2D_DrawTexturedRect4(x,y,w,h,a,b,c,d,0,pivo_padrao,pivo_padrao);
}
/* _Z13FTS2D_DrawBoxffffjf @001d0a84 */
void uvria_FTS2D_DrawBox(float x,float y,float w,float h,uint32_t cor,float esp)
{
    uvria_XGS2D_DrawRect(x+esp,y,w-esp,esp,cor,0,pivo_padrao,pivo_padrao);
    uvria_XGS2D_DrawRect(x,y,esp,h-esp,cor,0,pivo_padrao,pivo_padrao);
    uvria_XGS2D_DrawRect(x,(y+h)-esp,w-esp,esp,cor,0,pivo_padrao,pivo_padrao);
    uvria_XGS2D_DrawRect((x+w)-esp,y+esp,esp,h-esp,cor,0,pivo_padrao,pivo_padrao);
}
#include "uvria_CXGSMaterialManager.h"
typedef struct {uint32_t cabecalho;uvria_OpcoesTextura opcoes;uvria_PreparacaoMaterial preparacao;} uvria_OpcoesShader;
UVRIA_LAYOUT32(uvria_OpcoesShader,preparacao,0x24);
typedef struct {uint8_t parametros[0x11e];char nome[64];uint8_t fim[10];} uvria_DadosShader;
UVRIA_TAMANHO32(uvria_DadosShader,0x168);
typedef struct {char nome[64 + UVRIA_PONTEIROS(1)];uint32_t hash;uint8_t propriedades[0x190-0x44];uint32_t flags;uint8_t fim[0x24 + UVRIA_PONTEIROS(3)];} uvria_MaterialShader;
UVRIA_LAYOUT32(uvria_MaterialShader,flags,0x190);
UVRIA_TAMANHO32(uvria_MaterialShader,0x1b8);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesShader uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino,const char *origem,uint32_t cabe);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern void uvria_CXGSMaterial_cria_de(uvria_MaterialShader *destino,const uvria_DadosShader *origem);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern void uvria_CXGSMaterial_destroi(uvria_MaterialShader *material);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(uvria_CXGSMaterialManager *gerente,const uvria_MaterialShader *material,bool copiar,const uvria_PreparacaoMaterial *preparo);
/* _Z18FTS2D_CreateShaderPKc @001d0b7c; 99%: só falta a falha do canário da pilha.
*/
int32_t uvria_FTS2D_CreateShader(const char *nome)
{
    uvria_OpcoesShader *globais=&uvria_g_tGlobalTexLoadOptions;
    globais->preparacao.desconhecido_10=0;
    globais->preparacao.opcoes=globais->opcoes;
    uvria_PreparacaoMaterial preparo=globais->preparacao;
    uvria_DadosShader dados={0};uvria_MaterialShader mat;
    uvria_strlcpy(dados.nome,nome,sizeof dados.nome);
    uvria_CXGSMaterial_cria_de(&mat,&dados);mat.flags|=0x1000111u;
    int32_t indice=uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL,&mat,true,&preparo);
    uvria_CXGSMaterial_destroi(&mat);return indice;
}
