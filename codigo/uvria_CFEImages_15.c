/* Imagens da interface: textura avulsa (com versão reduzida) e os seis lugares de atlas. */
#include "uvria_CFEImages.h"
#include "uvria_CXGSTexture.h"
#include "uvria_GFXAID.h"

struct uvria_Atlas_textura {
    char nome[32];
    uint16_t total;
    uvria_CXGSTexture **texturas;
    uint16_t total_regioes;
    void *regioes;
};
UVRIA_TAMANHO32(uvria_Atlas_textura, 0x30);
typedef struct { uint32_t cabecalho; uvria_OpcaoTexIndicador opcoes; } uvria_Opcoes_globais_15;
enum { LUGARES_DE_ATLAS = 6 };

UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_Opcoes_globais_15 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN9CFEImages21s_bScaleLoadedTextureE) extern bool uvria_CFEImages_s_bScaleLoadedTexture;
UVRIA_JOGO(_ZN16CXGSTextureCache10GetTextureEPKcRK18CXGSTexLoadOptionsj) extern uvria_CXGSTexture *uvria_CXGSTextureCache_GetTexture(const char *arquivo, const uvria_OpcaoTexIndicador *opcoes, uint32_t modo);
UVRIA_JOGO(_ZN16CXGSTextureAtlas12LoadFromFileEPKcRK18CXGSTexLoadOptionsb) extern bool uvria_CXGSTextureAtlas_LoadFromFile(uvria_Atlas_textura *este, const char *nome, const uvria_OpcaoTexIndicador *opcoes, bool reduz);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_ZN9CFEImages9FreeAtlasE8TAtlasID) extern bool uvria_CFEImages_FreeAtlas(void *este, int32_t alvo);
UVRIA_JOGO(_ZN16CXGSTextureAtlasC1Ev) extern void *uvria_CXGSTextureAtlas_cria(void *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);

/* _ZN9CFEImages10GetTextureEPKcbibb @001d1684 : a versão reduzida de "nome.png" é "nome_SD.png"
*/
uvria_CXGSTexture *uvria_CFEImages_GetTexture(uvria_CFEImages *este, const char *nome, bool reduzida, int32_t indice, bool desconhecido, bool guarda)
{
    (void)este; (void)indice; (void)desconhecido;
    char arquivo[512];
    strlcpy(arquivo, nome, sizeof arquivo - 3);
    uvria_CFEImages_s_bScaleLoadedTexture = !reduzida;
    uvria_OpcaoTexIndicador opcoes = uvria_g_tGlobalTexLoadOptions.opcoes;
    if (reduzida) {
        const size_t extensao = strlen(arquivo) - 4;
        memmove(&arquivo[extensao + 3], &arquivo[extensao], 5);
        memcpy(&arquivo[extensao], "_SD", 3);
    }
    opcoes.ativada = guarda;
    return uvria_CXGSTextureCache_GetTexture(arquivo, &opcoes, 1);
}

/* _ZN9CFEImages9LoadAtlasE8TAtlasID @001d1c84 : devolve o lugar do atlas; sem lugar vago, sai o usado há mais tempo
*/
int32_t uvria_CFEImages_LoadAtlas(uvria_CFEImages *este, int32_t id)
{
    static const char *const arquivos[] = { "Data/HUD/HUD.atlas", "Data/HUD/Replay/HUDReplay.atlas", "Data/FE/UI/UI.atlas" };
    int32_t vago = -1, antigo = -1;
    uint32_t instante = INT32_MAX;
    for (int32_t i = 0; i < LUGARES_DE_ATLAS; ++i) {
        const uvria_Entrada_atlas *entrada = &este->cache->itens[i];
        if (entrada->id == id && entrada->atlas) return i;
        if (vago == -1 && (!entrada->atlas || entrada->id == id)) vago = i;
        else if (entrada->instante < instante) {
            instante = entrada->instante;
            antigo = i;
        }
    }
    if (vago < 0) {
        if (antigo < 0) return -1;
        uvria_CFEImages_FreeAtlas(este, antigo);
        vago = antigo;
    }
    uvria_OpcaoTexIndicador opcoes = uvria_g_tGlobalTexLoadOptions.opcoes;
    opcoes.ativada = 0;
    este->cache->itens[vago].atlas = uvria_CXGSTextureAtlas_cria(uvria_novo(sizeof(uvria_Atlas_textura), 0, 0));
    uvria_CXGSTextureAtlas_LoadFromFile(este->cache->itens[vago].atlas, arquivos[id], &opcoes, 0);
    este->cache->itens[vago].id = id;
    este->cache->itens[vago].instante = (uint32_t)uvria_SYSCORE_GetTick();
    return vago;
}
