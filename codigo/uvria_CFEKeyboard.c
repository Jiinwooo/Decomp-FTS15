/* Teclado de entrada de texto dos menus. */
#include "uvria_CFEKeyboard.h"

UVRIA_JOGO(_ZTV11CFEKeyboard) extern const void *const uvria_vt_CFEKeyboard[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(
    bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo,
    const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);

static void encerra_teclado(uvria_CFEKeyboard *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEKeyboard + 2);
    if (este->componente) {
        este->componente->vt->destroi_e_apaga(este->componente);
        este->componente = NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN11CFEKeyboardD2Ev @001ec218
*/
uvria_CFEKeyboard *uvria_CFEKeyboard_destroi(uvria_CFEKeyboard *este)
{
    encerra_teclado(este);
    return este;
}

/* _ZN11CFEKeyboardD0Ev @001ec26c
*/
void uvria_CFEKeyboard_destroi_e_apaga(uvria_CFEKeyboard *este)
{
    encerra_teclado(este);
    uvria_apaga(este);
}

/* _ZN11CFEKeyboard18SetPlaceHolderTextEPKw @001ec3c0 */
void uvria_CFEKeyboard_SetPlaceHolderText(uvria_CFEKeyboard *este, const uvria_letra *texto)
{
    (void)este;
    (void)texto;
}

/* _ZN11CFEKeyboard12ShowKeyboardEb @001ecfa8 */
void uvria_CFEKeyboard_ShowKeyboard(uvria_CFEKeyboard *este, bool mostrar)
{
    este->mostra_teclado = mostrar;
}

/* _ZN11CFEKeyboard15GetStringLengthEv @001ecfb0 */
int32_t uvria_CFEKeyboard_GetStringLength(uvria_CFEKeyboard *este)
{
    return uvria_xstrlen(este->texto);
}

/* _ZN11CFEKeyboard13ShowTextFieldEv @001ed6d4 */
void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este)
{
    este->mostra_campo = true;
}

/* _ZN11CFEKeyboard13HideTextFieldEv @001ed6e0 */
void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este)
{
    este->mostra_campo = false;
}

/* _ZN11CFEKeyboard18CheckMinimumLengthEv @001edac0
*/
bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este)
{
    if (uvria_xstrlen(este->texto) > 0) return true;
    uvria_letra aviso[512];
    uvria_xsprintf(aviso, uvria_FTSstring(0x55a), 1);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x93b), aviso, 0, NULL, 0, 128, false);
    return false;
}

/* _ZN11CFEKeyboard9GetStringEv @001edb48 */
uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este)
{
    return este->texto;
}

/* _ZN11CFEKeyboard9SetStringEPKw @001edb50 : defeito da original: não limita a cópia ao máximo configurado.
*/
void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto)
{
    memset(este->texto, 0, sizeof este->texto);
    uvria_xstrcpy(este->texto, texto);
    este->alterado = true;
}

/* _ZN11CFEKeyboard14SetMaxNumCharsEi @001edb8c */
void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo)
{
    este->maximo = maximo;
}

/* _ZN11CFEKeyboard4ShowEv @001edce8 */
void uvria_CFEKeyboard_Show(uvria_CFEKeyboard *este)
{
    (void)este;
}

/* _ZN11CFEKeyboard4HideEv @001edcec */
void uvria_CFEKeyboard_Hide(uvria_CFEKeyboard *este)
{
    (void)este;
}
