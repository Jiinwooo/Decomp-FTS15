/* Lista os roteiros de cada pasta de cenas. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct uvria_BuscaDeArquivo uvria_BuscaDeArquivo;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_BuscaDeArquivo *);
    int (*valida)(uvria_BuscaDeArquivo *);
    int (*pasta)(uvria_BuscaDeArquivo *);
    void *desconhecido_10;
    const char *(*nome)(uvria_BuscaDeArquivo *);
    int (*proximo)(uvria_BuscaDeArquivo *);     /* 0 enquanto houver */
} uvria_BuscaDeArquivo_vt;
struct uvria_BuscaDeArquivo { const uvria_BuscaDeArquivo_vt *vt; };
typedef struct { char *texto; } uvria_Ponteiro_nis;
typedef struct { char letra; } uvria_letra8_nis;
typedef struct uvria_PastasNIS uvria_PastasNIS;
typedef struct {
    void *desconhecido_0[7];
    int (*FindFirst)(uvria_PastasNIS *, const char *pasta, uvria_BuscaDeArquivo **sai);
} uvria_PastasNIS_vt;
struct uvria_PastasNIS { const uvria_PastasNIS_vt *vt; };
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_PastasNIS *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
/* _ZN7CNISAct13LoadFileNamesEPKciPS1_PPPcPh @002de790 : guarda: arquivo a mais na segunda passada
*/
void uvria_CNISAct_LoadFileNames(const char *raiz, int total, const char *const *pastas, char ***listas, uint8_t *quantos)
{
    char pasta[0x400];
    uvria_PastasNIS *fs = uvria_CXGSFileSystem_FindFileSystem("NIS");
    for (int i = 0; i < total; i++) {
        snprintf(pasta, sizeof pasta, "%s%s/", raiz, pastas[i]);
        uvria_BuscaDeArquivo *busca = NULL;
        fs->vt->FindFirst(fs, pasta, &busca);
        if (!busca) continue;
        do {
            if (busca->vt->valida(busca) != 1) break;
            if (!busca->vt->pasta(busca)) quantos[i]++;
        } while (!busca->vt->proximo(busca));
        int cabem = quantos[i];
        listas[i] = uvria_novo_vetor((uint32_t)(cabem * sizeof *listas[i]), 0, 0);
        memset(listas[i], 0, (size_t)cabem);    /* defeito da original: limpa um byte por arquivo */
        quantos[i] = 0;
        if (busca) busca->vt->destroi_e_apaga(busca);
        fs->vt->FindFirst(fs, pasta, &busca);
        do {
            if (busca->vt->valida(busca) != 1) break;
            if (!busca->vt->pasta(busca) && quantos[i] < cabem) {
                const char *nome = busca->vt->nome(busca);
                uint32_t letras = (uint32_t)(strlen(pasta) + strlen(nome) + 1);
                listas[i][quantos[i]] = uvria_novo_vetor(letras, 0, 0);
                snprintf(listas[i][quantos[i]], letras, "%s%s", pasta, nome);
                quantos[i]++;
            }
        } while (!busca->vt->proximo(busca));
        if (busca) busca->vt->destroi_e_apaga(busca);
    }
}
