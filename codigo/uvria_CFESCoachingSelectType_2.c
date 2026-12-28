/* Menu de categorias disponíveis para treinamento. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CDataBase.h"

typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[0xbc-0xa8];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecao;
    uint8_t desconhecido_d4;
    bool flag_d5;
    uint8_t desconhecido_d6[2];
} uvria_MenuCoaching_2;
UVRIA_TAMANHO32(uvria_MenuCoaching_2,0xd8);
typedef struct { uvria_CFEPanelScreen tela; uvria_MenuCoaching_2 *menu; } uvria_CFESCoachingSelectType_2;
UVRIA_LAYOUT32(uvria_CFESCoachingSelectType_2,menu,0xec);
typedef struct { uvria_CFEPanel *p; } uvria_RefPainelCoaching_2;
typedef struct {
    int32_t time,total;
    uvria_TTeamSpecificPlayerData dados[32];
    int32_t jogadores[32];
} uvria_TeamLinkCoaching_2;
UVRIA_LAYOUT_FIXO(uvria_TeamLinkCoaching_2,jogadores,0x88);
UVRIA_TAMANHO_FIXO(uvria_TeamLinkCoaching_2,0x108);

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_MenuCoaching_2 *uvria_CFEPanelMenu_cria_imagens(uvria_MenuCoaching_2 *este,uvria_CFEPanel **paineis,int32_t *textos,const char **imagens,int32_t total,int32_t largura,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(g_iTrainingOptions) extern int32_t uvria_g_iTrainingOptions[6];
UVRIA_JOGO(g_pTrainingImageNames) extern const char *uvria_g_pTrainingImageNames[6];
UVRIA_JOGO(_ZN18CPlayerDevelopment8ms_eModeE) extern int32_t uvria_CPlayerDevelopment_ms_eMode;
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern uvria_TPlayerInfo *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN18CPlayerDevelopment25PointsLeftForTrainingTypeEi22EPlayerDevTrainingTypei) extern int32_t uvria_CPlayerDevelopment_PointsLeftForTrainingType(int32_t jogador,int32_t tipo,int32_t setor);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TeamLinkCoaching_2 *uvria_CDataBase_GetTeamLink(int32_t time,uvria_TeamLinkCoaching_2 *lista,int32_t total);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,uvria_TPlayerROM *rom,int32_t indice);

static void bloqueia_treinamento(uvria_MenuCoaching_2 *m,int32_t i)
{
    m->opcoes[i].desconhecido_8[1]=1;
    m->paineis[i]->desconhecido_155[0]=1;
}

/* _ZN22CFESCoachingSelectType8InitMenuEv @0026867c
*/
void uvria_CFESCoachingSelectType_InitMenu(uvria_CFESCoachingSelectType_2 *este)
{
    uvria_RefPainelCoaching_2 *paineis=uvria_novo_vetor(6*sizeof *paineis,0,0);
    for(int i=0;i<6;++i) paineis[i].p=NULL;
    for(int i=0;i<6;++i) paineis[i].p=uvria_CFEPanelScreen_GetPanel(&este->tela,i<3?0:2,i%3);
    uvria_MenuCoaching_2 *m=uvria_novo(sizeof *m,0,0);
    este->menu=m=uvria_CFEPanelMenu_cria_imagens(m,(uvria_CFEPanel **)paineis,uvria_g_iTrainingOptions,uvria_g_pTrainingImageNames,6,90,false,-1);
    uvria_CFEComponent_SetPosition(&m->peca,0.0f,0.0f,0,NULL);
    if(uvria_CPlayerDevelopment_ms_eMode==0) {
        for(int i=0;i<6;++i)
            if(uvria_CPlayerDevelopment_PointsLeftForTrainingType(uvria_CFESSelectPlayer_ms_pPlayerInfo->id,i,uvria_CFESSelectPlayer_ms_pPlayerInfo->setor)==0)
                bloqueia_treinamento(este->menu,i);
    } else {
        int32_t time=uvria_CSeason_GetUserTeamID();
        uvria_TeamLinkCoaching_2 *elenco=uvria_CDataBase_GetTeamLink(time,NULL,0);
        for(int i=0;i<6;++i) {
            int32_t pontos=0;
            for(int j=0;j<elenco->total;++j) {
                uvria_TPlayerInfo info;
                if(uvria_CDataBase_GetPlayerInfo(&info,elenco->jogadores[j],-2,true,NULL,-1))
                    pontos+=uvria_CPlayerDevelopment_PointsLeftForTrainingType(info.id,i,info.setor);
            }
            if(pontos==0) bloqueia_treinamento(este->menu,i);
        }
    }
}
