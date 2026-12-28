#include "uvria_CXGSShaderBuilder.h"

/* _ZN17CXGSShaderBuilder7DoErrorEPKcz @0038fda4
*/
void uvria_CXGSShaderBuilder_DoError(uvria_ConstrutorShader *este,const char *formato,...)
{
    este->erro=true;
    if(este->relatar){va_list args;va_start(args,formato);este->relatar(este->contexto,formato,args);va_end(args);}
}

/* _ZN17CXGSShaderBuilderC2EPPK15TShaderFragmentib @0038fd7c */
uvria_ConstrutorShader *uvria_CXGSShaderBuilder_cria(uvria_ConstrutorShader *este,const void **fragmentos,int quantidade,bool opcao)
{ este->fragmentos=fragmentos; este->total=quantidade; este->opcao=opcao; este->proximo=1; este->relatar=NULL; return este; }
