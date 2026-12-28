/* Perfil da pessoa: enche os seis quadros da tela. */
#include "uvria_CFESMyProfile.h"
#include "uvria_CFEStatsBox_15.h"
#include "uvria_CTeam.h"

enum { DESCE = 1, QUADRO_DE_TEXTO = 0, QUADRO_NO_PAINEL = 7, DICAS = 30, DICAS_POR_FICHA = 5 };
enum { Q_OPCOES, Q_CONTROLES, Q_REPLAYS, Q_NUMEROS, Q_SITE, Q_DICAS, QUADROS };
typedef struct { uvria_CFEStatsBox *itens[QUADROS]; } uvria_Quadros_do_perfil_15;
typedef struct { uvria_CFEPanelScreen tela; uint32_t desconhecido_ec; uvria_Quadros_do_perfil_15 *quadros; } uvria_CFESMyProfile_15;
UVRIA_LAYOUT32(uvria_CFESMyProfile_15, quadros, 0xf0);
typedef struct {
    uint8_t desconhecido_0[4];
    int32_t quando;                     /* segundos desde 1970 */
    int32_t times[2];
    uvria_CTeam equipes[2];
    uint8_t desconhecido_2200[0x2c58 - 0x2200];
    int32_t gols[2];
    uint8_t desconhecido_2c60[9], lado;
    uint8_t desconhecido_2c6a[0x3d7c - 0x2c6a];
} uvria_Replay_do_perfil_15;
UVRIA_LAYOUT32(uvria_Replay_do_perfil_15, gols, 0x2c58);
UVRIA_LAYOUT32(uvria_Replay_do_perfil_15, lado, 0x2c69);
UVRIA_TAMANHO32(uvria_Replay_do_perfil_15, 0x3d7c);
typedef struct { int32_t total, comeco_dos_textos; uint64_t resto_dos_textos[0x7c08 / 8]; } uvria_Ficha_pronta_15;       /* uvria_Item_texto_15 que outra tela encheu: aqui só passa adiante */
UVRIA_TAMANHO_FIXO(uvria_Ficha_pronta_15, 0x7c10);
typedef struct { uvria_Ficha_pronta_15 opcoes[4], controles[3], numeros[4]; uvria_Item_texto_15 site, dicas, replay; } uvria_Fichas_do_perfil_15;
typedef struct { int32_t segundo, minuto, hora, dia, mes, ano; } uvria_Data_do_replay_15;      /* struct tm */

UVRIA_JOGO(_ZN16CFESReplayViewer13s_pReplayInfoE) extern uvria_Replay_do_perfil_15 *uvria_CFESReplayViewer_s_pReplayInfo;
UVRIA_JOGO(localtime) extern uvria_Data_do_replay_15 *uvria_localtime(const intptr_t *quando);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_Replay_do_perfil_15 *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const void *, const void *));
UVRIA_JOGO(_Z15QSortReplayInfoPKvS0_) extern int32_t uvria_QSortReplayInfo(const void *a, const void *b);
UVRIA_JOGO(_ZN5CStatC1Ev) extern void *uvria_CStat_cria(void *este);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_Item_texto_15 *uvria_CStat_cria_tipo(uvria_Item_texto_15 *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFESOptions14GetGameOptionsEi) extern uvria_Ficha_pronta_15 uvria_CFESOptions_GetGameOptions(int32_t menu);
UVRIA_JOGO(_ZN11CFESControl17GetControlOptionsEi) extern uvria_Ficha_pronta_15 uvria_CFESControl_GetControlOptions(int32_t aba);
UVRIA_JOGO(_ZN13CFESUserStats12GetUserStatsEi) extern uvria_Ficha_pronta_15 uvria_CFESUserStats_GetUserStats(int32_t opcao);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este, uvria_TRect area, bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, const void *itens, int32_t direcao);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, const void *item);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(void *este, void *item);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(void *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(void *este, void *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN16CFESReplayViewer9FindFilesEv) extern int uvria_CFESReplayViewer_FindFiles(void);
UVRIA_JOGO(_Z30XSYS_GetDateRegionFormatStringPwbiii) extern void uvria_XSYS_GetDateRegionFormatString(uvria_letra *saida, bool abreviar, int ano, int mes, int dia);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);

