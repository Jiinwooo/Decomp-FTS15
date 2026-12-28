/* Opções do perfil: dificuldade, duração, replays, data e volumes. */
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"

UVRIA_JOGO(MP_iHalfLengths) extern int32_t uvria_MP_iHalfLengths[5];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z10GetNumDaysi6EMonth) extern int32_t uvria_GetNumDays_mes(int32_t ano, int32_t mes);
UVRIA_JOGO(_Z28XSYS_GetCurrentMatchDateTimeP14TMatchDateTime) extern void uvria_XSYS_GetCurrentMatchDateTime(uvria_TMatchDateTime *quando);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN11CMatchSetup18SetAutoReplayShotsEb) extern void uvria_CMatchSetup_SetAutoReplayShots(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup18SetAutoReplayFoulsEb) extern void uvria_CMatchSetup_SetAutoReplayFouls(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup11SetOffsidesEb) extern void uvria_CMatchSetup_SetOffsides(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup11SetInjuriesEb) extern void uvria_CMatchSetup_SetInjuries(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup11SetBookingsEb) extern void uvria_CMatchSetup_SetBookings(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup13SetHalfLengthEi) extern void uvria_CMatchSetup_SetHalfLength(int32_t duracao);
UVRIA_JOGO(_ZN11CMatchSetup7SetBallE5EBall) extern void uvria_CMatchSetup_SetBall(int32_t bola);
UVRIA_JOGO(_ZN11CMatchSetup16SetCPUDifficultyEi) extern void uvria_CMatchSetup_SetCPUDifficulty(int32_t dificuldade);

/* _ZN20CProfileGameSettingsC1Ev @001ca02c */
uvria_CProfileGameSettings *uvria_CProfileGameSettings_cria(uvria_CProfileGameSettings *este) { return este; }
/* _ZN20CProfileGameSettingsD2Ev @001ca030 */
uvria_CProfileGameSettings *uvria_CProfileGameSettings_destroi(uvria_CProfileGameSettings *este) { return este; }

static void data_de_agora(uvria_CProfileGameSettings *este)
{
    uvria_TMatchDateTime agora;
    uvria_XSYS_GetCurrentMatchDateTime(&agora);
    agora.hora = 15;
    agora.minuto = 0;
    este->quando = agora;
}
static void limita(uint32_t *valor, uint32_t maximo, uint32_t padrao) { if (*valor > maximo) *valor = padrao; }
static void limita8(uint8_t *valor, uint8_t maximo, uint8_t padrao) { if (*valor > maximo) *valor = padrao; }

/* _ZN20CProfileGameSettings8ValidateEv @001ca048 : o que veio estragado do arquivo volta ao padrão

 *   este.desconhecido_24=0..3 este.desconhecido_28=0..4 este.desconhecido_2c=0..3 este.desconhecido_30=0..3 este.desconhecido_34=0..3 este.desconhecido_38=20..30
 *   este.desconhecido_3c=0..14 este.desconhecido_40=0..3 este.desconhecido_48=0..5 este.volumes=8..12 este.desconhecido_70=0..3 este.desconhecido_71=0..4
 *   este.desconhecido_72=0..3 este.desconhecido_73=0..4 este.desconhecido_74=0..3 este.desconhecido_7c=0..3 este.google_plus=0..3 este.desconhecido_84=0..3
 *   este.desconhecido_88=0..3 este.desconhecido_698=0..3 este.quando.ano=-1,0,2014,2015,2016,2017 este.quando.mes=-1,0,1,5,11,12,13 este.quando.dia=-1,0,1,20,29,30,31
 *   este.quando.hora=-1,0,5,12,22,23,24 este.quando.minuto=-1,0,5,30,58,59,60 este.quando.desconhecido_14=0,0,1,1,2 ret(uvria_GetNumDays_mes)=29..31 */
