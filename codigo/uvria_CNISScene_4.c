/* Cena: opções, área livre, câmera e sons lidos do roteiro. */
#include "uvria_NISCarga.h"
#include "uvria_CNISScene_carga.h"
#include "uvria_NISBandeiras.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN14CNISStringUtil15IsStringANumberEPKc) extern bool uvria_CNISStringUtil_IsStringANumber(const char *texto);
UVRIA_JOGO(_ZN15CNISRelVariableC1Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_cria(uvria_CNISRelVariable *este);
UVRIA_JOGO(_ZN15CNISRelVariable4InitEPKc) extern int uvria_CNISRelVariable_Init(uvria_CNISRelVariable *este, const char *texto);
UVRIA_JOGO(_ZN13CNISDirectionC2Ev) extern uvria_CNISDirection *uvria_CNISDirection_cria(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN13CNISDirection4InitEPKc) extern int uvria_CNISDirection_Init(uvria_CNISDirection *este, const char *texto);
UVRIA_JOGO(NIS_tSceneFlagsInfo) extern const uvria_TSceneFlagsInfo uvria_NIS_tSceneFlagsInfo[UVRIA_BANDEIRAS_NIS];
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil16GetStringSectionEPKcRi) extern const char *uvria_CNISStringUtil_GetStringSection(const char *texto, int *lidas);
UVRIA_JOGO(_ZN13CNISCamAction6CreateEP17CXGSXmlReaderNode) extern uvria_CNISCamAction *uvria_CNISCamAction_Create(const uvria_CXGSXmlReaderNode *no);
extern void uvria_CNISSound_Init(uvria_CNISSound_carga *este, const uvria_CXGSXmlReaderNode *no, int tipo);
static bool vale(const char *texto, const char *certo) { return texto && !strcmp(texto, certo); }
static void le_ponto(uvria_CNISRelVariable *sai, const char *texto, const char *falta, const char *errado)
{
    if (!texto) uvria_NISError_Print(3, falta);
    else if (!uvria_CNISRelVariable_Init(sai, texto)) uvria_NISError_Print(4, errado);
}
static void le_direcao(uvria_CNISDirection *sai, const char *texto)
{
    if (!texto) uvria_NISError_Print(3, "PodiumRot: not entered");
    else if (!uvria_CNISDirection_Init(sai, texto)) uvria_NISError_Print(4, "PodiumRot: expression not valid");
}
static void le_avisos(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "CallbackID");
    int i = 0;
    for (bool ha = uvria_CXGSXmlReaderNode_IsValid(&filho); ha; ha = uvria_CXGSXmlReaderNode_IsValid(&filho), i++) {
        const char *t = uvria_CXGSXmlReaderNode_GetText(&filho, NULL);
        if (!uvria_CNISStringUtil_IsStringANumber(t)) uvria_NISError_Print(4, "CallbackID %i: not a number");
        else if (i < 2) este->avisos[i] = (int16_t)atoi(t);
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "CallbackID");
    }
}
enum { UVRIA_CENA_FONTES = 1, UVRIA_CENA_FOGOS = 2, UVRIA_CENA_PODIO = 8, UVRIA_CENA_CONFETE = 0x10, UVRIA_CENA_BASE = 0x20 };
/* _ZN9CNISScene8LoadMiscEP17CXGSXmlReaderNode @002dfeb8 : guarda: só há lugar para dois CallbackID
*/
bool uvria_CNISScene_LoadMisc(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    const char *duracao = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    const char *inverte = uvria_CXGSXmlReaderNode_GetText(no, "FlipDirection");
    const char *devolve = uvria_CXGSXmlReaderNode_GetText(no, "ResetPlayers");
    uvria_CXGSXmlReaderNode_GetText(no, "ResetPlayersOnEnd");
    const char *devolve_bola = uvria_CXGSXmlReaderNode_GetText(no, "ResetBallOnEnd");
    const char *pula = uvria_CXGSXmlReaderNode_GetText(no, "SkipIfFollowOn");
    const char *bandeiras = uvria_CXGSXmlReaderNode_GetText(no, "Flags");
    const char *fogos = uvria_CXGSXmlReaderNode_GetText(no, "FireworksPos");
    const char *fonte1 = uvria_CXGSXmlReaderNode_GetText(no, "FountainPos1");
    const char *fonte2 = uvria_CXGSXmlReaderNode_GetText(no, "FountainPos2");
    const char *podio = uvria_CXGSXmlReaderNode_GetText(no, "PodiumPos");
    const char *podio_giro = uvria_CXGSXmlReaderNode_GetText(no, "PodiumRot");
    const char *confete = uvria_CXGSXmlReaderNode_GetText(no, "ConfettiPos");
    const char *base = uvria_CXGSXmlReaderNode_GetText(no, "PlinthPos");
    const char *base_giro = uvria_CXGSXmlReaderNode_GetText(no, "PlinthRot");
    if (duracao) {
        if (uvria_CNISStringUtil_IsStringANumber(duracao)) este->duracao = (int16_t)atoi(duracao);
        else uvria_NISError_Print(4, "Length: not a number");
    }
    if (vale(inverte, "true")) este->calcula_direcao = true;
    if (vale(pula, "true")) este->termina_se_seguindo = true;
    if (vale(devolve, "false")) este->modo &= 0xfd;
    if (vale(devolve_bola, "true")) este->restaura_bola = true;
    le_avisos(este, no);
    if (bandeiras) este->opcoes |= uvria_le_bandeiras(bandeiras, uvria_NIS_tSceneFlagsInfo);
    if (este->opcoes & UVRIA_CENA_FONTES) {
        le_ponto(&este->fontes[0], fonte1, "sFountain1Pos: not entered", "sFountain1Pos: expression not valid");
        le_ponto(&este->fontes[1], fonte2, "sFountain2Pos: not entered", "sFountain2Pos: expression not valid");
    }
    if (este->opcoes & UVRIA_CENA_FOGOS) le_ponto(&este->fogos, fogos, "FireworksPos: not entered", "FireworksPos: expression not valid");
    if (este->opcoes & UVRIA_CENA_PODIO) {
        le_ponto(&este->podio, podio, "PodiumPos: not entered", "PodiumPos: expression not valid");
        le_direcao(&este->direcao_podio, podio_giro);
    }
    if (este->opcoes & UVRIA_CENA_CONFETE) le_ponto(&este->confete, confete, "ConfettiPos: not entered", "ConfettiPos: expression not valid");
    if (este->opcoes & UVRIA_CENA_BASE) {
        le_ponto(&este->base, base, "PodiumPos: not entered", "PodiumPos: expression not valid");
        le_direcao(&este->direcao_base, base_giro);
    }
    return true;
}
/* _ZN9CNISScene13LoadClearAreaEP17CXGSXmlReaderNode @002e0614 : guarda: texto comprido ou sem a segunda parte
*/
bool uvria_CNISScene_LoadClearArea(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    char tudo[0x400], raio[0x200], centro[0x200];
    int lidas = 0;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Clear");
    if (!t) return true;
    if (!*t) { este->raio_area = 0; return true; }
    strlcpy(tudo, t, sizeof tudo);
    uvria_CNISStringUtil_RemoveWhiteSpace(tudo);
    const char *resto = uvria_CNISStringUtil_GetStringSection(tudo, &lidas);
    strlcpy(raio, resto ? resto : "", sizeof raio);
    strlcpy(centro, tudo, sizeof centro);
    if ((unsigned)lidas < sizeof centro) centro[lidas] = 0;
    if (!uvria_CNISStringUtil_IsStringANumber(raio)) {
        uvria_NISError_Print(4, "Clear: yards not a number");
        return false;
    }
    este->raio_area = (uint8_t)atoi(raio);
    uvria_CNISRelVariable *ponto = uvria_NISMem_Malloc(sizeof *ponto);
    if (ponto) ponto = uvria_CNISRelVariable_cria(ponto);
    este->centro_area = ponto;
    if (uvria_CNISRelVariable_Init(ponto, centro) == 1) return true;
    uvria_NISError_Print(4, "Clear is not a vector type expression");
    return false;
}
/* _ZN9CNISScene10LoadCameraEP17CXGSXmlReaderNode @002e07bc
*/
bool uvria_CNISScene_LoadCamera(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    const char *qual = "NISCameraX2";
    int total = uvria_CXGSXmlReaderNode_CountElement(no, qual);
    if (total < 1) total = uvria_CXGSXmlReaderNode_CountElement(no, qual = "NISCamera");
    if (total >= 2) uvria_NISError_Print(0, "More than 1 camera defined- the first will be loaded and the rest ignored");
    else if (total == 0) { uvria_NISError_Print(0, "No camera in scene"); return false; }
    uvria_CXGSXmlReaderNode camera = uvria_CXGSXmlReaderNode_GetFirstChild(no, qual);
    total = uvria_CXGSXmlReaderNode_CountElement(&camera, "NISCameraAction");
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(&camera, "NISCameraAction");
    uvria_CNISCamAction *primeira = NULL, *ultima = NULL;
    for (int i = 0; i < total; i++) {
        uvria_CNISCamAction *acao = uvria_CNISCamAction_Create(&filho);
        if (!acao) { uvria_NISError_Print(4, "Invalid camera action type"); return false; }
        if (ultima) ultima->seguinte = acao;
        else primeira = acao;
        ultima = acao;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "NISCameraAction");
    }
    este->camera = este->camera_inicial = primeira;
    return true;
}
/* _ZN9CNISScene9LoadSoundEP17CXGSXmlReaderNode @002e0a00
*/
bool uvria_CNISScene_LoadSound(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    static const char *const nomes[UVRIA_SONS_CENA] = {"Commentary", "SoundEffect", "Music", "Crowd"};
    este->sons = uvria_NISMem_Malloc(sizeof *este->sons);
    for (int i = 0; i < UVRIA_SONS_CENA; i++) { este->sons->faixas[i] = NULL; este->total_sons[i] = 0; }
    for (int i = 0; i < UVRIA_SONS_CENA; i++) {
        int total = uvria_CXGSXmlReaderNode_CountElement(no, nomes[i]);
        uvria_CXGSXmlReaderNode_CountElement(no, "Music");
        uvria_CXGSXmlReaderNode_CountElement(no, "NISPlayer");
        if (total <= 0) continue;
        este->sons->faixas[i] = uvria_NISMem_Malloc((uint32_t)total * (uint32_t)sizeof(uvria_CNISSound_carga));
        memset(este->sons->faixas[i], 0, (size_t)total * 4);    /* defeito da original: limpa só um quinto; CNISSound_Init preenche o resto */
    }
    for (int i = 0; i < UVRIA_SONS_CENA; i++) {
        int total = uvria_CXGSXmlReaderNode_CountElement(no, nomes[i]);
        este->total_sons[i] = total;
        if (total <= 0) continue;
        uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, nomes[i]);
        uvria_CNISSound_Init(&este->sons->faixas[i][0], &filho, i);
        for (int j = 1; j < total; j++) {
            filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, nomes[i]);
            uvria_CNISSound_Init(&este->sons->faixas[i][j], &filho, i);
        }
    }
    return true;
}
/* _ZN9CNISSound4InitEP17CXGSXmlReaderNode13ENISSoundType @002e38e4
*/
void uvria_CNISSound_Init(uvria_CNISSound_carga *este, const uvria_CXGSXmlReaderNode *no, int tipo)
{
    este->tipo = tipo;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Type");
    if (t && uvria_CNISStringUtil_IsStringANumber(t)) este->som = atoi(t);
    else uvria_NISError_Print(t ? 4 : 3, t ? "Type: not a number" : "Type: not entered");
    t = uvria_CXGSXmlReaderNode_GetText(no, "Number");
    if (t && uvria_CNISStringUtil_IsStringANumber(t)) este->numero = atoi(t);
    t = uvria_CXGSXmlReaderNode_GetText(no, "Frame");
    if (t && uvria_CNISStringUtil_IsStringANumber(t)) este->quadro = atoi(t);
    else uvria_NISError_Print(t ? 4 : 3, t ? "Frame: not a number" : "Frame: not entered");
    este->tocou = false;
}
