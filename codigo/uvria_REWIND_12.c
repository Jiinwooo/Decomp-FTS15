/* Repetição de jogo: a cada quadro grava os controles e, uma vez por segundo, uma cópia do estado. */
#include "uvria_XCTRL.h"

enum { UVRIA_AMOSTRAS_12 = 20, UVRIA_QUADROS_AMOSTRA_12 = 60, UVRIA_QUADROS_GRAVADOS_12 = 1200, UVRIA_BLOCOS_12 = 8 };

typedef struct { uint16_t palavras[7]; } uvria_Teclas_12;                 /* TKeyshareControllerData */
typedef struct { int32_t quadro; bool lance; uint8_t *blocos[UVRIA_BLOCOS_12]; } uvria_AmostraRebobina_12;
typedef struct {
    int32_t total, primeira, inicio, fim;                                 /* inicio: quadro da última amostra */
    uvria_AmostraRebobina_12 amostras[UVRIA_AMOSTRAS_12];
    uvria_Teclas_12 teclas[UVRIA_QUADROS_GRAVADOS_12][2];
    int32_t repetindo;
} uvria_Rebobina_12;
UVRIA_LAYOUT32(uvria_Rebobina_12, teclas, 0x330);
UVRIA_LAYOUT32(uvria_Rebobina_12, repetindo, 0x8670);
typedef struct { const uint8_t *dados; uint32_t bytes; } uvria_BlocoRebobina_12;

UVRIA_JOGO(REWIND_pInfo) extern uvria_Rebobina_12 *uvria_REWIND_pInfo;
UVRIA_JOGO(REWIND_iTick) extern int32_t uvria_REWIND_iTick;
UVRIA_JOGO(REWIND_tDataSpec) extern const uvria_BlocoRebobina_12 uvria_REWIND_tDataSpec[UVRIA_BLOCOS_12];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z36XCTRL_InputXCompressIntoKeyShareDataP23TKeyshareControllerDatai) extern void uvria_XCTRL_InputXCompressIntoKeyShareData(uvria_Teclas_12 *pacote, int controle);
UVRIA_JOGO(_Z44XCTRL_InputXExpandFromCompressedKeyShareDataiP23TKeyshareControllerData) extern void uvria_XCTRL_InputXExpandFromCompressedKeyShareData(int controle, uvria_Teclas_12 *pacote);

static void grava_amostra(uvria_AmostraRebobina_12 *amostra, bool lance)
{
    amostra->quadro = uvria_REWIND_iTick;
    amostra->lance = lance;
    for (int i = 0; i < UVRIA_BLOCOS_12; ++i) {
        const uvria_BlocoRebobina_12 *bloco = &uvria_REWIND_tDataSpec[i];
        if (amostra->blocos[i]) __builtin_memcpy(amostra->blocos[i], bloco->dados, bloco->bytes);
    }
}

/* Lugar das teclas deste quadro no anel de 20 segundos. */
static int lugar_das_teclas(const uvria_Rebobina_12 *info)
{
    const int amostra = (info->primeira + info->total - 1) % UVRIA_AMOSTRAS_12;
    return amostra * UVRIA_QUADROS_AMOSTRA_12 + uvria_REWIND_iTick - info->inicio;
}

static void grava_teclas(uvria_Rebobina_12 *info)
{
    uvria_Teclas_12 teclas[2];
    const int lugar = lugar_das_teclas(info) % UVRIA_QUADROS_GRAVADOS_12;
    for (int i = 0; i < 2; ++i) {
        uvria_XCTRL_InputXCompressIntoKeyShareData(&teclas[i], i);
        uvria_XCTRL_InputXExpandFromCompressedKeyShareData(i, &teclas[i]);
    }
    if (lugar < 0) return;
    info->teclas[lugar][0] = teclas[0];
    info->teclas[lugar][1] = teclas[1];
}

static void repete_teclas(uvria_Rebobina_12 *info)
{
    info->repetindo = 1;
    const int lugar = (lugar_das_teclas(info) + UVRIA_QUADROS_GRAVADOS_12) % UVRIA_QUADROS_GRAVADOS_12;
    if (lugar < 0) return;
    uvria_Teclas_12 teclas[2] = {info->teclas[lugar][0], info->teclas[lugar][1]};
    uvria_XCTRL_InputXExpandFromCompressedKeyShareData(0, &teclas[0]);
    uvria_XCTRL_InputXExpandFromCompressedKeyShareData(1, &teclas[1]);
}

/* _Z13REWIND_Updateb @0029009c : guarda: bloco que não foi alocado e quadro anterior à amostra
*/
void uvria_REWIND_Update(bool lance)
{
    uvria_Rebobina_12 *info = uvria_REWIND_pInfo;
    if (uvria_XNET_bAreLinked || !info) return;
    const int quadro = uvria_REWIND_iTick++;
    if (info->inicio == 0) {
        grava_amostra(&info->amostras[0], lance);
        info->primeira = 0;
        info->total = 1;
        info->inicio = uvria_REWIND_iTick;
        info->fim = uvria_REWIND_iTick;
        grava_teclas(info);
        return;
    }
    if (quadro < info->fim) {
        repete_teclas(info);
        return;
    }
    info->repetindo = 0;
    if (uvria_REWIND_iTick - info->inicio == UVRIA_QUADROS_AMOSTRA_12) {
        const int lugar = (info->total + info->primeira) % UVRIA_AMOSTRAS_12;
        if (lugar >= 0) grava_amostra(&info->amostras[lugar], lance);
        if (info->total < UVRIA_AMOSTRAS_12) ++info->total;
        else ++info->primeira;
        info->inicio = uvria_REWIND_iTick;
    }
    grava_teclas(info);
    info->fim = uvria_REWIND_iTick;
}