void uvria_CProfileGameSettings_Validate(uvria_CProfileGameSettings *este)
{
    limita(&este->modo_dificuldade, 2, 2);
    if (este->dificuldade > 400) este->dificuldade = 20;
    limita(&este->replay_chutes, 1, 1);
    limita(&este->replay_faltas, 1, 1);
    limita(&este->desconhecido_18, 1, 1);
    limita(&este->desconhecido_1c, 1, 0);
    limita(&este->desconhecido_24, 1, 1);
    limita(&este->desconhecido_28, 2, 2);
    limita(&este->desconhecido_2c, 1, 0);
    limita(&este->desconhecido_30, 1, 1);
    limita(&este->desconhecido_34, 1, 1);
    limita(&este->desconhecido_38, 25, 0);
    limita(&este->desconhecido_3c, 10, 5);
    limita(&este->desconhecido_40, 1, 1);
    limita(&este->desconhecido_48, 3, 3);
    uvria_TMatchDateTime q = este->quando;
    bool boa = q.mes >= 0 && q.mes < 13 && q.ano >= 0 && q.dia >= 0;
    if (q.dia >= 0 && q.dia > uvria_GetNumDays_mes(q.ano, q.mes) - 1) boa = false;
    if (!boa || (uint32_t)q.hora > 23 || (uint32_t)q.minuto > 59 || (uint32_t)q.desconhecido_14 > 1) data_de_agora(este);
    for (int32_t i = 0; i < 3; i++) limita(&este->volumes[i], 10, 5);
    limita8(&este->desconhecido_70, 1, 0);
    limita8(&este->desconhecido_71, 2, 2);
    limita8(&este->desconhecido_72, 1, 1);
    limita8(&este->desconhecido_73, 2, 2);
    limita8(&este->desconhecido_74, 1, 0);
    limita(&este->desconhecido_7c, 1, 0);
    limita(&este->google_plus, 1, 0);
    limita(&este->desconhecido_84, 1, 0);
    limita(&este->desconhecido_88, 1, 0);
    limita(&este->desconhecido_698, 1, 1);
}
/* _ZN20CProfileGameSettings14SetAllDefaultsEv @001ca2e4 */
void uvria_CProfileGameSettings_SetAllDefaults(uvria_CProfileGameSettings *este)
{
    int32_t guardado = este->idioma;
    memset(este, 0, sizeof *este);
    este->idioma = guardado;
    este->dificuldade = 20;
    este->duracao = 1;
    este->replay_chutes = este->replay_faltas = este->desconhecido_18 = 1;
    este->desconhecido_24 = 1;
    este->desconhecido_28 = 2;
    este->desconhecido_30 = este->desconhecido_34 = 1;
    este->desconhecido_3c = 5;
    este->desconhecido_40 = 1;
    este->desconhecido_48 = 3;
    data_de_agora(este);
    for (int32_t i = 0; i < 3; i++) este->volumes[i] = 5;
    este->desconhecido_71 = 2;
    este->desconhecido_72 = 1;
    este->desconhecido_73 = 2;
    for (int32_t i = 0; i < 3; i++) uvria_xstrcpy(este->nomes[i], u"");
    este->desconhecido_698 = 1;
}
/* _ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb @001ca440 : modo 0 usa a dificuldade inteira, 2 usa metade, 1 soma 600 e usa metade
*/
void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(uvria_CProfileGameSettings *este, bool sorteia_bola)
{
    uvria_CMatchSetup_SetAutoReplayShots(este->replay_chutes != 0);
    uvria_CMatchSetup_SetAutoReplayFouls(este->replay_faltas != 0);
    uvria_CMatchSetup_SetOffsides(true);
    uvria_CMatchSetup_SetInjuries(true);
    uvria_CMatchSetup_SetBookings(true);
    uvria_CMatchSetup_SetHalfLength(uvria_MP_iHalfLengths[este->duracao]);
    if (sorteia_bola) uvria_CMatchSetup_SetBall(-1);
    int32_t dificuldade = (int16_t)este->dificuldade;
    if (este->modo_dificuldade == 2) dificuldade = dificuldade / 2;
    else if (este->modo_dificuldade != 0) dificuldade = (dificuldade + 600) / 2;
    uvria_CMatchSetup_SetCPUDifficulty(dificuldade);
    uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade = 0;
}
/* _ZN20CProfileGameSettings23UpdateDynamicDifficultyEi @001ca510 */
void uvria_CProfileGameSettings_UpdateDynamicDifficulty(uvria_CProfileGameSettings *este, int32_t mudanca)
{
    este->dificuldade = (uint16_t)uvria_XMATH_Clamp((int16_t)(este->dificuldade + mudanca), 0, 400);
}
/* _ZN20CProfileGameSettings18SetAllowGooglePlusEb @001ca53c */
void uvria_CProfileGameSettings_SetAllowGooglePlus(uvria_CProfileGameSettings *este, bool deixa) { este->google_plus = deixa; }
