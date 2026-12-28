/* Ordenação de caracteres pela chave de 16 bits. */
#include "uvria_fts15_tipos.h"
typedef struct { uint16_t tipo,letra; } uvria_ItemLetra;
/* _Z18_LetterCompareFuncPKvS0_ @003953dc */
int uvria_LetterCompareFunc(const uvria_ItemLetra *a,const uvria_ItemLetra *b)
{
    if(a->letra<b->letra)return -1;return a->letra>b->letra;
}