static uvria_CFEPanel *painel_do_quadro(uvria_CFESMyProfile_15 *este, int32_t qual)
{
    static const int8_t lugares[QUADROS][2] = { { 0, 0 }, { 1, 0 }, { 2, 0 }, { 2, 1 }, { 3, 1 }, { 3, 0 } };
    return uvria_CFEPanelScreen_GetPanel(&este->tela, lugares[qual][0], lugares[qual][1]);
}

static void apaga_quadros(uvria_CFESMyProfile_15 *este)
{
    if (!este->quadros) return;
    for (int32_t i = 0; i < QUADROS; ++i) {
        if (!este->quadros->itens[i]) continue;
        uvria_CFEPanel_NullComponent(painel_do_quadro(este, i), &este->quadros->itens[i]->peca);
        uvria_CFEComponent *peca = &este->quadros->itens[i]->peca;
        peca->vt->destroi_e_apaga(peca);
        este->quadros->itens[i] = 0;
    }
    uvria_apaga_vetor(este->quadros);
    este->quadros = 0;
}

static uvria_CFEStatsBox *cria_quadro(uvria_CFESMyProfile_15 *este, uvria_CFEPanel *painel, int32_t qual, bool texto, int32_t total, const void *itens, int32_t direcao)
{
    uvria_CFEStatsBox *quadro = uvria_novo(sizeof *quadro, 0, 0);
    uvria_CFEStatsBox_cria(quadro, uvria_CFEComponent_GetDrawRect(&painel->peca), 1);
    este->quadros->itens[qual] = quadro;
    uvria_CFEStatsBox_Setup(quadro, texto, total, itens, direcao);
    return quadro;
}

static void cria_quadro_pronto(uvria_CFESMyProfile_15 *este, int32_t qual, int32_t total, const void *itens)
{
    uvria_CFEPanel *painel = painel_do_quadro(este, qual);
    uvria_CFEPanel_AddComponent(painel, &cria_quadro(este, painel, qual, 1, total, itens, 0)->peca, 0.0f, 32.0f, QUADRO_NO_PAINEL, 0, 0);
}

static void quadro_das_opcoes(uvria_CFESMyProfile_15 *este, uvria_Ficha_pronta_15 *fichas)
{
    for (int32_t i = 0; i < 4; ++i) uvria_CStat_cria(&fichas[i]);
    for (int32_t i = 0; i < 4; ++i) fichas[i] = uvria_CFESOptions_GetGameOptions(i);
    cria_quadro_pronto(este, Q_OPCOES, 4, fichas);
}

static void quadro_dos_controles(uvria_CFESMyProfile_15 *este, uvria_Ficha_pronta_15 *fichas)
{
    for (int32_t i = 0; i < 3; ++i) uvria_CStat_cria(&fichas[i]);
    for (int32_t i = 0; i < 3; ++i) fichas[i] = uvria_CFESControl_GetControlOptions(i);
    cria_quadro_pronto(este, Q_CONTROLES, 3, fichas);
}

static void quadro_dos_numeros(uvria_CFESMyProfile_15 *este, uvria_Ficha_pronta_15 *fichas)
{
    for (int32_t i = 0; i < 4; ++i) uvria_CStat_cria(&fichas[i]);
    for (int32_t i = 0; i < 4; ++i) fichas[i] = uvria_CFESUserStats_GetUserStats(i);
    cria_quadro_pronto(este, Q_NUMEROS, 4, fichas);
}

static void texto_da_ficha(uvria_Item_texto_15 *ficha, int32_t linha, int32_t id)
{
    uvria_xsnprintf(ficha->textos[linha], 512, u"%s", uvria_FTSstring(id));
}

static void quadro_do_site(uvria_CFESMyProfile_15 *este, uvria_Item_texto_15 *ficha)
{
    uvria_CFEPanel *painel = painel_do_quadro(este, Q_SITE);
    uvria_CFEStatsBox *quadro = cria_quadro(este, painel, Q_SITE, 0, 0, 0, -1);
    uvria_CStat_cria_tipo(ficha, 0);
    for (int32_t i = 0; i < 4; ++i) texto_da_ficha(ficha, i, 0xb24 + i);
    ficha->total = 4;
    uvria_CFEStatsBox_AddStat(quadro, ficha);
    uvria_CFEPanel_AddComponent(painel, &quadro->peca, 0.0f, 32.0f, QUADRO_NO_PAINEL, 0, 0);
}

