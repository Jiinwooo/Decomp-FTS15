/* Escolhe a textura de cada parte do boneco pelo nome do material. */
#include "uvria_CXGSTextureManager.h"
typedef struct { const char *nome; uint32_t id; } uvria_IdMaterial_12;
typedef struct { uvria_EntradaTextura *entradas; int32_t reservado, capacidade; } uvria_TabelaTexturas_12;
UVRIA_LAYOUT32(uvria_TabelaTexturas_12, capacidade, 8);
/* A guarda do compilador usa 4 bytes no ARM32 e 8 no ARM64; só o bit baixo interessa. */
typedef struct { uint8_t bits, reserva[sizeof(void *) - 1]; } uvria_Guarda_12;
_Static_assert(sizeof(uvria_Guarda_12) == sizeof(void *), "tamanho da guarda");
typedef struct { uint32_t id; uvria_Guarda_12 guarda; } uvria_NomeMaterial_12;
typedef struct { uvria_NomeMaterial_12 uniforme, atlas, pele, colete, cabelo, terno, luvas; } uvria_NomesMaterial_12;
UVRIA_LAYOUT32(uvria_NomesMaterial_12, luvas, 0x30);
typedef struct { uint8_t desconhecido_0[0xa00 + UVRIA_PONTEIROS(32)]; int32_t uniforme, pele; uint8_t desconhecido_a08[16]; int32_t luvas, terno; } uvria_TexturasBoneco_12;
UVRIA_LAYOUT32(uvria_TexturasBoneco_12, terno, 0xa1c);
typedef struct uvria_AlvoTextura uvria_AlvoTextura;
struct uvria_AlvoTextura { intptr_t desconhecido_0; };

UVRIA_JOGO(XGS_pTex) extern uvria_TabelaTexturas_12 *uvria_XGS_pTex;
UVRIA_JOGO(dado_00706a10) extern uvria_NomesMaterial_12 uvria_nomes_material_boneco;
UVRIA_JOGO(_ZN13CGfxCharacter21s_iKitSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iKitSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter23s_iAtlasSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iAtlasSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter18s_iHairMegaTextureE) extern int32_t uvria_CGfxCharacter_s_iHairMegaTexture;
UVRIA_JOGO(_ZN13CGfxCharacter10s_pMegaRTTE) extern uvria_AlvoTextura *uvria_CGfxCharacter_textura_global;
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(uvria_AlvoTextura *este);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(__cxa_guard_acquire) extern int32_t uvria_guard_acquire(uvria_Guarda_12 *guarda);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uvria_Guarda_12 *guarda);

static void prepara_nome(uvria_NomeMaterial_12 *material, const char *nome)
{
    if (__atomic_load_n((const uint8_t *)&material->guarda.bits, __ATOMIC_ACQUIRE) & 1u) return;
    if (!uvria_guard_acquire(&material->guarda)) return;
    material->id = uvria_XGSHash(nome);
    uvria_guard_release(&material->guarda);
}

static uvria_CXGSTexture *textura_do_indice(int32_t indice)
{
    if (indice < 0 || indice >= uvria_XGS_pTex->capacidade) return 0;
    return uvria_XGS_pTex->entradas[indice].textura;
}

static int32_t indice_do_brilho(uint32_t id)
{
    if (id == uvria_nomes_material_boneco.atlas.id) return uvria_CGfxCharacter_s_iAtlasSpecularTexture;
    if (id == uvria_nomes_material_boneco.uniforme.id) return uvria_CGfxCharacter_s_iKitSpecularTexture;
    return -1;
}

/* _Z16PlayerMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv @0017e858 : guarda: terno e luvas sem o boneco não mudam a textura
*/
void uvria_PlayerMaterialCB(const uvria_IdMaterial_12 *id, int32_t camada, uvria_CXGSTexture **saida, const uvria_TexturasBoneco_12 *boneco)
{
    uvria_NomesMaterial_12 *nomes = &uvria_nomes_material_boneco;
    prepara_nome(&nomes->uniforme, "kit");
    prepara_nome(&nomes->atlas, "atlas");
    prepara_nome(&nomes->pele, "skin");
    prepara_nome(&nomes->colete, "bib");
    prepara_nome(&nomes->cabelo, "hair");
    prepara_nome(&nomes->terno, "suit");
    prepara_nome(&nomes->luvas, "Gloves");
    if (camada != 0) {
        *saida = textura_do_indice(indice_do_brilho(id->id));
    } else if (id->id == nomes->uniforme.id) {
        if (boneco) *saida = textura_do_indice(boneco->uniforme);
    } else if (id->id == nomes->atlas.id) {
        *saida = uvria_CXGSRenderToTexture_GetTexture(uvria_CGfxCharacter_textura_global);
    } else if (id->id == nomes->pele.id) {
        if (boneco) *saida = textura_do_indice(boneco->pele);
    } else if (id->id == nomes->cabelo.id) {
        *saida = textura_do_indice(uvria_CGfxCharacter_s_iHairMegaTexture);
    } else if (id->id == nomes->terno.id) {
        if (boneco) *saida = textura_do_indice(boneco->terno);
    } else if (id->id == nomes->luvas.id) {
        if (boneco) *saida = textura_do_indice(boneco->luvas);
    }
}
