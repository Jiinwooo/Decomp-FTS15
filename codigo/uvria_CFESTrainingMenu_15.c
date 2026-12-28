/* Menu do treino, aberto durante a partida. */
#include "uvria_CFEScreen.h"
#include "uvria_CFEMenu_15.h"

enum { TREINO_FALTAS = 2, TREINO_PENALTIS = 3, ACAO_VOLTAR = 1, TECLA_RECARREGA_SOM = 0x109 };
typedef struct { uvria_CFEScreen tela; uvria_CFEMenu_15 *menu; } uvria_CFESTrainingMenu_15;
UVRIA_LAYOUT32(uvria_CFESTrainingMenu_15, menu, 0x2c);
typedef struct { uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)]; uint8_t lado; } uvria_Jogo_do_treino_15;

UVRIA_JOGO(tGame) extern uvria_Jogo_do_treino_15 uvria_tGame;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(s_bKeyStatesPressed) extern uint8_t uvria_s_bKeyStatesPressed[343];
UVRIA_JOGO(dado_0060891c) extern const int32_t uvria_modos_do_treino[4];
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_Z16TRAINING_SetMode13ETrainingType) extern void uvria_TRAINING_SetMode(int t);
UVRIA_JOGO(_Z16TRAINING_GetModev) extern int uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int time, bool a);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento, bool final, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_Z11SYSIGM_Backv) extern void uvria_SYSIGM_Back(void);
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool narracao);
UVRIA_JOGO(_Z12SNDGAME_Initv) extern void uvria_SNDGAME_Init(void);
UVRIA_JOGO(_Z15SYSIGM_ShutDownv) extern void uvria_SYSIGM_ShutDown(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);

/* _ZN16CFESTrainingMenu7ProcessEv @00246144 : a original manda ao serviço de estatísticas um texto que ninguém preencheu; aqui ele vai vazio
*/
void uvria_CFESTrainingMenu_Process(uvria_CFESTrainingMenu_15 *este)
{
    if (este->menu && este->menu->peca.vt->Process(&este->menu->peca)) {
        uvria_SNDFE_PlaySFX(0, 1.0f);
        uvria_TRAINING_SetMode(uvria_modos_do_treino[este->menu->selecao]);
        if (uvria_TRAINING_GetMode() == TREINO_FALTAS || uvria_TRAINING_GetMode() == TREINO_PENALTIS) uvria_GL_NewPlayMode(1, uvria_tGame.lado, 0);
        uvria_FootballAnalytics_LogEvent_valor(0x48, 0, u"", uvria_aEvents[0x48]);
        uvria_SYSIGM_Back();
        return;
    }
    if (uvria_s_bKeyStatesPressed[TECLA_RECARREGA_SOM]) {
        uvria_SNDGAME_Shutdown(1);
        uvria_SNDGAME_Init();
        uvria_SYSIGM_ShutDown();
    }
    if (uvria_CFEHelpTextManager_Process(este->tela.ajuda) == ACAO_VOLTAR) uvria_SYSIGM_Back();
}
