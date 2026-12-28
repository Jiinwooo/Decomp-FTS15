/* Escolhe a ação pelo nome escrito no roteiro e encadeia as ações de um jogador. */
#include "uvria_NISCarga.h"
#include "uvria_CNISAction_carga.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
extern uvria_CNISAction *uvria_CNISAction_Create(const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISActionMoveC1EP17CXGSXmlReaderNode) extern uvria_CNISActionMove_carga *uvria_CNISActionMove_cria(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN16CNISActionSetPosC2EP17CXGSXmlReaderNode) extern uvria_CNISActionSetPos *uvria_CNISActionSetPos_cria(uvria_CNISActionSetPos *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISActionStopC2EP17CXGSXmlReaderNode) extern uvria_CNISActionStop *uvria_CNISActionStop_cria(uvria_CNISActionStop *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN18CNISActionPlayAnimC1EP17CXGSXmlReaderNode) extern uvria_CNISActionPlayAnim_carga *uvria_CNISActionPlayAnim_cria(uvria_CNISActionPlayAnim_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISActionHideC2EP17CXGSXmlReaderNode) extern uvria_CNISActionHide *uvria_CNISActionHide_cria(uvria_CNISActionHide *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISActionWaitC1EP17CXGSXmlReaderNode) extern uvria_CNISActionWait *uvria_CNISActionWait_cria(uvria_CNISActionWait *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN15CNISActionHappyC2EP17CXGSXmlReaderNode) extern uvria_CNISActionHappy *uvria_CNISActionHappy_cria(uvria_CNISActionHappy *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN13CNISActionSadC1EP17CXGSXmlReaderNode) extern uvria_CNISActionSad *uvria_CNISActionSad_cria(uvria_CNISActionSad *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN16CNISActionFollowC1EP17CXGSXmlReaderNode) extern uvria_CNISActionFollow *uvria_CNISActionFollow_cria(uvria_CNISActionFollow *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN14CNISActionIdleC1EP17CXGSXmlReaderNode) extern uvria_CNISActionIdle *uvria_CNISActionIdle_cria(uvria_CNISActionIdle *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN25CNISActionSetFormationPosC2EP17CXGSXmlReaderNode) extern uvria_CNISActionSetFormationPos_carga *uvria_CNISActionSetFormationPos_cria(uvria_CNISActionSetFormationPos_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN22CNISActionWalkWithBallC2EP17CXGSXmlReaderNode) extern uvria_CNISActionWalkWithBall *uvria_CNISActionWalkWithBall_cria(uvria_CNISActionWalkWithBall *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN23CNISActionManagerFollowC1EP17CXGSXmlReaderNode) extern uvria_CNISActionManagerFollow_carga *uvria_CNISActionManagerFollow_cria(uvria_CNISActionManagerFollow_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN17CNISActionFakeSubC1EP17CXGSXmlReaderNode) extern uvria_CNISActionFakeSub *uvria_CNISActionFakeSub_cria(uvria_CNISActionFakeSub *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN20CNISActionPickUpBallC1EP17CXGSXmlReaderNode) extern uvria_CNISActionPickUpBall_carga *uvria_CNISActionPickUpBall_cria(uvria_CNISActionPickUpBall_carga *este, const uvria_CXGSXmlReaderNode *no);
UVRIA_JOGO(_ZN21CNISActionPutBallDownC1EP17CXGSXmlReaderNode) extern uvria_CNISActionPutBallDown_carga *uvria_CNISActionPutBallDown_cria(uvria_CNISActionPutBallDown_carga *este, const uvria_CXGSXmlReaderNode *no);
#define UVRIA_FAZ(classe) return &uvria_##classe##_cria(uvria_NISMem_Malloc(sizeof *uvria_##classe##_cria(NULL, NULL)), no)->acao
static uvria_CNISAction *faz_acao(const char *nome, const uvria_CXGSXmlReaderNode *no)
{
    if (!strcmp(nome, "MOVE")) UVRIA_FAZ(CNISActionMove);
    if (!strcmp(nome, "SETPOS")) UVRIA_FAZ(CNISActionSetPos);
    if (!strcmp(nome, "STOP")) UVRIA_FAZ(CNISActionStop);
    if (!strcmp(nome, "PLAYANIM")) UVRIA_FAZ(CNISActionPlayAnim);
    if (!strcmp(nome, "HIDE")) UVRIA_FAZ(CNISActionHide);
    if (!strcmp(nome, "WAIT")) UVRIA_FAZ(CNISActionWait);
    if (!strcmp(nome, "HAPPY")) UVRIA_FAZ(CNISActionHappy);
    if (!strcmp(nome, "SAD")) UVRIA_FAZ(CNISActionSad);
    if (!strcmp(nome, "FOLLOW")) UVRIA_FAZ(CNISActionFollow);
    if (!strcmp(nome, "IDLE")) UVRIA_FAZ(CNISActionIdle);
    if (!strcmp(nome, "SETFORMATIONPOS")) UVRIA_FAZ(CNISActionSetFormationPos);
    if (!strcmp(nome, "WALKWITHBALL")) UVRIA_FAZ(CNISActionWalkWithBall);
    if (!strcmp(nome, "MANAGERFOLLOW")) UVRIA_FAZ(CNISActionManagerFollow);
    if (!strcmp(nome, "SUBPLAYER")) UVRIA_FAZ(CNISActionFakeSub);
    if (!strcmp(nome, "PICKUPBALL")) UVRIA_FAZ(CNISActionPickUpBall);
    if (!strcmp(nome, "PUTDOWNBALL")) UVRIA_FAZ(CNISActionPutBallDown);
    return NULL;
}
/* _ZN10CNISAction6CreateEP17CXGSXmlReaderNode @002e3bdc
*/
uvria_CNISAction *uvria_CNISAction_Create(const uvria_CXGSXmlReaderNode *no)
{
    if (!uvria_CXGSXmlReaderNode_CountElement(no, "Action")) {
        uvria_NISError_Print(4, "You must specify an Action");
        return NULL;
    }
    uvria_CNISAction *acao = faz_acao(uvria_CXGSXmlReaderNode_GetText(no, "Action"), no);
    if (!acao) {
        uvria_NISError_Print(4, "Invalid action type MOVE, SETPOS, STOP, PLAYANIM, HIDE, WAIT, HAPPY, SAD, FOLLOW or BALL");
        return NULL;
    }
    return acao->atualiza_ao_iniciar ? acao : NULL;     /* aqui o campo ainda diz se o nó era válido */
}
/* _ZN10CNISAction16CreateActionListEP17CXGSXmlReaderNode @002e4030
*/
uvria_CNISAction *uvria_CNISAction_CreateActionList(const uvria_CXGSXmlReaderNode *no)
{
    int total = uvria_CXGSXmlReaderNode_CountElement(no, "NISAction");
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISAction");
    uvria_CNISAction *primeira = NULL, *ultima = NULL;
    for (int i = 0; i < total; i++) {
        uvria_CNISAction *acao = uvria_CNISAction_Create(&filho);
        if (!acao) {
            uvria_NISError_Print(4, "Invalid action type");
            return NULL;
        }
        if (ultima) ultima->proxima = acao;
        else primeira = acao;
        ultima = acao;
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "NISAction");
    }
    return primeira;
}
