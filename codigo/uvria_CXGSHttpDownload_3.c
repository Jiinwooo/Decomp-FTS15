#include "uvria_CXGSHttpDownload.h"
typedef struct { uint8_t opaco; } uvria_Curl_3;
typedef struct { uint8_t opaco; } uvria_ListaCurl_3;
typedef struct { uint8_t opaco; } uvria_FormularioCurl_3;
typedef struct { char valor; } uvria_LetraHTTP_3;
typedef struct {
    uvria_CXGSHttpDownload *download;
    char *url;
    uvria_FormularioCurl_3 *formulario, *fim_formulario;
    char *corpo;
    uvria_LetraHTTP_3 *cabecalhos;
    bool confere_certificado, confere_servidor;
    char *certificados;
    bool com_senha;
    char *senha;
    int32_t tempo_limite;
} uvria_PedidoHTTP_3;
UVRIA_LAYOUT32(uvria_PedidoHTTP_3, certificados, 0x1c);
UVRIA_LAYOUT32(uvria_PedidoHTTP_3, tempo_limite, 0x28);
UVRIA_LAYOUT32(uvria_CXGSHttpDownload, progresso, 0x34);
enum {
    UVRIA_CURL_TEMPO = 13, UVRIA_CURL_SEM_PROGRESSO = 43, UVRIA_CURL_POST = 47, UVRIA_CURL_SEGUIR = 52,
    UVRIA_CURL_CONFERE_CERTIFICADO = 64, UVRIA_CURL_CONFERE_SERVIDOR = 81,
    UVRIA_CURL_DESTINO = 10001, UVRIA_CURL_URL = 10002, UVRIA_CURL_SENHA = 10005, UVRIA_CURL_TEXTO_ERRO = 10010,
    UVRIA_CURL_CORPO = 10015, UVRIA_CURL_CABECALHOS = 10023, UVRIA_CURL_FORMULARIO = 10024, UVRIA_CURL_DESTINO_CABECALHO = 10029,
    UVRIA_CURL_DONO_PROGRESSO = 10057, UVRIA_CURL_CERTIFICADOS = 10065,
    UVRIA_CURL_AO_RECEBER = 20011, UVRIA_CURL_AO_AVANCAR = 20056, UVRIA_CURL_AO_CABECALHO = 20079
};
UVRIA_JOGO(curl_version_info) extern const void *uvria_curl_version_info(int32_t versao);
UVRIA_JOGO(curl_easy_init) extern uvria_Curl_3 *uvria_curl_easy_init(void);
/* Na libcurl o valor vem em "...". Com o tipo certo a prova consegue comparar, e o valor vai no mesmo registrador. */
UVRIA_JOGO(curl_easy_setopt) extern int32_t uvria_curl_easy_setopt(uvria_Curl_3 *curl, int32_t opcao, const void *valor);
UVRIA_JOGO(curl_easy_perform) extern int32_t uvria_curl_easy_perform(uvria_Curl_3 *curl);
UVRIA_JOGO(curl_easy_cleanup) extern void uvria_curl_easy_cleanup(uvria_Curl_3 *curl);
UVRIA_JOGO(curl_slist_append) extern uvria_ListaCurl_3 *uvria_curl_slist_append(uvria_ListaCurl_3 *lista, const char *texto);
UVRIA_JOGO(curl_slist_free_all) extern void uvria_curl_slist_free_all(uvria_ListaCurl_3 *lista);
UVRIA_JOGO(curl_formfree) extern void uvria_curl_formfree(uvria_FormularioCurl_3 *formulario);
UVRIA_JOGO(_ZN16CXGSHttpDownload16ProgressCallbackEPvdddd) extern int uvria_CXGSHttpDownload_ProgressCallback(uvria_CXGSHttpDownload *este, double total_down, double recebidos, double total_up, double enviados);
UVRIA_JOGO(_ZN16CXGSHttpDownload9WriteDataEPvjjS0_) extern uint32_t uvria_CXGSHttpDownload_WriteData(const char *entrada, uint32_t tamanho, uint32_t quantidade, void *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload10HeaderDataEPvjjS0_) extern uint32_t uvria_CXGSHttpDownload_HeaderData(const char *entrada, uint32_t tamanho, uint32_t quantidade, void *este);
UVRIA_JOGO(_ZN7CXGSJobD2Ev) extern uvria_JobHTTP *uvria_CXGSJob_destroi(uvria_JobHTTP *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

static inline void ajusta(uvria_Curl_3 *curl, int32_t opcao, intptr_t valor) { uvria_curl_easy_setopt(curl, opcao, (const void *)valor); }

/* _ZN16CXGSHttpDownload18StartAsyncDownloadEP7CXGSJobPv @00454f84
*/
void uvria_CXGSHttpDownload_StartAsyncDownload(uvria_JobHTTP *job, uvria_PedidoHTTP_3 *este)
{
    uvria_CXGSHttpDownload *d = este->download;
    if (d->progresso == 1) return;
    if (d->dados) {
        uvria_apaga_vetor(d->dados);
        d->dados = NULL;
    }
    d->bytes = 0;
    uvria_curl_version_info(3);
    uvria_Curl_3 *curl = uvria_curl_easy_init();
    uvria_ListaCurl_3 *lista = NULL;
    int estado = 4;
    if (curl) {
        uvria_curl_easy_setopt(curl, UVRIA_CURL_URL, este->url);
        uint8_t seguir = d->opcao;
        if (seguir) ajusta(curl, UVRIA_CURL_SEGUIR, seguir);
        if (este->confere_certificado && este->certificados) uvria_curl_easy_setopt(curl, UVRIA_CURL_CERTIFICADOS, este->certificados);
        ajusta(curl, UVRIA_CURL_CONFERE_CERTIFICADO, este->confere_certificado ? 1 : 0);
        ajusta(curl, UVRIA_CURL_CONFERE_SERVIDOR, este->confere_servidor ? 1 : 0);
        if (este->com_senha) uvria_curl_easy_setopt(curl, UVRIA_CURL_SENHA, este->senha);
        ajusta(curl, UVRIA_CURL_SEM_PROGRESSO, 0);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_AO_AVANCAR, (const void *)uvria_CXGSHttpDownload_ProgressCallback);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_DONO_PROGRESSO, este->download);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_TEXTO_ERRO, d->desconhecido_58);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_AO_RECEBER, (const void *)uvria_CXGSHttpDownload_WriteData);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_DESTINO, este->download);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_AO_CABECALHO, (const void *)uvria_CXGSHttpDownload_HeaderData);
        uvria_curl_easy_setopt(curl, UVRIA_CURL_DESTINO_CABECALHO, este->download);
        if (este->cabecalhos) {
            /* Os cabeçalhos vêm num texto só, separados por '|'. */
            char texto[256];
            strcpy(texto, &este->cabecalhos->valor);
            char *inicio = texto;
            for (char *fim; (fim = strchr(inicio, '|')); inicio = fim + 1) {
                *fim = 0;
                lista = uvria_curl_slist_append(lista, inicio);
            }
            lista = uvria_curl_slist_append(lista, inicio);
            uvria_curl_easy_setopt(curl, UVRIA_CURL_CABECALHOS, lista);
        }
        if (este->corpo) {
            ajusta(curl, UVRIA_CURL_POST, 1);
            uvria_curl_easy_setopt(curl, UVRIA_CURL_CORPO, este->corpo);
        }
        if (este->tempo_limite) ajusta(curl, UVRIA_CURL_TEMPO, este->tempo_limite);
        if (este->formulario) {
            ajusta(curl, UVRIA_CURL_POST, 1);
            uvria_curl_easy_setopt(curl, UVRIA_CURL_FORMULARIO, este->formulario);
        }
        d->progresso = 1;
        if (uvria_curl_easy_perform(curl) == 0 && !d->terminado) estado = !d->opcao || seguir ? 2 : 5;
    }
    uvria_curl_easy_cleanup(curl);
    if (este->cabecalhos) {
        uvria_curl_slist_free_all(lista);
        if (este->cabecalhos) uvria_apaga_vetor(este->cabecalhos);
        este->cabecalhos = NULL;
    }
    if (este->corpo) {
        uvria_apaga_vetor(este->corpo);
        este->corpo = NULL;
    }
    if (este->url) {
        uvria_apaga_vetor(este->url);
        este->url = NULL;
    }
    if (este->certificados) {
        uvria_apaga_vetor(este->certificados);
        este->certificados = NULL;
    }
    este->confere_certificado = false;
    este->confere_servidor = false;
    uvria_curl_formfree(este->formulario);
    este->formulario = NULL;
    este->fim_formulario = NULL;
    d->progresso = estado;
    if (job) {
        uvria_CXGSJob_destroi(job);
        uvria_apaga(job);
    }
}
