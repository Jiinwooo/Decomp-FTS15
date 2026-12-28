/* Leitor de roteiro: libera o texto que pertence à cena antes do leitor base. */
#include "uvria_CNISXmlReader.h"
UVRIA_JOGO(_ZTV13CNISXmlReader) extern const void *const uvria_vt_CNISXmlReader[];
UVRIA_JOGO(_ZN13CXGSXmlReaderD1Ev) extern uvria_CXGSXmlReader_cena *uvria_CXGSXmlReader_destroi(uvria_CXGSXmlReader_cena *base);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *dados);
static uvria_CXGSXmlReader_cena *limpa_texto(uvria_CNISXmlReader *este)
{
    este->base.vt = (const uvria_CNISXmlReader_vt *)(uvria_vt_CNISXmlReader + 2);
    if (este->texto) uvria_apaga_vetor(este->texto);
    return uvria_CXGSXmlReader_destroi(&este->base);
}
/* _ZN13CNISXmlReaderD1Ev @002f1dcc */
uvria_CNISXmlReader *uvria_CNISXmlReader_destroi(uvria_CNISXmlReader *este)
{
    return (uvria_CNISXmlReader *)limpa_texto(este);
}
/* _ZN13CNISXmlReaderD0Ev @002f1e10 */
void uvria_CNISXmlReader_destroi_e_apaga(uvria_CNISXmlReader *este)
{
    limpa_texto(este);
    uvria_apaga(este);
}
