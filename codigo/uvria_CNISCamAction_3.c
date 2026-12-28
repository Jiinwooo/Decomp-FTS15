/* Escolhe a ação de câmera pelo nome escrito no roteiro. */
#include "uvria_NISCarga.h"
#include "uvria_CNISCamAction_carga.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_ZN17CNISCamActionMoveC1EP17CXGSXmlReaderNode) extern uvria_CNISCamActionMove_carga *uvria_CNISCamActionMove_cria(uvria_CNISCamActionMove_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN19CNISCamActionSetPosC2EP17CXGSXmlReaderNode) extern uvria_CNISCamActionSetPos_carga *uvria_CNISCamActionSetPos_cria(uvria_CNISCamActionSetPos_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN17CNISCamActionWaitC2EP17CXGSXmlReaderNode) extern uvria_CNISCamActionWait *uvria_CNISCamActionWait_cria(uvria_CNISCamActionWait *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN22CNISCamActionMoveBasicC1EP17CXGSXmlReaderNode) extern uvria_CNISCamActionMoveBasic_carga *uvria_CNISCamActionMoveBasic_cria(uvria_CNISCamActionMoveBasic_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN24CNISCamActionSetPosBasicC2EP17CXGSXmlReaderNode) extern uvria_CNISCamActionSetPosBasic_carga *uvria_CNISCamActionSetPosBasic_cria(uvria_CNISCamActionSetPosBasic_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN24CNISCamActionFollowBasicC1EP17CXGSXmlReaderNode) extern uvria_CNISCamActionFollowBasic_carga *uvria_CNISCamActionFollowBasic_cria(uvria_CNISCamActionFollowBasic_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN19CNISCamActionFollowC2EP17CXGSXmlReaderNode) extern uvria_CNISCamActionFollow_carga *uvria_CNISCamActionFollow_cria(uvria_CNISCamActionFollow_carga *este, const uvria_CXGSXmlReaderNode *no);
#define UVRIA_FAZ(classe) return &uvria_##classe##_cria(uvria_NISMem_Malloc(sizeof *uvria_##classe##_cria(NULL, NULL)), no)->acao
static uvria_CNISCamAction *faz_acao(const char *nome, const uvria_CXGSXmlReaderNode *no)
{
    if (!strcmp(nome, "MOVE")) UVRIA_FAZ(CNISCamActionMove);
    if (!strcmp(nome, "SETPOS")) UVRIA_FAZ(CNISCamActionSetPos);
    if (!strcmp(nome, "WAIT")) UVRIA_FAZ(CNISCamActionWait);
    if (!strcmp(nome, "MOVE_BASIC")) UVRIA_FAZ(CNISCamActionMoveBasic);
    if (!strcmp(nome, "SETPOS_BASIC")) UVRIA_FAZ(CNISCamActionSetPosBasic);
    if (!strcmp(nome, "FOLLOW_BASIC")) UVRIA_FAZ(CNISCamActionFollowBasic);
    if (!strcmp(nome, "FOLLOW")) UVRIA_FAZ(CNISCamActionFollow);
    return NULL;
}
/* _ZN13CNISCamAction6CreateEP17CXGSXmlReaderNode @002e7cc0
*/
uvria_CNISCamAction *uvria_CNISCamAction_Create(const uvria_CXGSXmlReaderNode *no)
{
    const char *nome = uvria_CXGSXmlReaderNode_GetText(no, "Action");
    if (!nome) { uvria_NISError_Print(4, "Camera: Missing action"); return NULL; }
    uvria_CNISCamAction *acao = faz_acao(nome, no);
    if (!acao) { uvria_NISError_Print(4, "Camera: Invalid Action Type"); return NULL; }
    return acao->valida ? acao : NULL;
}