/* trinta dicas, cinco por ficha, todas com o mesmo título */
static void quadro_das_dicas(uvria_CFESMyProfile_15 *este, uvria_Item_texto_15 *ficha)
{
    cria_quadro_pronto(este, Q_DICAS, 0, 0);
    uvria_CStat_cria_tipo(ficha, 0);
    texto_da_ficha(ficha, 0, 0xb23);
    for (int32_t i = 0; i < DICAS; ++i) {
        const int32_t linha = i % DICAS_POR_FICHA;
        texto_da_ficha(ficha, linha + 1, 0xade + i);
        if (i != DICAS - 1 && linha != DICAS_POR_FICHA - 1) continue;
        ficha->total = linha + 2;
        uvria_CFEStatsBox_AddStat(este->quadros->itens[Q_DICAS], ficha);
    }
}

static void lado_do_replay(uvria_letra *texto, const uvria_Replay_do_perfil_15 *replay, int32_t lado)
{
    uvria_xsprintf_c(texto, "%s - %i", uvria_CDataBase_GetTeamName(replay->times[lado], 2, 1, -1), replay->gols[lado]);
}

static void quadro_dos_replays(uvria_CFESMyProfile_15 *este, uvria_Item_texto_15 *ficha)
{
    uvria_CFEPanel *painel = painel_do_quadro(este, Q_REPLAYS);
    uvria_CFEStatsBox *quadro = cria_quadro(este, painel, Q_REPLAYS, 1, 0, 0, 0);
    const int32_t total = uvria_CFESReplayViewer_FindFiles();
    if (total) uvria_qsort(uvria_CFESReplayViewer_s_pReplayInfo, (uint32_t)total, sizeof *uvria_CFESReplayViewer_s_pReplayInfo, uvria_QSortReplayInfo);
    else {
        uvria_CStat_cria_tipo(ficha, 0);
        texto_da_ficha(ficha, 0, 0x3ad);
        texto_da_ficha(ficha, 1, 0x552);
        ficha->total = 2;
        uvria_CFEStatsBox_AddStat(quadro, ficha);
    }
    for (int32_t i = 0; i < total; ++i) {
        const uvria_Replay_do_perfil_15 *replay = &uvria_CFESReplayViewer_s_pReplayInfo[i];
        const intptr_t quando = replay->quando;
        uvria_letra dia[16];
        uvria_CStat_cria_tipo(ficha, 0);
        const uvria_Data_do_replay_15 *data = uvria_localtime(&quando);
        texto_da_ficha(ficha, 0, 0x150);
        uvria_XSYS_GetDateRegionFormatString(dia, 0, data->dia, data->mes + 1, (data->ano + 1900) % 100);
        uvria_xsprintf_c(ficha->textos[1], "%s %02i:%02i", dia, data->hora, data->minuto);
        lado_do_replay(ficha->textos[2], replay, replay->lado & 1);
        lado_do_replay(ficha->textos[3], replay, !(replay->lado & 1));
        ficha->total = 4;
        uvria_CFEStatsBox_AddStat(quadro, ficha);
    }
    uvria_CFEPanel_AddComponent(painel, &quadro->peca, 0.0f, 0.0f, 0, 0, 0);
}

/* _ZN13CFESMyProfile9InitStatsEv @00231d58
 * a hora vai por uma cópia porque o time_t do ARM64 é de 8 bytes
*/
void uvria_CFESMyProfile_InitStats(uvria_CFESMyProfile_15 *este)
{
    uvria_Fichas_do_perfil_15 fichas;
    apaga_quadros(este);
    este->quadros = uvria_novo_vetor(sizeof *este->quadros, 0, 0);
    for (int32_t i = 0; i < QUADROS; ++i) este->quadros->itens[i] = 0;
    quadro_das_opcoes(este, fichas.opcoes);
    quadro_dos_controles(este, fichas.controles);
    quadro_dos_numeros(este, fichas.numeros);
    quadro_do_site(este, &fichas.site);
    quadro_das_dicas(este, &fichas.dicas);
    quadro_dos_replays(este, &fichas.replay);
}
