/* Leitor de mensagens da carreira: botões de resposta, resumo do adversário e ficha do jogador negociado. */
#include "uvria_CFEEmailReader_13.h"
#include "uvria_CFEStatsBars.h"
#include "uvria_CTeamManagement.h"
#include "uvria_FTS2D.h"
#include "uvria_CFEPitch.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeason.h"

typedef struct {                    /* TTeamInfo: os três destaques do time e um texto */
    int32_t desconhecido_0;
    uvria_TPlayerInfo destaques[3];
    uvria_letra tatica[512];        /* 0x160 */
} uvria_TTeamInfo_13;
UVRIA_LAYOUT_FIXO(uvria_TTeamInfo_13, tatica, 0x160);
typedef struct {                    /* o contrato que fica no estado do jogador na carreira */
    uint8_t desconhecido_0[0x2c], temporadas, desconhecido_2d[3];
    int32_t salario;                /* 0x30 */
    bool quer_sair;                 /* 0x34 */
} uvria_EstadoJogador_13;
UVRIA_LAYOUT_FIXO(uvria_EstadoJogador_13, salario, 0x30);
typedef int32_t (*uvria_Avalia_13)(uvria_TPlayerInfo *);

UVRIA_JOGO(_ZN16CFESSeasonEmails14EmailConfirmCBEiPv) extern bool uvria_CFESSeasonEmails_EmailConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN16CFESSeasonEmails12EmailExtraCBEiPv) extern bool uvria_CFESSeasonEmails_EmailExtraCB(int32_t resposta, void *dados);
UVRIA_JOGO(g_pPlayerSimpleRatingFuncs) extern uvria_Avalia_13 uvria_g_pPlayerSimpleRatingFuncs[6];
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoJogador_13 *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t jogador);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP11CXGSTextureffff) extern void uvria_FTS2D_DrawTexScale(void *textura, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t b, int32_t c, int32_t d);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN16CFESSeasonEmails13EmailRejectCBEiPv) extern bool uvria_CFESSeasonEmails_EmailRejectCB(int32_t resposta, void *excluir);
UVRIA_JOGO(_ZN12CFEStatsBarsC2Eib) extern uvria_CFEStatsBars *uvria_CFEStatsBars_cria(uvria_CFEStatsBars *este,int32_t time,bool esquerda);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool gradiente,uint32_t borda,bool extra);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo,float largura,const uvria_letra *texto,...);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t posicao);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);
UVRIA_JOGO(g_iPlayerSimpleRatingStrings) extern const int32_t uvria_g_iPlayerSimpleRatingStrings[6];
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a,uint32_t b,float mistura);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_Z28FESU_GetContractLengthStringi) extern const uvria_letra *uvria_FESU_GetContractLengthString(int32_t duracao);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador,int32_t a,bool b);

UVRIA_JOGO(_ZN7CSeason14GetManagerNameEv) extern uvria_letra * uvria_CSeason_GetManagerName(void);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(g_iIncomeStrings) extern int32_t uvria_g_iIncomeStrings[7];
UVRIA_JOGO(_Z17FTS2D_DrawLineColffffjb) extern void uvria_FTS2D_DrawLineCol(float x,float y,float w,float h,uint32_t cor,bool opcao);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_Z19FESU_GetMonthString6EMonth) extern const uvria_letra *uvria_FESU_GetMonthString(int32_t mes);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_CTeam *uvria_CTeam_cria(uvria_CTeam *este);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(FS_iFormationPlayerPos) extern int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_Z16MCU_GetMatchType16ETournamentIndex) extern int32_t uvria_MCU_GetMatchType(int32_t indice);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern void uvria_FESU_GetTeamPositionText(uint16_t,uvria_letra *);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(g_pTrainingImageNames) extern const char *uvria_g_pTrainingImageNames[6];
UVRIA_JOGO(_Z17FEBU_CoachStatBoxfffi) extern void uvria_FEBU_CoachStatBox(float x,float y,float lado,int32_t nivel);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_Z24FESU_GetAgentClassString11EAgentClassb) extern const uvria_letra *uvria_FESU_GetAgentClassString(int32_t classe,bool abreviado);
UVRIA_JOGO(_Z29FESU_GetAgentClassDescription11EAgentClass) extern const uvria_letra *uvria_FESU_GetAgentClassDescription(int32_t classe);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float x);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float y);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t esquerda,int32_t topo,int32_t direita,int32_t fundo);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);

enum { TEXTO = 256, LINHA = 128 };

/* Título "Oferta por <jogador>" e a pergunta com o time e, se houver, o valor. */
static bool pergunta_oferta(const uvria_DadosEmail_13 *oferta, int32_t formato, bool com_valor, uvria_letra *titulo, uvria_letra *mensagem)
{
    int32_t time = oferta->time, valor = oferta->valor;
    uvria_TPlayerInfo ficha;
    if (uvria_CDataBase_GetPlayerInfo(&ficha, oferta->jogador, -2, true, NULL, -1) != 1) return false;
    uvria_xsnprintf(titulo, TEXTO, uvria_FTSstring(0x7fb), ficha.nomes[1]);
    const uvria_letra *texto = uvria_FTSstring(formato);
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, true, -1);
    if (com_valor) uvria_xsnprintf(mensagem, TEXTO, texto, nome, uvria_FESU_GetMoneyString(valor, -1, -1, -1, true), ficha.nomes[1]);
    else uvria_xsnprintf(mensagem, TEXTO, texto, nome, ficha.nomes[1]);
    return true;
}

static void pergunta_emprego(const uvria_DadosEmail_13 *emprego, int32_t formato, uvria_letra *titulo, uvria_letra *mensagem)
{
    uvria_xsnprintf(titulo, TEXTO, u"%s", uvria_FTSstring(0x871));
    const uvria_letra *texto = uvria_FTSstring(formato);
    uvria_xsnprintf(mensagem, TEXTO, texto, uvria_CDataBase_GetTeamName(emprego->jogador, 2, true, -1));
}

static bool apertou(uvria_CFEButton_13 *botao)
{
    return botao && botao->peca.vt->Process(&botao->peca);
}

/* _ZN14CFEEmailReader7ProcessEv @001e1bf0
 * : guarda: título e mensagem começam vazios. Na original ficavam com lixo se a ficha do jogador não viesse ou se o tipo não tivesse pergunta
 * (recusar uma mensagem de escalação, tipo 17, mostra texto sem valor na original; aqui sai vazio).

 * ret(uvria_FTSstring)@0x7fb=texto:Oferta~%s ret(uvria_FTSstring)@0x953,0x954=texto:%s~paga~%s~por~%s
 * ret(uvria_FTSstring)@0x955,0x956=texto:Ir~para~%s ret(uvria_FTSstring)@0x9e4=texto:%s~e~%s */
bool uvria_CFEEmailReader_Process(uvria_CFEEmailReader_13 *este)
{
    uvria_letra titulo[TEXTO] = {0}, mensagem[TEXTO] = {0};
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if (!este->email) return false;
    if (apertou(este->aceitar)) {
        switch (este->email->tipo) {
        case UVRIA_EMAIL_OFERTA: pergunta_oferta(este->email->dados, 0x953, true, titulo, mensagem); break;
        case UVRIA_EMAIL_EMPREGO: pergunta_emprego(este->email->dados, 0x955, titulo, mensagem); break;
        case UVRIA_EMAIL_SERVICO: case UVRIA_EMAIL_ESCALACAO: case UVRIA_EMAIL_BUSCA:
            uvria_CFESSeasonEmails_EmailConfirmCB(0, NULL);
            return false;
        }
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_EmailConfirmCB, NULL, 1, titulo, mensagem, 0, NULL, 0, 0x80, false);
    }
    if (apertou(este->recusar)) {
        switch (este->email->tipo) {
        case UVRIA_EMAIL_OFERTA: pergunta_oferta(este->email->dados, 0x954, true, titulo, mensagem); break;
        case UVRIA_EMAIL_EMPREGO: pergunta_emprego(este->email->dados, 0x956, titulo, mensagem); break;
        case UVRIA_EMAIL_SERVICO: uvria_CFESSeasonEmails_EmailRejectCB(0, (void *)1); return false;
        case UVRIA_EMAIL_BUSCA: return false;
        }
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_EmailRejectCB, (void *)1, 1, titulo, mensagem, 0, NULL, 0, 0x80, false);
    }
    if (apertou(este->extra) && este->email->tipo == UVRIA_EMAIL_OFERTA && pergunta_oferta(este->email->dados, 0x9e4, false, titulo, mensagem))
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_EmailExtraCB, NULL, 1, titulo, mensagem, 0, NULL, 0, 0x80, false);
    return false;
}

