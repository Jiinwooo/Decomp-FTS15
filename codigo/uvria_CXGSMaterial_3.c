/* Material: cria as texturas e os shaders que ele pede e aplica tudo antes do desenho. */
#include "uvria_CXGSMaterial_3.h"
#include "uvria_pontos.h"
typedef struct uvria_CXGSTexture uvria_CXGSTexture;
typedef struct uvria_GestorTexturas uvria_GestorTexturas;
typedef struct { char nome[32]; } uvria_Fragmento_3;
typedef struct { uint32_t formato[5]; } uvria_DescrVertice_3;
typedef struct { int32_t formato, filtro; uint32_t *erro; int32_t resto[5]; } uvria_CargaTextura_3;
typedef struct { uint8_t desconhecido_00[16 + UVRIA_PONTEIROS(4)]; const char *pasta; uint8_t desconhecido_14[4 + UVRIA_PONTEIROS(1)]; uvria_CargaTextura_3 carga; } uvria_DadosMaterial_3;
UVRIA_LAYOUT32(uvria_DadosMaterial_3, carga, 0x18);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_Cor4_mat uvria_g_vMaterialAmbient;
UVRIA_JOGO(g_eXGSLightModel) extern uint32_t uvria_g_eXGSLightModel;
UVRIA_JOGO(_ZN10CXGSMatLib14AttachMaterialEP12CXGSMaterialb) extern uint32_t uvria_CXGSMatLib_AttachMaterial(uvria_CXGSMaterial_3 *material, bool forca);
UVRIA_JOGO(_ZN10CXGSMatLib19AllowMaterialDetachEv) extern bool uvria_CXGSMatLib_AllowMaterialDetach(void);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas *este, const char *caminho, const uvria_CargaTextura_3 *opcoes);
UVRIA_JOGO(_ZN18CXGSTextureManager10SetTextureEii) extern void uvria_CXGSTextureManager_SetTexture(uvria_GestorTexturas *este, int32_t unidade, int32_t textura);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Cor4_mat *valor, uint32_t quantos);
UVRIA_JOGO(_Z22XGSSetRenderStateBlocki) extern int32_t uvria_XGSSetRenderStateBlock(int32_t bloco);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int32_t shader, int32_t modo);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int32_t shader);
UVRIA_JOGO(_Z34XGSGraphicsInitialize_FogIsEnabledv) extern bool uvria_XGSGraphicsInitialize_FogIsEnabled(void);
UVRIA_JOGO(_Z23XGSGetDescriptorFromFVFP20TXGSVertexDescriptorjjbb) extern void uvria_XGSGetDescriptorFromFVF(uvria_DescrVertice_3 *descritor, uint32_t vagas, uint32_t formato, bool normal, bool cor);
UVRIA_JOGO(_Z15XGSCreateShaderPK16TFragmentRequestiP20TXGSVertexDescriptorbb) extern int32_t uvria_XGSCreateShader(const uvria_Fragmento_3 *pecas, int32_t quantas, const uvria_DescrVertice_3 *descritor, bool cor, bool normal);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t qual);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t qual);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t sentido);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t modo);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t origem, uint32_t destino);

/* O que cada camada de textura faz no material. */
enum {
    UVRIA_CAMADA_BASE, UVRIA_CAMADA_MODULA, UVRIA_CAMADA_NENHUMA, UVRIA_CAMADA_SOMA, UVRIA_CAMADA_SUBTRAI,
    UVRIA_CAMADA_RELEVO, UVRIA_CAMADA_VAZIA, UVRIA_CAMADA_ESPECULAR, UVRIA_CAMADA_AMBIENTE, UVRIA_CAMADA_LUZ
};

