#include "uvria_CGFXSHADOWStaticShadow.h"

/* _ZN22CGFXSHADOWStaticShadowC2EP9CXGSModel @00178750 */
uvria_SombraEstatica *uvria_CGFXSHADOWStaticShadow_cria(uvria_SombraEstatica *este,uvria_CXGSModel *modelo)
{ este->modelo=modelo; return este; }
/* _ZN22CGFXSHADOWStaticShadowD1Ev @00178758 */
uvria_SombraEstatica *uvria_CGFXSHADOWStaticShadow_destroi(uvria_SombraEstatica *este)
{ return este; }
