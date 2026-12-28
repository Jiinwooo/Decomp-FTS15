/* Hora certa pelo servidor, com o relógio do aparelho como reserva. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Jni_servidor uvria_Jni_servidor;
typedef struct {
    void *ate_soltar[23];
    void (*soltar_local)(uvria_Jni_servidor *, void *);
    void *ate_metodo[89];
    void *(*metodo_estatico)(uvria_Jni_servidor *, void *, const char *nome, const char *assinatura);
} uvria_VtJni_servidor;
struct uvria_Jni_servidor { const uvria_VtJni_servidor *vt; };
UVRIA_LAYOUT32(uvria_VtJni_servidor, metodo_estatico, 0x1c4);
#pragma pack(push, 8)                                           /* é do sistema, com o alinhamento dele */
typedef struct {            /* struct tm da Bionic */
    int32_t segundo, minuto, hora, dia, mes, ano, dia_semana, dia_ano, horario_verao;
    intptr_t fuso;          /* tm_gmtoff, segundos a leste de Greenwich */
    const char *zona;
} uvria_Calendario_3;
#pragma pack(pop)
UVRIA_LAYOUT32(uvria_Calendario_3, fuso, 0x24);
UVRIA_JOGO(_ZN14CXGSServerTime16s_bServerTimeSetE) extern uint8_t uvria_CXGSServerTime_s_bServerTimeSet;
UVRIA_JOGO(_ZN14CXGSServerTime20s_iServerTimeSecondsE) extern int64_t uvria_CXGSServerTime_s_iServerTimeSeconds;
UVRIA_JOGO(_ZN14CXGSServerTime13s_tServerTimeE) extern int32_t uvria_CXGSServerTime_s_tServerTime;
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_servidor *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticLongMethodEP7_jclassP10_jmethodIDz) extern int64_t uvria__JNIEnv_CallStaticLongMethod(uvria_Jni_servidor *, void *classe, void *metodo, ...);
UVRIA_JOGO(time) extern intptr_t uvria_time(intptr_t *agora);
UVRIA_JOGO(localtime) extern uvria_Calendario_3 *uvria_localtime(const intptr_t *instante);
UVRIA_JOGO(gmtime) extern uvria_Calendario_3 *uvria_gmtime(const intptr_t *instante);
UVRIA_JOGO(mktime) extern intptr_t uvria_mktime(uvria_Calendario_3 *calendario);

static int32_t soma(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t fuso_local(int32_t *agora)
{
    intptr_t instante = 0;
    uvria_time(&instante);
    *agora = (int32_t)instante;
    return (int32_t)uvria_localtime(&instante)->fuso;
}
static int32_t ligado_ha(void)
{
    uvria_Jni_servidor *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *metodo = jni->vt->metodo_estatico(jni, classe, "GetElapsedRealtime", "()J");
    int32_t segundos = (int32_t)uvria__JNIEnv_CallStaticLongMethod(jni, classe, metodo);
    jni->vt->soltar_local(jni, classe);
    return segundos;
}

/* _ZN14CXGSServerTime11GetDateTimeEbb @003b6ec8
 * : defeito da original: com a hora do servidor, o fuso só entra quando não foi pedido.
*/
int32_t uvria_CXGSServerTime_GetDateTime(bool local, bool do_aparelho)
{
    int32_t agora;
    if (!uvria_CXGSServerTime_s_bServerTimeSet || do_aparelho) {
        if (local) { int32_t fuso = fuso_local(&agora); return soma(agora, fuso); }
        intptr_t instante = 0;
        uvria_time(&instante);
        return (int32_t)instante;
    }
    int32_t fuso = local ? 0 : fuso_local(&agora);
    int32_t decorrido = soma(ligado_ha(), -(int32_t)uvria_CXGSServerTime_s_iServerTimeSeconds);
    return soma(soma(uvria_CXGSServerTime_s_tServerTime, fuso), decorrido);
}

/* _ZN14CXGSServerTime14GetCurDateTimeEPiS0_S0_S0_S0_S0_S0_S0_ @003b7148
*/
void uvria_CXGSServerTime_GetCurDateTime(int32_t *ano, int32_t *mes, int32_t *dia, int32_t *dia_semana, int32_t *hora, int32_t *minuto, int32_t *segundo, int32_t *horario_verao)
{
    intptr_t instante = uvria_CXGSServerTime_GetDateTime(false, false);
    const uvria_Calendario_3 *c = uvria_gmtime(&instante);
    if (segundo) *segundo = (int32_t)instante % 60;
    if (minuto) *minuto = c->minuto;
    if (hora) *hora = c->hora;
    if (dia) *dia = c->dia;
    if (dia_semana) *dia_semana = c->dia_semana;
    if (mes) *mes = c->mes;
    if (ano) *ano = soma(c->ano, 1900);
    if (horario_verao) *horario_verao = c->horario_verao;
}

/* Corta o texto na primeira vez que a letra aparece e devolve o que vem depois. */
static inline char *corta(char *texto, char letra)
{
    char *p = strchr(texto, letra);
    if (p) *p++ = 0;
    return p;
}
static inline int32_t mes_do_nome(const char *nome)
{
    static const char nomes[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int32_t i = 0; i < 12; i++)
        if (!strcmp(nome, nomes[i])) return i;
    return -1;
}

/* _ZN14CXGSServerTime17SetServerDateTimeEPKc @003b69e8
 * : lê a data de um cabeçalho HTTP: "Tue, 15 Nov 1994 08:12:31 GMT". Os segundos não são lidos.
 * : defeito da original: a cópia do texto não confere o tamanho (cabem 48 letras).
*/
void uvria_CXGSServerTime_SetServerDateTime(const char *data)
{
    char texto[48];
    strcpy(texto, data);
    char *dia = strstr(texto, ", ");
    if (!dia) return;
    dia += 2;
    char *mes = corta(dia, ' '), *ano = mes ? corta(mes, ' ') : NULL, *hora = ano ? corta(ano, ' ') : NULL, *minuto = hora ? corta(hora, ':') : NULL;
    if (!minuto) return;
    uvria_Calendario_3 c = {.minuto = atoi(minuto), .hora = atoi(hora), .dia = atoi(dia), .mes = mes_do_nome(mes), .ano = atoi(ano) - 1900};
    const int32_t instante = (int32_t)uvria_mktime(&c);
    uvria_CXGSServerTime_s_tServerTime = soma((int32_t)c.fuso, instante);
    uvria_CXGSServerTime_s_iServerTimeSeconds = ligado_ha();
    uvria_CXGSServerTime_s_bServerTimeSet = 1;
}
