/* Leitura de mensagens e exclusão de ofertas da temporada. */
#include "uvria_CFEEmailReader.h"

#include "uvria_CFE3DPlayer.h"
UVRIA_JOGO(_ZTV14CFEEmailReader) extern const void *const uvria_vt_CFEEmailReader[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool automatico, const char *nome);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_CFEButton *uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN7CSeason13GetEmailCountEv) extern int32_t uvria_CSeason_GetEmailCount(void);
UVRIA_JOGO(_ZN7CSeason12GetEmailInfoEi) extern uvria_Email_leitor *uvria_CSeason_GetEmailInfo(int32_t indice);
UVRIA_JOGO(_Z22MCE_SaveEmailOperation10EEmailType) extern bool uvria_MCE_SaveEmailOperation(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason11DeleteEmailEib) extern void uvria_CSeason_DeleteEmail(int32_t id, bool oferta);
UVRIA_JOGO(_ZN11CFE3DPlayer18GetHeadshotTextureEv) extern void *uvria_CFE3DPlayer_GetHeadshotTexture(uvria_CFE3DPlayer *modelo);

/* _ZN14CFEEmailReaderC2Eb @001e1724
*/
uvria_CFEEmailReader *uvria_CFEEmailReader_cria(uvria_CFEEmailReader *este, bool permite_excluir)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEEmailReader + 2);
    este->acao_a = NULL;
    este->acao_b = NULL;
    este->acao_c = NULL;
    este->selecionado = NULL;
    este->altura = 0.0f;
    este->retrato = NULL;
    este->excluir = NULL;
    if (permite_excluir) {
        uvria_CFEButton *memoria = uvria_novo(sizeof *memoria, 0, 0);
        este->excluir = (uvria_Botao_leitor *)uvria_CFEButton_cria(memoria);
    }
    return este;
}

/* _ZN14CFEEmailReader13ProcessDeleteEv @001e1bc0
*/
bool uvria_CFEEmailReader_ProcessDelete(uvria_CFEEmailReader *este)
{
    return este->excluir && este->excluir->vt->Process(este->excluir) != 0;
}

/* _ZN14CFEEmailReader12SetPanelRectEP5TRect @001e2094 */
void uvria_CFEEmailReader_SetPanelRect(uvria_CFEEmailReader *este, const uvria_TRect *painel)
{
    este->painel = *painel;
}

/* _ZN14CFEEmailReader16GetSelectedEmailEv @001e7b94 */
uvria_Email_leitor *uvria_CFEEmailReader_GetSelectedEmail(uvria_CFEEmailReader *este)
{
    return este->selecionado;
}

/* _ZN14CFEEmailReader26DeletePlayerContractEmailsEi @001e7c50
*/
void uvria_CFEEmailReader_DeletePlayerContractEmails(int32_t jogador)
{
    bool salvar = false;
    for (int32_t i = 0; i < uvria_CSeason_GetEmailCount(); ) {
        uvria_Email_leitor *email = uvria_CSeason_GetEmailInfo(i);
        if (email->tipo == 11 && email->dados->jogador == jogador) {
            salvar = uvria_MCE_SaveEmailOperation(11);
            uvria_CSeason_DeleteEmail(email->id, false);
        } else {
            ++i;
        }
    }
    if (salvar) uvria_CSeason_Save(false, NULL);
}

/* _ZN14CFEEmailReader17HasJobOfferEmailsEv @001e7cdc
*/
bool uvria_CFEEmailReader_HasJobOfferEmails(void)
{
    for (int32_t i = 0; i < uvria_CSeason_GetEmailCount(); ++i)
        if (uvria_CSeason_GetEmailInfo(i)->tipo == 9) return true;
    return false;
}

/* _ZN14CFEEmailReader25DeleteAllCoachOfferEmailsEv @001e7e9c
*/
void uvria_CFEEmailReader_DeleteAllCoachOfferEmails(void)
{
    bool salvar = false;
    for (int32_t i = 0; i < uvria_CSeason_GetEmailCount(); ) {
        uvria_Email_leitor *email = uvria_CSeason_GetEmailInfo(i);
        if (email->tipo == 13 && email->dados->assunto == 1) {
            salvar = uvria_MCE_SaveEmailOperation(13);
            uvria_CSeason_DeleteEmail(email->id, true);
        } else {
            ++i;
        }
    }
    if (salvar) uvria_CSeason_Save(false, NULL);
}

/* _ZN14CFEEmailReader26DeleteAllPlayerOfferEmailsEv @001e7f24
*/
void uvria_CFEEmailReader_DeleteAllPlayerOfferEmails(void)
{
    bool salvar = false;
    for (int32_t i = 0; i < uvria_CSeason_GetEmailCount(); ) {
        uvria_Email_leitor *email = uvria_CSeason_GetEmailInfo(i);
        if (email->tipo == 5) {
            salvar = uvria_MCE_SaveEmailOperation(5);
            uvria_CSeason_DeleteEmail(email->id, true);
        } else {
            ++i;
        }
    }
    if (salvar) uvria_CSeason_Save(false, NULL);
}

/* _ZN14CFEEmailReader21GetCurrentEmailHeightEv @001e8080 */
float uvria_CFEEmailReader_GetCurrentEmailHeight(uvria_CFEEmailReader *este)
{
    return este->altura + 60.0f;
}

/* _ZN14CFEEmailReader28Setup3DPlayerHeadshotTextureEP11CFE3DPlayer @001e8098 */
void uvria_CFEEmailReader_Setup3DPlayerHeadshotTexture(uvria_CFEEmailReader *este, uvria_CFE3DPlayer *modelo)
{
    este->retrato = uvria_CFE3DPlayer_GetHeadshotTexture(modelo);
}
