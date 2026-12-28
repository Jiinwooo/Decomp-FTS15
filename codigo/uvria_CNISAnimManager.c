/* Converte uma chave do roteiro e uma variante no identificador da animação. */
#include "uvria_CNISAnimManager.h"
UVRIA_JOGO(_ZN12CAnimManager9GetAnimIDEj) extern int uvria_CAnimManager_GetAnimID(unsigned chave);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
/* _ZNK15CNISAnimManager9GetAnimIDEji @002df0c4
*/
int uvria_CNISAnimManager_GetAnimID(const uvria_CNISAnimManager *este, unsigned chave, int indice)
{
    for (int i = 0; i < este->total; ++i) {
        uvria_NISGrupoAnim *g = este->grupos[i];
        if (g->chave != chave) continue;
        if (indice == -1) {
            indice = uvria_XSYS_Random(g->total);
            g = este->grupos[i];
        }
        return g->animacoes[indice];
    }
    return uvria_CAnimManager_GetAnimID(chave);
}
