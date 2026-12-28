/* Identificação e leitura dos vetores constantes nos roteiros NIS. */
#include "uvria_pontos.h"
#include "uvria_fts15_libc.h"
typedef struct {
    uint32_t id;
    const char *nome;
    uvria_TPoint3D ponto;
} uvria_ConstVetor_2;
UVRIA_TAMANHO32(uvria_ConstVetor_2,0x14);
UVRIA_JOGO(_ZN16CNISConstVectors16ms_cConstVectorsE) extern uvria_ConstVetor_2 uvria_CNISConstVectors_ms_cConstVectors[7];
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);

/* _ZN16CNISConstVectors15IsConstInStringEPKc @002f2440
*/
bool uvria_CNISConstVectors_IsConstInString(const char *texto)
{
    for(size_t i=0;i<sizeof uvria_CNISConstVectors_ms_cConstVectors/sizeof *uvria_CNISConstVectors_ms_cConstVectors;i++)
        if(strstr(texto,uvria_CNISConstVectors_ms_cConstVectors[i].nome))return true;
    return false;
}

/* _ZN16CNISConstVectors8GetConstEPKcR8TPoint3D @002f2290
 * A falha de canário da pilha só seria alcançada com corrupção de memória.
 * Prova complementar em cópia temporária com parâmetro de mesmo ABI apontando para array de 2050 chars: fronteiras 2047/2048/2049, 253 casos iguais, mutante que retorna 1 acima do limite reprovado. O parâmetro público permanece const char *.
*/
int uvria_CNISConstVectors_GetConst(const char *texto,uvria_TPoint3D *ponto)
{
    char buffer[2048];
    if(strlen(texto)>=sizeof buffer)return 0;
    strcpy(buffer,texto);
    uvria_CNISStringUtil_RemoveWhiteSpace(buffer);
    uint32_t id=uvria_XGSHash(buffer);
    for(size_t i=0;i<sizeof uvria_CNISConstVectors_ms_cConstVectors/sizeof *uvria_CNISConstVectors_ms_cConstVectors;i++)
        if(uvria_CNISConstVectors_ms_cConstVectors[i].id==id){*ponto=uvria_CNISConstVectors_ms_cConstVectors[i].ponto;return 1;}
    return 0;
}
