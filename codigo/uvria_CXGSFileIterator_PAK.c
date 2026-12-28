/* Enumeração das pastas antes dos arquivos no pacote. */
#include "uvria_CXGSFileIterator_PAK.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN20CXGSFileIterator_PAK7IsValidEv @003a0a64 */
bool uvria_CXGSFileIterator_PAK_IsValid(uvria_CXGSFileIterator_PAK *este)
{
    return este->indice<(int32_t)((uint32_t)este->diretorio->arquivos+este->diretorio->pastas);
}

/* _ZN20CXGSFileIterator_PAK11IsDirectoryEv @003a0a84 */
bool uvria_CXGSFileIterator_PAK_IsDirectory(uvria_CXGSFileIterator_PAK *este)
{
    return este->indice<este->diretorio->pastas;
}

/* _ZN20CXGSFileIterator_PAK13GetAttributesEP18TXGSFileAttributes @003a0aa0
*/
int uvria_CXGSFileIterator_PAK_GetAttributes(uvria_CXGSFileIterator_PAK *este,uvria_AtributosArquivo *atributos)
{
    atributos->tamanho=0; atributos->instante=0;
    const uvria_EntradaPAK *entrada=&este->diretorio->entradas[este->indice-este->diretorio->pastas];
    atributos->tamanho=entrada->tamanho; atributos->instante=entrada->instante; return 0;
}

/* _ZN20CXGSFileIterator_PAK7GetNameEv @003a0ae4
*/
const char * uvria_CXGSFileIterator_PAK_GetName(uvria_CXGSFileIterator_PAK *este)
{
    const uvria_DiretorioPAK *d=este->diretorio;
    return este->indice<d->pastas ? d->diretorios[este->indice].nome : d->entradas[este->indice-d->pastas].nome;
}

/* _ZN20CXGSFileIterator_PAK4NextEv @003a0b24 */
int uvria_CXGSFileIterator_PAK_Next(uvria_CXGSFileIterator_PAK *este)
{
    este->indice=(int32_t)((uint32_t)este->indice+1); return 0;
}

/* _ZN20CXGSFileIterator_PAKD1Ev @003a0a5c */
uvria_CXGSFileIterator_PAK *uvria_CXGSFileIterator_PAK_destroi(uvria_CXGSFileIterator_PAK *este)
{
    return este;
}

/* _ZN20CXGSFileIterator_PAKD0Ev @003a0a60 */
void uvria_CXGSFileIterator_PAK_destroi_e_apaga(uvria_CXGSFileIterator_PAK *este)
{
    uvria_apaga(este);
}

