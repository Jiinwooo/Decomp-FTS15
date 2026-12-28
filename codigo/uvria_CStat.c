/* Armazenamento das estatísticas. */
#include "uvria_CStat.h"
/* _ZN5CStatC1Ev @0020e0ac */
uvria_CStat *uvria_CStat_cria(uvria_CStat *este)
{
    este->tipo = 0;
    memset(este->armazenamento, 0, sizeof(este->armazenamento));
    return este;
}
