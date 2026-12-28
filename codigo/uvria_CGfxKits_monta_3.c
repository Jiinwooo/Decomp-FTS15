/* Uniformes: monta a textura de um uniforme juntando máscara, gola, emblema, liga, patrocinador e fabricante. */
#include "uvria_CXGSTexture.h"

enum { UVRIA_KIT_LINHA, UVRIA_KIT_GOLEIRO, UVRIA_KIT_JUIZ, UVRIA_KIT_COLETE };
#define UVRIA_FORMATO_16_BITS 2
#define UVRIA_COR_LOGO 5
typedef struct {
    int32_t id; uint8_t desconhecido_04[0x18 - 0x4];
    uint32_t linha[2][10], goleiro[2][10];                                                  /* 0x18 */
    uint8_t desconhecido_b8[0xe4 - 0xb8];
    uint8_t mascara_linha[2], mascara_goleiro[2], desconhecido_e8, gola_linha[2], gola_goleiro[2]; /* 0xe4 */
} uvria_EquipeKit_3;
UVRIA_LAYOUT_FIXO(uvria_EquipeKit_3, mascara_linha, 0xe4);
UVRIA_LAYOUT_FIXO(uvria_EquipeKit_3, gola_linha, 0xe9);
typedef struct {                    /* TBuildKitTeamTextures */
    uvria_EquipeKit_3 *equipe; int32_t tamanho, desconhecido_08;
    uvria_CXGSTexture *emblema, *liga, *patrocinador, *fabricante;                          /* 0x0c */
} uvria_TexturasEquipe_3;
UVRIA_LAYOUT32(uvria_TexturasEquipe_3, emblema, 0xc);
typedef struct { uint8_t desconhecido_00[0x18]; int32_t formato, tamanho; } uvria_EspecificacaoKit_3;
typedef struct { uint32_t camisa, calcao, detalhe; } uvria_CoresJuiz_3;
typedef struct { uint8_t desconhecido_0000[0x10d8 + UVRIA_PONTEIROS(4)]; int32_t uniforme_juiz; } uvria_InfoPartidaKit_3;
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTextura padrao; } uvria_OpcoesGlobaisKit_3;
typedef struct { uint32_t cor; } uvria_PontoKit_3;

UVRIA_JOGO(GFXSPEC_pSpecification) extern const uvria_EspecificacaoKit_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisKit_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(g_tRefKitProperty) extern uvria_CoresJuiz_3 uvria_g_tRefKitProperty[8];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_InfoPartidaKit_3 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uint8_t uvria_CContext_s_tRenderMutex[4];
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(dado_006a0ab8) extern const char *const uvria_coletes_treino[2];
UVRIA_JOGO(dado_006a0ac0) extern const char *const uvria_mascaras_uniforme[16];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern int32_t uvria_XMATH_RGBDiff(uint32_t a, uint32_t b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *nome, const uvria_OpcoesTextura *opcoes, bool espera, bool avisa);
UVRIA_JOGO(_Z18FETU_ResizeTextureP11CXGSTextureiibb) extern uvria_CXGSTexture *uvria_FETU_ResizeTexture(uvria_CXGSTexture *origem, int32_t largura, int32_t altura, bool destruir, bool proximo);
UVRIA_JOGO(_ZN8CGfxKits12GetCustomKitEP21TBuildKitTeamTexturesi15EKitTextureTypejRK18CXGSTexLoadOptions) extern uvria_CXGSTexture *uvria_CGfxKits_GetCustomKit(uvria_TexturasEquipe_3 *, int indice, int tipo, uint32_t formato, const uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN8CGfxKits17UpdateTeamColoursEP5CTeamP11CXGSTexturei15EKitTextureType) extern void uvria_CGfxKits_UpdateTeamColours(uvria_EquipeKit_3 *, uvria_CXGSTexture *, int indice, int tipo);
UVRIA_JOGO(_ZN8CGfxKits13ApplyTextureXEP11CXGSTextureS1_ii) extern void uvria_CGfxKits_ApplyTextureX(uvria_CXGSTexture *destino, uvria_CXGSTexture *origem, int x, int y);
UVRIA_JOGO(_ZN8CGfxKits16ApplyTextureColXEP11CXGSTextureS1_jiib) extern void uvria_CGfxKits_ApplyTextureColX(uvria_CXGSTexture *destino, uvria_CXGSTexture *origem, uint32_t cor, int x, int y, bool preserva);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_CXGSTexture *uvria_CXGSTexture_cria_dimensoes(uvria_CXGSTexture *, int largura, int altura, int niveis, int formato, int heap, bool local);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZN11CXGSTexture19ApplyTexLoadOptionsERK18CXGSTexLoadOptions) extern void uvria_CXGSTexture_ApplyTexLoadOptions(uvria_CXGSTexture *, const uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uvria_PontoKit_3 *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *, int x, int y);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_CXGSTexture *, int filtro);
UVRIA_JOGO(_ZN11CXGSTexture20FreeLocalTextureDataEv) extern void uvria_CXGSTexture_FreeLocalTextureData(uvria_CXGSTexture *);
UVRIA_JOGO(_ZN18CXGSTextureManager10AddTextureEP11CXGSTexture15EXGSTextureTypePKcPib) extern int32_t uvria_CXGSTextureManager_AddTexture(void *, uvria_CXGSTexture *, int32_t tipo, const char *nome, int32_t *indice, bool carregar);