/* _ZN12CXGSMaterial13CreateShadersEv @003986f0
 * : pede o shader pela lista de peças que ele junta, na ordem em que elas entram.
*/
int32_t uvria_CXGSMaterial_CreateShaders(uvria_CXGSMaterial_3 *este)
{
    enum { UVRIA_PECAS = 25, UVRIA_VAGAS = 16 };
    static const char *const luzes[2] = {"pv_", "pp_"};
    uint32_t luz = uvria_g_eXGSLightModel;
    uvria_Fragmento_3 pecas[UVRIA_PECAS];
    memset(pecas, 0, sizeof pecas);
    strcpy(pecas[0].nome, este->cor ? "position_inst" : "position");
    int texturas = 0;
    bool soma = false, subtrai = false, relevo = false, especular = false, ambiente = false, mapa_luz = false;
    for (uint32_t i = 0; i < este->n_camadas; i++) {
        switch (este->tipos[i]) {
        case UVRIA_CAMADA_BASE:
        case UVRIA_CAMADA_MODULA: texturas++; break;
        case UVRIA_CAMADA_SOMA: texturas++; soma = true; break;
        case UVRIA_CAMADA_SUBTRAI: texturas++; subtrai = true; break;
        case UVRIA_CAMADA_RELEVO: relevo = true; break;
        case UVRIA_CAMADA_ESPECULAR: especular = true; break;
        case UVRIA_CAMADA_AMBIENTE: ambiente = true; break;
        case UVRIA_CAMADA_LUZ: texturas++; mapa_luz = true; break;
        default: break;
        }
    }
    if (este->opcoes & 1 || relevo) luz = 1;
    bool brilha = (este->opcoes & 0x20) != 0;
    if (texturas) {
        const uint32_t primeira = este->tipos[0];
        if (primeira > 4 || primeira == 2) texturas = 0;
        if (este->n_camadas == 1) brilha = brilha || primeira == UVRIA_CAMADA_SOMA;
    }
    strcpy(pecas[1].nome, este->formato & 0xf0 ? "standardmaterialwithvtxcol" : "standardmaterial");
    int n = 2;
    if (este->formato & 0xf000) {
        if (especular) {
            strcpy(pecas[n++].nome, "specularmap");
            luz = 1;
        }
        strcpy(pecas[n].nome, luzes[luz]);
        strcat(pecas[n++].nome, "prelighthelper");
        if (relevo) strcpy(pecas[n++].nome, "bumpmap");
        strcpy(pecas[n].nome, luzes[luz]);
        strcat(pecas[n++].nome, "gllight");
    } else {
        strcpy(pecas[n].nome, luzes[luz]);
        strcat(pecas[n++].nome, "nolight");
    }
    if (texturas) {
        strcpy(pecas[n++].nome, "simpletexture_x1");
        if (texturas > 1) {
            if ((este->formato & 0xf000000) == 0x2000000) strcpy(pecas[n++].nome, mapa_luz ? "lightmap_coord1" : "simpletexture_x2_coord1");
            else strcpy(pecas[n++].nome, mapa_luz ? "lightmap_coord0" : "simpletexture_x2_coord0");
        }
        strcpy(pecas[n++].nome, "texturefunc_modulate");
    }
    if (ambiente) {
        if (relevo) strcpy(pecas[n++].nome, "environmentbumpmap2D");
        else strcpy(pecas[n++].nome, soma && especular ? "environmentmap2D_masked" : "environmentmap2D");
        strcpy(pecas[n++].nome, soma ? "texturefunc_additive" : subtrai ? "texturefunc_subtractive" : "texturefunc_modulate");
    }
    strcpy(pecas[n++].nome, "colourdouble");
    strcpy(pecas[n++].nome, "add_specular");
    if (uvria_XGSGraphicsInitialize_FogIsEnabled() && !este->usa_soma) strcpy(pecas[n++].nome, "fog");
    if (brilha) strcpy(pecas[n++].nome, "bloom");
    uvria_DescrVertice_3 descritor[UVRIA_VAGAS];
    uvria_XGSGetDescriptorFromFVF(descritor, UVRIA_VAGAS, este->formato, este->normal, este->cor);
    return uvria_XGSCreateShader(pecas, n, descritor, este->cor, este->normal);
}

/* _ZN12CXGSMaterial15CreateResourcesERK16CXGSMatSetupDatab @00398430
 * : devolve o erro da última textura que não carregou ou, sem nenhum, o da biblioteca de materiais.
*/
uint32_t uvria_CXGSMaterial_CreateResources(uvria_CXGSMaterial_3 *este, const uvria_DadosMaterial_3 *dados, bool forca)
{
    enum { UVRIA_LETRAS = 512, UVRIA_NAO_CARREGOU = 0x10000 };
    uint32_t resultado = uvria_CXGSMatLib_AttachMaterial(este, forca);
    if (!este->pronto && !este->troca_textura && !forca) {
        char caminho[UVRIA_LETRAS];
        const char *pasta = dados->pasta ? dados->pasta : "";
        size_t n = strlen(pasta);
        if (n) {
            const char ultima = pasta[n - 1];
            strcpy(caminho, pasta);
            if (ultima != '/' && ultima != '\\') strcat(&caminho[n++], "/");
        } else {
            strcpy(caminho, pasta);
        }
        for (uint32_t i = 0; i < este->n_camadas; i++) {
            strcpy(&caminho[n], este->texturas[i].nome);
            if (!caminho[0] || este->tipos[i] == UVRIA_CAMADA_NENHUMA || este->tipos[i] == UVRIA_SEM_TEXTURA) continue;
            uint32_t erro = 0;
            uvria_CargaTextura_3 carga = dados->carga;
            carga.erro = &erro;
            int32_t indice = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, &carga);
            if (erro) {
                resultado = erro;
                if (dados->carga.erro) *dados->carga.erro = erro;
            }
            if (indice != UVRIA_NAO_CARREGOU) este->unidades[i] = (uint16_t)indice;
        }
        este->pronto = true;
    }
    este->usa_alfa = este->usa_relevo = este->usa_soma = false;
    for (uint32_t i = 0; i < este->n_camadas; i++) {
        if (este->tipos[i] == UVRIA_CAMADA_SOMA) este->usa_soma = true;
        else if (este->tipos[i] == UVRIA_CAMADA_AMBIENTE) este->usa_alfa = true;
        else if (este->tipos[i] == UVRIA_CAMADA_RELEVO) este->usa_relevo = true;
    }
    if (este->shader_vertice == -1 && (!este->instancia || uvria_CXGSMatLib_AllowMaterialDetach()) && este->formato)
        este->shader_vertice = este->shader_pixel = uvria_CXGSMaterial_CreateShaders(este);
    return resultado;
}

