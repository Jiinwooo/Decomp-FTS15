/* Cópia da formação. */
#include "uvria_TFormationInfo.h"

/* _ZN14TFormationInfoaSERKS_ @002c2d00
*/
uvria_TFormationInfo *uvria_TFormationInfo_Atribuir(uvria_TFormationInfo *este, const uvria_TFormationInfo *origem)
{
    *este = *origem;
    return este;
}
