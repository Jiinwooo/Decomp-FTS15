/* A lista de escudos que o servidor oferece: time e versão. */
#include "uvria_CConfig.h"
#include "uvria_CXmlUtil.h"

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNodePKci) extern int32_t uvria_CXmlUtil_GetInteger_filho(uvria_CXGSXmlReaderNode no, const char *nome, int32_t padrao);

/* _ZN15CCustomLogoInfoD1Ev @00192854 */
uvria_CCustomLogoInfo *uvria_CCustomLogoInfo_destroi(uvria_CCustomLogoInfo *este)
{
    if (este->lista) { uvria_apaga_vetor(este->lista); este->lista = NULL; }
    este->quantos = 0;
    return este;
}

/* _ZN15CCustomLogoInfo12GetLogoCountEv @00192884 */
int32_t uvria_CCustomLogoInfo_GetLogoCount(uvria_CCustomLogoInfo *este)
{
    return este->quantos;
}

/* _ZN15CCustomLogoInfo11GetLogoInfoEi @0019288c
*/
uvria_TLogoInfo *uvria_CCustomLogoInfo_GetLogoInfo(uvria_CCustomLogoInfo *este, int32_t time)
{
    for (int32_t i = 0; i < este->quantos; i++) if (este->lista[i].time == time) return &este->lista[i];
    return NULL;
}

/* _ZN15CCustomLogoInfo18GetLogoInfoByIndexEi @001928d4
*/
uvria_TLogoInfo *uvria_CCustomLogoInfo_GetLogoInfoByIndex(uvria_CCustomLogoInfo *este, int32_t indice)
{
    return &este->lista[indice];
}

/* _ZN15CCustomLogoInfo8LoadInfoEP17CXGSXmlReaderNode @00190fd4 : defeito da original: sem escudos na lista nova, fica guardado o endereço já apagado
*/
void uvria_CCustomLogoInfo_LoadInfo(uvria_CCustomLogoInfo *este, uvria_CXGSXmlReaderNode *no)
{
    if (!no || !uvria_CXGSXmlReaderNode_IsValid(no)) return;
    uvria_CXGSXmlReaderNode escudo = uvria_CXGSXmlReaderNode_GetFirstChild(no, "LogoInfo");
    este->quantos = 0;
    if (este->lista) uvria_apaga_vetor(este->lista);
    while (uvria_CXGSXmlReaderNode_IsValid(&escudo)) {
        escudo = uvria_CXGSXmlReaderNode_GetNextSibling(&escudo, "LogoInfo");
        este->quantos++;
    }
    if (!este->quantos) return;
    este->lista = uvria_novo_vetor((uint32_t)este->quantos * sizeof *este->lista, 0, 0);
    escudo = uvria_CXGSXmlReaderNode_GetFirstChild(no, "LogoInfo");
    for (int32_t i = 0; uvria_CXGSXmlReaderNode_IsValid(&escudo); i++) {
        este->lista[i].time = uvria_CXmlUtil_GetInteger_filho(escudo, "TeamID", 0);
        este->lista[i].versao = uvria_CXmlUtil_GetInteger_filho(escudo, "Version", 0);
        escudo = uvria_CXGSXmlReaderNode_GetNextSibling(&escudo, "LogoInfo");
    }
}
