/* Pedaços do texto do roteiro: nome do jogador, do time e a próxima parte depois da vírgula. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(_ZN14CNISStringUtil18ms_sNISPlayerTypesE) extern const char *const uvria_CNISStringUtil_ms_sNISPlayerTypes[6];
UVRIA_JOGO(_ZN14CNISStringUtil16ms_sNISTeamTypesE) extern const char *const uvria_CNISStringUtil_ms_sNISTeamTypes[5];
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
static int procura(const char *texto, const char *const *nomes, int total)
{
    for (int i = 0; i < total; i++) if (!strncmp(texto, nomes[i], strlen(nomes[i]))) return i;
    return -1;
}
/* _ZN14CNISStringUtil13GetPlayerTypeEPKc @002f1204
*/
int uvria_CNISStringUtil_GetPlayerType(const char *texto)
{
    int i = procura(texto, uvria_CNISStringUtil_ms_sNISPlayerTypes, 6);
    if (i >= 0) return i;
    uvria_NISError_Print(4, "Invalid player type");
    return 0;
}
/* _ZN14CNISStringUtil11GetTeamTypeEPKc @002f13a4
*/
int uvria_CNISStringUtil_GetTeamType(const char *texto)
{
    int i = procura(texto, uvria_CNISStringUtil_ms_sNISTeamTypes, 5);
    if (i >= 0) return i;
    uvria_NISError_Print(4, "Invalid team");
    return 2;
}
/* _ZN14CNISStringUtil22GetStringSectionLengthEPKc @002f178c
*/
uint32_t uvria_CNISStringUtil_GetStringSectionLength(const char *texto)
{
    const char *virgula = strchr(texto, ',');
    return virgula ? (uint32_t)(virgula - texto) : (uint32_t)strlen(texto);
}
/* _ZN14CNISStringUtil16GetStringSectionEPKcRi @002f17b4
*/
const char *uvria_CNISStringUtil_GetStringSection(const char *texto, int *lidas)
{
    int n = (int)strlen(texto), i = 0;
    uint32_t colchetes = 0, parenteses = 0;
    *lidas = 0;
    while (i < n) {
        char c = texto[i];
        if (c == '(') parenteses++;
        else if (c == ')') parenteses--;
        else if (c == '[') colchetes++;
        else if (c == ']') colchetes--;
        /* defeito da original: só olha se a conta é ímpar, então dois parênteses abertos contam como nenhum */
        else if (!((colchetes | parenteses) & 1) && c == ',') break;
        *lidas = ++i;
    }
    if (i >= n) return NULL;
    if (colchetes || parenteses) {
        uvria_NISError_Print(2, "Bracket miss match");
        return NULL;
    }
    return texto + i + 1;
}
