/* Gerenciamento das texturas e dos atlas utilizados pelos menus. */
#include "uvria_CFEImages.h"
UVRIA_JOGO(_ZN9CFEImages7s_pInstE) extern uvria_CFEImages *uvria_CFEImages_instancia;
void uvria_CFEImages_FreeAtlases(uvria_CFEImages *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN16CXGSTextureAtlasD1Ev) extern uvria_Atlas_textura *uvria_CXGSTextureAtlas_destroi(uvria_Atlas_textura *atlas);
/* _ZN9CFEImages4FreeEv @001d13b8 */
void uvria_CFEImages_Free(uvria_CFEImages *este)
{
    uvria_CFEImages_FreeAtlases(este);
    if (uvria_CFEImages_instancia) {
        uvria_apaga(uvria_CFEImages_instancia); uvria_CFEImages_instancia=NULL;
    }
}
/* _ZN9CFEImages11GetInstanceEv @001d1628
*/
uvria_CFEImages *uvria_CFEImages_GetInstance(void)
{
    if (!uvria_CFEImages_instancia) {
        uvria_CFEImages *novo=uvria_novo(sizeof *novo,0,0);
        novo->carrega_escala=false; novo->cache=NULL; uvria_CFEImages_instancia=novo;
    }
    return uvria_CFEImages_instancia;
}
static void uvria_solte_entrada_atlas(uvria_CFEImages *este,size_t i)
{
    uvria_Atlas_textura *atlas=este->cache->itens[i].atlas;
    uvria_CXGSTextureAtlas_destroi(atlas); uvria_apaga(atlas);
    este->cache->itens[i].atlas=NULL; este->cache->itens[i].id=-1; este->cache->itens[i].instante=0;
}
/* _ZN9CFEImages14FreeAtlasCacheEb @001d2294
*/
void uvria_CFEImages_FreeAtlasCache(uvria_CFEImages *este,bool todos)
{
    if (!este->cache) return;
    for (size_t i=0;i<sizeof este->cache->itens/sizeof *este->cache->itens;++i) {
        const uvria_Entrada_atlas *entrada=&este->cache->itens[i];
        if (entrada->atlas && (todos || entrada->id!=2)) uvria_solte_entrada_atlas(este,i);
    }
}
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* _ZN9CFEImages11FreeAtlasesEv @001d1404 */
void uvria_CFEImages_FreeAtlases(uvria_CFEImages *este)
{
    if (este->cache) {
        for (size_t i=0; i<sizeof este->cache->itens/sizeof *este->cache->itens; ++i)
            if (este->cache->itens[i].atlas) uvria_solte_entrada_atlas(este,i);
        if (este->cache) uvria_apaga_vetor(este->cache);
        este->cache=NULL;
    }
    if (este->listas) {
        for (size_t i=0;i<sizeof este->listas->itens/sizeof *este->listas->itens;++i) {
            if (este->listas->itens[i]) uvria_apaga_vetor(este->listas->itens[i]);
        }
        if (este->listas) uvria_apaga_vetor(este->listas);
    }
    if (este->contagens) { uvria_apaga_vetor(este->contagens); este->contagens=NULL; }
}
/* _ZN9CFEImages9FreeAtlasE8TAtlasID @001d1fa8
*/
bool uvria_CFEImages_FreeAtlas(uvria_CFEImages *este,int32_t alvo)
{
    for (size_t i=0;i<sizeof este->cache->itens/sizeof *este->cache->itens;++i) {
        const uvria_Entrada_atlas *entrada=&este->cache->itens[i];
        if (entrada->id==alvo && entrada->atlas) {
            uvria_solte_entrada_atlas(este,i); return true;
        }
    }
    return false;
}
