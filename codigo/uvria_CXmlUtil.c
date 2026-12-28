/* Atalhos para ler e escrever XML. */
#include "uvria_CXmlUtil.h"

UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetNameEv) extern const char *uvria_CXGSXmlReaderNode_GetName(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZN17CXGSXmlWriterNode8AddChildEPKc) extern uvria_CXGSXmlWriterNode uvria_CXGSXmlWriterNode_AddChild(uvria_CXGSXmlWriterNode *este, const char *nome);
UVRIA_JOGO(_ZN17CXGSXmlWriterNode8SetValueEPKc) extern void uvria_CXGSXmlWriterNode_SetValue(uvria_CXGSXmlWriterNode *este, const char *valor);
UVRIA_JOGO(_ZN13CXGSXmlWriter5PrintEPKcbj) extern bool uvria_CXGSXmlWriter_Print(uvria_CXGSXmlWriter *este, const char *arquivo, bool compacto, uint32_t recuo);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *destino, const char *origem, uint32_t cabe);
UVRIA_JOGO(sTemp) extern uvria_letra uvria_sTemp[256];

/* _ZN8CXmlUtil12GetChildNodeE17CXGSXmlReaderNodePKc @00158f24
*/
uvria_CXGSXmlReaderNode uvria_CXmlUtil_GetChildNode(uvria_CXGSXmlReaderNode pai, const char *nome)
{
    uvria_CXGSXmlReaderNode filho, nenhum = {NULL};
    if (!uvria_CXGSXmlReaderNode_IsValid(&pai)) return nenhum;
    filho = uvria_CXGSXmlReaderNode_GetFirstChild(&pai, NULL);
    while (uvria_CXGSXmlReaderNode_IsValid(&filho)) {
        if (!strcmp(uvria_CXGSXmlReaderNode_GetName(&filho), nome)) return filho;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, NULL);
    }
    return nenhum;
}

/* _ZN8CXmlUtil7GetTextE17CXGSXmlReaderNodePKc @00158fc0 */
const char *uvria_CXmlUtil_GetText_filho(uvria_CXGSXmlReaderNode pai, const char *nome)
{
    uvria_CXGSXmlReaderNode filho;
    if (!uvria_CXGSXmlReaderNode_IsValid(&pai) || !uvria_CXGSXmlReaderNode_CountElement(&pai, nome)) return NULL;
    filho = uvria_CXmlUtil_GetChildNode(pai, nome);
    return uvria_CXGSXmlReaderNode_IsValid(&filho) ? uvria_CXGSXmlReaderNode_GetText(&filho, NULL) : NULL;
}

/* _ZN8CXmlUtil7GetTextE17CXGSXmlReaderNode @00159034 */
const char *uvria_CXmlUtil_GetText(uvria_CXGSXmlReaderNode no)
{
    return uvria_CXGSXmlReaderNode_GetText(&no, NULL);
}

/* _ZN8CXmlUtil14GetUnicodeTextE17CXGSXmlReaderNode @00159054 : o texto vale até a próxima chamada */
uvria_letra *uvria_CXmlUtil_GetUnicodeText(uvria_CXGSXmlReaderNode no)
{
    uvria_UTF8ToUnicode(uvria_sTemp, uvria_CXGSXmlReaderNode_GetText(&no, NULL), 256);
    return uvria_sTemp;
}

/* _ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNodePKci @00159168 */
int uvria_CXmlUtil_GetInteger_filho(uvria_CXGSXmlReaderNode pai, const char *nome, int32_t se_faltar)
{
    const char *texto;
    uvria_CXGSXmlReaderNode_IsValid(&pai);
    if (!uvria_CXGSXmlReaderNode_CountElement(&pai, nome)) return se_faltar;
    texto = uvria_CXmlUtil_GetText_filho(pai, nome);
    return texto ? atoi(texto) : se_faltar;
}

/* _ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNode @001591c4
*/
int uvria_CXmlUtil_GetInteger(uvria_CXGSXmlReaderNode no)
{
    return atoi(uvria_CXGSXmlReaderNode_GetText(&no, NULL));
}

/* _ZN8CXmlUtil7GetBoolE17CXGSXmlReaderNode @001591e8
*/
bool uvria_CXmlUtil_GetBool(uvria_CXGSXmlReaderNode no)
{
    return atoi(uvria_CXGSXmlReaderNode_GetText(&no, NULL)) != 0;
}

/* _ZN8CXmlUtil12AddChildNodeE17CXGSXmlWriterNodePKc @00159408 */
uvria_CXGSXmlWriterNode uvria_CXmlUtil_AddChildNode(uvria_CXGSXmlWriterNode pai, const char *nome)
{
    return uvria_CXGSXmlWriterNode_AddChild(&pai, nome);
}

/* _ZN8CXmlUtil10AddIntegerE17CXGSXmlWriterNodei @001594bc */
void uvria_CXmlUtil_AddInteger(uvria_CXGSXmlWriterNode no, int32_t valor)
{
    char texto[32];
    sprintf(texto, "%i", valor);
    uvria_CXGSXmlWriterNode_SetValue(&no, texto);
}

/* _ZN8CXmlUtil16WriteXmlDocumentER13CXGSXmlWriterPKcbj @001598b8 */
bool uvria_CXmlUtil_WriteXmlDocument(uvria_CXGSXmlWriter *documento, const char *arquivo, bool compacto, uint32_t recuo)
{
    return uvria_CXGSXmlWriter_Print(documento, arquivo, compacto, recuo);
}

/* o texto de <nome>, ou de <nome><dentro> */
static const char *texto_de(uvria_CXGSXmlReaderNode no, const char *nome, const char *dentro)
{
    if (!dentro) return uvria_CXGSXmlReaderNode_GetText(&no, nome);
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(&no, nome);
    return uvria_CXGSXmlReaderNode_GetText(&filho, dentro);
}

/* _Z9XMLGetInt17CXGSXmlReaderNodePKcS1_i @00159fc8
*/
int32_t uvria_XMLGetInt(uvria_CXGSXmlReaderNode no, const char *nome, const char *dentro, int32_t senao)
{
    const char *texto = texto_de(no, nome, dentro);
    return texto ? atoi(texto) : senao;
}

/* _Z12XMLGetString17CXGSXmlReaderNodePKcS1_S1_ @0015a078 */
const char *uvria_XMLGetString(uvria_CXGSXmlReaderNode no, const char *nome, const char *dentro, const char *senao)
{
    const char *texto = texto_de(no, nome, dentro);
    return texto ? texto : senao;
}
