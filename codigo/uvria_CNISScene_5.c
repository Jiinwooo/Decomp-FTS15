/* Cena: nasce do roteiro e monta a sequência de ações de cada jogador. */
#include "uvria_NISCarga.h"
#include "uvria_CNISScene_carga.h"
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
UVRIA_JOGO(_ZN9CNISScene8LoadMiscEP17CXGSXmlReaderNode) extern bool uvria_CNISScene_LoadMisc(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN9CNISScene13LoadClearAreaEP17CXGSXmlReaderNode) extern bool uvria_CNISScene_LoadClearArea(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN9CNISScene10LoadCameraEP17CXGSXmlReaderNode) extern bool uvria_CNISScene_LoadCamera(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN9CNISScene9LoadSoundEP17CXGSXmlReaderNode) extern bool uvria_CNISScene_LoadSound(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
extern bool uvria_CNISScene_LoadPlayers(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
extern bool uvria_CNISScene_LoadOtherPlayers(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no);
extern void uvria_CNISScene_AddTeamSequences(uvria_CNISScene_carga *este, int time, const uvria_CXGSXmlReaderNode *no);
extern bool uvria_CNISScene_CreateSequence(uvria_CNISScene_carga *este, int time, int jogador, int numero, uvria_CNISAction *acoes, uvria_CNISHeadAction *cabeca);
extern uvria_CNISPlayerSeq *uvria_CNISPlayerSeq_cria(uvria_CNISPlayerSeq *este, uvria_CNISScene_carga *cena, uvria_CNISAction *acoes, uvria_CNISHeadAction *cabeca);
extern void uvria_CNISPlayerSeq_CacheActionData(uvria_CNISPlayerSeq *este, uvria_CNISAct_carga *ato);
UVRIA_JOGO(_ZN10CNISAction16CreateActionListEP17CXGSXmlReaderNode) extern uvria_CNISAction *uvria_CNISAction_CreateActionList(const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISHeadAction16CreateActionListEP17CXGSXmlReaderNode) extern uvria_CNISHeadAction *uvria_CNISHeadAction_CreateActionList(const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil22GetStringSectionLengthEPKc) extern uint32_t uvria_CNISStringUtil_GetStringSectionLength(const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil13GetPlayerTypeEPKc) extern int uvria_CNISStringUtil_GetPlayerType(const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil11GetTeamTypeEPKc) extern int uvria_CNISStringUtil_GetTeamType(const char *texto);
/* _ZN13CNISPlayerSeqC2EP9CNISSceneP10CNISActionP14CNISHeadAction @002df9f4 */
uvria_CNISPlayerSeq *uvria_CNISPlayerSeq_cria(uvria_CNISPlayerSeq *este, uvria_CNISScene_carga *cena, uvria_CNISAction *acoes, uvria_CNISHeadAction *cabeca)
{
    este->jogador = NULL;
    este->tempo = 0;
    este->primeira = acoes;
    este->atual = NULL;
    este->cabeca = cabeca;
    este->cabeca_atual = NULL;
    este->cena = (uvria_CNISScene *)cena;
    return este;
}
/* _ZN13CNISPlayerSeq15CacheActionDataEP7CNISAct @002dfc84 */
void uvria_CNISPlayerSeq_CacheActionData(uvria_CNISPlayerSeq *este, uvria_CNISAct_carga *ato)
{
    for (uvria_CNISAction *a = este->primeira; a; a = a->proxima) a->vt->CacheData(a, (uvria_CNISAct *)ato);
}
/* _ZN9CNISSceneC2EP17CXGSXmlReaderNodeP7CNISAct @002dfcb8
*/
uvria_CNISScene_carga *uvria_CNISScene_cria(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no, uvria_CNISAct_carga *ato)
{
    este->ato = ato;
    este->maximo = UVRIA_ATORES_CENA;
    este->tempo = 0;
    este->duracao = -1;
    este->total = este->principais = 0;
    este->camera = este->camera_inicial = NULL;
    este->camera_ativa = false;
    for (int i = 0; i < 2; i++) este->reserva_area[i] = este->reserva_outros[i] = 0;
    uvria_CNISRelVariable_cria(&este->fogos);
    uvria_CNISRelVariable_cria(&este->fontes[0]);
    uvria_CNISRelVariable_cria(&este->fontes[1]);
    uvria_CNISRelVariable_cria(&este->podio);
    uvria_CNISDirection_cria(&este->direcao_podio);
    uvria_CNISRelVariable_cria(&este->confete);
    uvria_CNISDirection_cria(&este->direcao_base);
    uvria_CNISRelVariable_cria(&este->base);
    este->valida = true;
    este->centro_area = NULL;
    este->raio_area = 0;
    este->total_outros = 0;
    este->direcao = 1;
    este->calcula_direcao = este->termina_se_seguindo = false;
    este->modo = (este->modo & 0xfc) | 2;
    este->restaura_bola = false;
    este->sons = NULL;
    este->avisos[0] = este->avisos[1] = -1;
    este->opcoes = ato->opcoes;
    este->atores = uvria_NISMem_Malloc(sizeof(uvria_ListaDeAtores_nis));
    este->selecoes = uvria_NISMem_Malloc(sizeof(uvria_ListaDeSelecoes_nis));
    for (int i = 0; i < UVRIA_ATORES_CENA; i++) {
        este->sequencias[i] = NULL;
        este->atores[i] = NULL;
        este->selecoes[i] = (uvria_TSeqPlayerData_carga){0, 0};
    }
    for (int i = 0; i < 5; i++) { este->lados_outros[i] = -1; este->por_time[i] = 0; }
    este->nao_altera_campo = ato->nao_altera_campo;
    uvria_CNISScene_LoadMisc(este, no);
    if (!este->nao_altera_campo) {
        if (!uvria_CNISScene_LoadClearArea(este, no)) este->valida = false;
        if (!uvria_CNISScene_LoadCamera(este, no)) este->valida = false;
        uvria_CNISScene_LoadSound(este, no);
    }
    if (!uvria_CNISScene_LoadPlayers(este, no)) este->valida = false;
    if (!este->nao_altera_campo && !uvria_CNISScene_LoadOtherPlayers(este, no)) este->valida = false;
    return este;
}
enum { UVRIA_JOGADOR_NUMERO = 1, UVRIA_JOGADOR_SEM_NUMERO = 4 };
/* Uma parte de "TIME,JOGADOR,NÚMERO". Devolve o começo da seguinte, ou nulo se o tamanho não serve. */
static const char *corta(char parte[0x400], const char *texto, uint32_t n)
{
    if (n - 1 > 0x3fe) { uvria_NISError_Print(4, "NISPlayer string section length is too long"); return NULL; }
    strncpy(parte, texto, n);
    parte[n] = 0;
    return texto + n + 1;
}
/* Descobre o número do jogador; falso se o roteiro está errado. */
static bool le_numero(const uvria_CNISScene_carga *este, int tipo, bool tem_numero, const char *texto, int *numero)
{
    *numero = -1;
    if (tipo == UVRIA_JOGADOR_SEM_NUMERO) return true;
    if (!tem_numero) { uvria_NISError_Print(4, "NISPlayer: Not enough params for <PLAYER> type"); return false; }
    bool certo = uvria_CNISStringUtil_IsStringANumber(texto);
    *numero = certo ? atoi(texto) : 0;
    if (tipo != UVRIA_JOGADOR_NUMERO) return true;
    if (!certo) { uvria_NISError_Print(4, "Specified player value is not a number"); return false; }
    if ((uint32_t)*numero < 16 && (*numero > 10 || !este->nao_altera_campo)) return true;
    uvria_NISError_Print(4, "Specified player value is not in range. NPCs can only be 11-14 index");
    return false;
}
/* Defeito da original em que os roteiros do jogo se apoiam: quando falta o número (20 juízes, "TEAM_REF,PLAYER_REF"), a leitura
 * passa do fim do texto e acha a sobra do jogador anterior ("...TRIGGER,0"), que serve como número 0. Por isso o texto fica
 * guardado de um jogador para o outro. Versão segura: começa zerado e tem folga para o passo além do fim. */
enum { UVRIA_TEXTO_JOGADOR = 0x800, UVRIA_FOLGA_TEXTO = 2 };
static bool le_jogador(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no, char tudo[UVRIA_TEXTO_JOGADOR + UVRIA_FOLGA_TEXTO])
{
    char time[0x400], jogador[0x400], quanto[0x400];
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Player");
    if (strlen(t) > 0x7ff) { uvria_NISError_Print(4, "NISPlayer string length is too long"); return false; }
    strcpy(tudo, t);
    uvria_CNISStringUtil_RemoveWhiteSpace(tudo);
    if (!(t = corta(time, tudo, uvria_CNISStringUtil_GetStringSectionLength(tudo)))) return false;
    if (!(t = corta(jogador, t, uvria_CNISStringUtil_GetStringSectionLength(t)))) return false;
    uint32_t letras = uvria_CNISStringUtil_GetStringSectionLength(t);
    bool tem_numero = (int32_t)letras > 0;
    if (tem_numero && !corta(quanto, t, letras)) return false;
    int qual_time = uvria_CNISStringUtil_GetTeamType(time), tipo = uvria_CNISStringUtil_GetPlayerType(jogador), numero;
    if (!le_numero(este, tipo, tem_numero, quanto, &numero)) return false;
    uvria_CNISAction *acoes = uvria_CNISAction_CreateActionList(no);
    uvria_CNISHeadAction *cabeca = uvria_CNISHeadAction_CreateActionList(no);
    if (!acoes) return false;
    uvria_CNISScene_CreateSequence(este, qual_time, tipo, numero, acoes, cabeca);
    return true;
}
/* _ZN9CNISScene11LoadPlayersEP17CXGSXmlReaderNode @002e0cac
*/
bool uvria_CNISScene_LoadPlayers(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    char tudo[UVRIA_TEXTO_JOGADOR + UVRIA_FOLGA_TEXTO] = {0};
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISPlayer");
    for (bool ha = uvria_CXGSXmlReaderNode_IsValid(&filho); ha; ha = uvria_CXGSXmlReaderNode_IsValid(&filho)) {
        if (!le_jogador(este, &filho, tudo)) return false;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "NISPlayer");
    }
    return true;
}
/* _ZN9CNISScene16LoadOtherPlayersEP17CXGSXmlReaderNode @002e104c
*/
bool uvria_CNISScene_LoadOtherPlayers(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    uvria_CXGSXmlReaderNode gatilho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISTriggerTeamAction");
    uvria_CXGSXmlReaderNode outro = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISOtherTeamAction");
    uvria_CXGSXmlReaderNode juizes = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISOfficialsAction");
    bool por_lado = este->por_time[3] + este->por_time[4] != 0;
    if (este->por_time[0] + este->por_time[1] && por_lado) {
        uvria_NISError_Print(4, "Trigger Players and Home/Away Players added in the same scene. Only use 1");
        return false;
    }
    if (uvria_CXGSXmlReaderNode_IsValid(&gatilho)) uvria_CNISScene_AddTeamSequences(este, por_lado ? 3 : 0, &gatilho);
    if (uvria_CXGSXmlReaderNode_IsValid(&outro)) uvria_CNISScene_AddTeamSequences(este, por_lado ? 4 : 1, &outro);
    if (uvria_CXGSXmlReaderNode_IsValid(&juizes)) uvria_CNISScene_AddTeamSequences(este, 2, &juizes);
    return true;
}
/* _ZN9CNISScene14CreateSequenceENS_5ETeamENS_7EPlayerEiP10CNISActionP14CNISHeadAction @002e1198 : guarda: 33 lugares
*/
bool uvria_CNISScene_CreateSequence(uvria_CNISScene_carga *este, int time, int jogador, int numero, uvria_CNISAction *acoes, uvria_CNISHeadAction *cabeca)
{
    if (este->total >= UVRIA_ATORES_CENA) return false;
    uvria_CNISPlayerSeq *nova = uvria_NISMem_Malloc(sizeof *nova);
    if (nova) nova = uvria_CNISPlayerSeq_cria(nova, este, acoes, cabeca);
    uvria_TSeqPlayerData_carga *s = &este->selecoes[este->total];
    s->selecao = (uint16_t)((s->selecao & 0xf800) | (jogador & 0x3f) << 5 | (time & 0x1f));
    s->numero = (int16_t)numero;
    este->principais++;
    este->por_time[time]++;
    este->sequencias[este->total++] = nova;
    return true;
}
/* _ZN9CNISScene16AddTeamSequencesENS_5ETeamEP17CXGSXmlReaderNode @002e1268 : guarda: 33 lugares
*/
void uvria_CNISScene_AddTeamSequences(uvria_CNISScene_carga *este, int time, const uvria_CXGSXmlReaderNode *no)
{
    if (este->total_outros < 5) este->lados_outros[este->total_outros++] = (int8_t)time;
    int faltam = (time == 2 ? 3 : 15) - este->por_time[time];
    for (; faltam > 0; faltam--) {
        uvria_CNISAction *acoes = uvria_CNISAction_CreateActionList(no);
        if (!acoes || este->total >= UVRIA_ATORES_CENA) continue;
        uvria_CNISPlayerSeq *nova = uvria_NISMem_Malloc(sizeof *nova);
        if (nova) nova = uvria_CNISPlayerSeq_cria(nova, este, acoes, NULL);
        este->sequencias[este->total++] = nova;
    }
}
/* _ZN9CNISScene9CacheDataEv @002e37f8
*/
void uvria_CNISScene_CacheData(uvria_CNISScene_carga *este)
{
    for (int i = 0; i < este->total; i++) if (este->sequencias[i]) uvria_CNISPlayerSeq_CacheActionData(este->sequencias[i], este->ato);
}
