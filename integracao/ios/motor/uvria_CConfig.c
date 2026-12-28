/* A configuração que o jogo baixa: variáveis, anúncios, músicas, avisos. */
#include "uvria_CConfig.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXmlUtil.h"

enum { UVRIA_ARQUIVOS_BAIXADOS = 6, UVRIA_MUSICAS_PADRAO = 6, UVRIA_TEXTO_MUSICA = 0x100 };
typedef struct { char nome[0x100]; int32_t padrao; } uvria_VariavelConfig;
UVRIA_TAMANHO_FIXO(uvria_VariavelConfig, 0x104);
typedef struct CXGSRandomNumberGenerator uvria_CXGSRandomNumberGenerator;

UVRIA_JOGO(_ZN7CConfig12ms_cMessagesE) extern uvria_CMessagesInfo uvria_CConfig_ms_cMessages;
UVRIA_JOGO(_ZN7CConfig18ms_cProfileRestoreE) extern uvria_CProfileRestore uvria_CConfig_ms_cProfileRestore;
UVRIA_JOGO(_ZN7CConfig18ms_cCustomLogoInfoE) extern uvria_CCustomLogoInfo uvria_CConfig_ms_cCustomLogoInfo;
UVRIA_JOGO(_ZN7CConfig16ms_cUserTypeInfoE) extern uvria_CUserTypeInfo uvria_CConfig_ms_cUserTypeInfo;
UVRIA_JOGO(_ZN7CConfig19ms_cMultiplayerInfoE) extern uvria_CMultiplayerInfo uvria_CConfig_ms_cMultiplayerInfo;
UVRIA_JOGO(_ZN7CConfig8ms_iVarsE) extern int32_t uvria_CConfig_ms_iVars[UVRIA_VARIAVEIS];
UVRIA_JOGO(_ZN7CConfig23ms_iExpectedFileVersionE) extern int32_t uvria_CConfig_ms_iExpectedFileVersion[UVRIA_ARQUIVOS_BAIXADOS];
UVRIA_JOGO(_ZN7CConfig23ms_sYouTubeEmailAddressE) extern char uvria_CConfig_ms_sYouTubeEmailAddress[0x100];
UVRIA_JOGO(_ZN7CConfig29ms_uConsumableRechargeSecondsE) extern int32_t uvria_CConfig_ms_uConsumableRechargeSeconds[2];
UVRIA_JOGO(_ZN7CConfig10ms_eABUserE) extern int32_t uvria_CConfig_ms_eABUser;
UVRIA_JOGO(dado_005f5840) extern const uvria_VariavelConfig uvria_variaveis_config[UVRIA_VARIAVEIS];
UVRIA_JOGO(dado_006a0b00) extern const char *const uvria_nomes_estadios_config[3];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(SNDFE_Music_spFileNames) extern char **uvria_SNDFE_Music_spFileNames;
UVRIA_JOGO(SNDFE_Music_spArtistNames) extern char **uvria_SNDFE_Music_spArtistNames;
UVRIA_JOGO(SNDFE_Music_spTrackNames) extern char **uvria_SNDFE_Music_spTrackNames;
UVRIA_JOGO(SNDFE_Music_spFileNames_Default) extern const char uvria_SNDFE_Music_spFileNames_Default[UVRIA_MUSICAS_PADRAO][UVRIA_TEXTO_MUSICA];
UVRIA_JOGO(SNDFE_Music_spArtistNames_Default) extern const char uvria_SNDFE_Music_spArtistNames_Default[UVRIA_MUSICAS_PADRAO][UVRIA_TEXTO_MUSICA];
UVRIA_JOGO(SNDFE_Music_spTrackNames_Default) extern const char uvria_SNDFE_Music_spTrackNames_Default[UVRIA_MUSICAS_PADRAO][UVRIA_TEXTO_MUSICA];
UVRIA_JOGO(SNDFE_Music_iTrackCount) extern int32_t uvria_SNDFE_Music_iTrackCount;
UVRIA_JOGO(SNDFE_Music_bLoadedMusicList) extern bool uvria_SNDFE_Music_bLoadedMusicList;
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_CXGSRandomNumberGenerator *uvria_CXGSRandom_s_pDefaultRNG;

