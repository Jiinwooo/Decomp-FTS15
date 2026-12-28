/* Variável de posição ou de direção: um texto com até três contas separadas por vírgula. */
#include "uvria_NISCarga.h"
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
extern uvria_CNISRelVariable *uvria_CNISRelVariable_cria(uvria_CNISRelVariable *este);
extern int uvria_CNISRelVariable_Init(uvria_CNISRelVariable *este, const char *texto);
extern uvria_CNISDirection *uvria_CNISDirection_cria(uvria_CNISDirection *este);
extern int uvria_CNISDirection_Init(uvria_CNISDirection *este, const char *texto);
UVRIA_JOGO(_ZTV14CNISExpression) extern const void *const uvria_vt_CNISExpression[];
extern uvria_CNISExpression *uvria_CNISExpression_cria_vazia(uvria_CNISExpression *este);
UVRIA_JOGO(_ZN14CNISExpression13GetReturnTypeEv) extern int uvria_CNISExpression_GetReturnType(const uvria_CNISExpression *este);
UVRIA_JOGO(_ZN13CNISExpVector30HasComponentVectorInExpressionEPKc) extern bool uvria_CNISExpVector_HasComponentVectorInExpression(const char *texto);
/* _ZN14CNISExpressionC2Ev @002eb450 */
uvria_CNISExpression *uvria_CNISExpression_cria_vazia(uvria_CNISExpression *este)
{
    este->vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpression + 2);
    este->tipo = 2;
    este->desconhecido_8 = 3;
    este->operador = 4;
    este->desconhecido_10 = -1;
    este->total = 0;
    este->partes[0] = este->partes[1] = NULL;
    return este;
}
/* _ZN14CNISExpression9IsAVectorEv @002ebff0
*/
bool uvria_CNISExpression_IsAVector(const uvria_CNISExpression *este)
{
    int tipo = uvria_CNISExpression_GetReturnType(este);
    return tipo == 1 || tipo == 2;
}
/* _ZN15CNISRelVariableC1Ev @002f3320 */
uvria_CNISRelVariable *uvria_CNISRelVariable_cria(uvria_CNISRelVariable *este)
{
    este->expressoes = NULL;
    este->total = 0;
    este->tipo = 2;
    return este;
}
/* _ZN13CNISDirectionC2Ev @002eacc8 */
uvria_CNISDirection *uvria_CNISDirection_cria(uvria_CNISDirection *este)
{
    este->variavel = NULL;
    return este;
}
/* _ZN13CNISDirection4InitEPKc @002eace8
*/
int uvria_CNISDirection_Init(uvria_CNISDirection *este, const char *texto)
{
    if (!texto) return 0;
    uvria_CNISRelVariable *nova = uvria_NISMem_Malloc(sizeof *nova);
    if (nova) nova = uvria_CNISRelVariable_cria(nova);
    este->variavel = nova;
    return uvria_CNISRelVariable_Init(nova, texto) != 2;
}
enum { UVRIA_LETRAS_DA_CONTA = 0x400, UVRIA_CONTAS = 3 };
/* Reparte nas vírgulas que estão fora dos colchetes. Falha com mais de três partes. */
static bool separa(uvria_CNISRelVariable *este, char partes[UVRIA_CONTAS][UVRIA_LETRAS_DA_CONTA], const char *texto)
{
    int n = (int)strlen(texto), inicio = 0, nivel = 0;
    for (int i = 0; i < n; i++) {
        char c = texto[i];
        if (c == ']') nivel--;
        else if (c == '[') nivel++;
        bool fim = i == n - 1;
        if (!fim && !(nivel == 0 && c == ',')) continue;
        int letras = i - inicio + (fim ? 1 : 0);
        if (este->total >= UVRIA_CONTAS) return false;
        if (letras >= UVRIA_LETRAS_DA_CONTA) letras = UVRIA_LETRAS_DA_CONTA - 1;    /* guarda: a original não confere */
        strncpy(partes[este->total], texto + inicio, (size_t)letras);
        partes[este->total][letras] = 0;
        inicio = i + 1;
        este->total++;
    }
    return true;
}
/* _ZN15CNISRelVariable4InitEPKc @002f3338 : devolve 0 posição, 1 componentes, 2 inválida
*/
int uvria_CNISRelVariable_Init(uvria_CNISRelVariable *este, const char *texto)
{
    char partes[UVRIA_CONTAS][UVRIA_LETRAS_DA_CONTA];
    int tipos[UVRIA_CONTAS];
    memset(partes, 0, sizeof partes);
    if (!texto) return 2;
    if (uvria_CNISExpVector_HasComponentVectorInExpression(texto)) {
        strncpy(partes[0], texto, sizeof partes - 1);
        este->total = 1;
    } else if (!separa(este, partes, texto)) return 2;
    uvria_CNISExpression *contas = uvria_NISMem_Malloc(este->total * (uint32_t)sizeof *contas);
    if (contas) for (int i = 0; i < este->total; i++) uvria_CNISExpression_cria_vazia(&contas[i]);
    este->expressoes = contas;
    for (int i = 0; i < este->total; i++) {
        if (!este->expressoes[i].vt->Add(&este->expressoes[i], partes[i])) {
            este->expressoes = NULL;
            return 2;
        }
        tipos[i] = uvria_CNISExpression_GetReturnType(&este->expressoes[i]);
    }
    este->tipo = 1;
    if (este->total == 1) {
        if (tipos[0] == 0) este->tipo = 0;
    } else for (int i = 0; i < este->total; i++) if (tipos[i] != 0) este->tipo = 2;
    return este->tipo;
}
