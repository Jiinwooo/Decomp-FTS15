/* Caixa de entrada e decisões sobre ofertas de emprego. */
#include "uvria_CFESSeasonEmails.h"

#include "uvria_CFEEmailReader.h"

typedef struct {
    uint8_t desconhecido_0[4];
    int32_t time;
} uvria_Dados_oferta;
UVRIA_LAYOUT32(uvria_Dados_oferta, time, 4);

typedef struct {
    int32_t id, tipo;
    uint8_t desconhecido_8[0x24 + UVRIA_PONTEIROS(3)];
    uvria_Dados_oferta *dados;
} uvria_Email_oferta;
UVRIA_LAYOUT32(uvria_Email_oferta, tipo, 4);
UVRIA_LAYOUT32(uvria_Email_oferta, dados, 0x2c);

UVRIA_JOGO(_ZTV16CFESSeasonEmails) extern const void *const uvria_vt_CFESSeasonEmails[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_pEmailReaderE) extern uvria_CFEEmailReader *uvria_CFESSeasonEmails_ms_pEmailReader;
UVRIA_JOGO(_ZN16CFESSeasonEmails21ms_pEmailSubjectTableE) extern uvria_CFEComponent *uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
UVRIA_JOGO(_ZN16CFESSeasonEmails4ExitEv) extern void uvria_CFESSeasonEmails_Exit(uvria_CFESSeasonEmails *este);
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_bForwardOnlyE) extern bool uvria_CFESSeasonEmails_ms_bForwardOnly;
UVRIA_JOGO(_ZN16CFESSeasonEmails16ms_bEmailDeletedE) extern bool uvria_CFESSeasonEmails_ms_bEmailDeleted;
UVRIA_JOGO(_ZN14CFEEmailReader16GetSelectedEmailEv) extern uvria_Email_oferta *uvria_CFEEmailReader_GetSelectedEmail(uvria_CFEEmailReader *este);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool tempo, const uvria_letra *texto, const uvria_letra *chave);
UVRIA_JOGO(_ZN14CFEEmailReader23DeleteAllJobOfferEmailsEv) extern void uvria_CFEEmailReader_DeleteAllJobOfferEmails(uvria_CFEEmailReader *este);

static void finaliza(uvria_CFESSeasonEmails *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonEmails + 2);
    uvria_CFESSeasonEmails_Exit(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN16CFESSeasonEmailsC2Ev @00249278 */
uvria_CFESSeasonEmails *uvria_CFESSeasonEmails_cria(uvria_CFESSeasonEmails *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonEmails + 2);
    uvria_CFESSeasonEmails_ms_pEmailReader = NULL;
    uvria_CFESSeasonEmails_ms_pEmailSubjectTable = NULL;
    este->tracado = NULL;
    return este;
}

/* _ZN16CFESSeasonEmailsD2Ev @002492cc */
uvria_CFESSeasonEmails *uvria_CFESSeasonEmails_destroi(uvria_CFESSeasonEmails *este)
{
    finaliza(este);
    return este;
}

/* _ZN16CFESSeasonEmailsD0Ev @00249308 */
void uvria_CFESSeasonEmails_destroi_e_apaga(uvria_CFESSeasonEmails *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN16CFESSeasonEmails12InitHelpTextEv @00249c68 */
void uvria_CFESSeasonEmails_InitHelpText(uvria_CFESSeasonEmails *este)
{
    bool avancar = uvria_CFESSeasonEmails_ms_bForwardOnly;
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, avancar ? 0 : 1,
                                        uvria_FTSstring(avancar ? 54 : 52), -1);
}

/* _ZN16CFESSeasonEmails16NoEmailsCallbackEiPv @00249ccc */
bool uvria_CFESSeasonEmails_NoEmailsCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) uvria_FE_FlowForward();
    return false;
}

/* _ZN16CFESSeasonEmails18DeleteEmailConfirmEiPv @00249ce4 */
bool uvria_CFESSeasonEmails_DeleteEmailConfirm(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) uvria_CFESSeasonEmails_ms_bEmailDeleted = true;
    return false;
}

/* _ZN16CFESSeasonEmails13EmailRejectCBEiPv @00249eb4
*/
bool uvria_CFESSeasonEmails_EmailRejectCB(int32_t resposta, void *excluir)
{
    if (resposta != 0) return false;
    if (excluir) uvria_CFESSeasonEmails_ms_bEmailDeleted = true;
    uvria_Email_oferta *email = uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader);
    if (email->tipo == 9) {
        uvria_letra texto[256];
        uvria_xsprintf_c(texto, "%i", email->dados->time);
        uvria_FootballAnalytics_LogEvent_valor(84, false, texto, uvria_aEvents[84]);
    }
    return false;
}

/* _ZN16CFESSeasonEmails23DeleteJobOffersCallbackEiPv @0024a65c */
bool uvria_CFESSeasonEmails_DeleteJobOffersCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_CFEEmailReader_DeleteAllJobOfferEmails(uvria_CFESSeasonEmails_ms_pEmailReader);
        uvria_FE_FlowForward();
    }
    return false;
}

/* _ZN16CFESSeasonEmails8Render3DEv @0024aaa8 */
void uvria_CFESSeasonEmails_Render3D(uvria_CFESSeasonEmails *este)
{
    (void)este;
    uvria_CMessageBoxHandler_GetActive();
}

/* _ZN16CFESSeasonEmails12IsFullscreenEv @0024afc8 */
bool uvria_CFESSeasonEmails_IsFullscreen(uvria_CFESSeasonEmails *este)
{
    (void)este;
    return true;
}