UVRIA_JOGO(_ZN13CMessagesInfo8ShutDownEv) extern void uvria_CMessagesInfo_ShutDown(uvria_CMessagesInfo *este);
UVRIA_JOGO(_ZN13CMessagesInfo12LoadMessagesEP17CXGSXmlReaderNode) extern void uvria_CMessagesInfo_LoadMessages(uvria_CMessagesInfo *este, uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN15CProfileRestore8LoadInfoEP17CXGSXmlReaderNode) extern void uvria_CProfileRestore_LoadInfo(uvria_CProfileRestore *este, uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN13CUserTypeInfo8LoadInfoEP17CXGSXmlReaderNode) extern void uvria_CUserTypeInfo_LoadInfo(uvria_CUserTypeInfo *este, uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN16CMultiplayerInfo8LoadInfoEP17CXGSXmlReaderNode) extern void uvria_CMultiplayerInfo_LoadInfo(uvria_CMultiplayerInfo *este, uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN15CCustomLogoInfo8LoadInfoEP17CXGSXmlReaderNode) extern void uvria_CCustomLogoInfo_LoadInfo(uvria_CCustomLogoInfo *este, uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6GetIntEii) extern int32_t uvria_CXGSRandomNumberGenerator_GetInt_intervalo(uvria_CXGSRandomNumberGenerator *este, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZN8CXmlUtil7GetTextE17CXGSXmlReaderNode) extern const char *uvria_CXmlUtil_GetText(uvria_CXGSXmlReaderNode no);
UVRIA_JOGO(_ZN8CXmlUtil7GetTextE17CXGSXmlReaderNodePKc) extern const char *uvria_CXmlUtil_GetText_filho(uvria_CXGSXmlReaderNode no, const char *nome);
UVRIA_JOGO(_ZN8CXmlUtil10GetIntegerE17CXGSXmlReaderNodePKci) extern int32_t uvria_CXmlUtil_GetInteger_filho(uvria_CXGSXmlReaderNode no, const char *nome, int32_t padrao);
UVRIA_JOGO(_ZN8CCredits19SetNotificationInfoEiiiiPci) extern void uvria_CCredits_SetNotificationInfo(int32_t dias, int32_t horas, int32_t minutos, int32_t segundos, const char *texto, int32_t premio);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9FTSstringPKc) extern const uvria_letra *uvria_FTSstring_nome(const char *nome);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern void uvria_UnicodeToUTF8(char *destino, const uvria_letra *origem, uint32_t limite);
UVRIA_JOGO(_Z10SNDFE_Initb) extern void uvria_SNDFE_Init(bool a);
UVRIA_JOGO(_Z16SNDGEN_SetVolume12eAUDIO_TYPESf) extern void uvria_SNDGEN_SetVolume(int32_t tipo, float volume);

