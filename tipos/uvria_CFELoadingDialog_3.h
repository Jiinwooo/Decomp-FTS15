#ifndef UVRIA_CFELOADINGDIALOG_3_H
#define UVRIA_CFELOADINGDIALOG_3_H
#include "uvria_CFEButton.h"
#include "uvria_CDownloadFileInfo.h"
typedef void (*uvria_Acao_carregamento)(void);
typedef struct uvria_Botao_carregamento_3 uvria_Botao_carregamento_3;
typedef struct {
    void (*destroi)(uvria_Botao_carregamento_3*);
    void (*destroi_e_apaga)(uvria_Botao_carregamento_3*);
    int32_t (*Process)(uvria_Botao_carregamento_3*);
} uvria_Botao_carregamento_3_vt;
struct uvria_Botao_carregamento_3 {const uvria_Botao_carregamento_3_vt *vt;};
typedef struct { int32_t desconhecido_0, etapa, vaga; bool recarrega; } uvria_TCargaTemporada;
UVRIA_LAYOUT32(uvria_TCargaTemporada,etapa,4);
#endif
