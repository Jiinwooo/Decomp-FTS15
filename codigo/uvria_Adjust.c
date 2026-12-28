/* Seleção de constantes do material da cena. */
#include "uvria_CXGSBatchModelManager.h"
typedef struct { const char *texto; int nome; } uvria_Chave_adjust;
typedef struct { float valores[4]; } uvria_Registro_adjust;
/* LAB_0038d140 @0037d140 : textura que o lote pôs nesta etapa, no lugar da do material
*/
void uvria_CXGSBatchModelBin_TextureCB(const void *material, int32_t etapa, uvria_CXGSTexture **textura, const uvria_LoteModelo *lote)
{
    (void)material;
    if (lote->texturas[etapa]) *textura = lote->texturas[etapa];
}

/* FUN_0038d154 @0037d154
*/
void uvria_AdjustConstantCB(const void *ignorado,const uvria_Chave_adjust *chave,uvria_Registro_adjust *destino,const uvria_LoteModelo *material)
{
    (void)ignorado;int indice=0;
    if(material->total_constantes>1)for(int i=0;i<material->total_constantes;i++)if(material->ids[i]==(uint32_t)chave->nome){indice=i;break;}
    for(int i=0;i<4;i++)destino->valores[i]=material->constantes[indice][i];
}

UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*textura)(const void *, int32_t, uvria_CXGSTexture **, const uvria_LoteModelo *), void (*constante)(const void *, const uvria_Chave_adjust *, uvria_Registro_adjust *, const uvria_LoteModelo *), void (*estado)(const void *, int32_t, uint32_t *, void *), const uvria_LoteModelo *dono);
UVRIA_JOGO(_ZN14CXGSVertexList11SetMaterialEi) extern void uvria_CXGSVertexList_SetMaterial(uvria_CXGSVertexList *este, int32_t material);
UVRIA_JOGO(_ZN14CXGSVertexList31InsertIntoDisplayListNoSettingsEP13CXGSIndexListii) extern bool uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(uvria_CXGSVertexList *este, uvria_CXGSIndexList *indices, int32_t primeiro, int32_t quantos);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool todas);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int32_t unidade, uvria_CXGSTexture *textura);
UVRIA_JOGO(_ZN13CXGSIndexList17SetUpRenderStatesEv) extern void uvria_CXGSIndexList_SetUpRenderStates(uvria_CXGSIndexList *este);
UVRIA_JOGO(_ZN13CXGSIndexList19RestoreRenderStatesEv) extern void uvria_CXGSIndexList_RestoreRenderStates(uvria_CXGSIndexList *este);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void *este, uint16_t material);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
enum { UVRIA_SEMPRE_NA_FRENTE = 7, UVRIA_GL_TESTE_DE_PROFUNDIDADE = 0xb71, UVRIA_GL_NUNCA = 0x200 };

static void ajusta_profundidade(int32_t modo, bool grava)
{
    static const uint32_t FUNCOES[8] = {0x201, 0x202, 0x203, 0x204, 0x205, 0x206, 0x207, 0x203};
    if (modo == UVRIA_SEMPRE_NA_FRENTE && !grava) {
        uvria_glDisable(UVRIA_GL_TESTE_DE_PROFUNDIDADE);
        return;
    }
    uvria_glEnable(UVRIA_GL_TESTE_DE_PROFUNDIDADE);
    uvria_glDepthFunc(modo >= 1 && modo <= 8 ? FUNCOES[modo - 1] : UVRIA_GL_NUNCA);
    uvria_glDepthMask(grava);
}
/* Fila: 0, início e quantos desenha um trecho; etapa e textura troca a textura. */
static void toca_comandos(const uvria_LoteModelo *lote)
{
    uvria_GestorLotesModelo *gestor = lote->gestor;
    for (int32_t i = 0; i < lote->total_comandos;) {
        const uint32_t etapa = (uint32_t)(uintptr_t)lote->comandos[i];
        if (etapa) {
            uvria_XGSSetTexture(etapa & 7, lote->comandos[i + 1]);
            i += 2;
            continue;
        }
        const int32_t quantos = (int32_t)(uintptr_t)lote->comandos[i + 2];
        if (quantos > 0) {
            uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(gestor->listas[gestor->atual], lote->listas[lote->atual], (int32_t)(uintptr_t)lote->comandos[i + 1], quantos);
            gestor->desenhos++;
        }
        i += 3;
    }
}

/* _ZN17CXGSBatchModelBin5FlushEb @0037ae78 : desenha tudo o que o lote juntou, uma vez por material
*/
void uvria_CXGSBatchModelBin_Flush(uvria_LoteModelo *este, bool proximo)
{
    if (este->origem && este->origem->usados) uvria_CXGSBatchModelBin_Flush(este->origem, proximo);
    if (!este->usados) {
        este->total_comandos = 0;
        return;
    }
    uvria_CXGSMatLib_SetCallbacks(uvria_CXGSBatchModelBin_TextureCB, uvria_AdjustConstantCB, NULL, este);
    if (este->pendentes) {
        este->comandos[este->total_comandos++] = NULL;
        este->comandos[este->total_comandos++] = (void *)(uintptr_t)(uint32_t)este->inicio;
        este->comandos[este->total_comandos++] = (void *)(uintptr_t)(uint32_t)este->pendentes;
        este->inicio += este->pendentes;
        este->pendentes = 0;
    }
    for (int32_t i = 0; i < este->etapas; i++) {
        uvria_CXGSVertexList_SetMaterial(este->gestor->listas[este->gestor->atual], este->materiais[i]);
        uvria_XGSApplyShaderConstants(false);
        ajusta_profundidade(este->modos_profundidade[i], este->gravar_profundidade[i]);
        uvria_CXGSIndexList_SetUpRenderStates(este->listas[este->atual]);
        toca_comandos(este);
        uvria_CXGSIndexList_RestoreRenderStates(este->listas[este->atual]);
        if (este->materiais[i] != -1) uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL, (uint16_t)este->materiais[i]);
    }
    if (proximo) {
        este->inicio = este->usados = 0;
        este->pendentes = este->total_comandos = 0;
        este->atual = este->atual + 1 == 3 ? 0 : este->atual + 1;
    }
    for (int32_t i = 0; i < 5; i++) este->texturas[i] = NULL;
    uvria_CXGSMatLib_SetCallbacks(NULL, NULL, NULL, NULL);
}