/* apaga uma das três listas de textos das músicas */
static void uvria_apaga_textos(char ***lista)
{
    for (int32_t i = 0; i < uvria_SNDFE_Music_iTrackCount; i++)
        if ((*lista)[i]) {
            uvria_apaga_vetor((*lista)[i]);
            (*lista)[i] = 0;
        }
    if (*lista) {
        uvria_apaga_vetor(*lista);
        *lista = 0;
    }
}
/* _ZN7CConfig16DestroyMusicListEv @0018f860 */
void uvria_CConfig_DestroyMusicList(void)
{
    uvria_apaga_textos(&uvria_SNDFE_Music_spFileNames);
    uvria_apaga_textos(&uvria_SNDFE_Music_spArtistNames);
    uvria_apaga_textos(&uvria_SNDFE_Music_spTrackNames);
}
/* _ZN7CConfig8ShutDownEv @0018f094 */
void uvria_CConfig_ShutDown(void)
{
    uvria_CMessagesInfo_ShutDown(&uvria_CConfig_ms_cMessages);
    if (uvria_CConfig_ms_cProfileRestore.lista) {
        uvria_apaga_vetor(uvria_CConfig_ms_cProfileRestore.lista);
        uvria_CConfig_ms_cProfileRestore.lista = 0;
    }
    uvria_CConfig_ms_cProfileRestore.quantos = 0;
    if (uvria_CConfig_ms_cCustomLogoInfo.lista) {
        uvria_apaga_vetor(uvria_CConfig_ms_cCustomLogoInfo.lista);
        uvria_CConfig_ms_cCustomLogoInfo.lista = 0;
    }
    uvria_CConfig_ms_cCustomLogoInfo.quantos = 0;
    uvria_CConfig_DestroyMusicList();
}
/* _ZN7CConfig9SetABUserEv @0018f14c : sorteia uma vez o grupo de teste do usuário. Defeito da original: não confere se fopen deu nulo */
void uvria_CConfig_SetABUser(void)
{
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen("DOCS:ab_user.dat", "rb", 0);
    if (arquivo->vt->aberto(arquivo)) {
        arquivo->vt->Read(arquivo, &uvria_CConfig_ms_eABUser, sizeof uvria_CConfig_ms_eABUser);
    } else {
        uvria_CConfig_ms_eABUser = uvria_CXGSRandomNumberGenerator_GetInt_intervalo(uvria_CXGSRandom_s_pDefaultRNG, 0, 1);
        if (arquivo) arquivo->vt->destroi_e_apaga(arquivo);
        arquivo = uvria_CXGSFileSystem_fopen("DOCS:ab_user.dat", "wb", 0);
        if (arquivo->vt->aberto(arquivo)) arquivo->vt->Write(arquivo, &uvria_CConfig_ms_eABUser, sizeof uvria_CConfig_ms_eABUser);
    }
    if (arquivo) arquivo->vt->destroi_e_apaga(arquivo);
}
/* o valor de um estádio no XML, ou o padrão da tabela */
static int32_t uvria_valor_estadio(const uvria_CXGSXmlReaderNode *custos, int32_t estadio, const char *campo, int32_t padrao)
{
    if (!uvria_CXGSXmlReaderNode_IsValid(custos)) return padrao;
    uvria_CXGSXmlReaderNode no = uvria_CXGSXmlReaderNode_GetFirstChild(custos, uvria_nomes_estadios_config[estadio]);
    if (!uvria_CXGSXmlReaderNode_IsValid(&no)) return padrao;
    return uvria_CXmlUtil_GetInteger_filho(no, campo, padrao);
}
/* _ZN7CConfig8LoadVarsEP17CXGSXmlReaderNode @0018f358 */
void uvria_CConfig_LoadVars(uvria_CXGSXmlReaderNode *no)
{
    for (int32_t i = 0; i < UVRIA_VAR_ESTADIOS; i++)
        uvria_CConfig_ms_iVars[i] = uvria_CXmlUtil_GetInteger_filho(*no, uvria_variaveis_config[i].nome, uvria_variaveis_config[i].padrao);
    /* Uvria 15 | opções de sessão da edição local de testes para iPhone */
    uvria_CConfig_ms_iVars[0xa5] = 1; /* QuickMatchUnlocked */
    uvria_CConfig_ms_iVars[0xa6] = 1; /* TournamentModeUnlocked */
    uvria_CConfig_ms_iVars[0xa7] = 1; /* StarPlayerNormalUnlocked */
    uvria_CConfig_ms_iVars[0xa8] = 1; /* StarPlayerManagerModeUnlocked */
    uvria_CConfig_ms_iVars[0xa9] = 1; /* CustomDataUnlocked */
    uvria_CConfig_ms_iVars[0xaa] = 1; /* HalfLengthUnlocked */
    uvria_CConfig_ms_iVars[0xab] = 1; /* BallTypeUnlocked */
    uvria_CXGSXmlReaderNode custos = uvria_CXGSXmlReaderNode_GetFirstChild(no, "StadiumCosts");
    for (int32_t estadio = 0; estadio < 3; estadio++) {
        int32_t *valores = &uvria_CConfig_ms_iVars[UVRIA_VAR_ESTADIOS + estadio * 4];
        const uvria_VariavelConfig *padroes = &uvria_variaveis_config[UVRIA_VAR_ESTADIOS + estadio * 4];
        valores[0] = uvria_valor_estadio(&custos, estadio, "MinCost", padroes[0].padrao);
        valores[1] = uvria_valor_estadio(&custos, estadio, "MaxCost", padroes[1].padrao);
        valores[2] = uvria_valor_estadio(&custos, estadio, "MinConstructionTime", padroes[2].padrao);
        valores[3] = uvria_valor_estadio(&custos, estadio, "MaxConstructionTime", padroes[3].padrao);
    }
}
/* _ZN7CConfig23LoadYouTubeEmailAddressEP17CXGSXmlReaderNode @0018f688 */
void uvria_CConfig_LoadYouTubeEmailAddress(uvria_CXGSXmlReaderNode *no)
{
    uvria_CXGSXmlReaderNode email = uvria_CXGSXmlReaderNode_GetFirstChild(no, "YouTubeEmailAddress");
    memset(uvria_CConfig_ms_sYouTubeEmailAddress, 0, sizeof uvria_CConfig_ms_sYouTubeEmailAddress);
    if (uvria_CXGSXmlReaderNode_IsValid(&email))
        strcpy(uvria_CConfig_ms_sYouTubeEmailAddress, uvria_CXmlUtil_GetText(email));
    else
        strcpy(uvria_CConfig_ms_sYouTubeEmailAddress, "bytjy91u3fud@m.youtube.com");
}
/* _ZN7CConfig12LoadMessagesEP17CXGSXmlReaderNode @0018fa44 */
void uvria_CConfig_LoadMessages(uvria_CXGSXmlReaderNode *no) { uvria_CMessagesInfo_LoadMessages(&uvria_CConfig_ms_cMessages, no); }
/* _ZN7CConfig22LoadProfileRestoreInfoEP17CXGSXmlReaderNode @00190964 */
void uvria_CConfig_LoadProfileRestoreInfo(uvria_CXGSXmlReaderNode *no) { uvria_CProfileRestore_LoadInfo(&uvria_CConfig_ms_cProfileRestore, no); }
/* _ZN7CConfig16LoadUserTypeInfoEP17CXGSXmlReaderNode @00190b20 */
void uvria_CConfig_LoadUserTypeInfo(uvria_CXGSXmlReaderNode *no) { uvria_CUserTypeInfo_LoadInfo(&uvria_CConfig_ms_cUserTypeInfo, no); }
/* _ZN7CConfig19LoadMultiplayerInfoEP17CXGSXmlReaderNode @00190eb4 */
void uvria_CConfig_LoadMultiplayerInfo(uvria_CXGSXmlReaderNode *no) { uvria_CMultiplayerInfo_LoadInfo(&uvria_CConfig_ms_cMultiplayerInfo, no); }
/* _ZN7CConfig18LoadCustomLogoInfoEP17CXGSXmlReaderNode @00190fb4 */
void uvria_CConfig_LoadCustomLogoInfo(uvria_CXGSXmlReaderNode *no) { uvria_CCustomLogoInfo_LoadInfo(&uvria_CConfig_ms_cCustomLogoInfo, no); }

