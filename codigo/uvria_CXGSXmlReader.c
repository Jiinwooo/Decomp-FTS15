#include "uvria_CXGSXml_limpa.h"
typedef struct {const void *vt; void *fonte; uvria_DocumentoXml_writer *documento; void *buffer; bool falha;} uvria_LeitorXML;
UVRIA_LAYOUT32(uvria_LeitorXML,falha,16);
UVRIA_JOGO(_ZTV13CXGSXmlReader) extern const void *const uvria_vt_CXGSXmlReader[];
uvria_LeitorXML *uvria_CXGSXmlReader_destroi(uvria_LeitorXML *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN13CXGSXmlReader16UncompressFailedEv @004491dc */
bool uvria_CXGSXmlReader_UncompressFailed(uvria_LeitorXML *este)
{
    return este->falha;
}

/* _ZN13CXGSXmlReaderD0Ev @00449abc */
void uvria_CXGSXmlReader_destroi_e_apaga(uvria_LeitorXML *este) { uvria_apaga(uvria_CXGSXmlReader_destroi(este)); }

/* _ZN13CXGSXmlReaderD1Ev @00449960
 * O trecho morto é o destrutor do pool repetindo a limpeza que acabou de deixar só a reserva.
*/
uvria_LeitorXML *uvria_CXGSXmlReader_destroi(uvria_LeitorXML *este)
{
    este->vt=uvria_vt_CXGSXmlReader+2;
    uvria_xml_apaga_documento(&este->documento);
    if(este->buffer)uvria_apaga_vetor(este->buffer);
    este->buffer=NULL;
    return este;
}