typedef struct { uvria_CXGSTexture *mascara, *gola, *emblema, *liga, *patrocinador, *fabricante; bool degrade; } uvria_PecasKit_3;

/* As cores ficam na pilha sem valor inicial quando não há equipe nem juiz, como na original. */
static void le_cores(volatile uint32_t *cores, const uvria_TexturasEquipe_3 *kit, int indice, int tipo)
{
    if (kit && kit->equipe) {
        const uint32_t *equipe = tipo == UVRIA_KIT_GOLEIRO ? kit->equipe->goleiro[indice] : kit->equipe->linha[indice];
        for (int32_t i = 0; i < 10; i++) cores[i] = equipe[i];
    } else if (tipo == UVRIA_KIT_JUIZ) {
        const uvria_CoresJuiz_3 *juiz = &uvria_g_tRefKitProperty[uvria_CMatchSetup_ms_tInfo.uniforme_juiz];
        cores[0] = cores[1] = juiz->camisa;
        cores[2] = cores[6] = juiz->calcao;
        cores[3] = cores[4] = 0xff000000u;
        cores[5] = cores[7] = cores[8] = cores[9] = juiz->detalhe;
    }
}

static uint32_t cor_no_formato(uint32_t cor, int32_t formato)
{
    if (formato == UVRIA_FORMATO_16_BITS) return (cor & 0xf0) | cor >> 28 | (cor >> 8 & 0xf000) | (cor >> 4 & 0xf00);
    return (cor & 0xff00ff00u) | (cor >> 16 & 0xff) | (cor << 16 & 0xff0000);
}

static uvria_CXGSTexture *colete_mais_parecido(uint32_t camisa, uint32_t calcao, const uvria_OpcoesTextura *opcoes)
{
    int32_t casa = uvria_XMATH_RGBDiff(camisa, 0xffa0ff00u);
    casa += uvria_XMATH_RGBDiff(calcao, 0xffa0ff00u);
    int32_t fora = uvria_XMATH_RGBDiff(camisa, 0xffff3018u);
    fora += uvria_XMATH_RGBDiff(calcao, 0xffff3018u);
    return uvria_CXGSTexture_LoadName(uvria_coletes_treino[casa <= fora], opcoes, true, false);
}

/* As posições das peças foram medidas numa textura de 512 pontos. */
static int32_t escala(int32_t tamanho, int32_t pontos) { return tamanho * pontos / 512; }

static uvria_CXGSTexture *carrega(const char *nome, const uvria_OpcoesTextura *opcoes, int32_t lado, bool proximo)
{
    return uvria_FETU_ResizeTexture(uvria_CXGSTexture_LoadName(nome, opcoes, true, false), lado, lado, true, proximo);
}

