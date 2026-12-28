#include "uvria_CXGSHttpDownload.h"

/* _ZN7CXGSJobC2EPFvPS_PvES1_P14CXGSAsyncEventIS0_E @003b1bf4 */
uvria_JobHTTP *uvria_CXGSJob_cria(uvria_JobHTTP *este,void (*acao)(uvria_JobHTTP *,void *),void *dados,void *evento)
{
    este->fila=NULL; este->acao=acao; este->dados=dados; este->evento=evento; este->estado=0;
    return este;
}
/* _ZN7CXGSJobD2Ev @003b1c14 */
uvria_JobHTTP *uvria_CXGSJob_destroi(uvria_JobHTTP *este)
{ return este; }
