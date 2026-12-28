/* A fila de escudos personalizados: baixa um por vez e faz a miniatura de cada. */
#include "uvria_CDownloadFileInfo.h"
#include "uvria_CXGSFileSystem.h"
#include "uvria_CXGSTextureManager.h"

typedef struct {
    int32_t formato, desconhecido_04; uint32_t *erro; uint8_t desconhecido_0c[6];
    bool guarda_pixels; uint8_t desconhecido_13[13];
} uvria_OpcoesTextura_escudo;
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTextura_escudo padrao; } uvria_OpcoesGlobais_escudo;
UVRIA_TAMANHO32(uvria_OpcoesTextura_escudo, 0x20);
UVRIA_LAYOUT32(uvria_OpcoesTextura_escudo, guarda_pixels, 0x12);
enum { UVRIA_MINIATURA = 0x40 };

UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_escudo uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZTV20CCustomDownloadFiles) extern const void *const uvria_vt_CCustomDownloadFiles[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN16CXGSHttpDownload11GetDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7GetDataEv) extern void *uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN11CCustomData21GetCustomLogoFileNameEPciibb) extern void uvria_CCustomData_GetCustomLogoFileName(char *sai, int32_t time, int32_t versao, bool pequeno, bool com_pasta);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *nome);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas *este, const char *nome, const uvria_OpcoesTextura_escudo *opcoes);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_CXGSTexture *uvria_CXGSTexture_cria_dimensoes(uvria_CXGSTexture *este, int32_t largura, int32_t altura, int32_t tipo, int32_t formato, int32_t heap, bool a);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZN11CXGSTexture19ApplyTexLoadOptionsERK18CXGSTexLoadOptions) extern void uvria_CXGSTexture_ApplyTexLoadOptions(uvria_CXGSTexture *este, const uvria_OpcoesTextura_escudo *opcoes);
UVRIA_JOGO(_ZN11CXGSTexture8SaveNameEPKc22EXGSTextureSaveQuality) extern bool uvria_CXGSTexture_SaveName(uvria_CXGSTexture *este, const char *nome, int32_t qualidade);
UVRIA_JOGO(_Z18FETU_ResizeTextureP11CXGSTextureS0_) extern void uvria_FETU_ResizeTexture_filtrada(uvria_CXGSTexture *origem, uvria_CXGSTexture *destino);

/* _ZN20CCustomDownloadFilesD2Ev @00197c00 */
uvria_CCustomDownloadFiles *uvria_CCustomDownloadFiles_destroi(uvria_CCustomDownloadFiles *este)
{
    este->base.vt = (const uvria_CDownloadFileInfo_vt *)(uvria_vt_CCustomDownloadFiles + 2);
    if (este->escudos) uvria_apaga_vetor(este->escudos);
    return este;
}

/* _ZN20CCustomDownloadFilesD0Ev @00197c40 */
void uvria_CCustomDownloadFiles_destroi_e_apaga(uvria_CCustomDownloadFiles *este)
{
    este->base.vt = (const uvria_CDownloadFileInfo_vt *)(uvria_vt_CCustomDownloadFiles + 2);
    if (este->escudos) uvria_apaga_vetor(este->escudos);
    uvria_apaga(este);
}

/* _ZN20CCustomDownloadFiles8ShutDownEv @00197c84 : defeito da original: apaga a lista e deixa o endereço, que o destrutor apaga de novo */
void uvria_CCustomDownloadFiles_ShutDown(uvria_CCustomDownloadFiles *este)
{
    if (este->escudos) uvria_apaga_vetor(este->escudos);
}

/* _ZN20CCustomDownloadFiles11GetFileInfoEi @00197c94
*/
uvria_EscudoBaixado *uvria_CCustomDownloadFiles_GetFileInfo(uvria_CCustomDownloadFiles *este, int32_t time)
{
    if (!este->escudos) return NULL;
    for (int32_t i = 0; i < este->total; i++) if (este->escudos[i].time == time) return &este->escudos[i];
    return NULL;
}

/* _ZN20CCustomDownloadFiles10SetVersionEi @00197ce8 */
void uvria_CCustomDownloadFiles_SetVersion(uvria_CCustomDownloadFiles *este, int32_t versao)
{
    este->base.versao = versao;
}