/* _ZN7CConfig16LoadDownloadListEP17CXGSXmlReaderNode @00191178 */
void uvria_CConfig_LoadDownloadList(uvria_CXGSXmlReaderNode *no)
{
    uvria_CXGSXmlReaderNode lista = uvria_CXGSXmlReaderNode_GetFirstChild(no, "DownloadList");
    if (uvria_CXGSXmlReaderNode_IsValid(&lista))
        uvria_CConfig_ms_iExpectedFileVersion[0] = uvria_CXmlUtil_GetInteger_filho(lista, "FMAD", 0);
}
static void uvria_cria_listas_musicas(void)
{
    uvria_SNDFE_Music_spFileNames = uvria_novo_vetor((uint32_t)uvria_SNDFE_Music_iTrackCount * sizeof(char *), 0, 0);
    uvria_SNDFE_Music_spArtistNames = uvria_novo_vetor((uint32_t)uvria_SNDFE_Music_iTrackCount * sizeof(char *), 0, 0);
    uvria_SNDFE_Music_spTrackNames = uvria_novo_vetor((uint32_t)uvria_SNDFE_Music_iTrackCount * sizeof(char *), 0, 0);
}
/* _ZN7CConfig13LoadMusicListEP17CXGSXmlReaderNode @001911ec : conta as músicas ligadas, reserva 256 letras por texto e lê; sem nenhuma, usa as 6 do jogo */
void uvria_CConfig_LoadMusicList(uvria_CXGSXmlReaderNode *no)
{
    uvria_CConfig_DestroyMusicList();
    uvria_SNDFE_Music_iTrackCount = 0;
    uvria_CXGSXmlReaderNode lista = uvria_CXGSXmlReaderNode_GetFirstChild(no, "MusicList");
    if (uvria_CXGSXmlReaderNode_IsValid(&lista)) {
        uvria_CXGSXmlReaderNode musica = uvria_CXGSXmlReaderNode_GetFirstChild(&lista, "Music");
        while (uvria_CXGSXmlReaderNode_IsValid(&musica)) {
            if (uvria_CXmlUtil_GetInteger_filho(musica, "Enabled", 0) == 1) uvria_SNDFE_Music_iTrackCount++;
            musica = uvria_CXGSXmlReaderNode_GetNextSibling(&musica, "Music");
        }
        uvria_cria_listas_musicas();
        for (int32_t i = 0; i < uvria_SNDFE_Music_iTrackCount; i++) {
            uvria_SNDFE_Music_spFileNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
            uvria_SNDFE_Music_spArtistNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
            uvria_SNDFE_Music_spTrackNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
        }
        uvria_SNDFE_Music_iTrackCount = 0;
        musica = uvria_CXGSXmlReaderNode_GetFirstChild(&lista, "Music");
        while (uvria_CXGSXmlReaderNode_IsValid(&musica)) {
            if (uvria_CXmlUtil_GetInteger_filho(musica, "Enabled", 0) == 1) {
                char *texto = uvria_SNDFE_Music_spFileNames[uvria_SNDFE_Music_iTrackCount];
                sprintf(texto, "%s%s", "PKG:/data/audio/", uvria_CXGSXmlReaderNode_GetText(&musica, "FileName"));
                texto = uvria_SNDFE_Music_spArtistNames[uvria_SNDFE_Music_iTrackCount];
                strcpy(texto, uvria_CXGSXmlReaderNode_GetText(&musica, "ArtistName"));
                texto = uvria_SNDFE_Music_spTrackNames[uvria_SNDFE_Music_iTrackCount];
                strcpy(texto, uvria_CXGSXmlReaderNode_GetText(&musica, "TrackName"));
                uvria_SNDFE_Music_iTrackCount++;
            }
            musica = uvria_CXGSXmlReaderNode_GetNextSibling(&musica, "Music");
        }
        uvria_CConfig_ms_iExpectedFileVersion[0] = uvria_CXmlUtil_GetInteger_filho(lista, "FMAD", 0);
    }
    if (uvria_SNDFE_Music_iTrackCount == 0) {
        uvria_SNDFE_Music_iTrackCount = UVRIA_MUSICAS_PADRAO;
        uvria_cria_listas_musicas();
        for (int32_t i = 0; i < uvria_SNDFE_Music_iTrackCount; i++) {
            uvria_SNDFE_Music_spFileNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
            strcpy(uvria_SNDFE_Music_spFileNames[i], uvria_SNDFE_Music_spFileNames_Default[i]);
            uvria_SNDFE_Music_spArtistNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
            strcpy(uvria_SNDFE_Music_spArtistNames[i], uvria_SNDFE_Music_spArtistNames_Default[i]);
            uvria_SNDFE_Music_spTrackNames[i] = uvria_novo_vetor(UVRIA_TEXTO_MUSICA, 0, 0);
            strcpy(uvria_SNDFE_Music_spTrackNames[i], uvria_SNDFE_Music_spTrackNames_Default[i]);
        }
    }
    uvria_SNDFE_Music_bLoadedMusicList = true;
    uvria_SNDFE_Init(false);
    uvria_SNDGEN_SetVolume(0, (float)(int32_t)uvria_MP_cMyProfile.opcoes.volumes[1] * 0.06f);
}
/* _ZN7CConfig17LoadNotificationsEP17CXGSXmlReaderNode @001917d8 : avisos do celular. Defeito da original: tipo que não é Credits nem Tickets grava antes do começo da lista de prazos */
void uvria_CConfig_LoadNotifications(uvria_CXGSXmlReaderNode *no)
{
    uvria_letra largo[128], aviso[128];
    char padrao[128], texto[128];
    uvria_CConfig_ms_uConsumableRechargeSeconds[0] = 23 * 3600;
    uvria_xsprintf(largo, uvria_FTSstring(0x9d3));
    uvria_UnicodeToUTF8(padrao, largo, sizeof padrao);
    uvria_CCredits_SetNotificationInfo(0, 23, 0, 0, padrao, 0);
    uvria_CXGSXmlReaderNode item = uvria_CXGSXmlReaderNode_GetFirstChild(no, "Notification");
    while (uvria_CXGSXmlReaderNode_IsValid(&item)) {
        if (uvria_CXmlUtil_GetInteger_filho(item, "Enabled", 0) > 0) {
            int32_t dias = uvria_CXmlUtil_GetInteger_filho(item, "Days", 0);
            int32_t horas = uvria_CXmlUtil_GetInteger_filho(item, "Hours", 0);
            int32_t minutos = uvria_CXmlUtil_GetInteger_filho(item, "Minutes", 0);
            int32_t segundos = uvria_CXmlUtil_GetInteger_filho(item, "Seconds", 0);
            int32_t premio = uvria_CXmlUtil_GetInteger_filho(item, "Reward", 0);
            const uvria_letra *formato = uvria_FTSstring_nome(uvria_CXmlUtil_GetText_filho(item, "Text"));
            if (premio > 0) uvria_xsprintf(aviso, formato, premio);
            else uvria_xstrcpy(aviso, formato);
            uvria_UnicodeToUTF8(texto, aviso, sizeof texto);
            const char *tipo = uvria_CXmlUtil_GetText_filho(item, "Type");
            int32_t qual = strcmp(tipo, "Credits") == 0 ? 0 : strcmp(tipo, "Tickets") == 0 ? 1 : -1;
            uvria_CConfig_ms_uConsumableRechargeSeconds[qual] = dias * 86400 + horas * 3600 + minutos * 60 + segundos;
            if (qual == 0) uvria_CCredits_SetNotificationInfo(dias, horas, minutos, segundos, texto, premio);
        }
        item = uvria_CXGSXmlReaderNode_GetNextSibling(&item, "Notification");
    }
}
/* _ZN7CConfig6GetVarE20EConfigGameVariables @00190938 : */
int32_t uvria_CConfig_GetVar(int32_t qual) { return qual == -1 ? -1 : uvria_CConfig_ms_iVars[qual]; }
/* _ZN7CConfig15GetMessagesInfoEv @00191b9c */
uvria_CMessagesInfo *uvria_CConfig_GetMessagesInfo(void) { return &uvria_CConfig_ms_cMessages; }
/* _ZN7CConfig18GetMultiplayerInfoEv @00191bb8 */
uvria_CMultiplayerInfo *uvria_CConfig_GetMultiplayerInfo(void) { return &uvria_CConfig_ms_cMultiplayerInfo; }
/* _ZN7CConfig21GetProfileRestoreInfoEv @00191bf0 */
uvria_CProfileRestore *uvria_CConfig_GetProfileRestoreInfo(void) { return &uvria_CConfig_ms_cProfileRestore; }
/* _ZN7CConfig17GetCustomLogoInfoEv @00191c0c */
uvria_CCustomLogoInfo *uvria_CConfig_GetCustomLogoInfo(void) { return &uvria_CConfig_ms_cCustomLogoInfo; }
/* _ZN7CConfig24GetCreditRechargeSecondsEv @00191cfc */
int32_t uvria_CConfig_GetCreditRechargeSeconds(void) { return uvria_CConfig_ms_uConsumableRechargeSeconds[0]; }

