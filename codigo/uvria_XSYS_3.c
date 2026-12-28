/* Posição do Sol e hora em que ele nasce e se põe, pelo dia do ano e pelo lugar do estádio. */
#include "uvria_fts15_tipos.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_PI 3.14159274f
#define UVRIA_RADIANOS 0.0174532924f         /* por grau */
#define UVRIA_GRAUS 57.2957764f              /* por radiano */
extern double acos(double);
UVRIA_JOGO(modf) extern double uvria_modf(double valor, double *cheias);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float v, float minimo, float maximo);

static int32_t inteiro(double x) { return x != x ? 0 : x >= 2147483647.0 ? INT32_MAX : x <= -2147483648.0 ? INT32_MIN : (int32_t)x; }
static int32_t dia_do_ano(int32_t dia, int32_t mes, int32_t ano)   /* mês de 0 a 11 */
{
    double m = (int32_t)((uint32_t)mes + 1), a = ano;
    uint32_t ate_o_mes = (uint32_t)inteiro(floor(m * 275.0 / 9.0)), passou_fevereiro = (uint32_t)inteiro(floor((m + 9.0) / 12.0));
    uint32_t fevereiro = (uint32_t)inteiro(floor((a + floor(a * 0.25) * -4.0 + 2.0) / 3.0) + 1.0);    /* 1 no bissexto, 2 nos outros */
    return (int32_t)((uint32_t)dia + ate_o_mes - 30 - fevereiro * passou_fevereiro);
}

/* _Z14XSYS_GetSunPosiiiiiffRfS_ @001576d0
*/
void uvria_XSYS_GetSunPos(int32_t minuto, int32_t hora, int32_t dia, int32_t mes, int32_t ano, float longitude, float latitude, float *zenite, float *azimute)
{
    float horas = (float)(int32_t)((uint32_t)hora + 1) + (float)minuto / 60.0f;
    float g = (horas / 24.0f + (float)dia_do_ano(dia, mes, ano)) * 0.98562628f * UVRIA_PI / 180.0f, g2 = g + g, g3 = g * 3.0f;
    float declinacao = cosf(g) * -22.913271f + 0.39637199f + sinf(g) * 4.0254302f + cosf(g2) * -0.387205005f + sinf(g2) * 0.0519669987f + cosf(g3) * -0.154526994f + sinf(g3) * 0.0847980008f;
    float atraso = cosf(g) * 0.107028998f + 0.0042940001f + sinf(g) * -1.83787704f + cosf(g2) * -0.837378025f + sinf(g2) * -2.23047805f;
    float angulo_horario = (horas + -12.0f) * 15.0f + longitude + atraso;
    if (angulo_horario > 180.0f) angulo_horario += -360.0f;
    else if (angulo_horario < -180.0f) angulo_horario += 360.0f;

    float lat = latitude * UVRIA_PI / 180.0f, dec = declinacao * UVRIA_PI / 180.0f, hor = angulo_horario * UVRIA_PI / 180.0f;
    *zenite = acosf(uvria_XMATH_ClampFloat(sinf(lat) * sinf(dec) + cosf(lat) * cosf(dec) * cosf(hor), -1.0f, 1.0f));
    *azimute = acosf((sinf(dec) - sinf(lat) * cosf(*zenite)) / (cosf(lat) * sinf(*zenite)));
    *zenite = *zenite * 180.0f / UVRIA_PI;
    *azimute = *azimute * 180.0f / UVRIA_PI;
}

/* _Z22XSYS_GetSunSetRiseTimebiiiffiRiS_ @00157ae8
*/
void uvria_XSYS_GetSunSetRiseTime(bool por_do_sol, int32_t dia, int32_t mes, int32_t ano, float longitude, float latitude, int32_t fuso, int32_t *hora, int32_t *minuto)
{
    float hora_local = longitude / 15.0f;
    float t = ((por_do_sol ? 18.0f : 6.0f) - hora_local) / 24.0f + (float)dia_do_ano(dia, mes, ano);
    float anomalia = t * 0.985599995f + -3.28900003f;
    float longitude_do_sol = (float)fmod(sin(anomalia * 0.0349065848f) * 0.02f + (sin(anomalia * UVRIA_RADIANOS) * 1.916f + anomalia) + 282.634f, 360.0);
    double angulo = longitude_do_sol * UVRIA_RADIANOS;
    float ascensao = (float)fmod(atan(tan(angulo) * 0.91764f) * UVRIA_GRAUS, 360.0);
    ascensao = (ascensao + (floorf(longitude_do_sol / 90.0f) * 90.0f - floorf(ascensao / 90.0f) * 90.0f)) / 15.0f;       /* leva para o mesmo quadrante */

    float seno_dec = (float)(sin(angulo) * 0.39782f), cosseno_dec = (float)cos(asin(seno_dec));
    double lat = latitude * UVRIA_RADIANOS;
    /* o Sol toca o horizonte a 90,5 graus do alto: cosseno -0,0087 */
    float cosseno_hor = (float)((-0.00872652978228534 - seno_dec * sin(lat)) / (cosseno_dec * cos(lat)));
    double horario = acos(cosseno_hor) * UVRIA_GRAUS;           /* onde o Sol não nasce nem se põe dá NaN, e a hora sai 0 */
    if (!por_do_sol) horario = 360.0 - horario;
    float universal = fmodf(ascensao + (float)horario / 15.0f + t * -0.0657100007f + -6.62200022f - hora_local, 24.0f), horas;
    double cheias;
    horas = (float)fmod((float)fuso + (longitude * 24.0f / 360.0f + universal) + 24.0f, 24.0);
    float minutos = (float)(uvria_modf(horas, &cheias) * 60.0);
    *hora = inteiro(cheias);
    *minuto = inteiro(minutos);
}
