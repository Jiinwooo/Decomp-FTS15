/* Anúncios por tipo de usuário (novo ou pagante): em que telas cada formato aparece. */
#include "uvria_fts15_tipos.h"
#include "uvria_CXmlUtil.h"

enum { UVRIA_TIPOS_DE_USUARIO = 2, UVRIA_FORMATOS_DE_ANUNCIO = 3, UVRIA_ZONAS_DE_ANUNCIO = 6 };
typedef struct {
    bool zonas[UVRIA_TIPOS_DE_USUARIO][UVRIA_FORMATOS_DE_ANUNCIO][UVRIA_ZONAS_DE_ANUNCIO];
    int32_t comeca[UVRIA_TIPOS_DE_USUARIO][UVRIA_FORMATOS_DE_ANUNCIO];         /* "Introduce": a partir de quando */
} uvria_CUserTypeInfo;
UVRIA_LAYOUT_FIXO(uvria_CUserTypeInfo, comeca, 0x24);

UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN8CXmlUtil7GetBoolE17CXGSXmlReaderNode) extern bool uvria_CXmlUtil_GetBool(uvria_CXGSXmlReaderNode no);
UVRIA_JOGO(_ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNode) extern int uvria_CXmlUtil_GetInteger(uvria_CXGSXmlReaderNode no);

/* _ZN13CUserTypeInfo8LoadInfoEP17CXGSXmlReaderNode @00190b40 : sem o arquivo, tudo ligado
*/
bool uvria_CUserTypeInfo_LoadInfo(uvria_CUserTypeInfo *este, const uvria_CXGSXmlReaderNode *raiz)
{
    static const char *const usuarios[] = {"New", "Paid"}, *const formatos[] = {"VideoClips", "FullPageAds", "BannerAds"};
    static const char *const zonas[] = {"ZoneNIS", "ZoneHalfTime", "ZonePauseMenu", "ZonePostMatch", "ZonePostCreditSummary", "ZoneMainMenu"};
    memset(este->zonas, true, sizeof este->zonas);
    if (!raiz || !uvria_CXGSXmlReaderNode_IsValid(raiz)) return false;
    for (int32_t u = 0; u < UVRIA_TIPOS_DE_USUARIO; u++) {
        uvria_CXGSXmlReaderNode usuario = uvria_CXGSXmlReaderNode_GetFirstChild(raiz, usuarios[u]);
        if (!uvria_CXGSXmlReaderNode_IsValid(&usuario)) return false;
        for (int32_t f = 0; f < UVRIA_FORMATOS_DE_ANUNCIO; f++) {
            uvria_CXGSXmlReaderNode formato = uvria_CXGSXmlReaderNode_GetFirstChild(&usuario, formatos[f]);
            if (!uvria_CXGSXmlReaderNode_IsValid(&formato)) { este->comeca[u][f] = 0; return false; }
            for (int32_t z = 0; z < UVRIA_ZONAS_DE_ANUNCIO; z++) {
                uvria_CXGSXmlReaderNode zona = uvria_CXGSXmlReaderNode_GetFirstChild(&formato, zonas[z]);
                este->zonas[u][f][z] = uvria_CXGSXmlReaderNode_IsValid(&zona) && uvria_CXmlUtil_GetBool(zona);
            }
            este->comeca[u][f] = uvria_CXmlUtil_GetInteger(uvria_CXGSXmlReaderNode_GetFirstChild(&formato, "Introduce"));
        }
    }
    return true;
}
