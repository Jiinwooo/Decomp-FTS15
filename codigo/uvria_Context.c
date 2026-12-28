/* Encerramento e desenho do contexto atual. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t dados[172 + UVRIA_PONTEIROS(17)]; } uvria_Contexto_app;
UVRIA_JOGO(g_tContext) extern uvria_Contexto_app uvria_g_tContext;
UVRIA_JOGO(Context_NextContext) extern int uvria_Context_NextContext;
UVRIA_JOGO(g_bDontRenderOrProcessContext) extern bool uvria_g_bDontRenderOrProcessContext;
UVRIA_JOGO(_ZN8CContext12ExitFrontendEv) extern void uvria_CContext_ExitFrontend(uvria_Contexto_app *c);
UVRIA_JOGO(_ZN8CContext10ExitInGameEv) extern void uvria_CContext_ExitInGame(uvria_Contexto_app *c);
UVRIA_JOGO(_ZN9CFEScreen14ShutdownStaticEv) extern void uvria_CFEScreen_ShutdownStatic(void);
UVRIA_JOGO(_ZN8CContext6RenderEv) extern void uvria_CContext_Render(uvria_Contexto_app *c);
/* _Z12Context_Initv @0019ee9c */
void uvria_Context_Init(void)
{
    uvria_Context_NextContext=-1;
}
/* _Z12Context_Exitv @0019eec0 */
void uvria_Context_Exit(void)
{
    uvria_CContext_ExitFrontend(&uvria_g_tContext);uvria_CContext_ExitInGame(&uvria_g_tContext);
    uvria_Context_NextContext=-1;uvria_CFEScreen_ShutdownStatic();
}
/* _Z14Context_Renderv @0019f098 */
void uvria_Context_Render(void)
{
    if(!uvria_g_bDontRenderOrProcessContext)uvria_CContext_Render(&uvria_g_tContext);
}
