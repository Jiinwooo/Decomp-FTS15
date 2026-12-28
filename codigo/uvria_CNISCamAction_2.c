/* Ações de câmera de uma cena: cada uma nasce de um nó do roteiro. */
#include "uvria_NISCarga.h"
#include "uvria_CNISCamAction_carga.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil15IsStringANumberEPKc) extern bool uvria_CNISStringUtil_IsStringANumber(const char *texto);
UVRIA_JOGO(_ZN15CNISRelVariableC1Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_cria(uvria_CNISRelVariable *este);
UVRIA_JOGO(_ZN15CNISRelVariable4InitEPKc) extern int uvria_CNISRelVariable_Init(uvria_CNISRelVariable *este, const char *texto);
UVRIA_JOGO(_ZN13CNISDirectionC2Ev) extern uvria_CNISDirection *uvria_CNISDirection_cria(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN13CNISDirection4InitEPKc) extern int uvria_CNISDirection_Init(uvria_CNISDirection *este, const char *texto);
UVRIA_JOGO(strtod) extern double uvria_strtod(const char *texto, char **fim);
extern uvria_CNISCamAction *uvria_CNISCamAction_cria(uvria_CNISCamAction *este);
UVRIA_JOGO(_ZN13CNISCamAction12ms_bX2CameraE) extern bool uvria_CNISCamAction_camera_dupla;
UVRIA_JOGO(_ZTV13CNISCamAction) extern const void *const uvria_vt_CNISCamAction[];
UVRIA_JOGO(_ZTV17CNISCamActionMove) extern const void *const uvria_vt_CNISCamActionMove[];
UVRIA_JOGO(_ZTV19CNISCamActionSetPos) extern const void *const uvria_vt_CNISCamActionSetPos[];
UVRIA_JOGO(_ZTV17CNISCamActionWait) extern const void *const uvria_vt_CNISCamActionWait[];
UVRIA_JOGO(_ZTV22CNISCamActionMoveBasic) extern const void *const uvria_vt_CNISCamActionMoveBasic[];
UVRIA_JOGO(_ZTV24CNISCamActionSetPosBasic) extern const void *const uvria_vt_CNISCamActionSetPosBasic[];
UVRIA_JOGO(_ZTV24CNISCamActionFollowBasic) extern const void *const uvria_vt_CNISCamActionFollowBasic[];
UVRIA_JOGO(_ZTV19CNISCamActionFollow) extern const void *const uvria_vt_CNISCamActionFollow[];
static void veste(uvria_CNISCamAction *acao, const void *const *tabela)
{
    uvria_CNISCamAction_cria(acao);
    acao->vt = (const uvria_CNISCamAction_vt *)(tabela + 2);
}
/* Número do roteiro. Sem ele, só é erro quando "falta" diz a mensagem. */
static bool le_numero(int16_t *sai, const uvria_CXGSXmlReaderNode *no, const char *nome, const char *errado, const char *falta, int tipo_falta)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, nome);
    if (t && uvria_CNISStringUtil_IsStringANumber(t)) { *sai = (int16_t)atoi(t); return true; }
    if (!t && !falta) return true;
    uvria_NISError_Print(t ? 4 : tipo_falta, t ? errado : falta);
    return false;
}
static bool le_duracao(int16_t *sai, const uvria_CXGSXmlReaderNode *no)
{
    return le_numero(sai, no, "Length", "Length: not a number", "Length: not entered", 3);
}
static bool le_ponto(uvria_CNISRelVariable *sai, const uvria_CXGSXmlReaderNode *no, const char *nome, const char *errado)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, nome);
    if (!t || uvria_CNISRelVariable_Init(sai, t) == 1) return true;
    uvria_NISError_Print(4, errado);
    return false;
}
static bool le_rotacao(uvria_CNISDirection *sai, const uvria_CXGSXmlReaderNode *no, const char *errado)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Rotation");
    if (!t || uvria_CNISDirection_Init(sai, t)) return true;
    uvria_NISError_Print(4, errado);
    return false;
}
static bool le_porcentagem(uint8_t *sai, const uvria_CXGSXmlReaderNode *no, const char *errado, const char *falta)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "DistancePC");
    if (!t) {
        if (falta) uvria_NISError_Print(3, falta);
        return !falta;
    }
    if (uvria_CNISStringUtil_IsStringANumber(t)) {
        *sai = (uint8_t)atoi(t);
        if (*sai <= 100) return true;
        errado = "DistancePC: not in the range 0-100";
    }
    uvria_NISError_Print(4, errado);
    return false;
}
static bool tem_sim(const uvria_CXGSXmlReaderNode *no)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Smooth");
    return t && !strcmp(t, "true");
}
/* A altura do roteiro só vale com a câmera dupla. */
static const char *le_altura(const uvria_CXGSXmlReaderNode *no)
{
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Height");
    return t && uvria_CNISCamAction_camera_dupla && uvria_CNISStringUtil_IsStringANumber(t) ? t : NULL;
}
/* _ZN13CNISCamActionC2Ev @002e7c44 */
uvria_CNISCamAction *uvria_CNISCamAction_cria(uvria_CNISCamAction *este)
{
    este->vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamAction + 2);
    este->cena = NULL;
    este->tempo = 0;
    este->valida = 0;
    este->seguinte = este->anterior = NULL;
    return este;
}
/* _ZN19CNISCamActionFollowC2EP17CXGSXmlReaderNode @002e7f3c
*/
uvria_CNISCamActionFollow_carga *uvria_CNISCamActionFollow_cria(uvria_CNISCamActionFollow_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionFollow);
    uvria_CNISRelVariable_cria(&este->posicao);
    uvria_CNISRelVariable_cria(&este->alvo);
    este->tremor = 0;
    este->contagem = 0;
    este->duracao = este->distancia = 0;
    este->suave = 0;
    este->distancia_inicio = 0;
    este->periodo = 16;
    bool boa = le_ponto(&este->posicao, no, "Pos", "Pos: not a vector");
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Target");
    if (!t) { uvria_NISError_Print(3, "Target: not entered"); boa = false; }
    else if (uvria_CNISRelVariable_Init(&este->alvo, t) != 1) { uvria_NISError_Print(4, "Target: not a vector"); boa = false; }
    boa &= le_numero(&este->distancia, no, "FOV", "FOV: not a number", NULL, 0);
    boa &= le_duracao(&este->duracao, no);
    t = uvria_CXGSXmlReaderNode_GetText(no, "Smooth");
    if (t && strcmp(t, "true")) este->suave = 1;        /* defeito da original: aqui "true" desliga */
    le_numero((int16_t *)&este->tremor, no, "Shake", "Shake: not a number", NULL, 0);
    este->acao.valida = boa;
    return este;
}
/* _ZN24CNISCamActionFollowBasicC1EP17CXGSXmlReaderNode @002e8578
*/
uvria_CNISCamActionFollowBasic_carga *uvria_CNISCamActionFollowBasic_cria(uvria_CNISCamActionFollowBasic_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionFollowBasic);
    este->porcentagem = 0xff;
    este->distancia = -1;
    este->duracao = 0;
    este->afastamento[0] = este->afastamento[1] = este->rotacao[0] = este->rotacao[1] = este->altura_inicio = 0;
    este->altura = 0;
    este->distancia_inicio = este->distancia_fim = 0x200;
    este->suave = 0;
    este->alvo_inicio = (uvria_TPoint3D){0, 0, 0};
    uvria_CNISRelVariable_cria(&este->alvo);
    uvria_CNISDirection_cria(&este->direcao);
    bool boa = le_porcentagem(&este->porcentagem, no, "DistancePC: not a number", "DistancePC: not entered");
    boa &= le_rotacao(&este->direcao, no, "Rotation: not a number");
    boa &= le_numero(&este->duracao, no, "Length", "Length is not a number", "You did not specify a Length", 4);
    boa &= le_numero(&este->distancia, no, "FOV", "FOV: not a number", NULL, 0);
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Target");
    if (t && !uvria_CNISRelVariable_Init(&este->alvo, t)) { uvria_NISError_Print(4, "Target expression not valid"); boa = false; }
    if (!t || este->alvo.tipo != 1) {
        uvria_NISError_Print(4, t ? "Target is not a vector" : "You did not specify a Target");
        boa = false;
    }
    t = le_altura(no);
    este->altura = 0x60;
    if (t) {
        double altura = uvria_strtod(t, NULL) * 32768.0 * (1.0 / 1024);
        este->altura = altura > 0 ? (int32_t)altura : 0;
    }
    este->suave = 0;
    if (tem_sim(no)) este->suave = 1;
    este->acao.valida = boa;
    return este;
}
/* _ZN17CNISCamActionMoveC1EP17CXGSXmlReaderNode @002e8f4c
*/
uvria_CNISCamActionMove_carga *uvria_CNISCamActionMove_cria(uvria_CNISCamActionMove_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionMove);
    este->distancia = este->duracao = -1;
    este->distancia_inicio = este->distancia_fim = 0x200;
    este->suave = 0;
    este->contagem = 0;
    for (int i = 0; i < 4; i++) este->pontos[i] = (uvria_TPoint3D){0, 0, 0};
    este->tremor = 0;
    este->periodo = 16;
    uvria_CNISRelVariable_cria(&este->posicao);
    uvria_CNISRelVariable_cria(&este->alvo);
    bool boa = true, tem_posicao = false, tem_alvo = false;
    const char *t = uvria_CXGSXmlReaderNode_GetText(no, "Pos");
    if (t) {
        tem_posicao = true;
        if (uvria_CNISRelVariable_Init(&este->posicao, t) != 1) { uvria_NISError_Print(4, "Pos: not a vector"); boa = false; }
    }
    t = uvria_CXGSXmlReaderNode_GetText(no, "Target");
    if (t) {
        tem_alvo = true;
        if (uvria_CNISRelVariable_Init(&este->alvo, t) != 1) { uvria_NISError_Print(4, "Target: not a vector"); boa = false; }
    }
    boa &= le_numero(&este->distancia, no, "FOV", "FOV: not a number", NULL, 0);
    boa &= le_duracao(&este->duracao, no);
    if (tem_sim(no)) este->suave = 1;
    le_numero((int16_t *)&este->tremor, no, "Shake", "Shake: not a number", NULL, 0);
    este->acao.valida = boa && (tem_posicao || tem_alvo);
    return este;
}
/* _ZN22CNISCamActionMoveBasicC1EP17CXGSXmlReaderNode @002e9758
*/
uvria_CNISCamActionMoveBasic_carga *uvria_CNISCamActionMoveBasic_cria(uvria_CNISCamActionMoveBasic_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionMoveBasic);
    este->porcentagem = 0xff;
    este->duracao = 0;
    este->distancia = -1;
    este->afastamento[0] = este->afastamento[1] = este->rotacao[0] = este->rotacao[1] = este->altura_inicio = 0;
    este->altura = -1;
    este->suave = 0;
    este->distancia_inicio = este->distancia_fim = 0x200;
    este->posicoes[0] = este->posicoes[1] = (uvria_TPoint3D){0, 0, 0};
    uvria_CNISRelVariable_cria(&este->alvo);
    uvria_CNISDirection_cria(&este->direcao);
    bool boa = le_porcentagem(&este->porcentagem, no, "DistancePC: not valid", NULL);
    boa &= le_numero(&este->distancia, no, "FOV", "FOV: not a number", NULL, 0);
    boa &= le_rotacao(&este->direcao, no, "Rotation: not a number");
    boa &= le_duracao(&este->duracao, no);
    boa &= le_ponto(&este->alvo, no, "Target", "Target: not a vector");
    const char *t = le_altura(no);
    if (t) este->altura = (int32_t)(uvria_strtod(t, NULL) * 32768.0 * (1.0 / 1024));
    if (tem_sim(no)) este->suave = 1;
    este->acao.valida = boa;
    return este;
}
/* _ZN19CNISCamActionSetPosC2EP17CXGSXmlReaderNode @002ea148
*/
uvria_CNISCamActionSetPos_carga *uvria_CNISCamActionSetPos_cria(uvria_CNISCamActionSetPos_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionSetPos);
    uvria_CNISRelVariable_cria(&este->posicao);
    uvria_CNISRelVariable_cria(&este->alvo);
    este->distancia = -1;
    este->aplicada = 0;
    bool boa = le_ponto(&este->posicao, no, "Pos", "Pos: not a vector");
    boa &= le_ponto(&este->alvo, no, "Target", "Target: not a vector");
    boa &= le_numero(&este->distancia, no, "FOV", "FOV: not a number", NULL, 0);
    este->acao.valida = boa;
    return este;
}
/* _ZN24CNISCamActionSetPosBasicC2EP17CXGSXmlReaderNode @002ea5e4
*/
uvria_CNISCamActionSetPosBasic_carga *uvria_CNISCamActionSetPosBasic_cria(uvria_CNISCamActionSetPosBasic_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionSetPosBasic);
    este->porcentagem = 0xff;
    este->inclinacao = 0;
    este->altura = 0;
    este->distancia = este->afastamento = 0;
    este->aplicada = 0;
    este->rotacao = 0;
    uvria_CNISRelVariable_cria(&este->alvo);
    uvria_CNISDirection_cria(&este->direcao);
    bool boa = le_porcentagem(&este->porcentagem, no, "DistancePC: not a number", NULL);
    boa &= le_rotacao(&este->direcao, no, "Rotation: not valid");
    boa &= le_ponto(&este->alvo, no, "Target", "Target: not a vector");
    const char *t = le_altura(no);
    este->altura = t ? (float)uvria_strtod(t, NULL) : 3.0f;
    t = uvria_CXGSXmlReaderNode_GetText(no, "FOV");
    if (!t) este->distancia = -1;
    else if (uvria_CNISStringUtil_IsStringANumber(t)) este->distancia = (int16_t)atoi(t);
    else { uvria_NISError_Print(4, "FOV: not a number"); boa = false; }
    este->acao.valida = boa;
    return este;
}
/* _ZN17CNISCamActionWaitC2EP17CXGSXmlReaderNode @002eabbc
*/
uvria_CNISCamActionWait *uvria_CNISCamActionWait_cria(uvria_CNISCamActionWait *este, const uvria_CXGSXmlReaderNode *no)
{
    veste(&este->acao, uvria_vt_CNISCamActionWait);
    este->duracao = -1;
    if (le_duracao(&este->duracao, no)) este->acao.valida = 1;
    return este;
}