UVRIA_JOGO(_ZN13CProfileStats20GetSinglePlayerStatsEv) extern uvria_CUserStats uvria_CProfileStats_GetSinglePlayerStats(uvria_CProfileStats *este);
/* _ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone @00191c28 : só mostra anúncio depois de um mínimo de partidas */
bool uvria_CConfig_GetShowAdvert(int32_t tipo, int32_t zona)
{
    int32_t usuario = uvria_MP_cMyProfile.tipo_usuario;
    uvria_CUserStats totais = uvria_CProfileStats_GetSinglePlayerStats(&uvria_MP_cMyProfile.estatisticas);
    return totais.jogos + totais.abandonados >= uvria_CConfig_ms_cUserTypeInfo.minimo_jogos[usuario][tipo]
        && uvria_CConfig_ms_cUserTypeInfo.mostra[usuario][tipo][zona];
}

/* ---- anúncios ---- */
enum { UVRIA_VAR_PREMIO_VIDEO = 0x16, UVRIA_ZONAS_VIDEO = 7, UVRIA_ANUNCIO_SEM_REDE = -1 };
enum { UVRIA_VIDEO_ADCOLONY, UVRIA_VIDEO_FLURRY, UVRIA_VIDEO_APPLIFIER, UVRIA_VIDEO_APPLOVIN, UVRIA_VIDEO_CHARTBOOST, UVRIA_REDES_VIDEO };
enum { UVRIA_TELA_CHARTBOOST, UVRIA_TELA_APPLOVIN, UVRIA_TELA_MOPUB, UVRIA_TELA_FACEBOOK, UVRIA_REDES_TELA };
typedef struct uvria_Jni_anuncios uvria_Jni_anuncios;
typedef struct {
    void *reservados_0[23]; void (*DeleteLocalRef)(uvria_Jni_anuncios *, void *);
    void *reservados_18[89]; void *(*GetStaticMethodID)(uvria_Jni_anuncios *, void *, const char *, const char *);
} uvria_VtJni_anuncios;
struct uvria_Jni_anuncios { const uvria_VtJni_anuncios *vt; };
UVRIA_LAYOUT32(uvria_VtJni_anuncios, GetStaticMethodID, 0x1c4);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_anuncios *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_Jni_anuncios *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15ResetPrioritiesEv) extern void uvria_CXGSRewardedVideos_ResetPriorities(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos8ShutdownEi) extern void uvria_CXGSRewardedVideos_Shutdown_servico(int32_t rede);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10SetPercentEii) extern void uvria_CXGSRewardedVideos_SetPercent(int32_t rede, int32_t valor);
UVRIA_JOGO(_ZN18CXGSRewardedVideos11SetPriorityEii) extern void uvria_CXGSRewardedVideos_SetPriority(int32_t rede, int32_t valor);
UVRIA_JOGO(_ZN18CXGSRewardedVideos18InitialiseAdColonyEPKciPS1_Pi) extern void uvria_CXGSRewardedVideos_InitialiseAdColony(const char *app, int32_t zonas, const char **nomes, int32_t *premios);
UVRIA_JOGO(_ZN18CXGSRewardedVideos21InitialiseFlurryClipsEbiPPKcPib) extern void uvria_CXGSRewardedVideos_InitialiseFlurryClips(bool a, int32_t zonas, const char **nomes, int32_t *premios, bool b);
UVRIA_JOGO(_ZN18CXGSRewardedVideos25InitialiseApplifierImpactEPKciPS1_Pib) extern void uvria_CXGSRewardedVideos_InitialiseApplifierImpact(const char *app, int32_t zonas, const char **nomes, int32_t *premios, bool b);
UVRIA_JOGO(_ZN18CXGSRewardedVideos18InitialiseAppLovinEiPib) extern void uvria_CXGSRewardedVideos_InitialiseAppLovin(int32_t zonas, int32_t *premios, bool b);
UVRIA_JOGO(_ZN18CXGSRewardedVideos20InitialiseChartboostEPKcS1_iPib) extern void uvria_CXGSRewardedVideos_InitialiseChartboost(const char *app, const char *assinatura, int32_t zonas, int32_t *premios, bool b);
UVRIA_JOGO(_ZN17CXGSInterstitials15ResetPrioritiesEv) extern void uvria_CXGSInterstitials_ResetPriorities(void);
UVRIA_JOGO(_ZN17CXGSInterstitials10SetPercentEii) extern void uvria_CXGSInterstitials_SetPercent(int32_t rede, int32_t valor);
UVRIA_JOGO(_ZN17CXGSInterstitials11SetPriorityEii) extern void uvria_CXGSInterstitials_SetPriority(int32_t rede, int32_t valor);
UVRIA_JOGO(_ZN17CXGSInterstitials20InitialiseChartboostEPKcS1_) extern void uvria_CXGSInterstitials_InitialiseChartboost(const char *app, const char *assinatura);
UVRIA_JOGO(_ZN17CXGSInterstitials18InitialiseAppLovinEv) extern void uvria_CXGSInterstitials_InitialiseAppLovin(void);
UVRIA_JOGO(_ZN17CXGSInterstitials15InitialiseMoPubEPKc) extern void uvria_CXGSInterstitials_InitialiseMoPub(const char *app);
UVRIA_JOGO(_ZN17CXGSInterstitials18InitialiseFacebookEPKc) extern void uvria_CXGSInterstitials_InitialiseFacebook(const char *app);

