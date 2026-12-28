/* Peça de teste do placar: quadros por segundo e memória. */
#include "uvria_CHudComponent.h"
#include "uvria_Partida_12.h"
UVRIA_JOGO(_ZTV13CHudCompDebug) extern const void *const uvria_vt_CHudCompDebug[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *dados);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t fundo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t modo);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float x, float y, const char *formato, ...);
UVRIA_JOGO(_Z23XSYS_GetPlatformUsedMemv) extern int32_t uvria_XSYS_GetPlatformUsedMem(void);
UVRIA_JOGO(GFXRENDER_fFPS) extern float uvria_GFXRENDER_fFPS;
UVRIA_JOGO(_ZN16CXGSTextureCache21s_uUsedMainHeapMemoryE) extern uint32_t uvria_CXGSTextureCache_s_uUsedMainHeapMemory;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
/* _ZN13CHudCompDebugC2Ev @0027e0c4 */
uvria_CHudComponent *uvria_CHudCompDebug_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const void *)&uvria_vt_CHudCompDebug[2];
    return este;
}
/* _ZN13CHudCompDebugD2Ev @0027e0f0 */
uvria_CHudComponent *uvria_CHudCompDebug_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}
/* _ZN13CHudCompDebugD0Ev @0027e0f4 */
void uvria_CHudCompDebug_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_apaga(uvria_CHudComponent_destroi(este));
}
/* _ZN13CHudCompDebug4InitEi @0027e104 */
void uvria_CHudCompDebug_Init(uvria_CHudComponent *este, int32_t p)
{
    (void)este; (void)p;
}
/* _ZN13CHudCompDebug7ProcessEi @0027e108 */
void uvria_CHudCompDebug_Process(uvria_CHudComponent *este, int32_t p)
{
    (void)este; (void)p;
}
/* _ZN13CHudCompDebug6RenderEv @0027e10c
*/
void uvria_CHudCompDebug_Render(uvria_CHudComponent *este)
{
    if (este->estado != UVRIA_HUD_VISIVEL) return;
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetColour(0xc0ffffff, 0);
    uvria_XGSFont_SetAlign(2);
    float meio = uvria_CContext_s_fViewportWidth * 0.5f;
    int32_t quadros = (int32_t)(uvria_GFXRENDER_fFPS + 0.5f), texturas = (int32_t)uvria_CXGSTextureCache_s_uUsedMainHeapMemory;
    int32_t memoria = uvria_XSYS_GetPlatformUsedMem();
    uvria_XGSFont_Printf(meio, 2.0f, "%i F:%i T:%i P:%i D:%i", quadros, 0, texturas / 1024, memoria / 1024,
                         uvria_tGame.ia[1 - uvria_tGame.lado_local].desconhecido_5ac);
}
