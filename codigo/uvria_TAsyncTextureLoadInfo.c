/* A carga assíncrona libera o mutex incorporado à estrutura. */
#include "uvria_TAsyncTextureLoadInfo.h"
UVRIA_JOGO(_ZN8XGSMutexD1Ev) extern uvria_XGSMutex_textura *uvria_XGSMutex_destroi(uvria_XGSMutex_textura *trava);
/* _ZN21TAsyncTextureLoadInfoD2Ev @00275ca8 */
uvria_TAsyncTextureLoadInfo *uvria_TAsyncTextureLoadInfo_destroi(uvria_TAsyncTextureLoadInfo *este)
{
    return (uvria_TAsyncTextureLoadInfo *)uvria_XGSMutex_destroi(&este->trava);
}