void uvria_CFEEmailReader_RenderTeamStats(uvria_CFEEmailReader_13 *este, uvria_TRect r, float *y, int32_t time, uvria_TTeamInfo_13 *info)
{
    (void)este;
    float x = r.x + 16.0f, w = r.largura - 32.0f;
    uvria_CFEStatsBars *barras = uvria_CFEStatsBars_cria(uvria_novo(sizeof *barras, 0, 0), time, true);
    uvria_CFEComponent_SetPosition(&barras->peca, r.x + 60.0f, *y + 2.0f, 0, NULL);
    uvria_CFEComponent_SetDrawDimensions(&barras->peca, r.largura - 101.0f, 40.0f);
    uvria_CFEComponent_SetTouchDimensions(&barras->peca, r.largura - 101.0f, 40.0f);
    uvria_FEBU_PanelBox_coordenadas(x, *y, w, 42.0f, 0xff404040u, false, 15, true);
    barras->peca.vt->Render(&barras->peca);
    uvria_Imagem_2d escudo;
    uvria_FETU_GetTeamLogo(&escudo, time, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, r.x + 20.0f, *y + 4.0f, 32.0f, 32.0f, UINT32_MAX);
    *y += 44.0f;
    if (info->tatica[0]) {
        uvria_XGSFont_SetColour(0xff242424u, 0);
        uvria_XGSFont_PrintWrapfUnicode(x, *y, 2, w, r.altura, u"%s", info->tatica);
        *y += uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w, info->tatica).y + 5.0f;
    }
    uvria_XGSFont_PrintWrapfUnicode(x, *y, 2, w, r.altura, u"%s", uvria_FTSstring(0x399));
    *y += uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w, uvria_FTSstring(0x399)).y + 5.0f;
    float linha = 0.0f;
    for (int32_t i = 0; i < 3; ++i) {
        uvria_TPlayerInfo ficha = info->destaques[i];
        uvria_letra texto[LINHA];
        uint32_t cor = uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)ficha.setor);
        uvria_FEBU_PanelBox_coordenadas(x, *y, 27.0f, 12.0f, cor, false, 15, true);
        uvria_FEBU_PanelBox_coordenadas(r.x + 43.0f, *y, r.largura - 76.0f, 12.0f, uvria_XGSColour_AddPercentileAlpha(cor, 0.6f), false, 15, true);
        uvria_XGSFont_SetColour(UINT32_MAX, 0);
        uvria_XGSFont_SetAlign(1);
        uvria_xsprintf_c(texto, "%s", uvria_FESU_GetPlayerPosString(ficha.posicao));
        uvria_XGSFont_PrintWrapfUnicode(r.x + 40.0f, *y, 2, w, r.altura, u"%s", texto);
        uvria_PU_GetPlayerRating_ficha(&ficha);
        uvria_xsprintf_c(texto, "%s", ficha.nomes[1]);
        uvria_XGSFont_SetColour(0xff242424u, 0);
        uvria_XGSFont_SetAlign(0);
        uvria_XGSFont_PrintWrapfUnicode(r.x + 45.0f, *y, 2, w, r.altura, u"%s", texto);
        uvria_FEBU_RatingBox(r.x + r.largura - 32.0f, *y - 2.0f, 15.0f, 15.0f, 0xff303030u);
        uvria_XGSFont_SetColour(UINT32_MAX, 0);
        uvria_xsnprintf(texto, LINHA, u"%i", uvria_PU_GetPlayerRating_ficha(&ficha));
        uvria_XGSFont_PrintWrapfUnicode(r.x + r.largura - 30.0f, *y, 2, w, r.altura, u"%s", texto);
        linha = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w, texto).y;
        *y += linha + 4.0f;
    }
    *y += linha;
    barras->peca.vt->destroi_e_apaga(&barras->peca);
}

/* Um texto que se aperta para caber na largura. */
static void escreve(float x, float y, uvria_letra *texto, int32_t largura)
{
    uvria_FESU_SetFontScaleForWidth(texto, largura, -1.0f);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
}

/* As seis notas do jogador, em duas colunas de três. */
static void escreve_notas(uvria_TPlayerInfo *ficha, float x, float y, float largura)
{
    int32_t coluna = (int32_t)((largura - 92.0f) * 0.5f - 5.0f), topo = (int32_t)(y + 29.0f), esquerda = (int32_t)(x + 92.0f);
    for (int32_t i = 0; i < 6; ++i) {
        uvria_letra texto[LINHA];
        int32_t nota = uvria_g_pPlayerSimpleRatingFuncs[i](ficha);
        uvria_xsnprintf(texto, LINHA, u"%s:", uvria_FTSstring(uvria_g_iPlayerSimpleRatingStrings[i]));
        int32_t cx = i / 3 * coluna + esquerda;
        float cy = (float)(i % 3 * 13 + topo);
        escreve((float)cx, cy, texto, coluna / 2 + 10);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
        uvria_XGSFont_PrintfUnicode((float)(coluna / 2 + 12 + cx), cy, u"%i", nota);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
    }
}

/* _ZN14CFEEmailReader16RenderPlayerInfoERf5TRect11TPlayerInfo @001e6f24
*/
void uvria_CFEEmailReader_RenderPlayerInfo(uvria_CFEEmailReader_13 *este, float *y, uvria_TRect r, uvria_TPlayerInfo ficha)
{
    uvria_letra texto[LINHA];
    float x = r.x + 15.0f, w = r.largura - 30.0f;
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    uvria_FTS2D_DrawRectCol(x, *y, w, 72.0f, 0xff969696u);
    uvria_FTS2D_DrawRectCol(x, *y, w, 26.0f, 0xff303030u);
    uvria_FTS2D_DrawRectCol(x, *y, 72.0f, 72.0f, 0xff303030u);
    uint32_t cor = uvria_XMixCol(uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)ficha.setor), 0xff303030u, 0.2f);
    uvria_FTS2D_DrawRectCol(x, *y + 71.0f, w, 18.0f, cor);
    if (este->retrato) uvria_FTS2D_DrawTexScale(este->retrato, r.x + 16.0f + 3.0f, *y + 4.0f, 64.0f, 64.0f);
    uvria_XGSFont_SetAlign(0);
    escreve_notas(&ficha, r.x, *y, r.largura);

    const uvria_EstadoJogador_13 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), ficha.id);
    uvria_XGSFont_SetAlign(0);
    int32_t cabe = (int32_t)(r.largura - 112.0f);
    const uvria_letra *rotulo = uvria_FTSstring(0x7dd);
    uvria_xsnprintf(texto, LINHA, u"%s: %s", rotulo, estado ? uvria_FESU_GetContractLengthString(estado->temporadas) : uvria_FTSstring(0x717));
    escreve(r.x + 91.0f, *y + 2.0f, texto, cabe);
    rotulo = uvria_FTSstring(0x7d5);
    uvria_xsnprintf(texto, LINHA, u"%s: %s", rotulo, estado ? uvria_FESU_GetMoneyString(estado->salario, -1, -1, -1, true) : uvria_FTSstring(0x717));
    escreve(r.x + 91.0f, *y + 12.0f, texto, cabe);

    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFontScale(1.0f, -1.0f);
    uvria_FESU_SetFont(1);
    uvria_FESU_GetPlayerName(texto, &ficha, 300.0f);
    float metade = (r.largura - 32.0f) * 0.5f;
    escreve(r.x + 18.0f + 25.0f, *y + 74.0f, texto, (int32_t)(metade - 25.0f));
    float base = *y + 74.0f;
    uvria_XGSFont_PrintfUnicode(r.x + 18.0f, base, u"%s", uvria_FESU_GetPlayerPosString(ficha.desconhecido_54[0]));
    uvria_XGSFont_SetAlign(1);
    rotulo = uvria_FTSstring(0x244);
    uvria_xsnprintf(texto, LINHA, u"%s: %s", rotulo, uvria_FESU_GetMoneyString(uvria_CCompFinance_GetPlayerValue(&ficha, -1, false), -1, -1, -1, true));
    escreve(r.x + r.largura - 19.0f, *y + 74.0f, texto, (int32_t)(metade - 10.0f));
    *y += 105.0f;
}

/* ---- desenho da mensagem inteira: os anexos, um tipo para cada assunto ---- */
enum { UVRIA_IDIOMA_5 = 5, UVRIA_IDIOMA_6 = 6, UVRIA_IDIOMA_8 = 8 };     /* idiomas em que a frase troca a ordem dos dados */
#define UVRIA_PRETO 0xff242424u
#define UVRIA_AZUL 0xff8caaffu
#define UVRIA_FAIXA 0xffe6293bu
#define UVRIA_VERDE 0xff008000u
#define UVRIA_VERMELHO 0xffff0000u
#define UVRIA_BOTAO 0xff1c619fu
#define UVRIA_BRANCO 0xffffffffu

typedef struct { int32_t data, de, para, jogador, valor, situacao; } uvria_Negocio_13;
typedef struct { int32_t quantos; uvria_Negocio_13 negocios[16]; } uvria_AnexoNegocios_13;          /* tipos 7 e 8 */
typedef struct {                                                                                    /* tipo 1 */
    uvria_letra texto[256], fim[256]; uint8_t quantos, desconhecido_401[3]; int32_t times[32];
} uvria_AnexoTimes_13;
UVRIA_LAYOUT_FIXO(uvria_AnexoTimes_13, times, 0x404);
typedef struct { uvria_TPlayerInfo ficha; uvria_letra texto[256]; } uvria_AnexoJogador_13;           /* tipo 2 */
typedef struct { int32_t receitas[7], despesas[6], saldo; } uvria_AnexoContas_13;                   /* tipo 4 */
typedef struct { int32_t mes, formacao; uint8_t desconhecido_8[0x34 - 8]; int32_t times[11]; } uvria_AnexoSelecao_13;    /* tipo 6 */
typedef struct {                                                                                    /* tipo 11 */
    uvria_TPlayerInfo ficha; uint8_t temporadas, desconhecido_75[7], renovou;
} uvria_AnexoContrato_13;
UVRIA_LAYOUT_FIXO(uvria_AnexoContrato_13, renovou, 0x7c);
typedef struct {                                                                                    /* tipo 14 */
    uvria_letra texto[64], tatica[512]; int32_t torneio, time; uvria_TPlayerInfo destaques[3];
} uvria_AnexoTorneio_13;
UVRIA_LAYOUT_FIXO(uvria_AnexoTorneio_13, torneio, 0x480);
UVRIA_LAYOUT_FIXO(uvria_AnexoTorneio_13, destaques, 0x488);
typedef struct { uvria_letra textos[4][64]; int32_t torneio; } uvria_AnexoPremio_13;                 /* tipo 15 */
UVRIA_LAYOUT_FIXO(uvria_AnexoPremio_13, torneio, 0x200);
typedef struct { int32_t tipo, alvo, situacao; } uvria_Objetivo_13;                                 /* situação: 1 cumprido, 2 perdido */
typedef struct { uvria_Objetivo_13 itens[3]; uint8_t quantos, desconhecido_25[3]; } uvria_Objetivos_13;
UVRIA_TAMANHO_FIXO(uvria_Objetivos_13, 0x28);
/* No save os indicadores são bytes. O ARM compara com zero em 0x1e36fc (temporada) e 0x1e3df0 (à venda). */
typedef struct { uint8_t da_temporada, desconhecido_1[3]; uvria_Objetivos_13 listas[4]; } uvria_AnexoObjetivos_13;  /* tipo 16 */
UVRIA_LAYOUT_FIXO(uvria_AnexoObjetivos_13, listas[3].quantos, 0xa0);
typedef struct { int32_t desconhecido_0, valor; uint8_t a_venda, desconhecido_9[11]; } uvria_Achado_13;
typedef struct { uvria_TPlayerInfo fichas[32]; uvria_Achado_13 achados[32]; uvria_letra texto[64]; } uvria_AnexoBusca_13;    /* tipo 17 */
UVRIA_LAYOUT_FIXO(uvria_AnexoBusca_13, achados, 0xe80);
UVRIA_LAYOUT_FIXO(uvria_AnexoBusca_13, texto, 0x1100);

