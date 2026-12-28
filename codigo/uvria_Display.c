/* Texto e caixa de avaliação. Os formatos com e sem argumento são selecionados por chave. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int indice);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
typedef bool (*uvria_Responde_avaliacao)(int,void *);
UVRIA_JOGO(_Z15ReviewRequestCBiPv) extern bool uvria_ReviewRequestCB(int resposta,void *dados);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Responde_avaliacao cb,void *dados,int tipo,const uvria_letra *titulo,const uvria_letra *texto,int a,uvria_letra *campo,int b,int largura,bool modo);
/* _Z25DisplayReviewRequestPopupv @0018eef4
 * A dica global usa literal válido para as duas chamadas. Na prova suplementar
 * 1392 não tem conversão e 1393 tem %d, conferindo o valor de cada vararg.
*/
void uvria_DisplayReviewRequestPopup(void)
{
    int n=uvria_CConfig_GetVar(21);
    const uvria_letra *titulo=uvria_FTSstring(1389);uvria_letra texto[256];
    if(n==0)uvria_xsprintf(texto,uvria_FTSstring(1392));else uvria_xsprintf(texto,uvria_FTSstring(1393),n);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_ReviewRequestCB,NULL,3,titulo,texto,0,NULL,0,128,false);
}