static inline void usa_textura(const uvria_CXGSMaterial_3 *este, int32_t unidade, uint16_t textura)
{
    if (este->troca_textura) este->troca_textura(unidade, textura);
    else uvria_CXGSTextureManager_SetTexture(uvria_XGS_pTex, unidade, textura);
}

/* _ZN12CXGSMaterial5ApplyEj @00398ff0
*/
void uvria_CXGSMaterial_Apply(const uvria_CXGSMaterial_3 *este, uint32_t partes)
{
    enum { UVRIA_CONST_AMBIENTE = 24, UVRIA_CONST_DIFUSA, UVRIA_CONST_BRILHO };
    enum { UVRIA_GL_CORTE_FACES = 0xb44, UVRIA_GL_HORARIO = 0x900, UVRIA_GL_ANTIHORARIO = 0x901, UVRIA_GL_MISTURA = 0xbe2,
           UVRIA_GL_SOMA = 0x8006, UVRIA_GL_UM = 1, UVRIA_GL_ALFA = 0x302, UVRIA_GL_UM_MENOS_ALFA = 0x303 };
    if (partes & 1) uvria_XGSSetShaderConstant(UVRIA_CONST_DIFUSA, &este->difusa, 1);
    if (partes & 2) {
        uvria_g_vMaterialAmbient.x = este->ambiente.x;
        uvria_g_vMaterialAmbient.y = este->ambiente.y;
        uvria_g_vMaterialAmbient.z = este->ambiente.z;
        uvria_XGSSetShaderConstant(UVRIA_CONST_AMBIENTE, &uvria_g_vMaterialAmbient, 1);
    }
    if (partes & 4) uvria_XGSSetShaderConstant(UVRIA_CONST_BRILHO, &este->brilho, 1);
    if (partes & 0x80) {
        if (este->opcoes & 0x40) {
            uvria_glDisable(UVRIA_GL_CORTE_FACES);
        } else {
            uvria_glEnable(UVRIA_GL_CORTE_FACES);
            uvria_glFrontFace(uvria_XGS_eGraphicsState == 5 ? UVRIA_GL_ANTIHORARIO : UVRIA_GL_HORARIO);
        }
    }
    if (partes & 0x40) {
        uvria_XGSSetVertexShader(este->shader_vertice, 4);
        uvria_XGSSetPixelShader(este->shader_pixel);
    }
    if (!(partes & 0x10)) return;
    if (!este->n_camadas) {
        uvria_XGSSetRenderStateBlock(3);
        uvria_CXGSTextureManager_SetTexture(uvria_XGS_pTex, 0, -1);
        return;
    }
    if (!este->usa_relevo) {
        if (este->usa_alfa) {
            uvria_XGSSetRenderStateBlock(este->usa_soma ? 10 : 9);
        } else {
            uvria_XGSSetRenderStateBlock(2);
            if (partes & 0x20) {
                const bool soma = este->usa_soma;
                uvria_glEnable(UVRIA_GL_MISTURA);
                uvria_glBlendEquation(UVRIA_GL_SOMA);
                if (soma) uvria_glBlendFunc(UVRIA_GL_UM, UVRIA_GL_UM);
                else uvria_glBlendFunc(UVRIA_GL_ALFA, UVRIA_GL_UM_MENOS_ALFA);
            }
        }
    }
    int32_t unidade = 0;
    for (uint32_t i = 0; i < este->n_camadas; i++) {
        switch (este->tipos[i]) {
        case UVRIA_CAMADA_BASE:
        case UVRIA_CAMADA_MODULA:
        case UVRIA_CAMADA_SOMA:
        case UVRIA_CAMADA_SUBTRAI:
        case UVRIA_CAMADA_LUZ: usa_textura(este, unidade++, este->unidades[i]); break;
        case UVRIA_CAMADA_RELEVO: usa_textura(este, 3, este->unidades[i]); break;
        case UVRIA_CAMADA_ESPECULAR: usa_textura(este, 4, este->unidades[i]); break;
        case UVRIA_CAMADA_AMBIENTE: usa_textura(este, 2, este->unidades[i]); break;
        default: break;
        }
    }
}