typedef struct { uint8_t desconhecido_0[0x14]; int32_t torneios[3][4][14]; uint8_t desconhecido_2b4[0x2e4 - 0x2b4]; } uvria_TemporadaTorneios_13;
UVRIA_TAMANHO_FIXO(uvria_TemporadaTorneios_13, 0x2e4);
typedef struct { uint8_t desconhecido_0[0x106], notas[6]; } uvria_Treinador_13;
typedef struct { uint8_t desconhecido_0[0x108]; int32_t classe; } uvria_Agente_13;
typedef struct { uvria_CFEComponent peca; int32_t time, estilo; float alfa; } uvria_Estrelas_13;
UVRIA_TAMANHO32(uvria_Estrelas_13, 0xb0);

UVRIA_JOGO(g_iExpensesStrings) extern int32_t uvria_g_iExpensesStrings[6];
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TemporadaTorneios_13 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern const uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino, const uvria_CDateInfo *data, bool completa);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton_13 *este, const uvria_letra *texto, float x, float y, float largura, float altura, uint32_t cor, bool a, bool b);
UVRIA_JOGO(_ZN9CFEButton16SetImageInButtonEPKc) extern void uvria_CFEButton_SetImageInButton(uvria_CFEButton_13 *este, const char *imagem);
UVRIA_JOGO(_ZN8CFEStarsC2Eiffif) extern uvria_Estrelas_13 *uvria_CFEStars_cria(uvria_Estrelas_13 *este, int32_t time, float x, float y, int32_t estilo, float alfa);
UVRIA_JOGO(_ZN8CFEStars6RenderEv) extern void uvria_CFEStars_Render(uvria_Estrelas_13 *este);
UVRIA_JOGO(_ZN8CFEPitchC1Ev) extern uvria_CFEPitch *uvria_CFEPitch_cria(uvria_CFEPitch *este);
UVRIA_JOGO(_ZN8CFEPitch5SetupEP5CTeamfbb) extern void uvria_CFEPitch_Setup(uvria_CFEPitch *este, uvria_CTeam *time, float largura, bool ativo, bool secundario);
UVRIA_JOGO(_ZN8CFEPitch17SetHighlightIndexEib) extern void uvria_CFEPitch_SetHighlightIndex(uvria_CFEPitch *este, int32_t indice, bool ativo);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, const void *personalizado, uvria_TPlayerInfo *jogadores);
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern const uvria_letra *uvria_CSeason_GetStadiumInfo(void);     /* a ficha do estádio começa pelo nome */
UVRIA_JOGO(_ZN7CSeason21GetTransferWindowInfoEv) extern uvria_JanelaTemporada *uvria_CSeason_GetTransferWindowInfo(void); /* começa por "aberta" */
UVRIA_JOGO(_ZN12CCompCoaches35GetAvailableCoachInfoFromExactIndexEi) extern const uvria_Treinador_13 *uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(void *este, int32_t indice);
UVRIA_JOGO(_ZN11CCompAgents21GetAvailableAgentInfoEi) extern const uvria_Agente_13 *uvria_CCompAgents_GetAvailableAgentInfo(void *este, int32_t indice);
UVRIA_JOGO(_Z29FESU_GetSeasonObjectiveStringP16TSeasonObjectivePw) extern void uvria_FESU_GetSeasonObjectiveString(const uvria_Objetivo_13 *objetivo, uvria_letra *texto);
UVRIA_JOGO(_Z30FESU_GetMonthlyObjectiveStringP17TMonthlyObjectivePw) extern void uvria_FESU_GetMonthlyObjectiveString(const uvria_Objetivo_13 *objetivo, uvria_letra *texto);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(const uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z19FETU_GetTrophyImageP6TImage13ETournamentID) extern bool uvria_FETU_GetTrophyImage(uvria_Imagem_2d *imagem, int32_t torneio);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(uvria_Imagem_2d *imagem, int32_t time, int32_t modo);
UVRIA_JOGO(_Z19MCU_IsInternational9ESeasonID) extern bool uvria_MCU_IsInternational(int32_t temporada);
UVRIA_JOGO(_ZN14CFEEmailReader22RenderTournementHeaderERf5TRect13ETournamentID) extern void uvria_CFEEmailReader_RenderTournementHeader(uvria_CFEEmailReader_13 *este, float *y, uvria_TRect r, int32_t torneio);

typedef struct {                    /* o que todas as partes do desenho usam */
    uvria_CFEEmailReader_13 *este;
    uvria_TRect r;                  /* o papel: sem a borda de 2 */
    float x, largura;               /* a coluna do texto */
    float y;                        /* onde vai a próxima linha */
    int32_t idioma;
} uvria_Papel_13;

/* Texto que quebra a linha. */
static void quebra(const uvria_Papel_13 *p, float x, float y, float altura, const uvria_letra *texto)
{
    uvria_XGSFont_PrintWrapfUnicode(x, y, 2, p->largura, altura, u"%s", texto);
}

/* A medida recebe o próprio texto como formato, como na original (ver RenderTeamStats). */
static float altura_de(float largura, const uvria_letra *texto)
{
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, texto).y;
}

/* Cópia por "%s" de char: na original não tem limite. Só recebe textos curtos (nome de torneio, valor, rótulo). */
static void copia_curta(uvria_letra *destino, const uvria_letra *texto)
{
    uvria_xsprintf_c(destino, "%s", texto);
}

static void botao(uvria_CFEButton_13 *b, int32_t rotulo, float x, float y, float largura, float altura)
{
    uvria_CFEButton_Setup(b, uvria_FTSstring(rotulo), x, y, largura, altura, UVRIA_BOTAO, false, false);
}

static void desenha_botao(uvria_CFEButton_13 *b)
{
    b->peca.vt->Render(&b->peca);
}

/* Recusar à esquerda e aceitar à direita, meio a meio. */
static void dois_botoes(uvria_Papel_13 *p, int32_t recusar, int32_t aceitar, float avanco)
{
    float metade = (p->r.largura - 6.0f) * 0.5f;
    botao(p->este->recusar, recusar, p->r.x + 2.0f, p->y, metade, 30.0f);
    botao(p->este->aceitar, aceitar, p->r.x + 4.0f + metade, p->y, metade, 30.0f);
    desenha_botao(p->este->aceitar);
    desenha_botao(p->este->recusar);
    p->y += avanco;
}

static void rotulo_azul(const uvria_Papel_13 *p, int32_t id)
{
    uvria_letra texto[TEXTO];
    uvria_XGSFont_SetColour(UVRIA_AZUL, 0);
    uvria_xsnprintf(texto, TEXTO, u"%s:", uvria_FTSstring(id));
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", texto);
}

/* Assunto, data, destinatário e remetente. */
static void cabecalho(uvria_Papel_13 *p, const uvria_Email_13 *email)
{
    uvria_letra data[TEXTO], texto[TEXTO];
    float coluna = p->r.x + 64.0f;
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetAlign(0);
    uvria_CDateInfo quando = email->data;
    uvria_FESU_GetDateString(data, &quando, true);
    p->y += 12.0f;
    rotulo_azul(p, 0x792);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    if (email->assunto) {
        uvria_FESU_SetFontScaleForWidth(email->assunto, (int32_t)(p->r.largura - (coluna - p->r.x) - 10.0f), -1.0f);
        uvria_XGSFont_PrintfUnicode(coluna, p->y, u"%s", email->assunto);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
    } else {
        uvria_XGSFont_PrintfUnicode(coluna, p->y, u"-");
    }
    p->y += 12.0f;
    rotulo_azul(p, 0x8c7);
    copia_curta(texto, uvria_FESU_GetDateString(data, &quando, false));
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(coluna, p->y, u"%s", texto);
    p->y += 12.0f;
    rotulo_azul(p, 0x8c8);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(coluna, p->y, u"%s", uvria_CSeason_GetManagerName());
    p->y += 12.0f;
    rotulo_azul(p, 0x793);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(coluna, p->y, u"%s", email->remetente);
}

