/* Placa de substituição: carga e escolha das texturas dos números. */
#include "uvria_CXGSTextureManager.h"
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTextura padrao; } uvria_OpcoesGlobaisPlaca_3;
typedef struct { const char *texto; uint32_t nome; } uvria_IdMaterialPlaca_3;
typedef struct { uint32_t chave, guarda; } uvria_ChavePlaca_3;
enum { UVRIA_TEX_PLACA, UVRIA_TEX_ENTRA_DEZENA, UVRIA_TEX_ENTRA_UNIDADE, UVRIA_TEX_SAI_DEZENA, UVRIA_TEX_SAI_UNIDADE };

UVRIA_JOGO(_ZN12CGfxSubBoard10ms_iTexIDsE) extern int uvria_CGfxSubBoard_ms_iTexIDs[5];
UVRIA_JOGO(_ZN12CGfxSubBoard13ms_iAddedTimeE) extern int uvria_placar_acrescimo;
UVRIA_JOGO(_ZN12CGfxSubBoard15ms_iSubOnNumberE) extern int uvria_placar_entra;
UVRIA_JOGO(_ZN12CGfxSubBoard16ms_iSubOffNumberE) extern int uvria_placar_sai;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisPlaca_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(dado_0070e0f0) extern uvria_ChavePlaca_3 uvria_chaves_placa[5];
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *gerente, const char *caminho, const uvria_OpcoesTextura *opcoes);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uint32_t *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *);

static int32_t carrega_textura(const char *caminho) { return uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, &uvria_g_tGlobalTexLoadOptions.padrao); }

static int32_t carrega_numero(const char *formato, int32_t numero)
{
    char caminho[128];
    sprintf(caminho, formato, numero);
    return carrega_textura(caminho);
}

/* _ZN12CGfxSubBoard12LoadTexturesEv @0018c298
 * : nos acréscimos a placa mostra zero apagado em três lugares e o minuto em vermelho, com um algarismo só.
*/
void uvria_CGfxSubBoard_LoadTextures(void)
{
    int *texturas = uvria_CGfxSubBoard_ms_iTexIDs;
    if (texturas[UVRIA_TEX_PLACA] >= 0) return;
    texturas[UVRIA_TEX_PLACA] = carrega_textura("PKG:/Data/models/subsboard/subsboard.png");
    if (uvria_placar_acrescimo >= 0) {
        texturas[UVRIA_TEX_ENTRA_DEZENA] = carrega_textura("PKG:/Data/models/subsboard/green0.png");
        texturas[UVRIA_TEX_ENTRA_UNIDADE] = carrega_textura("PKG:/Data/models/subsboard/green0.png");
        texturas[UVRIA_TEX_SAI_DEZENA] = carrega_textura("PKG:/Data/models/subsboard/red0.png");
        texturas[UVRIA_TEX_SAI_UNIDADE] = carrega_numero("PKG:/Data/models/subsboard/red%d.png", uvria_placar_acrescimo);
    } else {
        texturas[UVRIA_TEX_ENTRA_DEZENA] = carrega_numero("PKG:/Data/models/subsboard/green%d.png", uvria_placar_entra / 10);
        texturas[UVRIA_TEX_ENTRA_UNIDADE] = carrega_numero("PKG:/Data/models/subsboard/green%d.png", uvria_placar_entra % 10);
        texturas[UVRIA_TEX_SAI_DEZENA] = carrega_numero("PKG:/Data/models/subsboard/red%d.png", uvria_placar_sai / 10);
        texturas[UVRIA_TEX_SAI_UNIDADE] = carrega_numero("PKG:/Data/models/subsboard/red%d.png", uvria_placar_sai % 10);
    }
}

static void prepara_chave(int32_t qual, const char *nome)
{
    uvria_ChavePlaca_3 *chave = &uvria_chaves_placa[qual];
    if (!(__atomic_load_n(&chave->guarda, __ATOMIC_ACQUIRE) & 1) && uvria_guard_acquire(&chave->guarda)) {
        chave->chave = uvria_XGSHash(nome);
        uvria_guard_release(&chave->guarda);
    }
}

static void troca_textura(const uvria_IdMaterialPlaca_3 *material, uvria_CXGSTexture **textura, int32_t chave, int32_t qual)
{
    if (material->nome != uvria_chaves_placa[chave].chave) return;
    int32_t id = uvria_CGfxSubBoard_ms_iTexIDs[qual];
    *textura = id >= 0 && id < uvria_XGS_pTex->capacidade ? uvria_XGS_pTex->entradas[id].textura : NULL;
}

/* _ZN12CGfxSubBoard25PreRenderMaterialCallbackEPK12CXGSMatLibIDiRP11CXGSTexturePv @0018c814
*/
void uvria_CGfxSubBoard_PreRenderMaterialCallback(const uvria_IdMaterialPlaca_3 *material, int unidade, uvria_CXGSTexture **textura, void *dados)
{
    (void)unidade; (void)dados;
    prepara_chave(0, "green01");
    prepara_chave(1, "green02");
    prepara_chave(2, "red01");
    prepara_chave(3, "red02");
    prepara_chave(4, "subsboard");
    troca_textura(material, textura, 0, UVRIA_TEX_ENTRA_DEZENA);
    troca_textura(material, textura, 1, UVRIA_TEX_ENTRA_UNIDADE);
    troca_textura(material, textura, 2, UVRIA_TEX_SAI_DEZENA);
    troca_textura(material, textura, 3, UVRIA_TEX_SAI_UNIDADE);
    troca_textura(material, textura, 4, UVRIA_TEX_PLACA);
}
