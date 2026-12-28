/* Conquistas e teclas do perfil (CProfileFeats e CProfileInput). */
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXmlUtil.h"

typedef struct { int32_t desconhecido_0, desconhecido_4; uvria_letra id_google[0x80]; } uvria_TFeito;
UVRIA_TAMANHO_FIXO(uvria_TFeito, 0x108);
enum { UVRIA_EVENTO_CONQUISTA = 0x15, UVRIA_REDE_GOOGLE = 8 };

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MP_bLoadingProfile) extern bool uvria_MP_bLoadingProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(dado_00726500) extern uvria_CProfileFeats uvria_copia_dos_feitos;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(sFeatStringEnglish) extern const uvria_letra *uvria_sFeatStringEnglish[UVRIA_CONQUISTAS];
UVRIA_JOGO(g_feats) extern uvria_TFeito uvria_g_feats[UVRIA_CONQUISTAS];
UVRIA_JOGO(_ZTV13CProfileFeats) extern const void *const uvria_vt_CProfileFeats[];
UVRIA_JOGO(_ZTV13CProfileInput) extern const void *const uvria_vt_CProfileInput[];
UVRIA_JOGO(_ZN10CGameFeatsC1Ev) extern uvria_CGameFeats *uvria_CGameFeats_cria(uvria_CGameFeats *este);
UVRIA_JOGO(_ZN10CGameFeatsD2Ev) extern uvria_CGameFeats *uvria_CGameFeats_destroi(uvria_CGameFeats *este);
UVRIA_JOGO(_ZN10CGameFeats18ResetFeatsCompleteEv) extern void uvria_CGameFeats_ResetFeatsComplete(uvria_CGameFeats *este);
UVRIA_JOGO(_ZN10CGameFeats15GetFeatCompleteEi) extern bool uvria_CGameFeats_GetFeatComplete(uvria_CGameFeats *este, int32_t feito);
UVRIA_JOGO(_ZN10CGameFeats15SetFeatCompleteEib) extern void uvria_CGameFeats_SetFeatComplete(uvria_CGameFeats *este, int32_t feito, bool completo);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN20CXGSSocialNetworking22SetAchievementCompleteEibPKwi) extern void uvria_CXGSSocialNetworking_SetAchievementComplete(int32_t rede, bool completo, const uvria_letra *id, int32_t valor);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_ZN13CXGSXmlReaderC2EPKcbj) extern uvria_CXGSXmlReader *uvria_CXGSXmlReader_cria(uvria_CXGSXmlReader *este, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZN8CXmlUtil14GetUnicodeTextE17CXGSXmlReaderNode) extern uvria_letra *uvria_CXmlUtil_GetUnicodeText(uvria_CXGSXmlReaderNode no);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN13CProfileFeatsC2Ev @001c9670 */
uvria_CProfileFeats *uvria_CProfileFeats_cria(uvria_CProfileFeats *este)
{
    uvria_CGameFeats_cria(&este->conquistas);
    este->conquistas.vt = uvria_vt_CProfileFeats + 2;
    uvria_copia_dos_feitos.marcas = NULL;
    return este;
}
/* _ZN13CProfileFeatsD1Ev @001c96b4 */
uvria_CProfileFeats *uvria_CProfileFeats_destroi(uvria_CProfileFeats *este)
{
    uvria_CGameFeats_destroi(&este->conquistas);
    return este;
}
/* _ZN13CProfileFeatsD0Ev @001c96b8 */
void uvria_CProfileFeats_destroi_e_apaga(uvria_CProfileFeats *este)
{
    uvria_CGameFeats_destroi(&este->conquistas);
    uvria_apaga(este);
}
/* _ZN13CProfileFeats14SetAllDefaultsEv @001c9800 */
void uvria_CProfileFeats_SetAllDefaults(uvria_CProfileFeats *este)
{
    uvria_CGameFeats_ResetFeatsComplete(&este->conquistas);
    este->quantas = UVRIA_LIDAS;
    este->marcas = uvria_novo_vetor(UVRIA_LIDAS, 0, 0);
    for (int32_t i = 0; i < este->quantas; i++) este->marcas[i] = false;
}
/* _ZN13CProfileFeats18ReadAchievementIDsEv @001c98d8 */
void uvria_CProfileFeats_ReadAchievementIDs(uvria_CProfileFeats *este)
{
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, "PKG:/data/game/AchievementIDs.xml", false, 0);
    uvria_CXGSXmlReaderNode ids = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "ids");
    uvria_CXGSXmlReaderNode_GetFirstChild(&ids, "iphone");
    uvria_CXGSXmlReaderNode android = uvria_CXGSXmlReaderNode_GetFirstChild(&ids, "android");
    int32_t quantas = uvria_CXGSXmlReaderNode_CountElement(&android, "string");
    uvria_CXGSXmlReaderNode texto = uvria_CXGSXmlReaderNode_GetFirstChild(&android, "string");
    for (int32_t i = 0; i < quantas; i++) {
        uvria_xstrcpy(este->conquistas.ids[i], uvria_CXmlUtil_GetUnicodeText(texto));
        texto = uvria_CXGSXmlReaderNode_GetNextSibling(&texto, "string");
    }
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
}
/* _ZN13CProfileFeats4SaveEP8CXGSFile @001c9a0c */
bool uvria_CProfileFeats_Save(uvria_CProfileFeats *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Write(arquivo, este->marcas, (uint32_t)este->quantas);
    return true;
}
/* _ZN13CProfileFeats4LoadEP8CXGSFile @001c9a40 */
bool uvria_CProfileFeats_Load(uvria_CProfileFeats *este, uvria_CXGSFile *arquivo)
{
    este->marcas = uvria_novo_vetor(UVRIA_LIDAS, 0, 0);
    if (este->quantas) arquivo->vt->Read(arquivo, este->marcas, (uint32_t)este->quantas);
    for (int32_t i = este->quantas; i < UVRIA_LIDAS; i++) este->marcas[i] = false;
    este->quantas = UVRIA_LIDAS;
    return true;
}
/* _ZN13CProfileFeats12FreePointersEv @001c9ac8 */
void uvria_CProfileFeats_FreePointers(uvria_CProfileFeats *este)
{
    if (este->marcas) {
        uvria_apaga_vetor(este->marcas);
        este->marcas = 0;
    }
    if (uvria_copia_dos_feitos.marcas) {
        uvria_apaga_vetor(uvria_copia_dos_feitos.marcas);
        uvria_copia_dos_feitos.marcas = NULL;
    }
}
/* _ZN13CProfileFeats15SetFeatCompleteE5EFeatbb @001c9b34 : não conta em rede nem no treino
*/
void uvria_CProfileFeats_SetFeatComplete(uvria_CProfileFeats *este, int32_t feito, bool completo, bool grava)
{
    if (uvria_XNET_bAreLinked || uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) return;
    if (uvria_CGameFeats_GetFeatComplete(&este->conquistas, feito)) return;
    uvria_CGameFeats_SetFeatComplete(&este->conquistas, feito, completo);
    if (completo && !uvria_MP_bLoadingProfile) {
        uvria_CCredits_ms_bDuringMatchCredits = true;
        uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_CONQUISTA, false, uvria_sFeatStringEnglish[feito], uvria_aEvents[UVRIA_EVENTO_CONQUISTA]);
    }
    if (grava) uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}