/* Uma linha do histórico: escudo do destino (ou o sinal de sem clube), jogador, valor e o caminho. */
static void mostra_negocio(uvria_Papel_13 *p, const uvria_Negocio_13 *n)
{
    uvria_TPlayerInfo ficha;
    uvria_letra origem[TEXTO], destino[TEXTO], nome[TEXTO], texto[TEXTO];
    uvria_Imagem_2d imagem;
    if (uvria_CDataBase_GetPlayerInfo(&ficha, n->jogador, -2, true, NULL, -1) != 1) return;
    uvria_xstrlcpy(origem, n->de == -1 ? uvria_FTSstring(0x8dc) : uvria_CDataBase_GetTeamName(n->de, 2, true, -1), TEXTO);
    uvria_xstrlcpy(destino, n->para == -1 ? uvria_FTSstring(0x8dc) : uvria_CDataBase_GetTeamName(n->para, 2, true, -1), TEXTO);
    uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
    if (n->para == -1) {
        uvria_FETU_GetImage(&imagem, "fe_circle.png", false, -1, false, false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, p->x, p->y, 20.0f, 20.0f, 0xff808080u);
        uvria_FETU_GetImage(&imagem, "fe_icon_transfer.png", false, -1, false, false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, p->x + 2.0f, p->y + 2.0f, 16.0f, 16.0f, UVRIA_BRANCO);
    } else {
        uvria_FETU_GetTeamLogoThumb(&imagem, n->para, 3);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, p->x, p->y, 20.0f, 20.0f, UVRIA_BRANCO);
    }
    const uvria_letra *valor = n->valor == -1 ? uvria_FTSstring(0x852) : n->para == -1 ? uvria_FTSstring(0x9d9) : uvria_FESU_GetMoneyString(n->valor, -1, 1, -1, true);
    uvria_xsnprintf(texto, TEXTO, u"%s (%s)", nome, valor);
    uvria_FESU_SetFont(1);
    float x = p->x + 20.0f + 2.0f, w = p->largura - 20.0f + 2.0f;
    uvria_XGSFont_PrintWrapfUnicode(x, p->y, 2, w, 24.0f, u"%s", texto);
    p->y = altura_de(w, texto) + p->y;
    uvria_xsnprintf(texto, TEXTO, u"%s  >  %s", origem, destino);
    uvria_FESU_SetFont(0);
    uvria_XGSFont_PrintWrapfUnicode(x, p->y, 2, w, 24.0f, u"%s", texto);
    p->y += altura_de(w, texto) + 6.0f;
}

static void mostra_negocios(uvria_Papel_13 *p, const uvria_AnexoNegocios_13 *a, int32_t formato)
{
    uvria_letra texto[TEXTO];
    uvria_CSeason_GetTransferWindowInfo();
    const uvria_letra *frase = uvria_FTSstring(formato);
    uvria_xsnprintf(texto, TEXTO, frase, uvria_FESU_GetTournamentName_indice(0, false));
    quebra(p, p->x, p->y, 48.0f, texto);
    p->y += altura_de(p->largura, texto) + 16.0f;
    for (int32_t i = 0; i < a->quantos; ++i) mostra_negocio(p, &a->negocios[i]);
    p->y += 16.0f;
}

/* Texto, lista de times com estrelas e texto final. */
static void mostra_times(uvria_Papel_13 *p, const uvria_AnexoTimes_13 *a)
{
    quebra(p, p->x, p->y, p->r.altura, a->texto);
    p->y += altura_de(p->largura, a->texto) + 5.0f;
    for (int32_t i = 0; i < a->quantos; ++i) {
        uvria_Imagem_2d escudo;
        uvria_letra nome[TEXTO];
        uvria_Estrelas_13 estrelas;
        float w = p->r.largura - 80.0f;
        uvria_FETU_GetTeamLogo(&escudo, a->times[i], false, -1, -2, 3);
        uvria_FTS2D_DrawTexScale_imagem(&escudo, p->x, p->y, 24.0f, 24.0f);
        uvria_xsnprintf(nome, TEXTO, u"%s", uvria_CDataBase_GetTeamName(a->times[i], 2, true, -1));
        uvria_XGSFont_PrintWrapfUnicode(p->x + 24.0f + 3.0f, p->y + 6.0f, 2, w - 24.0f, p->r.altura, u"%s", nome);
        uvria_CFEStars_cria(&estrelas, a->times[i], p->r.x + p->r.largura - 80.0f, p->y + 10.0f, 1, -1.0f);
        uvria_CFEStars_Render(&estrelas);
        p->y += 26.0f;
        uvria_CFEComponent_destroi(&estrelas.peca);
    }
    p->y += 10.0f;
    quebra(p, p->x, p->y, p->r.altura, a->fim);
    p->y += altura_de(p->largura, a->fim) + 5.0f;
}

static int32_t mostra_conta(uvria_Papel_13 *p, int32_t valor, int32_t rotulo, uint32_t cor)
{
    if (valor == 0) return 0;
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", uvria_FTSstring(rotulo));
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_SetColour(cor, 0);
    uvria_XGSFont_PrintfUnicode(p->r.x + p->r.largura - 16.0f, p->y, u"%s", uvria_FESU_GetMoneyString(valor, -1, 2, -1, true));
    p->y += 12.0f;
    return valor;
}

/* Receitas e despesas do mês, o resultado e o saldo. */
static void mostra_contas(uvria_Papel_13 *p, const uvria_AnexoContas_13 *a)
{
    int32_t total = 0;
    uvria_XGSFont_SetAlign(0);
    quebra(p, p->x, p->y, 48.0f, uvria_FTSstring(0x7ce));
    float altura = altura_de(p->largura, uvria_FTSstring(0x7ce));
    p->y += 16.0f;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    p->y = altura + p->y;
    for (int32_t i = 0; i < 7; ++i) total += mostra_conta(p, a->receitas[i], uvria_g_iIncomeStrings[i], UVRIA_VERDE);
    for (int32_t i = 0; i < 6; ++i) total += mostra_conta(p, -a->despesas[i], uvria_g_iExpensesStrings[i], UVRIA_VERMELHO);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_FTS2D_DrawLineCol(p->x, p->y, p->largura, 0.0f, UVRIA_PRETO, true);
    p->y += 4.0f;
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", uvria_FTSstring(0x9bd));
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_SetColour(total < 0 ? UVRIA_VERMELHO : UVRIA_VERDE, 0);
    uvria_XGSFont_PrintfUnicode(p->r.x + p->r.largura - 16.0f, p->y, u"%s", uvria_FESU_GetMoneyString(total, -1, 2, -1, true));
    p->y = p->y + 16.0f + 16.0f;
    uvria_FTS2D_DrawLineCol(p->x, p->y, p->largura, 0.0f, UVRIA_PRETO, true);
    p->y += 4.0f;
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", uvria_FTSstring(0x9bc));
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_SetColour(a->saldo < 0 ? UVRIA_VERMELHO : UVRIA_PRETO, 0);
    uvria_XGSFont_PrintfUnicode(p->x + p->r.largura - 32.0f, p->y, u"%s", uvria_FESU_GetMoneyString(a->saldo, -1, -1, -1, true));
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    p->y += 32.0f;
}

/* Proposta por um jogador nosso: a frase, a ficha e os botões (com empréstimo ou contraproposta, três). */
static void mostra_oferta(uvria_Papel_13 *p, const uvria_DadosEmail_13 *a)
{
    uvria_CFEEmailReader_13 *este = p->este;
    uvria_TPlayerInfo ficha;
    uvria_letra texto[TEXTO], aviso[TEXTO];
    if (uvria_CDataBase_GetPlayerInfo(&ficha, a->jogador, -2, true, NULL, -1) != 1) return;
    const uvria_EstadoJogador_13 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), a->jogador);
    const uvria_letra *frase = uvria_FTSstring(a->salario ? 0x9e7 : 0x7fc);
    const uvria_letra *time = uvria_CDataBase_GetTeamName(a->time, 2, true, -1);
    const uvria_letra *valor = uvria_FESU_GetMoneyString(a->valor, -1, -1, -1, true);
    if (p->idioma == (a->salario ? UVRIA_IDIOMA_5 : UVRIA_IDIOMA_6)) uvria_xsnprintf(texto, TEXTO, frase, time, ficha.nomes[1], valor);
    else uvria_xsnprintf(texto, TEXTO, frase, time, valor, ficha.nomes[1]);
    if (estado && estado->quer_sair) {
        uvria_xsnprintf(aviso, TEXTO, uvria_FTSstring(0x9f7), ficha.nomes[1]);
        uvria_xsnprintf(texto, TEXTO, u"%s\n%s", texto, aviso);     /* em cima do próprio texto, como na original: o formatador anda letra a letra */
    }
    float w = este->painel.largura - 32.0f;
    uvria_XGSFont_PrintWrapfUnicode(este->painel.x + 16.0f, p->y, 2, w, 48.0f, u"%s", texto);
    p->y += altura_de(w, texto) + 5.0f;
    uvria_CFEEmailReader_RenderPlayerInfo(este, &p->y, p->r, ficha);
    p->y -= 10.0f;

    int32_t quantos = a->salario ? 2 : 3;
    float folga = (float)(quantos + 1), lado = (p->r.largura - (folga + folga)) / (float)quantos;
    botao(este->recusar, 0xa3f, p->r.x + 2.0f, p->y, lado, 20.0f);
    if (a->salario) este->extra = NULL;
    else botao(este->extra, 0xa3e, p->r.x + 4.0f + lado, p->y, lado, 20.0f);
    botao(este->aceitar, 0x37, p->r.x + p->r.largura - 2.0f - lado, p->y, lado, 20.0f);
    bool aberta = uvria_CSeason_GetTransferWindowInfo()->desconhecido_0 != 0;
    este->aceitar->habilitado = aberta;
    este->recusar->habilitado = aberta;
    if (este->extra) este->extra->habilitado = aberta;
    desenha_botao(este->aceitar);
    desenha_botao(este->recusar);
    if (este->extra) desenha_botao(este->extra);
    p->y += 28.0f;
}

