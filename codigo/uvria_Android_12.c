/* Classes Java do jogo, procuradas pelo nome dentro do pacote. */
#include "uvria_fts15_tipos.h"
extern size_t strlen(const char *);
extern size_t strlcpy(char *, const char *, size_t);
extern int snprintf(char *, size_t, const char *, ...);
typedef struct uvria_Ambiente_12 uvria_Ambiente_12;
typedef struct uvria_MaquinaJava_12 uvria_MaquinaJava_12;
typedef struct { int32_t versao; const char *nome; void *grupo; } uvria_ThreadJava_12;
typedef struct { void (*reserva[4])(void); int32_t (*anexa)(uvria_MaquinaJava_12 *este, uvria_Ambiente_12 **ambiente, const uvria_ThreadJava_12 *dados); } uvria_VtMaquina_12;
typedef struct { void (*reserva[6])(void); void *(*acha_classe)(uvria_Ambiente_12 *este, const char *nome); } uvria_VtAmbiente_12;
struct uvria_Ambiente_12 { const uvria_VtAmbiente_12 *vt; };
struct uvria_MaquinaJava_12 { const uvria_VtMaquina_12 *vt; };
typedef struct { uvria_MaquinaJava_12 *maquina; void *atividade; char pacote[128]; } uvria_ProcessoJava_12;
UVRIA_JOGO(dado_009324e0) extern uvria_ProcessoJava_12 uvria_processo_jni;

/* _Z30AndroidApp_RegisterPackageNamePKc @003c07f0 : guarda: nome maior que o espaço do pacote
*/
void uvria_AndroidApp_RegisterPackageName(const char *nome)
{
    char *pacote = uvria_processo_jni.pacote;
    strlcpy(pacote, nome, sizeof uvria_processo_jni.pacote);
    const size_t n = strlen(pacote);
    if (n > 0 && pacote[n - 1] == '/') return;
    if (n + 1 >= sizeof uvria_processo_jni.pacote) return;
    pacote[n] = '/';
    pacote[n + 1] = 0;
}

/* _Z24AndroidApp_FindJavaClassPKc @003c0874 : guarda: thread sem ligação com o Java devolve nulo.
 * Trecho morto 0x3c08dc..0x3c08e0: sem a ligação, a original usa o ambiente nulo logo depois e cai.
*/
void *uvria_AndroidApp_FindJavaClass(const char *nome)
{
    const uvria_ThreadJava_12 dados = {0x10006, "NativeThread", 0};
    uvria_Ambiente_12 *ambiente = 0;
    if (uvria_processo_jni.maquina->vt->anexa(uvria_processo_jni.maquina, &ambiente, &dados)) ambiente = 0;
    char classe[256];
    snprintf(classe, sizeof classe, "%s%s", uvria_processo_jni.pacote, nome);
    return ambiente ? ambiente->vt->acha_classe(ambiente, classe) : 0;
}