static void pecas_do_juiz(uvria_PecasKit_3 *pecas, const uvria_OpcoesTextura *opcoes, int32_t tamanho)
{
    char texto[512];
    strcpy(texto, "PKG:/data/Models/Player/Referee/badge1.png");
    pecas->emblema = carrega(texto, opcoes, escala(tamanho, 48), false);
    pecas->fabricante = carrega("PKG:/Data/Models/Player/Referee/Badge2.png", opcoes, escala(tamanho, 48), false);
    sprintf(texto, "PKG:/data/models/player/kits/templates/kittemplate_trim_%i.png", uvria_XSYS_Random(4));
    pecas->gola = carrega(texto, opcoes, tamanho, true);
    sprintf(texto, "PKG:/data/models/player/kits/templates/%s.png", "kittemplate_mask_plain");
    pecas->mascara = carrega(texto, opcoes, tamanho, true);
    pecas->liga = pecas->patrocinador = NULL;
    pecas->degrade = false;
}

static void encolhe(uvria_CXGSTexture **textura, int32_t largura, int32_t altura)
{
    if (*textura) *textura = uvria_FETU_ResizeTexture(*textura, largura, altura, true, false);
}

static void pecas_da_equipe(uvria_PecasKit_3 *pecas, uvria_TexturasEquipe_3 *kit, int indice, int tipo, const uvria_OpcoesTextura *opcoes, int32_t tamanho, bool metade)
{
    if (metade) {
        encolhe(&kit->emblema, escala(tamanho, 48), escala(tamanho, 48));
        encolhe(&kit->liga, escala(tamanho, 48), escala(tamanho, 48));
        encolhe(&kit->fabricante, escala(tamanho, 48), escala(tamanho, 48));
        encolhe(&kit->patrocinador, escala(tamanho, 80), escala(tamanho, 40));
    }
    pecas->emblema = kit->emblema;
    pecas->liga = kit->liga;
    pecas->patrocinador = kit->patrocinador;
    pecas->fabricante = kit->fabricante;
    uvria_OpcoesTextura do_molde = *opcoes;
    do_molde.opcao4 = 1;
    const uvria_EquipeKit_3 *equipe = kit->equipe;
    uint8_t mascara = tipo == UVRIA_KIT_GOLEIRO ? equipe->mascara_goleiro[indice] : equipe->mascara_linha[indice];
    uint8_t gola = tipo == UVRIA_KIT_GOLEIRO ? equipe->gola_goleiro[indice] : equipe->gola_linha[indice];
    char texto[512];
    sprintf(texto, "PKG:/data/models/player/kits/templates/%s.png", uvria_mascaras_uniforme[mascara]);
    pecas->mascara = carrega(texto, &do_molde, tamanho, true);
    sprintf(texto, "PKG:/data/models/player/kits/templates/kittemplate_trim_%i.png", gola);
    pecas->gola = carrega(texto, &do_molde, tamanho, true);
    pecas->degrade = mascara == 13 || mascara == 14;
}

/* Defeito da original: abaixo do cinza 4 (ou 64, em 32 bits) o peso fica negativo e dá a volta. */
static uint32_t degrade_16(uint32_t cinza, uint32_t a, uint32_t b)
{
    int32_t peso = (uint16_t)(((int32_t)cinza * 15 - 60) / 11), resto = 16 - peso;
    int32_t alto = (int32_t)(a >> 12 & 15) * resto + (int32_t)(b >> 12 & 15) * peso;
    int32_t meio = (int32_t)(a >> 8 & 15) * resto + (int32_t)(b >> 8 & 15) * peso;
    int32_t baixo = (int32_t)(a >> 4 & 15) * resto + (int32_t)(b >> 4 & 15) * peso;
    return (uint32_t)(alto / 16) << 12 | (uint32_t)(meio / 16) << 8 | (uint32_t)(baixo / 16) << 4 | 0xf;
}

static uint32_t degrade_32(uint32_t cinza, uint32_t a, uint32_t b)
{
    uint32_t peso = (cinza * 255 - 0x3fc0) / 191, resto = 256 - peso;
    uint32_t azul = (a & 0xff) * resto + (b & 0xff) * peso;
    uint32_t verde = (a >> 8 & 0xff) * resto + (b >> 8 & 0xff) * peso;
    uint32_t vermelho = (a >> 16 & 0xff) * resto + (b >> 16 & 0xff) * peso;
    return 0xff000000u | (vermelho >> 8 & 0xff) << 16 | (verde & 0xffff00) | azul >> 8;
}