/* Os onze da seleção do mês: um campo de mentira com eles e a lista com os clubes. */
static void mostra_selecao(uvria_Papel_13 *p, const uvria_AnexoSelecao_13 *a)
{
    uvria_letra texto[TEXTO];
    uvria_TPlayerInfo jogadores[11];
    uvria_CTeam time;
    if (a->mes == 4) {
        const uvria_letra *frase = uvria_FTSstring(0x835);
        uvria_xsnprintf(texto, TEXTO, frase, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(0)), false));
    } else {
        const uvria_letra *frase = uvria_FTSstring(0x829);
        if (p->idioma == UVRIA_IDIOMA_8) {
            const uvria_letra *mes = uvria_FESU_GetMonthString(a->mes);
            uvria_xsnprintf(texto, TEXTO, frase, mes, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(0)), false));
        } else {
            const uvria_letra *torneio = uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(0)), false);
            uvria_xsnprintf(texto, TEXTO, frase, torneio, uvria_FESU_GetMonthString(a->mes));
        }
    }
    quebra(p, p->x, p->y, 48.0f, texto);
    p->y += altura_de(p->largura, texto) + 16.0f;

    uvria_CTeamManagement *gestao = uvria_CTeamManagement_cria(uvria_novo(sizeof *gestao, 0, 0));
    uvria_CTeamManagement_SetDefaults(gestao, -2, 2, NULL, a, NULL);
    uvria_CTeam_cria(&time);
    uvria_CDataBase_ExpandTeam(&time, jogadores, NULL, -2, gestao, -1, false, 0);
    uvria_CFEPitch *campo = uvria_CFEPitch_cria(uvria_novo(sizeof *campo, 0, 0));
    uvria_CFEPitch_Setup(campo, &time, p->r.x - 64.0f, false, true);     /* a original manda o x, e não a largura */
    campo->mostrar_nota = false;
    uvria_CFEComponent_SetPosition(&campo->peca, p->r.x + 32.0f, p->y, 0, NULL);
    p->y += uvria_CFEComponent_GetDrawH(&campo->peca) + 16.0f;
    uvria_FESU_SetFont(0);
    int32_t esquerda = (int32_t)(p->r.x + 32.0f), coluna = (int32_t)(p->r.x + 55.0f);
    for (int32_t i = 0; i < time.total_jogadores; ++i) {
        const uvria_TPlayerInfo *jogador = &time.jogadores[i];
        uint32_t cor = uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)jogador->setor);
        uvria_FEBU_PanelBox_coordenadas((float)(esquerda - 1), p->y, 22.0f, 9.0f, cor, false, 15, true);
        uvria_FEBU_PanelBox_coordenadas((float)(coluna - 3), p->y, p->r.largura - 84.0f, 9.0f, uvria_XGSColour_AddPercentileAlpha(cor, 0.4f), false, 15, true);
        uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetPlayerPosString(uvria_FS_iFormationPlayerPos[a->formacao][i]));
        uvria_XGSFont_SetAlign(1);
        uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
        quebra(p, (float)(esquerda + 19), p->y, 48.0f, texto);
        uvria_xsnprintf(texto, TEXTO, u"%s (%s)", jogador->nomes[1], uvria_CDataBase_GetTeamName(a->times[i], 2, true, -1));
        uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(p->r.largura - 64.0f), -1.0f);
        uvria_XGSFont_SetAlign(0);
        uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
        quebra(p, (float)coluna, p->y, 48.0f, texto);
        altura_de(p->r.largura - 50.0f, texto);
        p->y += 10.0f;
        if (uvria_CSeason_GetUserTeamID() == a->times[i]) uvria_CFEPitch_SetHighlightIndex(campo, i, true);
    }
    campo->peca.vt->Render(&campo->peca);
    p->y += 16.0f;
    if (gestao) uvria_apaga(uvria_CTeamManagement_destroi(gestao));
    campo->peca.vt->destroi_e_apaga(&campo->peca);
    uvria_CTeam_destroi(&time);
}

/* As competições do clube que oferece o emprego, com a colocação na principal. */
static void mostra_competicoes(uvria_Papel_13 *p, const uvria_AnexoEmprego_13 *a)
{
    uvria_letra texto[TEXTO], colocacao[4];
    for (int32_t i = 0; i < 14; ++i) {
        if (i == 10) i = 11;
        uint32_t jogos = uvria_MCU_GetMatchType(i);
        if (!(a->torneios & jogos)) continue;
        int32_t torneio = uvria_MC_tSeasonInfo[a->temporada].torneios[a->pais][a->nivel][uvria_MCU_GetTournamentIndex(jogos)];
        if (torneio == -1) continue;
        if (torneio != a->torneio) {
            copia_curta(texto, uvria_FESU_GetTournamentName_id(torneio, false));
        } else if (a->colocacao == -1) {
            uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetTournamentName_id(torneio, false));
        } else {
            uvria_FESU_GetTeamPositionText((uint16_t)(a->colocacao + 1), colocacao);
            uvria_xsnprintf(texto, TEXTO, u"%s - %s", uvria_FESU_GetTournamentName_id(torneio, false), colocacao);
        }
        uvria_XGSFont_PrintWrapfUnicode(p->x, p->y, 2, p->r.largura * 0.5f, 48.0f, u"%s", texto);
        p->y = altura_de(p->largura, texto) + p->y;
    }
}

/* Proposta de emprego: escudo, competições, destaques do elenco e estádio. */
static void mostra_emprego(uvria_Papel_13 *p, const uvria_AnexoEmprego_13 *a)
{
    uvria_letra texto[TEXTO], nome[TEXTO];
    uvria_Imagem_2d escudo;
    float metade = p->r.largura * 0.5f, meio = p->r.x + (p->r.largura + 64.0f) * 0.5f;
    if (uvria_MCU_IsInternational(a->temporada) != 1 && a->colocacao != -1) {
        uvria_FESU_GetTeamPositionText((uint16_t)(a->colocacao + 1), nome);
        const uvria_letra *frase = uvria_FTSstring(0x872), *time = uvria_CDataBase_GetTeamName(a->time, 2, true, -1);
        uvria_xsnprintf(texto, TEXTO, frase, time, uvria_FESU_GetTournamentName_id(a->torneio, false));
    } else {
        const uvria_letra *frase = uvria_FTSstring(0x896);
        uvria_xsnprintf(texto, TEXTO, frase, uvria_CDataBase_GetTeamName(a->time, 2, true, -1));
    }
    quebra(p, p->x, p->y, 48.0f, texto);
    float altura = altura_de(p->largura, texto);
    uvria_FTS2D_DrawLineCol(p->x, altura + p->y + 5.0f, p->largura, 0.0f, 0xff404040u, false);
    p->y = altura + 10.0f + p->y;
    uvria_FESU_SetFont(1);
    uvria_FESU_Capitalize(texto, uvria_CDataBase_GetTeamName(a->time, 2, true, -1), TEXTO);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)metade, -1.0f);
    float nome_x = meio - (uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, metade, texto).x - 64.0f) * 0.5f;
    uvria_XGSFont_PrintWrapfUnicode(nome_x, p->y, 2, metade, 48.0f, u"%s", texto);
    uvria_FETU_GetTeamLogo(&escudo, a->time, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScale_imagem(&escudo, meio, p->y + 12.0f, 64.0f, 64.0f);
    copia_curta(texto, uvria_FTSstring(0x2a4));
    quebra(p, p->x, p->y, 48.0f, texto);
    p->y += altura_de(p->largura, texto) + 2.0f;
    uvria_FESU_SetFont(0);
    mostra_competicoes(p, a);
    p->y += 12.0f;
    uvria_FESU_SetFont(1);
    copia_curta(texto, uvria_FTSstring(0x9b1));
    quebra(p, p->x, p->y, 48.0f, texto);
    p->y += altura_de(p->largura, texto) + 2.0f;
    uvria_FESU_SetFont(0);
    for (int32_t i = 0; i < 4; ++i) {
        uvria_TPlayerInfo ficha = a->destaques[i];
        uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
        uvria_xsnprintf(texto, TEXTO, u"%s: %s", uvria_FTSstring(0x78 + i), nome);
        uvria_XGSFont_PrintWrapfUnicode(p->x, p->y, 2, metade, 48.0f, u"%s", texto);
        p->y = altura_de(p->largura, texto) + p->y;
    }
    uvria_FESU_SetFont(1);
    uvria_xsnprintf(texto, TEXTO, u"%s: %s", uvria_FTSstring(0x7ca), a->dinheiro);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)metade, -1.0f);
    nome_x = meio - (uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, p->r.largura, texto).x - 64.0f) * 0.5f;
    uvria_XGSFont_PrintWrapfUnicode(nome_x, p->y - 10.0f, 2, metade, 48.0f, u"%s", texto);
    uvria_FTS2D_DrawLineCol(p->x, p->y + 5.0f, p->largura, 0.0f, 0xff404040u, false);
    p->y = p->y + 10.0f + 19.0f;
    dois_botoes(p, 0xa3f, 0x37, 32.0f);
}

static void mostra_ficha(uvria_Papel_13 *p, const uvria_letra *texto, const uvria_TPlayerInfo *ficha)
{
    quebra(p, p->x, p->y, p->r.altura, texto);
    p->y += altura_de(p->largura, texto) + 10.0f;
    uvria_CFEEmailReader_RenderPlayerInfo(p->este, &p->y, p->r, *ficha);
}

/* Contrato renovado ou acabando: nome, temporadas e salário. */
static void mostra_contrato(uvria_Papel_13 *p, uvria_AnexoContrato_13 *a)
{
    uvria_letra texto[TEXTO], nome[TEXTO];
    const uvria_EstadoJogador_13 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), a->ficha.id);
    const uvria_letra *frase = uvria_FTSstring(a->renovou ? 0x815 : 0xa63);
    const uvria_letra *jogador = uvria_FESU_GetPlayerName(nome, &a->ficha, 300.0f);
    int32_t temporadas = a->temporadas;
    const uvria_letra *salario = uvria_FESU_GetMoneyString(estado ? estado->salario : 0, -1, -1, -1, true);
    if (p->idioma == UVRIA_IDIOMA_5 || p->idioma == UVRIA_IDIOMA_8) uvria_xsnprintf(texto, TEXTO, frase, jogador, salario, temporadas);
    else uvria_xsnprintf(texto, TEXTO, frase, jogador, temporadas, salario);
    mostra_ficha(p, texto, &a->ficha);
}

