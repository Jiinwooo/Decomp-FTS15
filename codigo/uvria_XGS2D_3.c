/* Lista de triângulos com textura, repartida pelo espaço livre do lote. */
#include "uvria_XGS2D.h"
UVRIA_JOGO(XGS2D_pCurrentTexture) extern uvria_Textura2D *uvria_XGS2D_pCurrentTexture;
UVRIA_JOGO(XGS2D_pBatchController) extern uvria_Controlador2D *uvria_XGS2D_pBatchController;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN22CXGS2D_BatchControllerC1Ehj) extern uvria_Controlador2D *uvria_CXGS2D_BatchController_constroi(uvria_Controlador2D *este, uint8_t caixas, uint32_t capacidade);
UVRIA_JOGO(_Z23XGS2D_SetupRenderStatesP11CXGSTexture) extern void uvria_XGS2D_SetupRenderStates(uvria_Textura2D *textura);
UVRIA_JOGO(_ZN22CXGS2D_BatchController13GetSpaceInBinEj) extern uint32_t uvria_CXGS2D_BatchController_GetSpaceInBin(uvria_Controlador2D *este, unsigned tipo);
UVRIA_JOGO(_ZN22CXGS2D_BatchController12AddBatchDataEjPvjj) extern void uvria_CXGS2D_BatchController_AddBatchData(uvria_Controlador2D *este, unsigned tipo, const void *dados, unsigned passo, unsigned total);

/* _Z26XGS2D_DrawTexturedVertListP19CXGS2D_TexturedVerti @00375eac
 * : defeito da original: com triângulo incompleto no fim ela nunca termina. O jogo só passa seis vértices por letra; a dica usa múltiplos de três.
*/
void uvria_XGS2D_DrawTexturedVertList(const uvria_Vertice2D *vertices, int32_t quantos)
{
    uvria_XGS2D_SetupRenderStates(uvria_XGS2D_pCurrentTexture);
    int32_t cabem = (int32_t)(uvria_CXGS2D_BatchController_GetSpaceInBin(uvria_XGS2D_pBatchController, 4) / sizeof(uvria_Vertice2D));
    if (cabem < 3) cabem = 3;
    for (int32_t feitos = 0; feitos < quantos;) {
        int32_t agora = quantos - feitos < cabem ? quantos - feitos : cabem;
        agora = agora / 3 * 3;
        uvria_CXGS2D_BatchController_AddBatchData(uvria_XGS2D_pBatchController, 4, &vertices[feitos], sizeof(uvria_Vertice2D), (unsigned)agora);
        feitos += agora;
    }
}

/* _Z21XGS2D_BatchInitialisehj @00372ea4
*/
void uvria_XGS2D_BatchInitialise(uint8_t caixas, uint32_t capacidade)
{
    uvria_Controlador2D *controlador = uvria_novo(sizeof *controlador, 0, 0);
    uvria_XGS2D_pBatchController = uvria_CXGS2D_BatchController_constroi(controlador, caixas < 3 ? 3 : caixas, capacidade);
}
