/* Nomes de constantes das cenas. */
#include "uvria_fts15_tipos.h"
typedef struct {uint32_t id;int valor;} uvria_ConstanteCena_3;
UVRIA_JOGO(_ZN10CNISConsts10ms_cConstsE) extern uvria_ConstanteCena_3 uvria_CNISConsts_ms_cConsts[24];
UVRIA_JOGO(strlen) extern size_t uvria_strlen(const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);

bool uvria_CNISConsts_GetConst(const char *texto,int *valor){
    if(uvria_strlen(texto)>=2048)return false;
    char local[2048];strcpy(local,texto);uvria_CNISStringUtil_RemoveWhiteSpace(local);
    uint32_t h=uvria_XGSHash(local);
    for(int i=0;i<24;i++)if(uvria_CNISConsts_ms_cConsts[i].id==h){*valor=uvria_CNISConsts_ms_cConsts[i].valor;return true;}
    return false;
}