/* Na máscara, cinza é a camisa, e cada cor pura escolhe outra cor do uniforme. A gola vem por cima. */
static uint32_t cor_16(uint32_t mascara, uint32_t gola, const volatile uint32_t *cores, bool degrade)
{
    uint32_t cor = 0, cinza = mascara >> 4 & 15;
    if (mascara & 15) {
        if (!(mascara & 0xf00) && cinza == mascara >> 12 && cinza) cor = degrade ? degrade_16(cinza, cores[0], cores[1]) : cores[0];
        else if (mascara == 0x00ff) cor = cores[3];
        else if (mascara == 0x0f0f) cor = cores[4];
        else if (mascara == 0x0fff) cor = cores[1];
    }
    if (gola >= 0x1000) {
        if (gola == 0x888f) cor = cores[9];
        else if (gola == 0xff0f) cor = cores[8];
        else if (gola == 0xf00f) cor = cores[7];
    }
    return cor;
}

static uint32_t cor_32(uint32_t mascara, uint32_t gola, const volatile uint32_t *cores, bool degrade)
{
    uint32_t cor = 0, cinza = mascara >> 16 & 0xff;
    if (mascara >= 0x1000000) {
        if (!(mascara & 0xff00) && cinza == (mascara & 0xff) && cinza) cor = degrade ? degrade_32(cinza, cores[0], cores[1]) : cores[0];
        else if (mascara == 0xff00ff00u) cor = cores[4];
        else if (mascara == 0xffff0000u) cor = cores[3];
        else if (mascara == 0xffffff00u) cor = cores[1];
    }
    if (gola >= 0x1000000) {
        if (gola == 0xff808080u) cor = cores[9];
        else if (gola == 0xff00ffffu) cor = cores[8];
        else if (gola == 0xff0000ffu) cor = cores[7];
    }
    return cor;
}

static void pinta(uvria_CXGSTexture *destino, const uvria_PecasKit_3 *pecas, const volatile uint32_t *cores, int32_t formato)
{
    int32_t pontos = pecas->mascara->largura * pecas->mascara->altura;
    uvria_PontoKit_3 *para = uvria_CXGSTexture_GetPixel(destino, 0, 0);
    const uvria_PontoKit_3 *mascara = uvria_CXGSTexture_GetPixel(pecas->mascara, 0, 0), *gola = uvria_CXGSTexture_GetPixel(pecas->gola, 0, 0);
    if (formato == UVRIA_FORMATO_16_BITS) {
        uint16_t *para_16 = (uint16_t *)para;
        const uint16_t *mascara_16 = (const uint16_t *)mascara, *gola_16 = (const uint16_t *)gola;
        for (int32_t i = 0; i < pontos; i++) para_16[i] = (uint16_t)cor_16(mascara_16[i], gola_16[i], cores, pecas->degrade);
    } else {
        for (int32_t i = 0; i < pontos; i++) para[i].cor = cor_32(mascara[i].cor, gola[i].cor, cores, pecas->degrade);
    }
}

static void joga_fora(uvria_CXGSTexture *textura)
{
    if (!textura) return;
    uvria_CXGSTexture_destroi(textura);
    uvria_apaga(textura);
}

/* _ZN8CGfxKits12BuildTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions @001824fc
 * : a original só soltaria os dados locais da textura com a opção 0x12 desligada, e ela acabou de ligá-la; o final 0x183380 não acontece.

 *        uvria_CMatchSetup_ms_tInfo.uniforme_juiz=0..7 mascara_linha=0..15 mascara_goleiro=0..15 ret(uvria_CGfxKits_GetCustomKit)=0,0,0,1 ret(uvria_FETU_ResizeTexture)=! ret(uvria_FETU_ResizeTexture.largura)=0,4,8,8 ret(uvria_FETU_ResizeTexture.altura)=0,1,8,8
 *        ret(uvria_CXGSTexture_LoadName.largura)=32,64,128,256 ret(uvria_CXGSTexture_GetPixel)=[64] ret(uvria_CXGSTexture_GetPixel.cor)=0xff00ff00,0xffff0000,0xffffff00,0xff808080,0xff00ffff,0xff0000ff,0xff450045,0xff100010,0xffff00ff,0x00ffffff,0x00ff0f0f,0x0fff888f,0xff0ff00f,0x808f404f,0x101ff0ff */
