/* Os callbacks de progresso, registrados como void (*)(int,int), não fazem trabalho. */
#include "uvria_fts15_tipos.h"
/* _Z42SafeMode_ProfileRestoreFileDownloadProcessii @00372328 */
void uvria_SafeMode_ProfileRestoreFileDownloadProcess(int feito,int tamanho)
{
    (void)feito;(void)tamanho;
}
/* _Z34SafeMode_ConfigFileDownloadProcessii @00372370 */
void uvria_SafeMode_ConfigFileDownloadProcess(int feito,int tamanho)
{
    (void)feito;(void)tamanho;
}
typedef struct { uint8_t perfil, falha, configuracao; } uvria_Fim_download;
UVRIA_JOGO(dado_00843a84) extern uvria_Fim_download uvria_fim_download;
/* _Z34SafeMode_ConfigFileDownloadSuccessP16CXGSHttpDownload @00372374 */
void uvria_SafeMode_ConfigFileDownloadSuccess(void *download)
{
    (void)download;uvria_fim_download.configuracao=1;
}
/* _Z31SafeMode_ConfigFileDownloadFailv @00372398 */
void uvria_SafeMode_ConfigFileDownloadFail(void)
{
    uvria_fim_download.falha=1;
}
/* Notificações do transporte: não leem, restauram, validam nem autorizam o perfil. */
/* _Z42SafeMode_ProfileRestoreFileDownloadSuccessP16CXGSHttpDownload @0037232c */
void uvria_SafeMode_ProfileRestoreFileDownloadSuccess(void *download)
{
    (void)download;uvria_fim_download.perfil=1;
}
/* _Z39SafeMode_ProfileRestoreFileDownloadFailv @0037234c */
void uvria_SafeMode_ProfileRestoreFileDownloadFail(void)
{
    uvria_fim_download.falha=1;
}
