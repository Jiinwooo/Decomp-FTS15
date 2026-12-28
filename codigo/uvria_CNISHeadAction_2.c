/* Movimentos da cabeça de um jogador durante a cena. */
#include "uvria_NISCarga.h"
enum { UVRIA_CABECA_OLHA, UVRIA_CABECA_GIRA, UVRIA_CABECA_ESPERA, UVRIA_CABECA_FIM, UVRIA_CABECA_INVALIDA };
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil15IsStringANumberEPKc) extern bool uvria_CNISStringUtil_IsStringANumber(const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_ZN14CNISExpressionC2Ev) extern uvria_CNISExpression *uvria_CNISExpression_cria_vazia(uvria_CNISExpression *este);
UVRIA_JOGO(_ZN14CNISExpression9IsAVectorEv) extern bool uvria_CNISExpression_IsAVector(const uvria_CNISExpression *este);
extern uvria_CNISHeadAction *uvria_CNISHeadAction_cria(uvria_CNISHeadAction *este, const uvria_CXGSXmlReaderNode *no);
static bool le_conta(uvria_CNISHeadAction *este, const uvria_CXGSXmlReaderNode *no, const char *nome)
{
    uvria_CNISExpression *conta = uvria_NISMem_Malloc(sizeof *conta);
    if (conta) conta = uvria_CNISExpression_cria_vazia(conta);
    este->conta = conta;
    return conta->vt->Add(conta, uvria_CXGSXmlReaderNode_GetText(no, nome));
}
static uvria_CNISHeadAction *invalida(uvria_CNISHeadAction *este, int tipo, const char *erro)
{
    uvria_NISError_Print(tipo, erro);
    este->tipo = UVRIA_CABECA_INVALIDA;
    return este;
}
/* _ZN14CNISHeadActionC2EP17CXGSXmlReaderNode @002ed200
*/
uvria_CNISHeadAction *uvria_CNISHeadAction_cria(uvria_CNISHeadAction *este, const uvria_CXGSXmlReaderNode *no)
{
    este->anterior = este->proxima = NULL;
    este->sequencia = NULL;
    este->conta = NULL;
    este->rotacao = 0;
    este->tempo = 0;
    este->tipo = UVRIA_CABECA_INVALIDA;
    const char *acao = uvria_CXGSXmlReaderNode_GetText(no, "Action");
    if (!acao) {
        uvria_NISError_Print(4, "<Action>: missing");
        return este;
    }
    if (!strcmp(acao, "LOOKAT")) {
        este->tipo = UVRIA_CABECA_OLHA;
        if (!le_conta(este, no, "Pos")) return invalida(este, 3, "ROTATE: missing tag <Pos>");
        return uvria_CNISExpression_IsAVector(este->conta) ? este : invalida(este, 4, "<Rot> is not an INT");
    }
    if (!strcmp(acao, "ROTATE")) {
        este->tipo = UVRIA_CABECA_GIRA;
        if (!le_conta(este, no, "Rot")) {
            uvria_NISError_Print(3, "missing tag <Rot>");       /* defeito da original: continua valendo */
            return este;
        }
        return uvria_CNISExpression_IsAVector(este->conta) ? invalida(este, 4, "<Rot> is not an INT") : este;
    }
    if (strcmp(acao, "WAIT")) return este;
    este->tipo = UVRIA_CABECA_ESPERA;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    if (!t) return invalida(este, 4, "<Rot> is not an INT");
    if (!uvria_CNISStringUtil_IsStringANumber(t)) return invalida(este, 4, "<Time>: not a number");
    este->rotacao = (int16_t)atoi(t);
    return este;
}
/* _ZN14CNISHeadAction16CreateActionListEP17CXGSXmlReaderNode @002ed6f4
*/
uvria_CNISHeadAction *uvria_CNISHeadAction_CreateActionList(const uvria_CXGSXmlReaderNode *no)
{
    int total = uvria_CXGSXmlReaderNode_CountElement(no, "NISHeadAction");
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISHeadAction");
    uvria_CNISHeadAction *primeira = NULL, *ultima = NULL;
    for (int i = 0; i < total; i++) {
        uvria_CNISHeadAction *acao = NULL;
        if (!uvria_CXGSXmlReaderNode_CountElement(&filho, "Action")) uvria_NISError_Print(4, "You must specify an Action");
        else {
            acao = uvria_NISMem_Malloc(sizeof *acao);
            uvria_CNISHeadAction_cria(acao, &filho);
        }
        if (!acao || acao->tipo == UVRIA_CABECA_INVALIDA) {
            uvria_NISError_Print(4, "Invalid action type");
            return NULL;
        }
        if (ultima) ultima->proxima = acao;
        else primeira = acao;
        ultima = acao;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "NISHeadAction");
    }
    if (ultima) {
        uvria_CNISHeadAction *fim = uvria_NISMem_Malloc(sizeof *fim);
        if (fim) {
            fim->anterior = fim->proxima = NULL;
            fim->sequencia = NULL;
            fim->conta = NULL;
            fim->rotacao = 0;
            fim->tempo = 0;
            fim->tipo = UVRIA_CABECA_FIM;
        }
        ultima->proxima = fim;
    }
    return primeira;
}
UVRIA_JOGO(_ZNK14CNISExpression10GetPoint3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISExpression_GetPoint3D(const uvria_CNISExpression *este, const uvria_CNISScene *cena);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor, int minimo, int maximo);
enum { UVRIA_CABECA_PONTO, UVRIA_CABECA_GIRO, UVRIA_CABECA_RETA = 3, UVRIA_GIRO_MAXIMO = 0x800 };
/* _ZN14CNISHeadAction4InitEPS_P13CNISPlayerSeq @002ed4f0
*/
void uvria_CNISHeadAction_Init(uvria_CNISHeadAction *este, uvria_CNISHeadAction *anterior, uvria_CNISPlayerSeq *sequencia)
{
    este->tempo = 0;
    este->anterior = anterior;
    este->sequencia = sequencia;
    int giro;
    if (este->tipo == UVRIA_CABECA_GIRO) {
        este->rotacao = (int16_t)(int32_t)(este->conta->vt->GetFloat(este->conta, sequencia->cena) * (UVRIA_VOLTA / 360.0f));
        giro = este->rotacao;
    } else if (este->tipo == UVRIA_CABECA_PONTO) {
        const uvria_CPlayer *j = sequencia->jogador;
        uvria_TPoint3D p = uvria_CNISExpression_GetPoint3D(este->conta, sequencia->cena);
        int alvo = uvria_XMATH_ArcTan(j->posicao.y - p.y, p.x - j->posicao.x);
        giro = ((alvo + UVRIA_VOLTA / 2 - j->rot) & (UVRIA_VOLTA - 1)) - UVRIA_VOLTA / 2;
    } else {
        if (este->tipo == UVRIA_CABECA_RETA) este->rotacao = 0;
        return;
    }
    este->rotacao = (int16_t)uvria_XMATH_Clamp(giro, -UVRIA_GIRO_MAXIMO, UVRIA_GIRO_MAXIMO);
}
