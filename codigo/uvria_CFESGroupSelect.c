/* Tabelas da seleção de grupos da copa. */
#include "uvria_CFESGroupSelect.h"
#include "uvria_CFETable.h"
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZTV15CFESGroupSelect) extern const void *const uvria_vt_CFESGroupSelect[];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
void uvria_CFESGroupSelect_Exit(uvria_CFESGroupSelect *este);
/* _ZN15CFESGroupSelectC1Ev @00271c30 */
uvria_CFESGroupSelect *uvria_CFESGroupSelect_cria(uvria_CFESGroupSelect *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESGroupSelect + 2);
    return este;
}
static void uvria_desmonta_grupo(uvria_CFESGroupSelect *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESGroupSelect + 2);
    uvria_CFESGroupSelect_Exit(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}
/* _ZN15CFESGroupSelectD1Ev @00271c5c */
uvria_CFESGroupSelect *uvria_CFESGroupSelect_destroi(uvria_CFESGroupSelect *este)
{
    uvria_desmonta_grupo(este); return este;
}
/* _ZN15CFESGroupSelectD0Ev @00271c98 */
void uvria_CFESGroupSelect_destroi_e_apaga(uvria_CFESGroupSelect *este)
{
    uvria_desmonta_grupo(este); uvria_apaga(este);
}
/* _ZN15CFESGroupSelect12IsFullscreenEv @002733e4 */
bool uvria_CFESGroupSelect_IsFullscreen(const uvria_CFESGroupSelect *este)
{
    (void)este; return true;
}


/* _ZN15CFESGroupSelect6RenderEv @002733bc */
void uvria_CFESGroupSelect_Render(uvria_CFESGroupSelect *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
}
typedef struct { uvria_CFETable *itens[8]; } uvria_Tabelas_grupos;
typedef struct { int32_t times[4]; } uvria_Chave_grupo;
typedef struct { uvria_Chave_grupo grupos[8]; } uvria_Times_grupos;
UVRIA_JOGO(_ZN15CFESGroupSelect10ms_pTablesE) extern uvria_Tabelas_grupos uvria_CFESGroupSelect_ms_pTables;
UVRIA_JOGO(MC_iWorldTrophyTeamIDs) extern uvria_Times_grupos uvria_MC_iWorldTrophyTeamIDs;
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t id,int32_t formato,bool localizado,int32_t idioma);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *tab,int32_t coluna,int32_t linha,const uvria_letra *texto,bool copia,int32_t limite);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *tab,int32_t coluna,int32_t linha,const char *formato,...);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN8CFETable13SetTextColourEiij) extern void uvria_CFETable_SetTextColour(uvria_CFETable *tab,int32_t coluna,int32_t linha,uint32_t cor);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *tab,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t botao,bool ativo);
/* _ZN15CFESGroupSelect9FillTableEv @00272114
*/
void uvria_CFESGroupSelect_FillTable(void)
{
    for (size_t g=0;g<sizeof uvria_MC_iWorldTrophyTeamIDs.grupos/sizeof *uvria_MC_iWorldTrophyTeamIDs.grupos;++g) {
        const uvria_Chave_grupo *grupo=&uvria_MC_iWorldTrophyTeamIDs.grupos[g];
        for (size_t i=0;i<sizeof grupo->times/sizeof *grupo->times;++i) {
            int32_t id=grupo->times[i]; uvria_CFETable *tab=uvria_CFESGroupSelect_ms_pTables.itens[g];
            if (id==-2) uvria_CFETable_SetCellLabel(tab,1,i,u"",false,0);
            else {
                const uvria_letra *nome=uvria_CDataBase_GetTeamName(id,2,true,-1);
                uvria_CFETable_SetCellLabel_formato(tab,1,i,"%s",nome);
            }
            int32_t usuario=uvria_CSeason_GetUserTeamID();
            uvria_CFETable_SetTextColour(uvria_CFESGroupSelect_ms_pTables.itens[g],1,i,id==usuario?0xffffff00u:0xffffffffu);
            uvria_CFETable_SetCellLabel(uvria_CFESGroupSelect_ms_pTables.itens[g],0,i,u"",false,0);
            uvria_CFETable_SetCellImageOverride(uvria_CFESGroupSelect_ms_pTables.itens[g],0,i,0,NULL,id,25.0f,25.0f,-1);
        }
        uvria_CFETable_SetSelection(uvria_CFESGroupSelect_ms_pTables.itens[g],-1,-1);
    }
}
/* _ZN15CFESGroupSelect12InitHelpTextEv @002722f4 */
void uvria_CFESGroupSelect_InitHelpText(uvria_CFESGroupSelect *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,0,NULL,-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,2,NULL,-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,4,NULL,-1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,true);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,2,false);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,4,false);
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,20,NULL,-1);
}
/* _ZN15CFESGroupSelect4ExitEv @002723b4
*/
void uvria_CFESGroupSelect_Exit(uvria_CFESGroupSelect *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    for (size_t i=0;i<sizeof uvria_CFESGroupSelect_ms_pTables.itens/sizeof *uvria_CFESGroupSelect_ms_pTables.itens;++i) {
        uvria_CFETable *tab=uvria_CFESGroupSelect_ms_pTables.itens[i];
        if (tab) {
            tab->peca.vt->destroi_e_apaga(&tab->peca);
            uvria_CFESGroupSelect_ms_pTables.itens[i]=NULL;
        }
    }
}