/* _ZN20CCustomDownloadFiles18VerifyFileContentsEP16CXGSHttpDownload @00197cf0 : a original busca os dados e não confere nada */
bool uvria_CCustomDownloadFiles_VerifyFileContents(uvria_CCustomDownloadFiles *este, uvria_CXGSHttpDownload *download)
{
    (void)este;
    uvria_CXGSHttpDownload_GetDataSize(download);
    uvria_CXGSHttpDownload_GetData(download);
    return true;
}

/* _ZN20CCustomDownloadFiles11AddLogoFileEii @00196b84 : defeito da original: a primeira lista tem lugar para um só, mesmo com total maior que zero
*/
void uvria_CCustomDownloadFiles_AddLogoFile(uvria_CCustomDownloadFiles *este, int32_t time, int32_t versao)
{
    char nome[0x100], nome_pequeno[0x100], caminho[0x100], caminho_pequeno[0x100];
    uvria_CCustomData_GetCustomLogoFileName(nome, time, versao, false, false);
    uvria_CCustomData_GetCustomLogoFileName(nome_pequeno, time, versao, true, false);
    sprintf(caminho, "DOCS:/%s", nome);
    sprintf(caminho_pequeno, "DOCS:/%s", nome_pequeno);
    if (versao < UVRIA_VERSAO_DADOS) return;
    if (este->escudos) {
        uvria_EscudoBaixado *maior = uvria_novo_vetor((uint32_t)(este->total + 1) * sizeof *maior, 0, 0);
        memcpy(maior, este->escudos, (uint32_t)este->total * sizeof *maior);
        if (este->escudos) uvria_apaga_vetor(este->escudos);
        este->escudos = maior;
    } else {
        este->escudos = uvria_novo_vetor(sizeof *este->escudos, 0, 0);
    }
    uvria_EscudoBaixado *novo = &este->escudos[este->total];
    novo->existe = false;
    novo->versao = versao;
    novo->time = time;
    if (uvria_CXGSFileSystem_FileExists(caminho) && uvria_CXGSFileSystem_FileExists(caminho_pequeno)) novo->existe = true;
    este->total++;
}

/* _ZN20CCustomDownloadFiles13CopyThumbnailEv @001959dc : defeito da original: só apaga o escudo grande da memória quando a gravação falha
*/
void uvria_CCustomDownloadFiles_CopyThumbnail(uvria_CCustomDownloadFiles *este)
{
    char nome[0x100], nome_pequeno[0x100];
    const uvria_EscudoBaixado *escudo = este->total ? &este->escudos[este->atual] : NULL;
    uvria_CCustomData_GetCustomLogoFileName(nome, escudo->time, escudo->versao, false, true);
    if (!uvria_CXGSFileSystem_FileExists(nome)) return;
    uvria_OpcoesTextura_escudo opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    opcoes.guarda_pixels = true;
    opcoes.formato = opcoes.desconhecido_04 = 3;
    int32_t qual = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, nome, &opcoes);
    uvria_CXGSTexture *grande = NULL;
    if (qual >= 0 && qual < uvria_XGS_pTex->capacidade) grande = uvria_XGS_pTex->entradas[qual].textura;
    uvria_CXGSTexture *pequena = uvria_novo(sizeof *pequena, 0, 0);
    uvria_CXGSTexture_cria_dimensoes(pequena, UVRIA_MINIATURA, UVRIA_MINIATURA, 1, 3, 0, false);
    uvria_CXGSTexture_ApplyTexLoadOptions(pequena, &opcoes);
    uvria_FETU_ResizeTexture_filtrada(grande, pequena);
    uvria_CCustomData_GetCustomLogoFileName(nome_pequeno, escudo->time, escudo->versao, true, true);
    if (uvria_CXGSFileSystem_FileExists(nome_pequeno)) {
        uvria_CXGSFileSystem *documentos = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
        documentos->vt->Delete(documentos, nome_pequeno);
    }
    bool gravou = uvria_CXGSTexture_SaveName(pequena, nome_pequeno, 2);
    if (grande && !gravou) { uvria_CXGSTexture_destroi(grande); uvria_apaga(grande); }
    if (pequena) { uvria_CXGSTexture_destroi(pequena); uvria_apaga(pequena); }
}
