/* Caixa de diálogo com teclado: guarda o que foi digitado e vê se a pessoa aceitou ou cancelou. */
#include "uvria_CFEKeyboard_15.h"
#include "uvria_CMessageBox.h"

UVRIA_JOGO(_ZN17CFEKeyboardDialog12ms_pKeyboardE) extern uvria_CFEKeyboard_15 *uvria_CFEKeyboardDialog_teclado;
UVRIA_JOGO(_ZN17CFEKeyboardDialog10ms_pCancelE) extern uvria_CFEComponent *uvria_CFEKeyboardDialog_cancelar;
UVRIA_JOGO(_ZN17CFEKeyboardDialog10ms_pAcceptE) extern uvria_CFEComponent *uvria_CFEKeyboardDialog_aceitar;
UVRIA_JOGO(_ZN17CFEKeyboardDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEKeyboardDialog_caixa;
UVRIA_JOGO(_ZN17CFEKeyboardDialog8ms_pTextE) extern uvria_letra *uvria_CFEKeyboardDialog_texto;
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida, const uvria_letra *origem);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(void *este);

static bool acionado(uvria_CFEComponent *peca)
{
    return peca->vt->Process(peca) != 0;
}

/* _ZN17CFEKeyboardDialog7ProcessEv @001ee4c0 : 1 quando a caixa pode fechar
*/
int32_t uvria_CFEKeyboardDialog_Process(void)
{
    uvria_CFEKeyboard_15 *teclado = uvria_CFEKeyboardDialog_teclado;
    if (acionado(&teclado->peca)) return 0;
    if (!uvria_CFEKeyboardDialog_teclado->mostra_teclado) {
        uvria_CFEKeyboardDialog_teclado->peca.desconhecido_1c[0] = 0;
        uvria_xstrcpy(uvria_CFEKeyboardDialog_texto, uvria_CFEKeyboard_GetString(uvria_CFEKeyboardDialog_teclado));
    }
    const bool cancelou = acionado(uvria_CFEKeyboardDialog_cancelar);
    if (!cancelou && !acionado(uvria_CFEKeyboardDialog_aceitar)) return 0;
    uvria_CFEKeyboardDialog_caixa->selecao = cancelou ? 0 : 1;
    return 1;
}