/* o Java precisa saber quantos créditos cada zona de vídeo dá */
static void avisa_premio(int32_t premio)
{
    uvria_Jni_anuncios *env = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("AdSupport");
    void *metodo = env->vt->GetStaticMethodID(env, classe, "setRewardAmount", "(II)V");
    for (int32_t i = 0; i < UVRIA_ZONAS_VIDEO; i++) uvria__JNIEnv_CallStaticVoidMethod(env, classe, metodo, i, premio);
    env->vt->DeleteLocalRef(env, classe);
}
static void liga_video(int32_t rede, int32_t premio)
{
    int32_t premios[UVRIA_ZONAS_VIDEO];
    for (int32_t i = 0; i < UVRIA_ZONAS_VIDEO; i++) premios[i] = premio;
    switch (rede) {
    case UVRIA_VIDEO_ADCOLONY: {
        const char *nomes[UVRIA_ZONAS_VIDEO] = {"vz8fdd8bc023e84f97b0", "vz7ea4d03bd3204764bf", "vz626eedd0232b4eec88", "vz649431165d3d4160bf", "vz75361d3ca22d433498", "vza68e9f596caa4ed2bb", "vz22addd6f9e3c48e3b3"};
        uvria_CXGSRewardedVideos_InitialiseAdColony("app712bd8ea6a6a46689b", UVRIA_ZONAS_VIDEO, nomes, premios);
        break;
    }
    case UVRIA_VIDEO_FLURRY: {
        const char *nomes[UVRIA_ZONAS_VIDEO] = {"FTS15MainMenu", "FTS15Shop", "FTS15FullTime", "FTS15SeasonHub", "FTS15MatchTickets", "FTS15HelpText", "FTS15PauseMenu"};
        uvria_CXGSRewardedVideos_InitialiseFlurryClips(false, UVRIA_ZONAS_VIDEO, nomes, premios, true);
        break;
    }
    case UVRIA_VIDEO_APPLIFIER: {
        const char *nomes[UVRIA_ZONAS_VIDEO];
        for (int32_t i = 0; i < UVRIA_ZONAS_VIDEO; i++) nomes[i] = "defaultVideoAndPictureZone";
        uvria_CXGSRewardedVideos_InitialiseApplifierImpact("15553", UVRIA_ZONAS_VIDEO, nomes, premios, false);
        break;
    }
    case UVRIA_VIDEO_APPLOVIN: uvria_CXGSRewardedVideos_InitialiseAppLovin(UVRIA_ZONAS_VIDEO, premios, true); break;
    case UVRIA_VIDEO_CHARTBOOST:
        uvria_CXGSRewardedVideos_InitialiseChartboost("53ec9e1e89b0bb33b03037e9", "6edc983086bd50a0a34784ee02ad7ce9b3a15efb", UVRIA_ZONAS_VIDEO, premios, true);
    }
}
static int32_t qual_rede(const char *nome, const char *const *redes, int32_t quantas, int32_t anterior)
{
    for (int32_t i = 0; i < quantas; i++) if (strcmp(nome, redes[i]) == 0) return i;
    return anterior;
}
static void carrega_videos(uvria_CXGSXmlReaderNode *video)
{
    static const char *const redes[] = {"AdColony", "Flurry", "ApplifierImpact", "AppLovin", "Chartboost"};
    int32_t premio = uvria_CConfig_ms_iVars[UVRIA_VAR_PREMIO_VIDEO], rede = UVRIA_ANUNCIO_SEM_REDE;
    if (premio > 0) avisa_premio(premio);
    uvria_CXGSXmlReaderNode anuncio = uvria_CXGSXmlReaderNode_GetFirstChild(video, "Advert");
    for (; uvria_CXGSXmlReaderNode_IsValid(&anuncio); anuncio = uvria_CXGSXmlReaderNode_GetNextSibling(&anuncio, "Advert")) {
        rede = qual_rede(uvria_CXmlUtil_GetText_filho(anuncio, "Network"), redes, UVRIA_REDES_VIDEO, rede);
        if (!uvria_CXmlUtil_GetInteger_filho(anuncio, "Enabled", 0)) {
            uvria_CXGSRewardedVideos_Shutdown_servico(rede);
            continue;
        }
        if ((uint32_t)rede >= UVRIA_REDES_VIDEO) continue;
        liga_video(rede, premio);
        int32_t parte = uvria_CXmlUtil_GetInteger_filho(anuncio, "Percent", 0), prioridade = uvria_CXmlUtil_GetInteger_filho(anuncio, "Priority", 0);
        uvria_CXGSRewardedVideos_SetPercent(rede, parte);
        if (prioridade > 0) uvria_CXGSRewardedVideos_SetPriority(rede, prioridade);
    }
}
static bool tem_tela_cheia(int32_t usuario)
{
    for (int32_t i = 0; i < UVRIA_ZONAS_ANUNCIO; i++) if (uvria_CConfig_ms_cUserTypeInfo.mostra[usuario][1][i]) return true;
    return false;
}
static void liga_tela_cheia(int32_t rede)
{
    switch (rede) {
    case UVRIA_TELA_CHARTBOOST: uvria_CXGSInterstitials_InitialiseChartboost(NULL, NULL); break;
    case UVRIA_TELA_APPLOVIN: uvria_CXGSInterstitials_InitialiseAppLovin(); break;
    case UVRIA_TELA_MOPUB: uvria_CXGSInterstitials_InitialiseMoPub("9641e749fb6e47deb66d66dc41a17de1"); break;
    case UVRIA_TELA_FACEBOOK: uvria_CXGSInterstitials_InitialiseFacebook("1455592768026221_1540962999489197");
    }
}
/* _ZN7CConfig10LoadAdInfoEP17CXGSXmlReaderNode @0018ff70 : defeitos da original: um anúncio "iAd" não passa para o seguinte (fica preso nele),
 * a rede desconhecida vale a do anúncio anterior, e desligar um de tela cheia desliga o de vídeo com o mesmo número */
