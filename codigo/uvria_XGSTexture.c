/* Consulta as versões dos dois formatos de imagem disponíveis no motor. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z20PNG_PrintVersionInfov) extern void uvria_PNG_PrintVersionInfo(void);
UVRIA_JOGO(_Z20JPG_PrintVersionInfov) extern void uvria_JPG_PrintVersionInfo(void);
/* _Z23XGSTexture_PrintLibInfov @003c9b50 */
void uvria_XGSTexture_PrintLibInfo(void){uvria_PNG_PrintVersionInfo();uvria_JPG_PrintVersionInfo();}
