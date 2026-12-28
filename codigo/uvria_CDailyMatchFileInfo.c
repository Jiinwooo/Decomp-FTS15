/* O arquivo da Partida do Dia (fmad.dat). */
#include "uvria_CDailyMatchFileInfo.h"
#include "uvria_CXmlUtil.h"
UVRIA_JOGO(DMC_tDailyMatchChallengeInfo) extern uvria_TDailyMatchChallengeInfo uvria_DMC_tDailyMatchChallengeInfo;
UVRIA_JOGO(_ZTV19CDailyMatchFileInfo) extern const void *const uvria_vt_CDailyMatchFileInfo[];
UVRIA_JOGO(_ZN12CFESMainMenu16ms_bReinitPanelsE) extern bool uvria_CFESMainMenu_ms_bReinitPanels;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN16CXGSHttpDownload11GetDataSizeEv) extern int32_t uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN16CXGSHttpDownload7GetDataEv) extern void *uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este);
UVRIA_JOGO(_ZN17CDownloadFileInfo11ValidateXMLEPKciS1_b) extern bool uvria_CDownloadFileInfo_ValidateXML(uvria_CDownloadFileInfo *este, const char *texto, int32_t bytes, const char *raiz, bool comprimido);
UVRIA_JOGO(_ZN10CDownloads11GetFileNameEP17CDownloadFileInfo) extern char *uvria_CDownloads_GetFileName(uvria_CDownloadFileInfo *arquivo);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern void *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern uint32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN17CXGSDateTimeUtils14DecodeDateTimeEPKcPiS2_S2_) extern void uvria_CXGSDateTimeUtils_DecodeDateTime_texto(const char *data, int32_t *ano, int32_t *mes, int32_t *dia);
UVRIA_JOGO(_ZN17CXGSDateTimeUtils14DecodeDateTimeElPiS0_S0_S0_S0_S0_) extern void uvria_CXGSDateTimeUtils_DecodeDateTime(intptr_t instante, int32_t *ano, int32_t *mes, int32_t *dia, int32_t *da_semana, int32_t *hora, int32_t *minuto);
UVRIA_JOGO(_ZN17CXGSDateTimeUtils14EncodeDateTimeEiii) extern int32_t uvria_CXGSDateTimeUtils_EncodeDateTime(int32_t ano, int32_t mes, int32_t dia);
UVRIA_JOGO(_ZN13CXGSXmlReaderC2EPKcbj) extern uvria_CXGSXmlReader *uvria_CXGSXmlReader_cria(uvria_CXGSXmlReader *este, const char *arquivo, bool cifrado, uint32_t chave);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetPrevSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetPrevSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_Z9XMLGetInt17CXGSXmlReaderNodePKcS1_i) extern int32_t uvria_XMLGetInt(uvria_CXGSXmlReaderNode no, const char *nome, const char *dentro, int32_t senao);
UVRIA_JOGO(_Z12XMLGetString17CXGSXmlReaderNodePKcS1_S1_) extern const char *uvria_XMLGetString(uvria_CXGSXmlReaderNode no, const char *nome, const char *dentro, const char *senao);

/* _ZN19CDailyMatchFileInfoC2Ev @001971d0 */
uvria_CDownloadFileInfo *uvria_CDailyMatchFileInfo_cria(uvria_CDownloadFileInfo *este)
{
    este->versao = 0;
    memset(este->url, 0, sizeof este->url);
    este->terminado = este->pedido = este->baixando = false;
    este->vt = (const uvria_CDownloadFileInfo_vt *)(uvria_vt_CDailyMatchFileInfo + 2);
    este->do_banco = false;
    este->fica_comprimido = true;
    este->qual = 0;
    este->variavel = -1;
    strcpy(este->nome, "fmad.dat");
    este->nome_local[0] = 0;
    este->carregado = false;
    return este;
}

/* _ZN19CDailyMatchFileInfoD0Ev @00197258 */
void uvria_CDailyMatchFileInfo_destroi_e_apaga(uvria_CDownloadFileInfo *este) { uvria_apaga(este); }

/* _ZN19CDailyMatchFileInfo6LoadedEv @001936b0 */
bool uvria_CDailyMatchFileInfo_Loaded(const uvria_CDownloadFileInfo *este) { return este->carregado; }

/* _ZN19CDailyMatchFileInfo8ShutDownEv @0019725c */
void uvria_CDailyMatchFileInfo_ShutDown(uvria_CDownloadFileInfo *este) { (void)este; }

/* _ZN19CDailyMatchFileInfo10SetVersionEi @00197260 */
void uvria_CDailyMatchFileInfo_SetVersion(uvria_CDownloadFileInfo *este, int32_t versao) { este->versao = versao; }

/* _ZN19CDailyMatchFileInfo18VerifyFileContentsEP16CXGSHttpDownload @00197268
*/
bool uvria_CDailyMatchFileInfo_VerifyFileContents(uvria_CDownloadFileInfo *este, uvria_CXGSHttpDownload *download)
{
    int32_t bytes = uvria_CXGSHttpDownload_GetDataSize(download);
    return uvria_CDownloadFileInfo_ValidateXML(este, uvria_CXGSHttpDownload_GetData(download), bytes, "FMAD", true);
}

bool uvria_CDailyMatchFileInfo_ValidateDailyMatchFile(void);