/* _ZN13CProfileFeats31SendAllAchievementsToGooglePlayEv @001c9c4c */
void uvria_CProfileFeats_SendAllAchievementsToGooglePlay(uvria_CProfileFeats *este)
{
    for (int32_t i = 0; i < UVRIA_CONQUISTAS; i++)
        if (uvria_CGameFeats_GetFeatComplete(&este->conquistas, i))
            uvria_CXGSSocialNetworking_SetAchievementComplete(UVRIA_REDE_GOOGLE, true, uvria_g_feats[i].id_google, -1);
}
/* _ZN13CProfileFeats29SendAllAchievementsToFacebookEv @001c9cb4 : vazia na original */
void uvria_CProfileFeats_SendAllAchievementsToFacebook(uvria_CProfileFeats *este) { (void)este; }

/* _ZN13CProfileInputC1Ev @001ca544 */
uvria_CProfileInput *uvria_CProfileInput_cria(uvria_CProfileInput *este)
{
    uvria_CGameFeats_cria(&este->conquistas);
    este->conquistas.vt = uvria_vt_CProfileInput + 2;
    return este;
}
/* _ZN13CProfileInputD1Ev @001ca570 */
uvria_CProfileInput *uvria_CProfileInput_destroi(uvria_CProfileInput *este)
{
    uvria_CGameFeats_destroi(&este->conquistas);
    return este;
}
/* _ZN13CProfileInputD0Ev @001ca574 */
void uvria_CProfileInput_destroi_e_apaga(uvria_CProfileInput *este)
{
    uvria_CGameFeats_destroi(&este->conquistas);
    uvria_apaga(este);
}
/* _ZN13CProfileInput14SetAllDefaultsEv @001ca584 : vazia na original */
void uvria_CProfileInput_SetAllDefaults(uvria_CProfileInput *este) { (void)este; }
/* _ZNK13CProfileInput17GetKeyboardButtonEi @001ca588 */
int32_t uvria_CProfileInput_GetKeyboardButton(const uvria_CProfileInput *este, int32_t qual) { return este->teclas[qual]; }
/* _ZN13CProfileInput17SetKeyboardButtonEii @001ca598 */
void uvria_CProfileInput_SetKeyboardButton(uvria_CProfileInput *este, int32_t qual, int32_t tecla) { este->teclas[qual] = tecla; }
/* _ZN13CProfileFeats9CopyFeatsEv @001c9d38 : guarda uma cópia de tudo antes de mexer
*/
void uvria_CProfileFeats_CopyFeats(uvria_CProfileFeats *este)
{
    memcpy(uvria_copia_dos_feitos.conquistas.concluidas, este->conquistas.concluidas, sizeof este->conquistas.concluidas);
    if (!uvria_copia_dos_feitos.marcas) uvria_copia_dos_feitos.marcas = uvria_novo_vetor((uint32_t)este->quantas, 0, 0);
    memcpy(uvria_copia_dos_feitos.marcas, este->marcas, (uint32_t)este->quantas);
    memcpy(uvria_copia_dos_feitos.conquistas.ids, este->conquistas.ids, sizeof este->conquistas.ids);
}
