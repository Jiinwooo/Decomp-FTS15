/* O arquivo cifrado com os créditos comprados e a hora do último prêmio. */
#include "uvria_CConfig.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXmlUtil.h"

#define UVRIA_ARQUIVO_ITENS "DOCS:unlockstuff.dat"
enum { UVRIA_CHAVE_ITENS = 0x53d392af, UVRIA_GASTO_VIP = 1, UVRIA_ITEM_VIP = 0 };
struct uvria_CXGSXmlWriter { uvria_CXGSXmlWriterNode raiz; };

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CCredits20ms_iPurchasedCreditsE) extern int32_t uvria_CCredits_ms_iPurchasedCredits;
UVRIA_JOGO(_ZN8CCredits23ms_iLastCreditAwardTimeE) extern int32_t uvria_CCredits_ms_iLastCreditAwardTime;
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *nome);
UVRIA_JOGO(_ZN13CXGSXmlReaderC2EPKcbj) extern uvria_CXGSXmlReader *uvria_CXGSXmlReader_cria(uvria_CXGSXmlReader *este, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZN13CXGSXmlWriterC1EPKc) extern uvria_CXGSXmlWriter *uvria_CXGSXmlWriter_cria(uvria_CXGSXmlWriter *este, const char *raiz);
UVRIA_JOGO(_ZN13CXGSXmlWriterD2Ev) extern uvria_CXGSXmlWriter *uvria_CXGSXmlWriter_destroi(uvria_CXGSXmlWriter *este);
UVRIA_JOGO(_ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNodePKci) extern int32_t uvria_CXmlUtil_GetInteger_filho(uvria_CXGSXmlReaderNode no, const char *nome, int32_t padrao);
UVRIA_JOGO(_ZN8CXmlUtil12AddChildNodeE17CXGSXmlWriterNodePKc) extern uvria_CXGSXmlWriterNode uvria_CXmlUtil_AddChildNode(uvria_CXGSXmlWriterNode no, const char *nome);
UVRIA_JOGO(_ZN8CXmlUtil10AddIntegerE17CXGSXmlWriterNodei) extern void uvria_CXmlUtil_AddInteger(uvria_CXGSXmlWriterNode no, int32_t valor);
UVRIA_JOGO(_ZN8CXmlUtil16WriteXmlDocumentER13CXGSXmlWriterPKcbj) extern bool uvria_CXmlUtil_WriteXmlDocument(uvria_CXGSXmlWriter *documento, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN8CCredits11SetDefaultsEv) extern void uvria_CCredits_SetDefaults(void);
UVRIA_JOGO(_ZN8CCredits19SetPurchasedCreditsEi) extern void uvria_CCredits_SetPurchasedCredits(int32_t quantos);
UVRIA_JOGO(_ZN8CCredits22SetLastCreditAwardTimeEib) extern void uvria_CCredits_SetLastCreditAwardTime(int32_t quando, bool grava);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN10CMyProfile10UnlockItemE11EUnlockable) extern void uvria_CMyProfile_UnlockItem(uvria_CMyProfile *este, int32_t item);
UVRIA_JOGO(_ZN10CMyProfile11SetUserTypeE9EUserTypeb) extern void uvria_CMyProfile_SetUserType(uvria_CMyProfile *este, int32_t tipo, bool grava);

/* _ZN12CUnlockables7PreInitEv @001cd570 */
void uvria_CUnlockables_PreInit(void) {}
/* _ZN12CUnlockables8ShutdownEv @001cd83c */
void uvria_CUnlockables_Shutdown(void) {}

/* _ZN12CUnlockables4SaveEv @001cd680 : o "Credits" gravado aqui não é lido de volta; quem vale é o do perfil */
void uvria_CUnlockables_Save(void)
{
    uvria_CXGSXmlWriter documento;
    uvria_CXGSXmlWriter_cria(&documento, "UnlockStuff");
    uvria_CXGSXmlWriterNode no = uvria_CXmlUtil_AddChildNode(documento.raiz, "Credits");
    uvria_CXmlUtil_AddInteger(no, uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile));
    no = uvria_CXmlUtil_AddChildNode(documento.raiz, "PurchasedCredits");
    uvria_CXmlUtil_AddInteger(no, uvria_CCredits_ms_iPurchasedCredits);
    no = uvria_CXmlUtil_AddChildNode(documento.raiz, "LastCreditAwardTime");
    uvria_CXmlUtil_AddInteger(no, uvria_CCredits_ms_iLastCreditAwardTime);
    uvria_CXmlUtil_AddChildNode(documento.raiz, "Unlockables");
    uvria_CXmlUtil_WriteXmlDocument(&documento, UVRIA_ARQUIVO_ITENS, true, UVRIA_CHAVE_ITENS);
    uvria_CXGSXmlWriter_destroi(&documento);
}
/* _ZN12CUnlockables11SaveCreditsEv @001cd7c8 */
void uvria_CUnlockables_SaveCredits(void) { uvria_CUnlockables_Save(); }

/* _ZN12CUnlockables4InitEb @001cd574 */
void uvria_CUnlockables_Init(bool zera)
{
    if (zera) uvria_CCredits_SetDefaults();
    if (!uvria_CXGSFileSystem_FileExists(UVRIA_ARQUIVO_ITENS)) {
        uvria_CUnlockables_Save();
        return;
    }
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, UVRIA_ARQUIVO_ITENS, true, UVRIA_CHAVE_ITENS);
    uvria_CXGSXmlReaderNode raiz = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "UnlockStuff");
    uvria_CCredits_SetPurchasedCredits(uvria_CXmlUtil_GetInteger_filho(raiz, "PurchasedCredits", 0));
    uvria_CCredits_SetLastCreditAwardTime(uvria_CXmlUtil_GetInteger_filho(raiz, "LastCreditAwardTime", 0), false);
    uvria_CXGSXmlReaderNode_GetFirstChild(&raiz, "Unlockables");
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
}
/* _ZN12CUnlockables13UnlockVIPPassEb @001cd7cc */
void uvria_CUnlockables_UnlockVIPPass(bool cobra)
{
    if (cobra) {
        uvria_CREDITS_eSpendTrigger = UVRIA_GASTO_VIP;
        uvria_CCredits_SubtractCredits(uvria_CConfig_GetVar(UVRIA_VAR_PRECO_VIP));
    }
    uvria_CMyProfile_UnlockItem(&uvria_MP_cMyProfile, UVRIA_ITEM_VIP);
    uvria_CMyProfile_SetUserType(&uvria_MP_cMyProfile, UVRIA_USUARIO_PAGO, true);
}
