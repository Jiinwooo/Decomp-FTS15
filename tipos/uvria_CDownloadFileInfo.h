/* Um arquivo que o jogo baixa do servidor, e o caso dos escudos personalizados. */
#ifndef UVRIA_CDOWNLOADFILEINFO_H
#define UVRIA_CDOWNLOADFILEINFO_H
#include "uvria_CXGSHttpDownload.h"

/* EDownloadFile */
enum {
    UVRIA_BAIXA_CONFIG, UVRIA_BAIXA_PARTIDA_DO_DIA, UVRIA_BAIXA_TIMES, UVRIA_BAIXA_JOGADORES, UVRIA_BAIXA_ELENCOS,
    UVRIA_BAIXA_TECNICOS, UVRIA_BAIXA_TEXTOS, UVRIA_BAIXA_CREDITOS, UVRIA_BAIXA_NOMES_TIMES, UVRIA_BAIXA_NADA,
    UVRIA_BAIXA_ESCUDOS, UVRIA_BAIXA_REEMBOLSO, UVRIA_BAIXA_TOTAL
};
enum { UVRIA_VERSAO_DADOS = 0x82a };        /* pasta do servidor: .../2090A/ */

typedef struct uvria_CDownloadFileInfo uvria_CDownloadFileInfo;
typedef void (*uvria_AoBaixar)(uvria_CXGSHttpDownload *);
typedef void (*uvria_AoFalhar)(void);
typedef void (*uvria_AoAndar)(int32_t bytes, int32_t esperados);
typedef struct {
    uvria_CDownloadFileInfo *(*destroi)(uvria_CDownloadFileInfo *);
    void (*destroi_e_apaga)(uvria_CDownloadFileInfo *);
    void (*ShutDown)(uvria_CDownloadFileInfo *);
    bool (*VerifyFileContents)(uvria_CDownloadFileInfo *, uvria_CXGSHttpDownload *);
    void (*SetVersion)(uvria_CDownloadFileInfo *, int32_t versao);
} uvria_CDownloadFileInfo_vt;
struct uvria_CDownloadFileInfo {
    const uvria_CDownloadFileInfo_vt *vt;
    uvria_AoBaixar sucesso;
    uvria_AoFalhar falha;
    uvria_AoAndar processo;
    uvria_letra url[0x200];
    bool terminado, pedido, baixando;
    int32_t versao;
    int32_t qual;                       /* EDownloadFile */
    int32_t variavel;                   /* a variável do config com a versão esperada; -1 = nenhuma */
    char nome[0x100];
    char nome_local[0x100];             /* o que veio no APK, enquanto não baixa um */
    bool do_banco;                      /* a versão está dentro do arquivo */
    bool fica_comprimido;
    bool carregado;
};
UVRIA_LAYOUT32(uvria_CDownloadFileInfo, terminado, 0x410);
UVRIA_LAYOUT32(uvria_CDownloadFileInfo, versao, 0x414);
UVRIA_LAYOUT32(uvria_CDownloadFileInfo, nome, 0x420);
UVRIA_LAYOUT32(uvria_CDownloadFileInfo, do_banco, 0x620);
UVRIA_TAMANHO32(uvria_CDownloadFileInfo, 0x624);

typedef struct { int32_t time, versao; bool existe; } uvria_EscudoBaixado;
typedef struct {
    uvria_CDownloadFileInfo base;
    int32_t atual, total;
    uvria_EscudoBaixado *escudos;
    bool iniciado;
} uvria_CCustomDownloadFiles;
UVRIA_LAYOUT32(uvria_CCustomDownloadFiles, atual, 0x624);
UVRIA_LAYOUT32(uvria_CCustomDownloadFiles, iniciado, 0x630);
UVRIA_TAMANHO32(uvria_CCustomDownloadFiles, 0x634);

/* Quem está baixando agora e, um bit por arquivo, o que ainda falta. */
typedef struct { int32_t atual; uint32_t faltam; } uvria_TDownloadFilesInfo;
#endif
