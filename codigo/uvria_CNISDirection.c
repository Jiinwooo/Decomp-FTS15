/* Direção vinculada a uma expressão do roteiro. */
#include "uvria_CNISScene.h"
/* _ZN13CNISDirectionD1Ev @002eacd4 */
uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este)
{
    if (este->variavel) este->variavel = NULL;
    return este;
}
