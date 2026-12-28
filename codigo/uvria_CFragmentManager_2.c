/* Cadastro dos fragmentos e cálculo da chave da combinação de shader. */
#include "uvria_CFragmentManager.h"
UVRIA_JOGO(_Z7XGSHashPKvi) extern uint32_t uvria_XGSHash_dados(const void *,int);
/* _ZN16CFragmentManager11AddFragmentEPK15TShaderFragment @0038fb90
*/
void uvria_CFragmentManager_AddFragment(uvria_GestorFragmentos *este,const uvria_FragmentoShader *fragmento)
{
    este->alterado=true;
    int i;
    for(i=0;i<este->total;i++)if(!strcasecmp(fragmento->nome,este->fragmentos[i].nome))break;
    if(i==este->total)++este->total;
    uvria_FragmentoShader *f=&este->fragmentos[i];
    *f=*fragmento;
    f->chave=uvria_XGSHash_dados(f->fonte[3],(int)strlen(f->fonte[3]));
    f->chave+=uvria_XGSHash_dados(f->fonte[1],(int)strlen(f->fonte[1]));
    f->chave+=uvria_XGSHash_dados(f->fonte[2],(int)strlen(f->fonte[2]));
    f->chave+=uvria_XGSHash_dados(f->fonte[0],(int)strlen(f->fonte[0]));
    f->chave+=uvria_XGSHash_dados(f->entradas,32);
    f->chave+=uvria_XGSHash_dados(f->saidas,32);
}
