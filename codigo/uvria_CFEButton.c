/* Texto e imagens dos botões do menu. */
#include "uvria_CFEButton.h"

UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);

/* _ZN9CFEButtonD2Ev @001dcb1c */
uvria_CFEButton *uvria_CFEButton_destroi(uvria_CFEButton *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

/* _ZN9CFEButtonD0Ev @001dcb20 */
void uvria_CFEButton_destroi_e_apaga(uvria_CFEButton *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN9CFEButton16SetImageInButtonEPKc @001dcb4c : defeito da original: não limita o tamanho do nome.
*/
void uvria_CFEButton_SetImageInButton(uvria_CFEButton *este, const char *nome)
{
    strcpy(este->imagem_interna, nome);
}

/* _ZN9CFEButton7SetTextEPKw @001dcd24 : defeito da original: copia sem verificar se o texto cabe. */
void uvria_CFEButton_SetText(uvria_CFEButton *este, const uvria_letra *texto)
{
    static const uvria_letra vazio[] = {0};
    uvria_xstrcpy(este->texto, texto ? texto : vazio);
    este->tem_texto = texto != NULL;
}
