/* Histórico de transferências da carreira. O conteúdo vai para o save. */
#include "uvria_CTransferHistory.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

/* _ZN16CTransferHistoryC2Ev @00357224 */
uvria_CTransferHistory *uvria_CTransferHistory_cria(uvria_CTransferHistory *este)
{
    este->total = 0;
    este->transferencias = NULL;
    return este;
}

/* _ZN16CTransferHistoryD1Ev @00357270 */
uvria_CTransferHistory *uvria_CTransferHistory_destroi(uvria_CTransferHistory *este)
{
    este->total = 0;
    if (este->transferencias) {
        uvria_apaga_vetor(este->transferencias);
        este->transferencias = NULL;
    }
    return este;
}

/* _ZN16CTransferHistoryC2EPS_ @0035729c
*/
uvria_CTransferHistory *uvria_CTransferHistory_copia(uvria_CTransferHistory *este, const uvria_CTransferHistory *outro)
{
    este->total = outro->total;
    if (!este->total) {
        este->transferencias = NULL;
        return este;
    }
    este->transferencias = uvria_novo_vetor(este->total * sizeof *este->transferencias, 0, 0);
    memcpy(este->transferencias, outro->transferencias, este->total * sizeof *este->transferencias);
    return este;
}

/* _ZN16CTransferHistory4LoadEP8CXGSFile @0035753c
*/
void uvria_CTransferHistory_Load(uvria_CTransferHistory *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, &este->total, 4);
    if (!este->total) return;
    este->transferencias = uvria_novo_vetor(este->total * sizeof *este->transferencias, 0, 0);
    arquivo->vt->Read(arquivo, este->transferencias, este->total * (int32_t)sizeof *este->transferencias);
}

/* _ZN16CTransferHistory4SaveEP8CXGSFile @003575c0
*/
bool uvria_CTransferHistory_Save(uvria_CTransferHistory *este, uvria_CXGSFile *arquivo)
{
    bool certo = arquivo->vt->Write(arquivo, &este->total, 4) == 4;
    if (este->total) {
        int32_t bytes = este->total * (int32_t)sizeof *este->transferencias;
        certo &= arquivo->vt->Write(arquivo, este->transferencias, bytes) == bytes;
    }
    return certo;
}

/* _ZN16CTransferHistory11NewTransferEP25TSeasonPlayerTransferInfo @00357654
*/
void uvria_CTransferHistory_NewTransfer(uvria_CTransferHistory *este, const uvria_TSeasonPlayerTransferInfo *nova)
{
    int32_t total = este->total + 1;
    uvria_TSeasonPlayerTransferInfo *lista = uvria_novo_vetor(total * sizeof *lista, 0, 0);
    memcpy(lista, este->transferencias, este->total * sizeof *lista);
    lista[este->total] = *nova;
    este->total = total;
    if (este->transferencias) uvria_apaga_vetor(este->transferencias);
    este->transferencias = lista;
}

/* _ZN16CTransferHistory16GetTransferCountEv @003577a8 */
int uvria_CTransferHistory_GetTransferCount(const uvria_CTransferHistory *este)
{
    return este->total;
}

/* _ZN16CTransferHistory15GetTransferInfoEv @003577b0 */
uvria_TSeasonPlayerTransferInfo *uvria_CTransferHistory_GetTransferInfo(const uvria_CTransferHistory *este)
{
    return este->transferencias;
}
