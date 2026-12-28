/* A heurística do jogo considera diretório qualquer nome sem ponto. */
#include "uvria_CXGSFileIterator_AndroidZip.h"
UVRIA_JOGO(_ZTV27CXGSFileIterator_AndroidZip) extern const void *const uvria_vt_CXGSFileIterator_AndroidZip[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void liberar(uvria_IteradorZip *este){
    este->base.vt=(const uvria_IteradorZipVT *)(uvria_vt_CXGSFileIterator_AndroidZip+2);
    if(este->caminho) uvria_apaga_vetor(este->caminho);
}

/* _ZN27CXGSFileIterator_AndroidZip7IsValidEv @003c29c8 */
bool uvria_CXGSFileIterator_AndroidZip_IsValid(uvria_IteradorZip *este)
{
    return este->nome!=NULL;
}

/* _ZN27CXGSFileIterator_AndroidZip11IsDirectoryEv @003c29d8
*/
bool uvria_CXGSFileIterator_AndroidZip_IsDirectory(uvria_IteradorZip *este)
{
    return strchr(este->nome,'.')==NULL;
}

/* _ZN27CXGSFileIterator_AndroidZip13GetAttributesEP18TXGSFileAttributes @003c29fc */
bool uvria_CXGSFileIterator_AndroidZip_GetAttributes(uvria_IteradorZip *este,uvria_AtributosArquivo *saida)
{
    (void)este; (void)saida; return false;
}

/* _ZN27CXGSFileIterator_AndroidZip7GetNameEv @003c2a04 */
const char * uvria_CXGSFileIterator_AndroidZip_GetName(uvria_IteradorZip *este)
{
    return este->nome;
}
/* _ZN27CXGSFileIterator_AndroidZipD2Ev @003c293c */
uvria_IteradorZip *uvria_CXGSFileIterator_AndroidZip_destroi(uvria_IteradorZip *este) { liberar(este); este->caminho=NULL; return este; }
/* _ZN27CXGSFileIterator_AndroidZipD0Ev @003c2984 */
void uvria_CXGSFileIterator_AndroidZip_destroi_e_apaga(uvria_IteradorZip *este) { liberar(este); uvria_apaga(este); }

