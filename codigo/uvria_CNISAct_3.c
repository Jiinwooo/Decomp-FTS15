/* Ato: carrega o roteiro com todas as cenas, pula cenas e lista os arquivos de roteiro. */
#include "uvria_NISCarga.h"
#include "uvria_CNISScene_carga.h"
#include "uvria_CNISXmlReader_2.h"
#include "uvria_NISBandeiras.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(NIS_tSceneFlagsInfo) extern const uvria_TSceneFlagsInfo uvria_NIS_tSceneFlagsInfo[UVRIA_BANDEIRAS_NIS];
UVRIA_JOGO(_ZN13CNISXmlReaderC1EPKc) extern uvria_CNISXmlReader_2 *uvria_CNISXmlReader_cria(uvria_CNISXmlReader_2 *este, const char *nome);
UVRIA_JOGO(_ZN13CNISXmlReaderD1Ev) extern uvria_CNISXmlReader_2 *uvria_CNISXmlReader_destroi(uvria_CNISXmlReader_2 *este);
UVRIA_JOGO(_ZN15CNISAnimManagerC2Ev) extern uvria_CNISAnimManager_carga *uvria_CNISAnimManager_cria(uvria_CNISAnimManager_carga *este);
UVRIA_JOGO(_ZN15CNISAnimManagerC2EP17CXGSXmlReaderNode) extern uvria_CNISAnimManager_carga *uvria_CNISAnimManager_cria_xml(uvria_CNISAnimManager_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN9CNISSceneC2EP17CXGSXmlReaderNodeP7CNISAct) extern uvria_CNISScene_carga *uvria_CNISScene_cria(uvria_CNISScene_carga *este, const uvria_CXGSXmlReaderNode *no, uvria_CNISAct_carga *ato);
UVRIA_JOGO(_ZN9CNISScene9CacheDataEv) extern void uvria_CNISScene_CacheData(uvria_CNISScene_carga *este);
UVRIA_JOGO(_ZN9CNISScene3EndEv) extern void uvria_CNISScene_End(uvria_CNISScene_carga *cena);
UVRIA_JOGO(_ZN9CNISScene4InitEv) extern int uvria_CNISScene_Init(uvria_CNISScene_carga *cena);
UVRIA_JOGO(_Z14SNDFE_Shutdownv) extern void uvria_SNDFE_Shutdown(void);
static bool diz_sim(const uvria_CXGSXmlReaderNode *no, const char *nome)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, nome);
    return t && !strcmp(t, "true");
}
static void le_opcoes(uvria_CNISAct_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    if (diz_sim(no, "Loop")) este->repete = true;
    if (diz_sim(no, "ResetPositions")) este->restaura_jogadores = este->restaura_bola = true;
    if (diz_sim(no, "ResetBall")) este->restaura_bola = true;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "SkipToScene");
    este->pula_para = t ? (uint8_t)atoi(t) : 0;
    este->nao_pula = diz_sim(no, "Unskippable");
    if (diz_sim(no, "DisableBallPhysics")) este->congela_bola = true;
}
static bool le_cenas(uvria_CNISAct_carga *este, const uvria_CXGSXmlReaderNode *no, int total)
{
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISScene");
    for (int i = 0; i < total; i++) {
        uvria_CNISScene_carga *cena = uvria_NISMem_Malloc(sizeof *cena);
        if (cena) cena = uvria_CNISScene_cria(cena, &filho, este);
        if (!cena || !cena->valida || este->total >= UVRIA_CENAS_ATO || este->cenas[este->total]) return false;
        este->cenas[este->total++] = cena;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "NISScene");
    }
    return true;
}
static void carrega(uvria_CNISAct_carga *este, const uvria_CNISXmlReader_2 *leitor)
{
    uvria_CXGSXmlReaderNode raiz = uvria_CXGSXmlReaderNode_GetFirstChild(&leitor->raiz, "NIS");
    bool tem_listas = uvria_CXGSXmlReaderNode_CountElement(&raiz, "NISAnimLists") != 0;
    uvria_CNISAnimManager_carga *animacoes = uvria_NISMem_Malloc(sizeof *animacoes);
    if (animacoes) animacoes = tem_listas ? uvria_CNISAnimManager_cria_xml(animacoes, &raiz) : uvria_CNISAnimManager_cria(animacoes);
    este->animacoes = animacoes;
    uvria_CXGSXmlReaderNode no = uvria_CXGSXmlReaderNode_GetFirstChild(&raiz, "NISAct");
    const char *bandeiras = uvria_CXGSXmlReaderNode_GetText(&no, "Flags");
    if (bandeiras) este->opcoes |= uvria_le_bandeiras(bandeiras, uvria_NIS_tSceneFlagsInfo);
    int total = uvria_CXGSXmlReaderNode_CountElement(&no, "NISScene");
    le_opcoes(este, &no);
    if (!le_cenas(este, &no, total)) {
        for (int i = 0; i < este->total; i++) este->cenas[i] = NULL;
        este->animacoes = NULL;
        este->carregado = false;
        return;
    }
    for (int i = 0; i < este->total; i++) if (este->cenas[i]) uvria_CNISScene_CacheData(este->cenas[i]);
}
/* _ZN7CNISActC1EPKcb @002dd9bc
*/
uvria_CNISAct_carga *uvria_CNISAct_cria(uvria_CNISAct_carga *este, const char *nome, bool nao_altera_campo)
{
    uvria_CNISXmlReader_2 leitor;
    este->tempo = 0;
    este->total = este->atual = 0;
    memset(este->jogadores, 0, sizeof este->jogadores);
    este->equipe = este->quantos_a = este->quantos_b = 0;
    este->opcoes = 0;
    este->repete = este->restaura_jogadores = este->restaura_bola = este->congela_bola = false;
    for (int i = 0; i < UVRIA_CENAS_ATO; i++) este->cenas[i] = NULL;
    este->nao_altera_campo = nao_altera_campo;
    este->animacoes = NULL;
    este->carregado = true;
    uvria_CNISXmlReader_cria(&leitor, nome);
    if (!leitor.erro) carrega(este, &leitor);
    else if (leitor.erro == 3) uvria_NISError_Print(3, "Include Tag Miss match");
    else uvria_NISError_Print(1, "NIS Act file does not exist or could not be opened");
    uvria_CNISXmlReader_destroi(&leitor);
    return este;
}
/* _ZN7CNISAct4SkipEv @002de408
*/
bool uvria_CNISAct_Skip(uvria_CNISAct_carga *este)
{
    if (este->pula_para <= este->atual || este->pula_para >= UVRIA_CENAS_ATO) return false;
    uvria_SNDFE_Shutdown();
    uvria_CNISScene_End(este->cenas[este->atual]);
    este->atual = este->pula_para;
    uvria_CNISScene_Init(este->cenas[este->atual]);
    return true;
}
/* _ZN7CNISAct16IsNearlyFinishedEv @002de708
*/
bool uvria_CNISAct_IsNearlyFinished(const uvria_CNISAct_carga *este)
{
    if (este->repete || este->atual != este->total - 1) return false;
    const uvria_CNISScene_carga *cena = este->cenas[este->atual];
    return cena->tempo == cena->duracao - 1;
}
