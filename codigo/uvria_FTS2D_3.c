/* Materiais básicos de mistura da interface 2D. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSMaterial.h"
#include "uvria_CXGSMaterialManager.h"
typedef struct { uint32_t cabecalho; uvria_OpcoesTextura opcoes; uvria_PreparacaoMaterial preparacao; } uvria_OpcoesShader_3;
UVRIA_LAYOUT32(uvria_OpcoesShader_3,preparacao,0x24);
typedef struct { uint8_t parametros[0x11e]; char nome[64]; uint8_t fim[10]; } uvria_DadosShader_3;
UVRIA_TAMANHO32(uvria_DadosShader_3,0x168);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesShader_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino,const char *origem,uint32_t cabe);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern void uvria_CXGSMaterial_cria_de(uvria_Material *destino,const uvria_DadosShader_3 *origem);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_Material *uvria_CXGSMaterial_destroi(uvria_Material *material);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(uvria_CXGSMaterialManager *gerente,const uvria_Material *material,bool copiar,const uvria_PreparacaoMaterial *preparo);
UVRIA_JOGO(_Z20XGSFont_SetSDFShaderi) extern void uvria_XGSFont_SetSDFShader(int32_t indice);
UVRIA_JOGO(FTS2D_iMaterialAlpha) extern int32_t uvria_FTS2D_iMaterialAlpha;
UVRIA_JOGO(FTS2D_iMaterialAdditive) extern int32_t uvria_FTS2D_iMaterialAdditive;
UVRIA_JOGO(FTS2D_iMaterialSubtractive) extern int32_t uvria_FTS2D_iMaterialSubtractive;
UVRIA_JOGO(FTS2D_iMaterialCopy) extern int32_t uvria_FTS2D_iMaterialCopy;
UVRIA_JOGO(FTS2D_iMaterialBlur) extern int32_t uvria_FTS2D_iMaterialBlur;
UVRIA_JOGO(FTS2D_iMaterialSDFFont) extern int32_t uvria_FTS2D_iMaterialSDFFont;
static int32_t cria_material_2d(const char *nome)
{
    uvria_OpcoesShader_3 *globais=&uvria_g_tGlobalTexLoadOptions;
    globais->preparacao.opcoes=globais->opcoes;
    globais->preparacao.desconhecido_10=0;
    uvria_PreparacaoMaterial preparo=globais->preparacao;
    uvria_DadosShader_3 dado={0};
    uvria_Material material;
    uvria_strlcpy(dado.nome,nome,sizeof dado.nome);
    uvria_CXGSMaterial_cria_de(&material,&dado);
    material.formato|=0x1000111u;
    int32_t id=uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL,&material,true,&preparo);
    uvria_CXGSMaterial_destroi(&material);
    return id;
}
/* _Z10FTS2D_Initv @001d0cb4 */
void uvria_FTS2D_Init(void)
{
    uvria_FTS2D_iMaterialAlpha=cria_material_2d("2d_alpha");
    uvria_FTS2D_iMaterialAdditive=cria_material_2d("2d_additive");
    uvria_FTS2D_iMaterialSubtractive=cria_material_2d("2d_subtractive");
    uvria_FTS2D_iMaterialCopy=cria_material_2d("2d_copy");
    uvria_FTS2D_iMaterialBlur=cria_material_2d("2d_blur");
    uvria_FTS2D_iMaterialSDFFont=cria_material_2d("2d_sdffont");
    uvria_XGSFont_SetSDFShader(uvria_FTS2D_iMaterialSDFFont);
}
