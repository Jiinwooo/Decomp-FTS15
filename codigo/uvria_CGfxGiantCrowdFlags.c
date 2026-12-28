/* Libera as texturas e as listas de desenho das bandeiras da torcida. */
#include "uvria_CXGSTextureManager.h"
#include "uvria_CXGSIndexList.h"
typedef struct uvria_ListaVertices_bandeira uvria_ListaVertices_bandeira;
typedef struct { uvria_ListaVertices_bandeira *(*destroi)(uvria_ListaVertices_bandeira *); void (*destroi_e_apaga)(uvria_ListaVertices_bandeira *); } uvria_VtVertices_bandeira;
struct uvria_ListaVertices_bandeira { const uvria_VtVertices_bandeira *vt; };
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags15ms_bInitialisedE) extern uint8_t uvria_bandeiras_iniciadas;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags13ms_iHomeTexIDE) extern int32_t uvria_textura_bandeira_casa;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags13ms_iAwayTexIDE) extern int32_t uvria_textura_bandeira_fora;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags17ms_pFlagIndexListE) extern uvria_CXGSIndexList *uvria_indices_bandeira;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags15ms_pVertexListsE) extern uvria_ListaVertices_bandeira *uvria_vertices_bandeira[2];
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *,int,bool);
UVRIA_JOGO(_ZN13CXGSIndexListD1Ev) extern uvria_CXGSIndexList *uvria_CXGSIndexList_destroi(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void solta_textura(int32_t *indice)
{
    if (*indice<0) return;
    uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,*indice,false);
    *indice=-1;
}
static void solta_vertices(uvria_ListaVertices_bandeira **lista)
{
    if (*lista) { (*lista)->vt->destroi_e_apaga(*lista); *lista=NULL; }
}
/* _ZN19CGfxGiantCrowdFlags8ShutdownEv @0016b6b4
*/
void uvria_CGfxGiantCrowdFlags_Shutdown(void)
{
    if(!uvria_bandeiras_iniciadas) return;
    solta_textura(&uvria_textura_bandeira_casa);
    solta_textura(&uvria_textura_bandeira_fora);
    if(uvria_indices_bandeira) {
        uvria_apaga(uvria_CXGSIndexList_destroi(uvria_indices_bandeira));
        uvria_indices_bandeira=NULL;
    }
    solta_vertices(&uvria_vertices_bandeira[0]);
    solta_vertices(&uvria_vertices_bandeira[1]);
    uvria_bandeiras_iniciadas=0;
}