/* Um jogador que foi embora ou voltou. */
static void mostra_saida(uvria_Papel_13 *p, const uvria_AnexoSaida_13 *a)
{
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], texto[TEXTO];
    if (uvria_CDataBase_GetPlayerInfo(&ficha, a->jogador, -2, true, NULL, -1) != 1) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    if (a->saiu && a->dispensado) {
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0xa4d), nome);
    } else if (!a->saiu && a->time == -1) {
        const uvria_letra *frase = uvria_FTSstring(0x98e);
        uvria_xsnprintf(texto, TEXTO, frase, nome, uvria_FESU_GetMoneyString(a->valor, -1, -1, -1, true));
    } else {
        const uvria_letra *frase = uvria_FTSstring(!a->saiu ? 0x80b : a->de_volta ? 0x80f : 0x812);
        const uvria_letra *time = uvria_CDataBase_GetTeamName(a->time, 2, true, -1);
        uvria_xsnprintf(texto, TEXTO, frase, nome, time, uvria_FESU_GetMoneyString(a->valor, -1, -1, -1, true));
    }
    mostra_ficha(p, texto, &ficha);
}

/* Faixa vermelha com o título no meio. */
static void faixa_titulo(const uvria_Papel_13 *p)
{
    uvria_FTS2D_DrawRectCol(p->r.x, p->y, p->r.largura, 15.0f, UVRIA_FAIXA);
}

static void servico_estadio(uvria_Papel_13 *p, const uvria_AnexoServico_13 *a)
{
    const uvria_letra *estadio = uvria_CSeason_GetStadiumInfo();
    float meio = p->r.x + p->r.largura * 0.5f;
    faixa_titulo(p);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode(meio, p->y + 2.0f, u"%s", estadio);
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetAlign(0);
    p->y += 32.0f;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    quebra(p, meio, p->y, p->r.altura, a->texto);
    p->y += altura_de(p->largura, a->texto) + 16.0f;
}

static void servico_treinador(uvria_Papel_13 *p, const uvria_AnexoServico_13 *a)
{
    uvria_letra texto[TEXTO];
    float meio = p->r.x + p->r.largura * 0.5f;
    faixa_titulo(p);
    uvria_FTS2D_DrawRectCol(p->r.x, p->y + 17.0f, p->r.largura, 42.0f, 0xff303030u);
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_xsnprintf(texto, TEXTO, u"%s %s", uvria_FTSstring(0x950), a->titulo);
    uvria_XGSFont_PrintfUnicode(meio, p->y + 1.0f, u"%s", texto);
    uvria_XGSFont_SetAlign(0);
    p->y += 19.0f;
    const uvria_Treinador_13 *treinador = uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(uvria_CSeason_GetCoaches(), a->indice);
    altura_de(p->largura, uvria_FTSstring(0x950));
    int32_t x = (int32_t)(meio - 98.0f);
    for (int32_t i = 0; i < 6; ++i, x += 36) {
        uvria_Imagem_2d icone;
        uvria_FETU_GetImage(&icone, uvria_g_pTrainingImageNames[i], false, -1, false, false);
        uvria_FTS2D_DrawTexScale_imagem(&icone, (float)x, p->y, 16.0f, 16.0f);
        uvria_FEBU_CoachStatBox((float)x, p->y + 16.0f + 4.0f, 16.0f, treinador->notas[i]);
    }
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    p->y += 42.0f;
    uvria_FESU_SetFont(1);
    quebra(p, p->x, p->y, p->r.altura, a->texto);
    p->y += altura_de(p->largura, a->texto) + 16.0f;
}

/* "Rótulo: valor", com o valor verde ou vermelho. */
static void linha_dinheiro(uvria_Papel_13 *p, int32_t rotulo, int32_t valor)
{
    uvria_letra texto[TEXTO];
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_xsnprintf(texto, TEXTO, u"%s: ", uvria_FTSstring(rotulo));
    quebra(p, p->x, p->y, p->r.altura, texto);
    float x = p->x + uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, p->largura, texto).x + 2.0f;
    if (rotulo == 0x8b3) valor = uvria_CSeason_GetBalance();
    uvria_XGSFont_SetColour(valor > 0 ? UVRIA_VERDE : UVRIA_VERMELHO, 0);
    copia_curta(texto, uvria_FESU_GetMoneyString(valor, -1, -1, -1, true));
    quebra(p, x, p->y, p->r.altura, texto);
    p->y += altura_de(p->largura, texto) + 2.0f;
}

static void servico_investimento(uvria_Papel_13 *p, const uvria_AnexoServico_13 *a)
{
    uvria_letra texto[TEXTO];
    linha_dinheiro(p, 0x8b3, 0);
    linha_dinheiro(p, 0x8b4, a->indice);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    const uvria_letra *frase = uvria_FTSstring(0x89c);
    const uvria_letra *valor = uvria_FESU_GetMoneyString(uvria_CConfig_GetVar(0x9c) * 100, -1, -1, -1, true);
    if (p->idioma == UVRIA_IDIOMA_5 || p->idioma == UVRIA_IDIOMA_8) uvria_xsnprintf(texto, TEXTO, frase, 100, valor);
    else uvria_xsnprintf(texto, TEXTO, frase, valor, 100);
    quebra(p, p->x, p->y, p->r.altura, texto);
    p->y += altura_de(p->largura, texto) + 6.0f;
    uvria_FTS2D_DrawRectCol(p->x, p->y, p->largura, 1.0f, UVRIA_FAIXA);
    p->y += 5.0f;
    quebra(p, p->x, p->y, p->r.altura, a->texto);
    p->y += altura_de(p->largura, a->texto) + 16.0f;
}

static void servico_agente(uvria_Papel_13 *p, const uvria_AnexoServico_13 *a)
{
    uvria_letra texto[TEXTO];
    faixa_titulo(p);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode(p->r.x + p->r.largura * 0.5f, p->y + 1.0f, u"%s", a->titulo);
    p->y += 16.0f;
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_XGSFont_SetAlign(0);
    const uvria_Agente_13 *agente = uvria_CCompAgents_GetAvailableAgentInfo(uvria_CSeason_GetAgents(), a->indice);
    const uvria_letra *classe = uvria_FESU_GetAgentClassString(agente->classe, true);
    uvria_xsnprintf(texto, TEXTO, u"%s %s", classe, uvria_FTSstring(0x951));
    quebra(p, p->x, p->y, p->r.altura, texto);
    float altura = altura_de(p->largura, texto);
    uvria_FESU_SetFont(0);
    p->y = altura + 2.0f + p->y;
    quebra(p, p->x, p->y, p->r.altura, uvria_FESU_GetAgentClassDescription(agente->classe));
    p->y += altura_de(p->largura, uvria_FESU_GetAgentClassDescription(agente->classe)) + 2.0f;
    uvria_FTS2D_DrawRectCol(p->r.x, p->y, p->r.largura, 1.0f, UVRIA_FAIXA);
    p->y += 12.0f;
    uvria_FESU_SetFont(1);
    quebra(p, p->x, p->y, p->r.altura, a->texto);
    p->y += altura_de(p->largura, a->texto) + 16.0f;
}

static void mostra_servico(uvria_Papel_13 *p, const uvria_AnexoServico_13 *a)
{
    switch (a->servico) {
    case 0: servico_estadio(p, a); break;
    case 1: servico_treinador(p, a); break;
    case 2: servico_investimento(p, a); break;
    case 3: servico_agente(p, a); break;
    }
    p->y += 10.0f;
    dois_botoes(p, 0x766, 0x1a6, 45.0f);
}

/* Fim de torneio: o texto e o time campeão, ou outro texto. */
static void mostra_torneio(uvria_Papel_13 *p, const uvria_AnexoTorneio_13 *a)
{
    float meio = p->r.x + p->largura * 0.5f + 16.0f;
    uvria_CFEEmailReader_RenderTournementHeader(p->este, &p->y, p->r, a->torneio);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    quebra(p, meio, p->y, p->r.altura, a->texto);
    p->y += 23.0f;
    uvria_FTS2D_DrawLineCol(p->x, p->y - 4.0f, p->largura, 0.0f, UVRIA_FAIXA, false);
    if (a->time != -1) {
        uvria_TTeamInfo_13 info;
        for (int32_t i = 0; i < 3; ++i) info.destaques[i] = a->destaques[i];
        uvria_xsnprintf(info.tatica, 512, u"%s", a->tatica);
        uvria_CFEEmailReader_RenderTeamStats(p->este, p->r, &p->y, a->time, &info);
    } else {
        quebra(p, meio, p->y, p->r.altura, a->tatica);
        p->y += altura_de(p->largura, a->tatica) + 10.0f;
    }
}

/* Prêmio: a taça e três linhas de texto. */
static void mostra_premio(uvria_Papel_13 *p, const uvria_AnexoPremio_13 *a)
{
    uvria_Imagem_2d taca;
    float meio = p->r.x + p->r.largura * 0.5f, coluna = p->r.x + 18.0f;
    uvria_FTS2D_DrawRectCol(p->r.x, p->y + 4.0f, p->r.largura, 16.0f, UVRIA_FAIXA);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    uvria_FESU_SetFont(2);
    quebra(p, meio, p->y + 4.0f, p->r.altura, uvria_FTSstring(0x23d));
    p->y += 21.0f;
    float avanco = 3.0f;
    if (uvria_FETU_GetTrophyImage(&taca, a->torneio) == 1) {
        uvria_FTS2D_DrawTexScale_imagem(&taca, p->r.x + (p->r.largura - 70.0f) * 0.5f, p->y, 70.0f, 70.0f);
        avanco = 73.0f;
    }
    p->y = avanco + p->y;
    uvria_FTS2D_DrawRectCol(p->x, p->y, p->largura, 1.0f, UVRIA_FAIXA);
    p->y += 5.0f;
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    quebra(p, p->x, p->y, p->r.altura, a->textos[0]);
    p->y += altura_de(p->largura, a->textos[0]) + 4.0f;
    uvria_FTS2D_DrawRectCol(p->r.x, p->y, p->r.largura, 16.0f, UVRIA_FAIXA);
    uvria_FTS2D_DrawRectCol(p->x, p->y + 17.0f, p->largura, 1.0f, UVRIA_FAIXA);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    quebra(p, meio, p->y + 1.0f, p->r.altura, uvria_FTSstring(0x395));
    p->y += 22.0f;
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    quebra(p, coluna, p->y, p->r.altura, a->textos[1]);
    p->y += 13.0f;
    quebra(p, coluna, p->y, p->r.altura, a->textos[2]);
    p->y += 18.0f;
    uvria_FTS2D_DrawRectCol(p->x, p->y - 2.0f, p->largura, 1.0f, UVRIA_FAIXA);
    quebra(p, coluna, p->y, p->r.altura, a->textos[3]);
    uvria_FTS2D_DrawRectCol(p->x, p->y + 24.0f, p->largura, 1.0f, UVRIA_FAIXA);
    p->y += 35.0f;
}

