/* Torcida: pinta a textura dos torcedores com as cores dos dois times em campo. */
#include "uvria_CXGSColour.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_ARGB_8888 3
#define UVRIA_APAGA 0.699999988f

typedef struct { uint32_t cor, segunda; uint8_t desconhecido_8[0x28 - 8]; } uvria_UniformeTorcida_3;
typedef struct { uint8_t inicio_do_item[0x18]; uvria_UniformeTorcida_3 uniformes[4]; uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)]; } uvria_TimeTorcida_3;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_TimeTorcida_3 times[2];
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lados_invertidos;
} uvria_TGameTorcida_3;
UVRIA_LAYOUT32(uvria_TGameTorcida_3, lados_invertidos, 0x8aab);
/* normal, clara, escura da camisa; depois o mesmo da segunda cor */
enum { UVRIA_NORMAL, UVRIA_CLARA, UVRIA_ESCURA, UVRIA_TONS };
typedef struct { uvria_CXGSColourHsl primeira[UVRIA_TONS], segunda[UVRIA_TONS]; } uvria_TonsTorcida_3;
typedef struct { uint32_t primeira[UVRIA_TONS], segunda[UVRIA_TONS]; } uvria_PixelsTorcida_3;

UVRIA_JOGO(tGame) extern uvria_TGameTorcida_3 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z22GFXUTIL_BrightenColourR10CXGSColouri) extern void uvria_GFXUTIL_BrightenColour(uvria_CXGSColour *cor, int delta);
UVRIA_JOGO(_ZN13CXGSColourHsl13SetFromColourERK10CXGSColour) extern void uvria_CXGSColourHsl_SetFromColour(uvria_CXGSColourHsl *este, const uvria_CXGSColour *rgb);
UVRIA_JOGO(_ZN10CXGSColour10SetFromHslERK13CXGSColourHsl) extern void uvria_CXGSColour_SetFromHsl(uvria_CXGSColour *este, const uvria_CXGSColourHsl *hsl);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *, int, int);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_CXGSTexture *este, int novas);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_CXGSTexture *este, int filtro);
UVRIA_JOGO(_ZN11CXGSTexture20FreeLocalTextureDataEv) extern void uvria_CXGSTexture_FreeLocalTextureData(uvria_CXGSTexture *este);

static uvria_CXGSColour abre_cor(uint32_t cor)
{
    uvria_CXGSColour aberta = {
        (float)(cor >> 16 & 0xff) / 255.0f, (float)(cor >> 8 & 0xff) / 255.0f, (float)(cor & 0xff) / 255.0f
    };
    return aberta;
}

static void apaga(uvria_CXGSColourHsl *tom)
{
    tom->saturacao *= UVRIA_APAGA;
    tom->luminosidade *= UVRIA_APAGA;
}

static void prepara_tons(uvria_TonsTorcida_3 *tons, const uvria_UniformeTorcida_3 *uniforme)
{
    uvria_CXGSColour primeira[UVRIA_TONS], segunda[UVRIA_TONS];
    primeira[UVRIA_NORMAL] = primeira[UVRIA_CLARA] = primeira[UVRIA_ESCURA] = abre_cor(uniforme->cor);
    segunda[UVRIA_NORMAL] = segunda[UVRIA_CLARA] = segunda[UVRIA_ESCURA] = abre_cor(uniforme->segunda);
    uvria_GFXUTIL_BrightenColour(&primeira[UVRIA_ESCURA], -50);
    uvria_GFXUTIL_BrightenColour(&primeira[UVRIA_CLARA], 50);
    uvria_GFXUTIL_BrightenColour(&segunda[UVRIA_ESCURA], -50);
    uvria_GFXUTIL_BrightenColour(&segunda[UVRIA_CLARA], 50);
    for (int32_t i = 0; i < UVRIA_TONS; i++) uvria_CXGSColourHsl_SetFromColour(&tons->primeira[i], &primeira[i]);
    for (int32_t i = 0; i < UVRIA_TONS; i++) uvria_CXGSColourHsl_SetFromColour(&tons->segunda[i], &segunda[i]);
    for (int32_t i = 0; i < UVRIA_TONS; i++) {
        apaga(&tons->primeira[i]);
        apaga(&tons->segunda[i]);
    }
}

static uint32_t canal(float valor)
{
    int32_t inteiro = (int32_t)(valor * 255.0f);
    return inteiro < 0 ? 0 : inteiro > 255 ? 255 : (uint32_t)inteiro;
}

static uint32_t fecha_cor(const uvria_CXGSColour *cor)
{
    return canal(cor->vermelho) << 16 | canal(cor->verde) << 8 | canal(cor->azul);
}

