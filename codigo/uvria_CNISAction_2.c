/* Ações dos jogadores numa cena: cada uma nasce de um nó <NISAction> do roteiro. */
#include "uvria_NISCarga.h"
#include "uvria_CNISAction_carga.h"
enum { UVRIA_ANIM_NENHUMA_NIS = 0x5fb };
UVRIA_JOGO(strtod) extern double uvria_strtod(const char *texto, char **fim);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil15IsStringANumberEPKc) extern bool uvria_CNISStringUtil_IsStringANumber(const char *texto);
UVRIA_JOGO(_ZN15CNISRelVariableC1Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_cria(uvria_CNISRelVariable *este);
UVRIA_JOGO(_ZN15CNISRelVariable4InitEPKc) extern int uvria_CNISRelVariable_Init(uvria_CNISRelVariable *este, const char *texto);
UVRIA_JOGO(_ZN13CNISDirectionC2Ev) extern uvria_CNISDirection *uvria_CNISDirection_cria(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN13CNISDirection4InitEPKc) extern int uvria_CNISDirection_Init(uvria_CNISDirection *este, const char *texto);
extern uvria_CNISAction *uvria_CNISAction_cria(uvria_CNISAction *este);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZTV10CNISAction) extern const void *const uvria_vt_CNISAction[];
UVRIA_JOGO(_ZTV17CNISActionFakeSub) extern const void *const uvria_vt_CNISActionFakeSub[];
UVRIA_JOGO(_ZTV16CNISActionFollow) extern const void *const uvria_vt_CNISActionFollow[];
UVRIA_JOGO(_ZTV15CNISActionHappy) extern const void *const uvria_vt_CNISActionHappy[];
UVRIA_JOGO(_ZTV14CNISActionHide) extern const void *const uvria_vt_CNISActionHide[];
UVRIA_JOGO(_ZTV14CNISActionIdle) extern const void *const uvria_vt_CNISActionIdle[];
UVRIA_JOGO(_ZTV23CNISActionManagerFollow) extern const void *const uvria_vt_CNISActionManagerFollow[];
UVRIA_JOGO(_ZTV14CNISActionMove) extern const void *const uvria_vt_CNISActionMove[];
UVRIA_JOGO(_ZTV20CNISActionPickUpBall) extern const void *const uvria_vt_CNISActionPickUpBall[];
UVRIA_JOGO(_ZTV18CNISActionPlayAnim) extern const void *const uvria_vt_CNISActionPlayAnim[];
UVRIA_JOGO(_ZTV21CNISActionPutBallDown) extern const void *const uvria_vt_CNISActionPutBallDown[];
UVRIA_JOGO(_ZTV13CNISActionSad) extern const void *const uvria_vt_CNISActionSad[];
UVRIA_JOGO(_ZTV25CNISActionSetFormationPos) extern const void *const uvria_vt_CNISActionSetFormationPos[];
UVRIA_JOGO(_ZTV16CNISActionSetPos) extern const void *const uvria_vt_CNISActionSetPos[];
UVRIA_JOGO(_ZTV14CNISActionStop) extern const void *const uvria_vt_CNISActionStop[];
UVRIA_JOGO(_ZTV14CNISActionWait) extern const void *const uvria_vt_CNISActionWait[];
UVRIA_JOGO(_ZTV22CNISActionWalkWithBall) extern const void *const uvria_vt_CNISActionWalkWithBall[];
extern void uvria_CNISActionMove_CreateTypeDest(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no);
extern void uvria_CNISActionMove_CreateTypeDirLen(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no);
static void veste(uvria_CNISAction *acao, const void *const *tabela)
{
    uvria_CNISAction_cria(acao);
    acao->vt = (const uvria_CNISAction_vt *)(tabela + 2);
}
static bool diz_sim(const char *texto) { return texto && !strcmp(texto, "true"); }
/* _ZN10CNISActionC2Ev @002e3b28 */
uvria_CNISAction *uvria_CNISAction_cria(uvria_CNISAction *este)
{
    este->vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISAction + 2);
    este->anterior = este->proxima = NULL;
    este->sequencia = NULL;
    este->tempo = 0;
    este->atualiza_ao_iniciar = 0;
    return este;
}
/* _ZN17CNISActionFakeSubC1EP17CXGSXmlReaderNode @002e4198
*/
uvria_CNISActionFakeSub *uvria_CNISActionFakeSub_cria(uvria_CNISActionFakeSub *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionFakeSub);
    este->acao.modo_inicial = 0;
    este->acao.modo_inicial = diz_sim(uvria_CXGSXmlReaderNode_GetText(no, "SubDone"));
    este->acao.atualiza_ao_iniciar = 1;
    return este;
}
/* _ZN16CNISActionFollowC1EP17CXGSXmlReaderNode @002e4390
*/
uvria_CNISActionFollow *uvria_CNISActionFollow_cria(uvria_CNISActionFollow *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionFollow);
    uvria_CNISRelVariable_cria(&este->alvo);
    este->destino = (uvria_TPoint){0, 0};
    este->urgencia = 0;
    bool tem_posicao = false, tem_tempo = false;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Pos");
    if (!t) uvria_NISError_Print(3, "Pos: not entered");
    else if (uvria_CNISRelVariable_Init(&este->alvo, t)) tem_posicao = true;
    else uvria_NISError_Print(4, "Pos: expression not valid");
    t = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    if (!t) uvria_NISError_Print(3, "Length: not entered");
    else if (!uvria_CNISStringUtil_IsStringANumber(t)) uvria_NISError_Print(4, "Length: not a number");
    else { este->urgencia = (int16_t)atoi(t); tem_tempo = true; }
    este->acao.atualiza_ao_iniciar = tem_posicao && tem_tempo;
    return este;
}
/* _ZN15CNISActionHappyC2EP17CXGSXmlReaderNode @002e4668 */
uvria_CNISActionHappy *uvria_CNISActionHappy_cria(uvria_CNISActionHappy *este, const uvria_CXGSXmlReaderNode *no)
{
    (void)no;
    veste(&este->acao, uvria_vt_CNISActionHappy);
    este->espera = -1;
    este->modo = 3;
    este->animacao = UVRIA_ANIM_NENHUMA_NIS;
    este->acao.atualiza_ao_iniciar = 1;
    return este;
}
/* _ZN14CNISActionHideC2EP17CXGSXmlReaderNode @002e49cc */
uvria_CNISActionHide *uvria_CNISActionHide_cria(uvria_CNISActionHide *este, const uvria_CXGSXmlReaderNode *no)
{
    (void)no;
    veste(&este->acao, uvria_vt_CNISActionHide);
    este->destino = (uvria_TPoint){0x3f0000, 0};
    este->acao.atualiza_ao_iniciar = 1;
    return este;
}
/* _ZN14CNISActionIdleC1EP17CXGSXmlReaderNode @002e4a5c */
uvria_CNISActionIdle *uvria_CNISActionIdle_cria(uvria_CNISActionIdle *este, const uvria_CXGSXmlReaderNode *no)
{
    (void)no;
    veste(&este->acao, uvria_vt_CNISActionIdle);
    este->acao.modo_inicial = 0;
    este->inicio_animacao = -1;
    este->animacao = 0;
    este->acao.atualiza_ao_iniciar = 1;
    return este;
}
/* _ZN23CNISActionManagerFollowC1EP17CXGSXmlReaderNode @002e4d40
*/
uvria_CNISActionManagerFollow_carga *uvria_CNISActionManagerFollow_cria(uvria_CNISActionManagerFollow_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionManagerFollow);
    este->duracao = 0;
    este->destino = (uvria_TPoint){0, 0};
    este->olha_bola = 1;
    este->gesticula = 0;
    este->canto_longe = este->canto_perto = 0;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    if (!t) { uvria_NISError_Print(4, "Length: not spcified"); return este; }
    este->acao.atualiza_ao_iniciar = 1;
    if (uvria_CNISStringUtil_IsStringANumber(t)) este->duracao = (uint16_t)atoi(t);
    return este;
}
/* _ZN14CNISActionMoveC1EP17CXGSXmlReaderNode @002e5194
*/
uvria_CNISActionMove_carga *uvria_CNISActionMove_cria(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionMove);
    uvria_CNISRelVariable_cria(&este->posicao);
    uvria_CNISDirection_cria(&este->direcao);
    uvria_CNISDirection_cria(&este->face);
    este->modo = (este->modo & 0xfc) | 2;
    este->urgencia = 0xff;
    este->duracao = este->rotacao = -1;
    este->distancia = 0;
    este->destino = (uvria_TPoint){0, 0};
    este->acao.atualiza_ao_iniciar = 1;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Type");
    if (!t) uvria_NISError_Print(4, "You must specify an action type");
    else if (!strcmp(t, "DEST")) uvria_CNISActionMove_CreateTypeDest(este, no);
    else if (!strcmp(t, "DIRECTION")) uvria_CNISActionMove_CreateTypeDirLen(este, no);
    else uvria_NISError_Print(4, "Invalid move action type DEST or DIRECTION");
    este->acao.atualiza_ao_iniciar = (este->modo & 3) != 2;
    return este;
}
static void le_direcao(uvria_CNISDirection *direcao, const uvria_CXGSXmlReaderNode *no, const char *nome, const char *erro)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, nome);
    if (t && !uvria_CNISDirection_Init(direcao, t)) uvria_NISError_Print(4, erro);
}
/* _ZN14CNISActionMove14CreateTypeDestEP17CXGSXmlReaderNode @002e5300
*/
void uvria_CNISActionMove_CreateTypeDest(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    bool tem_posicao = false, tem_tempo = false, tem_urgencia = false;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Pos");
    if (!t) uvria_NISError_Print(4, "Pos: not specified");
    else if (!uvria_CNISRelVariable_Init(&este->posicao, t)) uvria_NISError_Print(4, "Pos: expression not valid");
    else tem_posicao = true;
    le_direcao(&este->face, no, "Face", "Face: expression not valid");
    t = uvria_CXGSXmlReaderNode_GetText(no, "Time");
    if (t) {
        if (uvria_CNISStringUtil_IsStringANumber(t)) { este->duracao = (int16_t)atoi(t); tem_tempo = true; }
        else uvria_NISError_Print(4, "Time: not a number");
    }
    t = uvria_CXGSXmlReaderNode_GetText(no, "Urgency");
    if (t) {
        if (uvria_CNISStringUtil_IsStringANumber(t)) { este->urgencia = (uint8_t)atoi(t); tem_urgencia = true; }
        else uvria_NISError_Print(4, "Urgency: is not a number");
    }
    /* defeito da original: este aviso olha a posição, e não o tempo */
    if (!tem_urgencia && !tem_posicao) uvria_NISError_Print(4, "Time and Urgency: neither entered");
    if (tem_posicao && (tem_tempo || tem_urgencia)) este->modo &= 0xfc;
    else uvria_NISError_Print(4, "MoveDest: needs pos & time or urgency");
}
/* _ZN14CNISActionMove16CreateTypeDirLenEP17CXGSXmlReaderNode @002e5538
*/
void uvria_CNISActionMove_CreateTypeDirLen(uvria_CNISActionMove_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    bool tem_distancia = false, tem_tempo = false, tem_urgencia = false;
    le_direcao(&este->direcao, no, "Rotation", "Rotation: expression not valid");
    le_direcao(&este->face, no, "Face", "Face: expression not valid");
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Distance");
    if (!t) uvria_NISError_Print(4, "Distance: is not specify");
    else if (!uvria_CNISStringUtil_IsStringANumber(t)) uvria_NISError_Print(4, "Distance: is not a number");
    else { este->distancia = (uint16_t)((int32_t)(uvria_strtod(t, NULL) * 32768.0) / 1024); tem_distancia = true; }
    t = uvria_CXGSXmlReaderNode_GetText(no, "Time");
    if (t) {
        if (uvria_CNISStringUtil_IsStringANumber(t)) { este->duracao = (int16_t)atoi(t); tem_tempo = true; }
        else uvria_NISError_Print(4, "Time: is not a number");
    }
    t = uvria_CXGSXmlReaderNode_GetText(no, "Urgency");
    if (t) {
        if (uvria_CNISStringUtil_IsStringANumber(t)) {
            este->urgencia = (uint8_t)atoi(t);
            tem_urgencia = true;
            if (este->urgencia > 10) uvria_NISError_Print(4, "Urgency: is < 0 or > 10");
        } else uvria_NISError_Print(4, "Urgency: is not a number");
    }
    if (tem_distancia && (tem_tempo || tem_urgencia)) este->modo = (este->modo & 0xfc) | 1;
    else uvria_NISError_Print(4, "MoveDirection: needs rot & dist & time or urgency");
}
/* Animação obrigatória e posição opcional, comuns a pegar e largar a bola. */
static bool le_anim_e_posicao(uint32_t *animacao, uvria_CNISRelVariable *posicao, const uvria_CXGSXmlReaderNode *no)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "AnimID");
    bool boa = t != NULL;
    if (t) *animacao = uvria_XGSHash(t);
    else uvria_NISError_Print(4, "AnimID: not spcified");
    t = uvria_CXGSXmlReaderNode_GetText(no, "Pos");
    if (t && !uvria_CNISRelVariable_Init(posicao, t)) { uvria_NISError_Print(4, "Pos: not valid!"); boa = false; }
    return boa;
}
/* _ZN20CNISActionPickUpBallC1EP17CXGSXmlReaderNode @002e5be8
*/
uvria_CNISActionPickUpBall_carga *uvria_CNISActionPickUpBall_cria(uvria_CNISActionPickUpBall_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionPickUpBall);
    uvria_CNISRelVariable_cria(&este->posicao);
    este->destino = (uvria_TPoint){0, 0};
    este->iniciou = 0;
    este->animacao = 0;
    este->id_animacao = 0;
    uvria_CXGSXmlReaderNode_GetText(no, "Type");
    este->acao.atualiza_ao_iniciar = le_anim_e_posicao(&este->id_animacao, &este->posicao, no);
    return este;
}
/* Número opcional: fica como está se não veio. Devolve falso se veio e não é número. */
static bool le_numero(int16_t *sai, const uvria_CXGSXmlReaderNode *no, const char *nome, const char *erro)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, nome);
    if (!t) return true;
    if (!uvria_CNISStringUtil_IsStringANumber(t)) { uvria_NISError_Print(4, erro); return false; }
    *sai = (int16_t)atoi(t);
    return true;
}
/* _ZN18CNISActionPlayAnimC1EP17CXGSXmlReaderNode @002e60d8
*/
uvria_CNISActionPlayAnim_carga *uvria_CNISActionPlayAnim_cria(uvria_CNISActionPlayAnim_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionPlayAnim);
    este->animacao = 0;
    este->limite = -1;
    este->cache = -1;
    este->animacao_atual = UVRIA_ANIM_NENHUMA_NIS;
    este->tocando = false;
    este->percentual = -1;
    este->modo = 2;
    uvria_CNISRelVariable_cria(&este->origem);
    uvria_CNISRelVariable_cria(&este->destino);
    este->quadro_impulso = este->duracao = -1;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "AnimID");
    if (t) este->animacao = uvria_XGSHash(t);
    t = uvria_CXGSXmlReaderNode_GetText(no, "AnimSpeedPC");
    if (t && uvria_CNISStringUtil_IsStringANumber(t)) este->percentual = (int8_t)atoi(t);
    bool boa = le_numero(&este->limite, no, "Length", "Length: not a number");
    t = uvria_CXGSXmlReaderNode_GetText(no, "Blend");
    if (t) {
        if (!strcmp("false", t)) este->modo = 0;
        else if (!strcmp("true", t)) este->modo = 1;
    }
    t = uvria_CXGSXmlReaderNode_GetText(no, "BallPosition");
    if (t) uvria_CNISRelVariable_Init(&este->origem, t);
    t = uvria_CXGSXmlReaderNode_GetText(no, "BallDestination");
    if (t) uvria_CNISRelVariable_Init(&este->destino, t);
    boa &= le_numero(&este->quadro_impulso, no, "BallFrame", "BallFrame: not a number");
    boa &= le_numero(&este->duracao, no, "BallNumberOfFrames", "BallNumberOfFrames: not a number");
    este->acao.atualiza_ao_iniciar = boa;
    return este;
}
/* _ZN21CNISActionPutBallDownC1EP17CXGSXmlReaderNode @002e67f4
*/
uvria_CNISActionPutBallDown_carga *uvria_CNISActionPutBallDown_cria(uvria_CNISActionPutBallDown_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionPutBallDown);
    uvria_CNISRelVariable_cria(&este->posicao);
    este->urgencia = 0;
    este->animacao = 0;
    este->iniciou = false;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Urgency");
    if (t) {
        if (uvria_CNISStringUtil_IsStringANumber(t)) {
            este->urgencia = (int8_t)atoi(t);
            if ((uint8_t)este->urgencia > 10) uvria_NISError_Print(4, "Urgency: is < 0 or > 10");
        } else uvria_NISError_Print(4, "Urgency: is not a number");
    }
    este->acao.atualiza_ao_iniciar = le_anim_e_posicao(&este->animacao, &este->posicao, no);
    return este;
}
/* _ZN13CNISActionSadC1EP17CXGSXmlReaderNode @002e6da4 */
uvria_CNISActionSad *uvria_CNISActionSad_cria(uvria_CNISActionSad *este, const uvria_CXGSXmlReaderNode *no)
{
    (void)no;
    veste(&este->acao, uvria_vt_CNISActionSad);
    este->espera = -1;
    este->animacao = UVRIA_ANIM_NENHUMA_NIS;
    este->modo = 3;
    este->acao.atualiza_ao_iniciar = 1;
    return este;
}
/* _ZN25CNISActionSetFormationPosC2EP17CXGSXmlReaderNode @002e70dc
*/
uvria_CNISActionSetFormationPos_carga *uvria_CNISActionSetFormationPos_cria(uvria_CNISActionSetFormationPos_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionSetFormationPos);
    este->acao.atualiza_ao_iniciar = 1;
    este->acao.modo_inicial = 0;
    este->troca_lados = false;
    if (diz_sim(uvria_CXGSXmlReaderNode_GetText(no, "MoveToPosition"))) este->acao.modo_inicial = 1;
    if (diz_sim(uvria_CXGSXmlReaderNode_GetText(no, "SwapSides"))) este->troca_lados = true;
    return este;
}
/* _ZN16CNISActionSetPosC2EP17CXGSXmlReaderNode @002e7320
*/
uvria_CNISActionSetPos *uvria_CNISActionSetPos_cria(uvria_CNISActionSetPos *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionSetPos);
    uvria_CNISRelVariable_cria(&este->coordenadas);
    uvria_CNISDirection_cria(&este->direcao);
    bool boa = false;
    este->posicao = (uvria_TPoint3D){0, 0, 0};
    este->rotacao = -1;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Pos");
    if (!t) uvria_NISError_Print(3, "Pos: not entered");
    else if (!uvria_CNISRelVariable_Init(&este->coordenadas, t)) uvria_NISError_Print(4, "Pos: expression not valid");
    else if (este->coordenadas.tipo != 1) uvria_NISError_Print(4, "Pos: not a vector");
    else boa = true;
    t = uvria_CXGSXmlReaderNode_GetText(no, "Face");
    if (!t) uvria_NISError_Print(4, "Face: not specified");
    else if (!uvria_CNISDirection_Init(&este->direcao, t)) { uvria_NISError_Print(4, "Face: expression not valid"); boa = false; }
    este->acao.atualiza_ao_iniciar = boa;
    return este;
}
/* _ZN14CNISActionStopC2EP17CXGSXmlReaderNode @002e769c
*/
uvria_CNISActionStop *uvria_CNISActionStop_cria(uvria_CNISActionStop *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionStop);
    uvria_CNISDirection_cria(&este->direcao);
    este->rotacao = -1;
    este->suaviza = 0;
    este->acao.atualiza_ao_iniciar = 1;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Face");
    if (t && !uvria_CNISDirection_Init(&este->direcao, t)) {
        uvria_NISError_Print(4, "Face expression not valid");
        este->acao.atualiza_ao_iniciar = 0;
    }
    if (diz_sim(uvria_CXGSXmlReaderNode_GetText(no, "Blend"))) este->suaviza = 1;
    return este;
}
/* _ZN14CNISActionWaitC1EP17CXGSXmlReaderNode @002e78fc
*/
uvria_CNISActionWait *uvria_CNISActionWait_cria(uvria_CNISActionWait *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionWait);
    este->espera = -1;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    este->acao.atualiza_ao_iniciar = t && uvria_CNISStringUtil_IsStringANumber(t);
    if (este->acao.atualiza_ao_iniciar) este->espera = (int16_t)atoi(t);
    else if (t) uvria_NISError_Print(4, "Length is not a number");
    else uvria_NISError_Print(3, "Length: missing");
    return este;
}
/* _ZN22CNISActionWalkWithBallC2EP17CXGSXmlReaderNode @002e7a30
*/
uvria_CNISActionWalkWithBall *uvria_CNISActionWalkWithBall_cria(uvria_CNISActionWalkWithBall *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISActionWalkWithBall);
    este->duracao = 0;
    este->acao.atualiza_ao_iniciar = 0;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Length");
    if (!t) uvria_NISError_Print(4, "Length: not found");
    else if (!uvria_CNISStringUtil_IsStringANumber(t)) uvria_NISError_Print(4, "Length: not a number");
    else {
        este->duracao = (int16_t)atoi(t);
        este->acao.atualiza_ao_iniciar = 1;
    }
    return este;
}