typedef struct { uvria_Imagem_2d perdido, cumprido, aberto; } uvria_Icones_13;

static void texto_objetivo(const uvria_Objetivo_13 *o, bool mensal, uvria_letra *texto)
{
    if (mensal) uvria_FESU_GetMonthlyObjectiveString(o, texto);
    else uvria_FESU_GetSeasonObjectiveString(o, texto);
}

static void titulo_objetivos(uvria_Papel_13 *p, int32_t titulo, bool alinha)
{
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    uvria_FTS2D_DrawRectCol(p->r.x, p->y - 1.0f, p->r.largura, 14.0f, UVRIA_FAIXA);
    if (alinha) uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    quebra(p, p->x, p->y, p->r.altura, uvria_FTSstring(titulo));
    p->y += altura_de(p->largura, uvria_FTSstring(titulo)) + 5.0f;
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
}

/* Os objetivos principais: só cumprido, perdido ou em aberto. */
static void lista_objetivos(uvria_Papel_13 *p, const uvria_Objetivos_13 *lista, bool mensal, const uvria_Icones_13 *icones)
{
    if (!lista->quantos) return;
    titulo_objetivos(p, mensal ? 0xa05 : 0xa03, false);
    float w = p->largura - 18.0f;
    for (int32_t i = 0; i < lista->quantos; ++i) {
        uvria_letra texto[TEXTO];
        int32_t situacao = lista->itens[i].situacao;
        texto_objetivo(&lista->itens[i], mensal, texto);
        float altura = altura_de(w, texto);
        uvria_FTS2D_DrawTexScale_imagem(situacao == 2 ? &icones->perdido : situacao == 1 ? &icones->cumprido : &icones->aberto,
                                        p->x, p->y + altura * 0.5f - 3.0f, 14.0f, 14.0f);
        uvria_XGSFont_PrintWrapfUnicode(p->x + 18.0f, p->y + 4.0f, 2, w, p->r.altura, u"%s", texto);
        p->y += altura_de(w, texto) + (mensal ? 10.0f : 12.0f);
    }
    p->y += 3.0f;
}

/* Os que rendem XP e créditos, com a soma do que já foi ganho. */
static void lista_recompensas(uvria_Papel_13 *p, const uvria_Objetivos_13 *lista, bool mensal, const uvria_Icones_13 *icones)
{
    uvria_letra texto[TEXTO], creditos[16];
    int32_t xp = 0, ganhos = 0;
    if (!lista->quantos) return;
    titulo_objetivos(p, mensal ? 0xa04 : 0xa02, true);
    float w = p->largura - 18.0f;
    for (int32_t i = 0; i < lista->quantos; ++i) {
        int32_t situacao = lista->itens[i].situacao;
        texto_objetivo(&lista->itens[i], mensal, texto);
        float altura = altura_de(w, texto);
        uvria_FTS2D_DrawTexScale_imagem(situacao == 2 ? &icones->perdido : situacao == 1 ? &icones->cumprido : &icones->aberto,
                                        p->x, p->y + altura * 0.5f - 3.0f, 14.0f, 14.0f);
        if (situacao == 1) {
            xp += uvria_CConfig_GetVar(mensal ? 0x54 + i : 0x53);
            ganhos += uvria_CConfig_GetVar(mensal ? 0x18 + i : 0x17);
        }
        uvria_XGSFont_PrintWrapfUnicode(p->x + 18.0f, p->y + 4.0f, 2, w, p->r.altura, u"%s", texto);
        p->y = altura + 10.0f + p->y;
    }
    p->y += 4.0f;
    uvria_FTS2D_DrawLineCol(p->x - 2.0f, p->y, p->largura + 4.0f, 0.0f, UVRIA_FAIXA, false);
    p->y += 3.0f;
    uvria_FESU_SetFont(1);
    uvria_xsnprintf(creditos, 16, uvria_FTSstring(0x75d), ganhos);
    uvria_xsnprintf(texto, TEXTO, u"%i %s   %s", xp, uvria_FTSstring(0x8f4), creditos);
    quebra(p, p->x, p->y, p->r.altura, uvria_FTSstring(0x465));
    uvria_XGSFont_SetAlign(1);
    quebra(p, p->r.x + p->r.largura - 32.0f, p->y, p->r.altura, texto);
    p->y += altura_de(p->largura, uvria_FTSstring(0x465)) + 3.0f;
    uvria_FTS2D_DrawLineCol(p->x - 2.0f, p->y, p->largura + 4.0f, 0.0f, UVRIA_FAIXA, false);
}

static void mostra_objetivos(uvria_Papel_13 *p, const uvria_AnexoObjetivos_13 *a)
{
    uvria_Icones_13 icones;
    uvria_FETU_GetImage(&icones.perdido, "fe_cross.png", false, -1, false, false);
    uvria_FETU_GetImage(&icones.cumprido, "fe_tick.png", false, -1, false, false);
    uvria_FETU_GetImage(&icones.aberto, "fe_incomplete.png", false, -1, false, false);
    bool mensal = !a->da_temporada;
    const uvria_Objetivos_13 *listas = &a->listas[mensal ? 2 : 0];
    lista_objetivos(p, &listas[0], mensal, &icones);
    lista_recompensas(p, &listas[1], mensal, &icones);
    p->y += 15.0f;
}

/* Título de coluna em maiúsculas. */
static void coluna_busca(const uvria_Papel_13 *p, float x, int32_t rotulo)
{
    uvria_letra texto[TEXTO];
    uvria_FESU_Capitalize(texto, uvria_FTSstring(rotulo), TEXTO);
    quebra(p, x, p->y, p->r.altura, texto);
}

static void mostra_achado(uvria_Papel_13 *p, uvria_TPlayerInfo *ficha, const uvria_Achado_13 *achado)
{
    uvria_letra texto[TEXTO], nota[4];
    float base = p->x - 1.0f, direita = p->x + p->largura - 5.0f, meio = p->x + 30.0f + 60.0f;
    uvria_XGSFont_SetAlign(1);
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)ficha->setor), 0.8f);
    uvria_FEBU_PanelBox_coordenadas(base, p->y, 28.0f, 12.0f, cor, false, 15, true);
    uvria_FEBU_PanelBox_coordenadas(base + 28.0f, p->y, p->largura + 2.0f - 28.0f, 12.0f, uvria_XGSColour_AddPercentileAlpha(cor, 0.2f), false, 15, true);
    quebra(p, p->x + 24.0f, p->y, p->r.altura, uvria_FESU_GetPlayerPosString(ficha->posicao));
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_FESU_SetFontScaleForWidth(ficha->nomes[1], 55, -1.0f);
    quebra(p, p->x + 30.0f, p->y, p->r.altura, ficha->nomes[1]);
    uvria_FESU_SetFontScale(1.0f, -1.0f);
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    uvria_FEBU_RatingBox(meio - 2.0f, p->y - 2.0f, 16.0f, 16.0f, 0xff303030u);
    uvria_xsnprintf(nota, 4, u"%i", uvria_PU_GetPlayerRating_id(ficha->id));
    quebra(p, meio, p->y, p->r.altura, nota);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetMoneyString(achado->valor, -1, -1, -1, true));
    uvria_FESU_SetFontScaleForWidth(texto, 45, -1.0f);
    quebra(p, meio + 21.0f, p->y, p->r.altura, texto);
    uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetMoneyString(uvria_CCompFinance_GetPlayerValue(ficha, -1, false), 3, 1, -1, true));
    uvria_XGSFont_SetAlign(1);
    uvria_FESU_SetFontScale(1.0f, -1.0f);
    quebra(p, direita, p->y, p->r.altura, texto);
    if (achado->a_venda) {
        uvria_Imagem_2d icone;
        uvria_FETU_GetImage(&icone, "transferlist_icon.png", false, -1, false, false);
        uvria_FTS2D_DrawTexScale_imagem(&icone, direita, p->y + 3.0f, 20.0f, 20.0f);
    }
    p->y += 20.0f;
}

/* Jogadores que o olheiro encontrou, até 32. */
static void mostra_busca(uvria_Papel_13 *p, uvria_AnexoBusca_13 *a)
{
    uvria_letra texto[TEXTO];
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
    uvria_FESU_SetFont(1);
    quebra(p, p->x, p->y, p->r.altura, a->texto);
    p->y = altura_de(p->largura, a->texto) + p->y;
    uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
    uvria_XGSFont_SetAlign(0);
    uvria_FEBU_PanelBox_coordenadas(p->x - 1.0f, p->y, p->largura + 2.0f, 12.0f, 0xff202020u, false, 15, true);
    uvria_FESU_Capitalize(texto, uvria_FTSstring(0xbd), TEXTO);
    p->y += (12.0f - altura_de(p->largura, texto)) * 0.5f;
    quebra(p, p->x + 2.0f, p->y, p->r.altura, texto);
    uvria_XGSFont_SetAlign(2);
    coluna_busca(p, p->x + 129.0f, 0x8be);
    uvria_XGSFont_SetAlign(1);
    coluna_busca(p, p->x + p->largura - 2.0f, 0x244);
    p->y += 15.0f;
    for (int32_t i = 0; i < 32; ++i) {
        uvria_XGSFont_SetColour(UVRIA_BRANCO, 0);
        if (a->fichas[i].id) mostra_achado(p, &a->fichas[i], &a->achados[i]);
    }
    p->y += 5.0f;
    botao(p->este->aceitar, 0x13a, p->r.x + (p->r.largura - 128.0f) * 0.5f, p->y, 128.0f, 30.0f);
    desenha_botao(p->este->aceitar);
    p->y += 40.0f;
}