void uvria_CConfig_LoadAdInfo(uvria_CXGSXmlReaderNode *no)
{
    static const char *const redes[] = {"Chartboost", "AppLovin", "MoPub", "Facebook"};
    uvria_CXGSRewardedVideos_ResetPriorities();
    int32_t usuario = uvria_MP_cMyProfile.tipo_usuario;
    uvria_CXGSXmlReaderNode video = uvria_CXGSXmlReaderNode_GetFirstChild(no, "Video");
    if (uvria_CXGSXmlReaderNode_IsValid(&video)) carrega_videos(&video);
    uvria_CXGSInterstitials_ResetPriorities();
    if (!tem_tela_cheia(usuario)) return;
    uvria_CXGSXmlReaderNode tela = uvria_CXGSXmlReaderNode_GetFirstChild(no, "Interstitial");
    if (!uvria_CXGSXmlReaderNode_IsValid(&tela)) return;
    int32_t rede = UVRIA_ANUNCIO_SEM_REDE;
    uvria_CXGSXmlReaderNode anuncio = uvria_CXGSXmlReaderNode_GetFirstChild(&tela, "Advert");
    while (uvria_CXGSXmlReaderNode_IsValid(&anuncio)) {
        const char *nome = uvria_CXmlUtil_GetText_filho(anuncio, "Network");
        if (strcmp(nome, "iAd") == 0) continue;
        rede = qual_rede(nome, redes, UVRIA_REDES_TELA, rede);
        if (!uvria_CXmlUtil_GetInteger_filho(anuncio, "Enabled", 0)) uvria_CXGSRewardedVideos_Shutdown_servico(rede);
        else if ((uint32_t)rede < UVRIA_REDES_TELA) {
            liga_tela_cheia(rede);
            int32_t parte = uvria_CXmlUtil_GetInteger_filho(anuncio, "Percent", 0), prioridade = uvria_CXmlUtil_GetInteger_filho(anuncio, "Priority", 0);
            uvria_CXGSInterstitials_SetPercent(rede, parte);
            if (prioridade > 0) uvria_CXGSInterstitials_SetPriority(rede, prioridade);
        }
        anuncio = uvria_CXGSXmlReaderNode_GetNextSibling(&anuncio, "Advert");
    }
}
