/* Grupo de teste do jogador (DOCS:Bucket.dat). */
#include "uvria_CXGSFile.h"

typedef struct { int32_t grupo; } uvria_TBucketInfo;
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);

/* _ZN11TBucketInfo10SetDefaultEv @001c94f4 */
void uvria_TBucketInfo_SetDefault(uvria_TBucketInfo *este)
{
    este->grupo = 0;
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("DOCS:Bucket.dat", "wb", 0);
    if (!arquivo) return;
    if (arquivo->vt->aberto(arquivo)) {
        uvria_SYSCORE_SetGameDirectory(2);
        arquivo->vt->Write(arquivo, este, sizeof *este);
    }
    arquivo->vt->destroi_e_apaga(arquivo);
}

/* _ZN11TBucketInfo4LoadEv @001c9440 */
bool uvria_TBucketInfo_Load(uvria_TBucketInfo *este)
{
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("DOCS:Bucket.dat", "rb", 0);
    if (!arquivo) return false;
    bool abriu = arquivo->vt->aberto(arquivo);
    if (abriu) {
        uvria_SYSCORE_SetGameDirectory(2);
        arquivo->vt->Read(arquivo, este, sizeof *este);
    }
    arquivo->vt->destroi_e_apaga(arquivo);
    return abriu;
}
