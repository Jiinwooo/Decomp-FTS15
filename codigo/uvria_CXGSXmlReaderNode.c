#include "uvria_fts15_tipos.h"
typedef struct {const char *nome;} uvria_NoLeitura;
typedef struct {uvria_NoLeitura *no;} uvria_RefLeitura;
UVRIA_JOGO(_ZZN8rapidxml8xml_baseIcE7nullstrEvE4zero) extern const char uvria_xml_texto_vazio;

/* _ZN17CXGSXmlReaderNodeC2Ev @00448a08 : não zera nada, igual à original */
uvria_RefLeitura *uvria_CXGSXmlReaderNode_cria(uvria_RefLeitura *este)
{
    return este;
}

/* _ZNK17CXGSXmlReaderNode7IsValidEv @00448a14 */
bool uvria_CXGSXmlReaderNode_IsValid(const uvria_RefLeitura *este)
{
    return este->no!=NULL;
}

/* _ZNK17CXGSXmlReaderNode7GetNameEv @00448de0
*/
const char * uvria_CXGSXmlReaderNode_GetName(const uvria_RefLeitura *este)
{
    return este->no->nome ? este->no->nome : &uvria_xml_texto_vazio;
}