/* Convite para escalar: dois textos e o botão. */
static void mostra_convite(uvria_Papel_13 *p, const uvria_letra *texto)
{
    quebra(p, p->x, p->y, p->r.altura, texto);
    p->y += altura_de(p->largura, texto) + 10.0f;
    quebra(p, p->x, p->y, p->r.altura, uvria_FTSstring(0xabe));
    p->y = p->y + (altura_de(p->largura, uvria_FTSstring(0xabe)) + 10.0f) + 10.0f;
    botao(p->este->aceitar, 0x1a6, p->r.x + (p->r.largura - 128.0f) * 0.5f, p->y, 128.0f, 30.0f);
    desenha_botao(p->este->aceitar);
    p->y += 32.0f;
}

static void mostra_anexo(uvria_Papel_13 *p, const uvria_Email_13 *email)
{
    void *dados = email->dados;
    switch (email->tipo) {
    case 0:
        quebra(p, p->x, p->y, p->r.altura, email->texto);
        p->y += altura_de(p->largura, email->texto) + 16.0f;
        break;
    case 1: mostra_times(p, dados); break;
    case 2: {
        const uvria_AnexoJogador_13 *a = dados;
        uvria_TPlayerInfo ficha = a->ficha;
        mostra_ficha(p, a->texto, &ficha);
        break;
    }
    case 3: uvria_CFEEmailReader_RenderTeamStats(p->este, p->r, &p->y, email->dados->time, dados); break;
    case 4: mostra_contas(p, dados); break;
    case UVRIA_EMAIL_OFERTA: mostra_oferta(p, dados); break;
    case 6: mostra_selecao(p, dados); break;
    case 7: case 8: mostra_negocios(p, dados, email->tipo == 8 ? 0x8ba : 0x83a); break;
    case UVRIA_EMAIL_EMPREGO: mostra_emprego(p, dados); break;
    case 10: {
        uvria_letra texto[TEXTO];
        uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FTSstring(0x7e4));
        quebra(p, p->x, p->y, 48.0f, texto);
        p->y += altura_de(p->largura, texto) + 16.0f;
        break;
    }
    case 11: mostra_contrato(p, dados); break;
    case 12: mostra_saida(p, dados); break;
    case UVRIA_EMAIL_SERVICO: mostra_servico(p, dados); break;
    case 14: mostra_torneio(p, dados); break;
    case 15: mostra_premio(p, dados); break;
    case 16: mostra_objetivos(p, dados); break;
    case UVRIA_EMAIL_ESCALACAO: mostra_busca(p, dados); break;
    case UVRIA_EMAIL_BUSCA: mostra_convite(p, (const uvria_letra *)dados + 2); break;
    }
}

/* O rodapé: uma frase sorteada (sempre a mesma para o mesmo assunto) e o assunto repetido. */
static void rodape(uvria_Papel_13 *p, const uvria_Email_13 *email)
{
    if (!email->assunto) return;
    int32_t soma = 0;
    for (uint32_t i = 0; i < (uint32_t)uvria_xstrlen(email->assunto); ++i) soma += email->assunto[i];
    uvria_XSYS_RandomSetSeed(soma);
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", uvria_FTSstring(uvria_XSYS_Random(6) + 0x7b9));
    p->y += 16.0f;
    uvria_XGSFont_PrintfUnicode(p->x, p->y, u"%s", email->assunto);
}

/* _ZN14CFEEmailReader6RenderEv @001e20b8
 * Trechos mortos: em cada uma das quatro listas de objetivos a original confere a quantidade para pôr o título e, só com SetColour no meio, confere
 * a mesma quantidade outra vez antes do laço; a segunda conferência nunca dá zero.

 * vt=! Render=! destroi_e_apaga=! novo=uvria_CTeamManagement,uvria_CFEPitch
 * ignora=uvria_CFEEmailReader_RenderTournementHeader.este,uvria_CFEEmailReader_RenderTeamStats.este
 * uvria_MP_cMyProfile.opcoes.idioma=0,5,5,6,6,8,8,8 este.email.dados.quantos_a=0,1,2,3,3,3 este.email.dados.quantos_b=0,1,2,3,3,3 este.email.dados.quantos_c=0,1,2,3,3,3 este.email.dados.quantos_d=0,1,2,3,3,3
 * trecho_morto=0x1e5728..0x1e572c,0x1e5984..0x1e599c,0x1e6578..0x1e657c,0x1e67c4..0x1e67dc ret(uvria_CSeason_GetBalance)=-5,0,1000 este.email.dados.treinador=-1,0,1,2,3
 * este.email.dados.servico=0..4 este.email.dados.salario=0,0,1,2,2,3,3 este.email.dados.time=-1,-1,0,2,4,4 este.email.dados.extra_14=-1,0,1,5,900 este.email.dados.extra_20=-1,0,5,5000 este.email.dados.extra_24=-1,0,5,5000 este.email.dados.colocacao=-1,-1,-1,-1,0,3,256,65792,16777472
 * este.email.dados.renovou=0,1 este.email.dados.itens_b=-1,-1,0,1,1,2,2,3 este.email.dados.itens_c=0,1,1,2,2,3 este.email.dados.itens_d=0,1,1,2,2,3 ret(uvria_CSeason_GetUserTeamID)=0..3
 * este.email.dados.valor=0..19 este.email.dados.jogador=0..19 este.email.dados.pais=0..2 este.email.dados.nivel=0..3 este.email.dados.time_484=-1,5
 * ret(uvria_CDataBase_GetPlayerInfo)=0,1,1,1 uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 uvria_FESU_GetPlayerName.jogador.nomes=0,65,66
 * ret(uvria_CSeason_GetTransferWindowInfo)=! ret(uvria_CCompAgents_GetAvailableAgentInfo)=! ret(uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex)=!
 * saida(uvria_CTeam_cria.este)=uvria_CTeam uvria_CTeam_cria.este.jogadores=[11] uvria_CTeam_cria.este.total_jogadores=0..11
 * ret(uvria_MCU_GetTournamentIndex)=0..13 ret(uvria_FESU_GetPlayerName)=! ret(uvria_FESU_GetDateString)=!
 * ret(uvria_FTSstring)@0x8ba,0x83a,0x835,0x896,0x9f7,0xa4d=texto:Um~%s ret(uvria_FTSstring)@0x829,0x872,0x98e,0x89c=texto:%s~de~%s
 * ret(uvria_FTSstring)@0x9e7,0x7fc,0x815,0xa63,0x80b=texto:%s,~%s~e~%s ret(uvria_FTSstring)@0x75d=texto:%d~cr */
void uvria_CFEEmailReader_Render(uvria_CFEEmailReader_13 *este)
{
    int32_t esquerda = (int32_t)uvria_CContext_GetNativeXFromUniformX(uvria_CFEComponent_GetDrawX(&este->peca));
    int32_t topo = (int32_t)uvria_CContext_GetNativeYFromUniformY(este->painel.y);
    int32_t direita = (int32_t)uvria_CContext_GetNativeXFromUniformX(uvria_CFEComponent_GetDrawX(&este->peca) + este->painel.largura - 2.0f + 64.0f);
    int32_t fundo = (int32_t)uvria_CContext_GetNativeYFromUniformY(este->painel.y + este->painel.altura - 2.0f);
    uvria_XGS2D_EnableScissorTesting(esquerda, topo, direita, fundo);
    const uvria_Email_13 *email = este->email;
    if (email) {
        uvria_Papel_13 p = {.este = este, .idioma = uvria_MP_cMyProfile.opcoes.idioma};
        p.r.x = uvria_CFEComponent_GetDrawX(&este->peca);
        p.r.y = uvria_CFEComponent_GetDrawY(&este->peca);
        p.r.largura = este->painel.largura - 2.0f;
        p.r.altura = este->painel.altura - 2.0f;
        p.x = p.r.x + 16.0f;
        p.largura = p.r.largura - 32.0f;
        p.y = p.r.y;
        uvria_FTS2D_DrawRectCol(p.r.x, p.r.y, p.r.largura, 60.0f, UVRIA_BRANCO);
        uvria_FEBU_PanelBox_coordenadas(p.r.x, p.r.y + 60.0f, p.r.largura, este->altura < p.r.altura ? p.r.altura : este->altura, UVRIA_BRANCO, false, 15, true);
        cabecalho(&p, email);
        uvria_FTS2D_DrawLineCol(p.r.x, p.r.y + 60.0f, p.r.largura - 1.0f, 0.0f, UVRIA_AZUL, true);
        if (este->excluir) {
            uvria_CFEButton_Setup(este->excluir, NULL, p.r.x + (p.r.largura - 22.0f) - 5.0f, p.r.y + 5.0f, 22.0f, 16.0f, UVRIA_BOTAO, false, false);
            uvria_CFEButton_SetImageInButton(este->excluir, "helptext_bin.png");
            desenha_botao(este->excluir);
        }
        p.y += 25.0f;
        uvria_FESU_SetFont(1);
        uvria_XGSFont_SetAlign(0);
        uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
        mostra_anexo(&p, email);
        uvria_XGSFont_SetColour(UVRIA_PRETO, 0);
        uvria_FESU_SetFont(0);
        uvria_XGSFont_SetAlign(0);
        rodape(&p, email);
        este->altura = p.y - uvria_CFEComponent_GetDrawY(&este->peca) - 4.0f;
    }
    uvria_XGS2D_DisableScissorTesting();
}
