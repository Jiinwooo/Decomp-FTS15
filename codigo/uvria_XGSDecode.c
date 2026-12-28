/* Implementação C existente do formato de arquivo, com a chave recebida do chamador. */
#include "uvria_fts15_tipos.h"
/* _Z9XGSDecodePvij @003ad39c
 * O par de instruções não alcançado segue dois testes idênticos de tamanho com sentidos opostos, sem mudança de registro entre eles.
*/
void uvria_XGSDecode(uint8_t *dados, int32_t tamanho, uint32_t chave)
{
    uint32_t quantidade = (uint32_t)(tamanho / 4);
    uint8_t *cursor = dados;
    while (quantidade--) {
        uint32_t palavra;
        __builtin_memcpy(&palavra, cursor, sizeof(palavra));
        palavra ^= chave;
        __builtin_memcpy(cursor, &palavra, sizeof(palavra));
        cursor += sizeof(palavra);
    }
}