static int32_t le_clima(const char *nome)
{
    if (!nome) return UVRIA_TEMPO_QUALQUER;
    if (!strcmp(nome, "FINE")) return UVRIA_TEMPO_BOM;
    if (!strcmp(nome, "RAIN")) return UVRIA_CHUVA;
    return !strcmp(nome, "SNOW") ? UVRIA_NEVE : UVRIA_TEMPO_QUALQUER;
}

/* _ZN19CDailyMatchFileInfo18LoadDailyMatchFileEb @00193bf8 : sem o clima no arquivo a original cai
*/
bool uvria_CDailyMatchFileInfo_LoadDailyMatchFile(uvria_CDownloadFileInfo *este, bool confere)
{
    uvria_TDailyMatchChallengeInfo *info = &uvria_DMC_tDailyMatchChallengeInfo;
    uvria_CXGSXmlReader *leitor = uvria_novo(sizeof *leitor, 0, 0);
    uvria_CXGSXmlReader_cria(leitor, uvria_CDownloads_GetFileName(este), false, 0);
    int32_t agora = (int32_t)uvria_CXGSServerTime_GetDateTime(false, false);
    uvria_CXGSXmlReaderNode raiz = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "FMAD");
    info->versao = uvria_XMLGetInt(raiz, "Version", NULL, 0);
    const char *comeco = uvria_XMLGetString(raiz, "StartDate", NULL, NULL);
    if (!comeco) {
        if (leitor) leitor->vt->destroi_e_apaga(leitor);
        return false;
    }
    info->hoje = agora / UVRIA_SEGUNDOS_DO_DIA * UVRIA_SEGUNDOS_DO_DIA;
    int32_t ano, mes, dia;
    uvria_CXGSDateTimeUtils_DecodeDateTime_texto(comeco, &ano, &mes, &dia);
    /* o meio-dia arredonda o fuso do aparelho */
    int32_t data = (int32_t)((uint32_t)uvria_CXGSDateTimeUtils_EncodeDateTime(ano, mes, dia) + UVRIA_SEGUNDOS_DO_DIA / 2);
    data = data / UVRIA_SEGUNDOS_DO_DIA * UVRIA_SEGUNDOS_DO_DIA;

    uvria_CXGSXmlReaderNode partida = uvria_CXGSXmlReaderNode_GetFirstChild(&raiz, "Match");
    bool tem = uvria_CXGSXmlReaderNode_IsValid(&partida);
    while (tem && data != info->hoje) {                    /* uma partida por dia: anda até a de hoje */
        partida = uvria_CXGSXmlReaderNode_GetNextSibling(&partida, "Match");
        data += UVRIA_SEGUNDOS_DO_DIA;
        tem = uvria_CXGSXmlReaderNode_IsValid(&partida);
    }
    int32_t total = 0;
    while (uvria_CXGSXmlReaderNode_IsValid(&partida) && total < UVRIA_DESAFIOS) {
        uvria_DesafioDoDia *d = &info->dias[total];
        d->instante = data;
        d->casa = uvria_XMLGetInt(partida, "Home", NULL, 0);
        d->fora = uvria_XMLGetInt(partida, "Away", NULL, 0);
        d->lado = (uint8_t)uvria_XMLGetInt(partida, "User", NULL, 0);
        uvria_CXGSDateTimeUtils_DecodeDateTime(data, &d->ano, &d->mes, &d->dia, NULL, NULL, NULL);
        d->hora = uvria_XMLGetInt(partida, "Hours", NULL, 0);
        d->minuto = uvria_XMLGetInt(partida, "Minutes", NULL, 0);
        d->clima = le_clima(uvria_XMLGetString(partida, "Weather", NULL, NULL));
        partida = uvria_CXGSXmlReaderNode_GetPrevSibling(&partida, "Match");
        ++total;
        data -= UVRIA_SEGUNDOS_DO_DIA;
    }
    info->total = total;
    if (leitor) leitor->vt->destroi_e_apaga(leitor);
    if (confere) uvria_CDailyMatchFileInfo_ValidateDailyMatchFile();
    uvria_CFESMainMenu_ms_bReinitPanels = true;
    este->carregado = true;
    return true;
}

/* _ZN19CDailyMatchFileInfo22ValidateDailyMatchFileEv @001940c8 : defeito da original: com o visitante inválido, troca é o mandante
*/
bool uvria_CDailyMatchFileInfo_ValidateDailyMatchFile(void)
{
    enum { TIME_CASA = 105, TIME_FORA = 113, HORA = 15 };
    uvria_TDailyMatchChallengeInfo *info = &uvria_DMC_tDailyMatchChallengeInfo;
    bool certo = true;
    for (int32_t i = 0; i < info->total; ++i) {
        uvria_DesafioDoDia *d = &info->dias[i];
        if (!uvria_CDataBase_GetTeamByID(d->casa)) { d->casa = TIME_CASA; certo = false; }
        if (!uvria_CDataBase_GetTeamByID(d->fora)) { d->casa = TIME_FORA; certo = false; }
        if (d->lado > 1) { d->lado = 0; certo = false; }
        if ((uint32_t)d->hora > 23) { d->hora = HORA; certo = false; }
        if ((uint32_t)d->minuto > 59) { d->minuto = 0; certo = false; }
        if (d->clima == UVRIA_TEMPO_QUALQUER) certo = false;
    }
    return certo;
}