static void prepara_linha(uvria_PixelsTorcida_3 *pixels, const uvria_TonsTorcida_3 *tons)
{
    uvria_CXGSColour primeira[UVRIA_TONS], segunda[UVRIA_TONS];
    for (int32_t i = 0; i < UVRIA_TONS; i++) uvria_CXGSColour_SetFromHsl(&primeira[i], &tons->primeira[i]);
    for (int32_t i = 0; i < UVRIA_TONS; i++) uvria_CXGSColour_SetFromHsl(&segunda[i], &tons->segunda[i]);
    for (int32_t i = 0; i < UVRIA_TONS; i++) {
        pixels->primeira[i] = fecha_cor(&primeira[i]);
        pixels->segunda[i] = fecha_cor(&segunda[i]);
    }
}

/* A arte marca a primeira cor em vermelho puro e a segunda em azul puro; a intensidade escolhe o tom. */
static uint32_t tinge(const uvria_PixelsTorcida_3 *pixels, uint32_t cor)
{
    uint32_t vermelho = cor >> 16 & 0xff, azul = cor & 0xff;
    if (!(cor & 0xffff) && vermelho > 0x40)
        return pixels->primeira[vermelho >= 0xb4 ? UVRIA_CLARA : vermelho > 0xa9 ? UVRIA_NORMAL : UVRIA_ESCURA];
    if (!(cor & 0xffff00) && azul > 0x40)
        return pixels->segunda[azul >= 0xbe ? UVRIA_CLARA : azul > 0x95 ? UVRIA_NORMAL : UVRIA_ESCURA];
    return cor;
}

/* Na folha de 16 bits a original troca os papéis: azul puro vira a primeira cor e vermelho puro a segunda. */
static uint32_t tinge_16(const uvria_PixelsTorcida_3 *pixels, uint32_t cor)
{
    uint32_t vermelho = cor >> 8 & 0xf0, azul = cor & 0xf0, nova;
    if (!(cor & 0xff00) && azul > 0x40)
        nova = pixels->primeira[azul >= 0xb4 ? UVRIA_CLARA : azul > 0xa9 ? UVRIA_NORMAL : UVRIA_ESCURA];
    else if (!(cor & 0xff0) && vermelho > 0x40)
        nova = pixels->segunda[vermelho >= 0xbe ? UVRIA_CLARA : vermelho > 0x95 ? UVRIA_NORMAL : UVRIA_ESCURA];
    else return cor & 0xfff0;
    return (nova >> 8 & 0xf000) | (nova >> 4 & 0xf00) | (nova & 0xf0);
}

/* _ZN9CGfxCrowd11EditTextureEP11CXGSTexture @0015d05c
*/
void uvria_CGfxCrowd_EditTexture(uvria_CXGSTexture *textura)
{
    int32_t lado = uvria_tGame.lados_invertidos;
    uvria_TonsTorcida_3 tons[2];
    uvria_PixelsTorcida_3 pixels;
    prepara_tons(&tons[0], &uvria_tGame.times[(int16_t)lado].uniformes[uvria_CMatchSetup_ms_tInfo.uniformes[0]]);
    prepara_tons(&tons[1], &uvria_tGame.times[(int16_t)(lado ^ 1)].uniformes[uvria_CMatchSetup_ms_tInfo.uniformes[1]]);
    int32_t formato = textura->formato;
    void *inicio = uvria_CXGSTexture_GetPixel(textura, 0, 0);
    if (formato == UVRIA_ARGB_8888) {
        uint32_t *pixel = inicio;
        for (int32_t y = 0; y < textura->altura; y++) {             /* a metade de cima é do primeiro time */
            prepara_linha(&pixels, &tons[y >= textura->altura >> 1]);
            for (int32_t x = 0; x < textura->largura; x++, pixel++)
                if (*pixel >> 24) *pixel = (tinge(&pixels, *pixel) & 0xffffff) | (*pixel & 0xff000000);
        }
    } else {
        uint16_t *pixel = inicio;
        for (int32_t y = 0; y < textura->altura; y++) {
            prepara_linha(&pixels, &tons[y >= textura->altura >> 1]);
            for (int32_t x = 0; x < textura->largura; x++, pixel++)
                if (*pixel & 0xf) *pixel = (uint16_t)(tinge_16(&pixels, *pixel) | (*pixel & 0xf));
        }
    }
    uvria_CXGSTexture_AddFlags(textura, 2);
    textura->estado = 1;
    uvria_CXGSTexture_RebuildMipMaps(textura, -1);
    uvria_CXGSTexture_FreeLocalTextureData(textura);
}