uvria_CXGSTexture *uvria_CGfxKits_BuildTexture(int32_t *id, uvria_TexturasEquipe_3 *kit, int indice, int tipo, const uvria_OpcoesTextura *opcoes)
{
    int32_t formato = uvria_GFXSPEC_pSpecification->formato;
    uvria_OpcoesTextura opcao = opcoes ? *opcoes : uvria_g_tGlobalTexLoadOptions.padrao;
    opcao.desconhecido_00 = opcao.desconhecido_04 = formato;
    opcao.opcao8 = 1;
    uvria_XGSMutex_Lock(uvria_CContext_s_tRenderMutex);
    volatile uint32_t cores[10];
    le_cores(cores, kit, indice, tipo);
    for (int32_t i = 0; i < 10; i++) cores[i] = cor_no_formato(cores[i], formato);
    uint32_t cor_logo = kit && kit->equipe ? cores[UVRIA_COR_LOGO] : formato == UVRIA_FORMATO_16_BITS ? 0xfffff : UINT32_MAX;

    bool juiz = tipo == UVRIA_KIT_JUIZ, metade = tipo >= UVRIA_KIT_JUIZ && tipo <= UVRIA_KIT_COLETE + 1;
    uvria_CXGSTexture *colete = tipo == UVRIA_KIT_COLETE || tipo == UVRIA_KIT_COLETE + 1 ? colete_mais_parecido(cores[0], cores[1], &opcao) : NULL;
    int32_t tamanho = juiz ? uvria_GFXSPEC_pSpecification->tamanho : kit->tamanho;
    if (metade) tamanho /= 2;
    if (colete && colete->largura != tamanho) colete = uvria_FETU_ResizeTexture(colete, tamanho, tamanho, true, false);

    uvria_PecasKit_3 pecas = {0};
    uvria_CXGSTexture *destino = uvria_CGfxKits_GetCustomKit(kit, indice, tipo, formato, &opcao);
    if (destino) {
        destino->estado = 1;
        uvria_CGfxKits_UpdateTeamColours(kit->equipe, destino, indice, tipo);
        destino = uvria_FETU_ResizeTexture(destino, tamanho, tamanho, true, true);
    } else {
        if (juiz) pecas_do_juiz(&pecas, &opcao, tamanho);
        else pecas_da_equipe(&pecas, kit, indice, tipo, &opcao, tamanho, metade);
        destino = uvria_novo(sizeof *destino, 0, 0);
        uvria_CXGSTexture_cria_dimensoes(destino, tamanho, tamanho, 0, formato, 0, false);
        uvria_CXGSTexture_ApplyTexLoadOptions(destino, &opcao);
        pinta(destino, &pecas, cores, formato);
        if (pecas.patrocinador) uvria_CGfxKits_ApplyTextureColX(destino, pecas.patrocinador, cor_logo, escala(tamanho, 216), escala(tamanho, 238), false);
        if (pecas.emblema) uvria_CGfxKits_ApplyTextureX(destino, pecas.emblema, escala(tamanho, 12), escala(tamanho, 144));
        if (pecas.liga) uvria_CGfxKits_ApplyTextureX(destino, pecas.liga, escala(tamanho, 12), escala(tamanho, 210));
        if (pecas.fabricante && juiz) uvria_CGfxKits_ApplyTextureX(destino, pecas.fabricante, escala(tamanho, 454), escala(tamanho, 146));
        else if (pecas.fabricante) uvria_CGfxKits_ApplyTextureColX(destino, pecas.fabricante, cor_logo, escala(tamanho, 454), escala(tamanho, 146), true);
    }
    if (colete) uvria_CGfxKits_ApplyTextureX(destino, colete, 0, 0);
    if (juiz) {
        joga_fora(pecas.emblema);
        joga_fora(pecas.fabricante);
    }
    joga_fora(pecas.mascara);
    joga_fora(pecas.gola);
    joga_fora(colete);
    if (!opcao.opcao4) uvria_CXGSTexture_RebuildMipMaps(destino, -1);
    *id = uvria_CXGSTextureManager_AddTexture(uvria_XGS_pTex, destino, 0, NULL, NULL, true);
    uvria_XGSMutex_Unlock(uvria_CContext_s_tRenderMutex);
    return destino;
}
