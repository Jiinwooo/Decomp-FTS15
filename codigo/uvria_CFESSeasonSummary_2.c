/* Tela de resumo de objetivos e estatísticas. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
typedef struct {uvria_CFETable base;uint8_t desconhecido_110[8];} uvria_TabelaObjetivos_2;
UVRIA_TAMANHO32(uvria_TabelaObjetivos_2,0x118);
typedef struct {uint8_t posicao; uint8_t desconhecido_1[31];int32_t equipes[16];} uvria_ResumoInfo_2;
typedef struct {uvria_CFEPanelScreen tela;uvria_ResumoInfo_2 *extra;uvria_TabelaObjetivos_2 *tabela,*estatisticas,*promrel,*outros,*trofeus; uvria_letra resumo[256],campeao[256],adversario[256]; int32_t id_adversario,id_campeao; bool pronto;} uvria_ResumoObjetivos_2;
UVRIA_LAYOUT32(uvria_ResumoObjetivos_2,tabela,0xf0);
typedef struct {uint8_t desconhecido_0[8];int32_t estado;} uvria_ObjetivoTemporada_2;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaObjetivos_2 *uvria_CFETable_cria(uvria_TabelaObjetivos_2 *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaObjetivos_2 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_TabelaObjetivos_2 *,int32_t,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN7CSeason18GetSeasonObjectiveEi) extern uvria_ObjetivoTemporada_2 *uvria_CSeason_GetSeasonObjective(int32_t);
UVRIA_JOGO(_Z29FESU_GetSeasonObjectiveStringP16TSeasonObjectivePw) extern void uvria_FESU_GetSeasonObjectiveString(uvria_ObjetivoTemporada_2 *,uvria_letra *);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_TabelaObjetivos_2 *,int32_t,int32_t,const uvria_letra *,bool,int32_t);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_TabelaObjetivos_2 *,int32_t,int32_t,int32_t,const char *,int32_t,float,float,int32_t);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN17CFESSeasonSummary27SetupAndFillObjectivesTableEv @0025d154
*/
void uvria_CFESSeasonSummary_SetupAndFillObjectivesTable(uvria_ResumoObjetivos_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_TabelaObjetivos_2 *t=uvria_novo(sizeof *t,0,0);
    uvria_CFETable_cria(t,uvria_CSeason_GetNumSeasonObjectives(),2,0,0,NULL);
    este->tabela=t;
    uvria_CFETable_SetColWidth(este->tabela,0,uvria_CFEComponent_GetDrawW(&p->peca)-30.0f);
    uvria_CFETable_SetColWidth(este->tabela,1,30.0f);
    t=este->tabela;
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    uvria_CFETable_SetRowHeight(t,-2,(h-20.0f)/(float)uvria_CSeason_GetNumSeasonObjectives());
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x6dc));
    for(int32_t i=0;i<uvria_CSeason_GetNumSeasonObjectives();++i) {
        uvria_ObjetivoTemporada_2 *o=uvria_CSeason_GetSeasonObjective(i);
        uvria_letra texto[256];
        uvria_FESU_GetSeasonObjectiveString(o,texto);
        uvria_CFETable_SetCellLabel(este->tabela,0,i,texto,false,0);
        const char *imagem=o->estado==1?"fe_tick.png":o->estado==2?"fe_cross.png":"fe_incomplete.png";
        uvria_CFETable_SetCellImageOverride(este->tabela,1,i,0,imagem,-1,18.0f,18.0f,-1);
    }
    uvria_CFEPanel_AddComponent(p,&este->tabela->base.peca,0,20.0f,0,true,false);
}


UVRIA_LAYOUT32(uvria_ResumoObjetivos_2,resumo,0x104);
UVRIA_LAYOUT32(uvria_ResumoObjetivos_2,id_campeao,0x708);
typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t desconhecido_e[2];int32_t largura,altura;} uvria_ResumoImagem_2;
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *,bool,bool,void (*)(void *),void *);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_ResumoImagem_2 *,int32_t,bool,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN7CSeason18GetInitialCompMaskEv) extern int32_t uvria_CSeason_GetInitialCompMask(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_ResumoImagem_2 *,float,float,float,float);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_Z19FETU_GetTrophyImageP6TImage13ETournamentID) extern bool uvria_FETU_GetTrophyImage(uvria_ResumoImagem_2 *,int32_t);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_ResumoImagem_2 *,float,float,float,float,uint32_t);
/* _ZN17CFESSeasonSummary6RenderEv @0025ed3c
*/
void uvria_CFESSeasonSummary_Render(uvria_ResumoObjetivos_2 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if(uvria_CSeason_GetIsManagerMode()) return;
    uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    float y=uvria_CFEComponent_GetDrawY(p),h=uvria_CFEComponent_GetDrawH(p);
    uvria_XGSFont_SetAlign(2);
    float w=uvria_CFEComponent_GetDrawW(p);
    uvria_FESU_SetFontScaleForWidth(este->resumo,(int32_t)((w-42.0f)-160.0f),-1.0f);
    (void)uvria_XGSFont_GetUnicodeTextDimensionsf(este->resumo);
    w=uvria_CFEComponent_GetDrawW(p);
    y+=20.0f;
    uvria_XGSFont_PrintfUnicode(w*0.5f,y+5.0f,este->resumo);
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    uvria_ResumoImagem_2 logo,trofeu;
    uvria_FETU_GetTeamLogo(&logo,este->id_campeao,false,-1,-2,3);
    int32_t mascara=uvria_CSeason_GetInitialCompMask();
    if(mascara==4) mascara=16;
    else if(mascara==8) mascara=32;
    else {int32_t temporada=uvria_CSeason_GetSeasonID();if(mascara==1&&temporada==8) mascara=0x800;}
    void *torneio=uvria_CSeason_GetSpecificTournament(uvria_MCU_GetTournamentIndex(mascara));
    float x=uvria_CFEComponent_GetDrawX(p)+20.0f;
    float yy=(y+(h-20.0f)*0.5f)-52.5f;
    uvria_FTS2D_DrawTexScale_imagem(&logo,x,yy,80.0f,80.0f);
    uvria_FESU_SetFontScaleForWidth(este->campeao,100,-1.0f);
    uvria_XGSFont_PrintfUnicode(x+40.0f,yy+80.0f,este->campeao);
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    x=uvria_CFEComponent_GetDrawX(p);w=uvria_CFEComponent_GetDrawW(p);
    uvria_FETU_GetTeamLogo(&logo,este->id_adversario,false,-1,-2,3);
    x=((x+w)-20.0f)-80.0f;
    uvria_FTS2D_DrawTexScale_imagem(&logo,x,yy,80.0f,80.0f);
    uvria_FESU_SetFontScaleForWidth(este->adversario,100,-1.0f);
    uvria_XGSFont_PrintfUnicode(x+40.0f,yy+80.0f,este->adversario);
    if(uvria_FETU_GetTrophyImage(&trofeu,uvria_CTournament_GetID(torneio))) {
        x=uvria_CFEComponent_GetDrawX(p);w=uvria_CFEComponent_GetDrawW(p);
        h=uvria_CFEComponent_GetDrawH(p);
        x=(x+w*0.5f)-40.0f;
        yy=(y+(h-5.0f)*0.5f)-40.0f;
        uvria_FEBU_RoundedBox_coordenadas(x-1.0f,yy-1.0f,82.0f,82.0f,0x88111111u,false,0,15,1.0f,false,0xff000000u);
        uint32_t cor=uvria_CSeason_GetUserTeamID()==este->id_campeao?UINT32_MAX:0xff000000u;
        uvria_FTS2D_DrawTexScaleCol_imagem(&trofeu,x,yy,80.0f,80.0f,cor);
    }
}

typedef struct {uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_ContextoResumo_2;
typedef struct {uint8_t desconhecido_0[0x8be4 + UVRIA_PONTEIROS(6)];int32_t idioma;} uvria_PerfilResumo_2;
typedef struct {int32_t itens[8];} uvria_IndicesArvore_2;
typedef struct {uint8_t total; uint8_t desconhecido_1[3]; uvria_IndicesArvore_2 *indices;} uvria_ArvoreResumo_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoResumo_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilResumo_2 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN7CSeason20GetSeasonSummaryInfoEv) extern uvria_ResumoInfo_2 *uvria_CSeason_GetSeasonSummaryInfo(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason17GetLeagueTreeInfoE9ESeasonID) extern uvria_ArvoreResumo_2 *uvria_CSeason_GetLeagueTreeInfo(int32_t);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN17CFESSeasonSummary22SetupAndFillStatsTableEv) extern void uvria_CFESSeasonSummary_SetupAndFillStatsTable(uvria_ResumoObjetivos_2 *);
void uvria_CFESSeasonSummary_SetupAndFillPromRelTable(uvria_ResumoObjetivos_2 *);
UVRIA_JOGO(_ZN17CFESSeasonSummary26SetupAndFillUserStatsTableEv) extern void uvria_CFESSeasonSummary_SetupAndFillUserStatsTable(uvria_ResumoObjetivos_2 *);
UVRIA_JOGO(_ZN17CFESSeasonSummary32SetupAndFillTournamentStatsTableEv) extern void uvria_CFESSeasonSummary_SetupAndFillTournamentStatsTable(uvria_ResumoObjetivos_2 *);
UVRIA_JOGO(_ZN11CTournament9GetWinnerEv) extern int32_t uvria_CTournament_GetWinner(void *);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *,int32_t);
UVRIA_JOGO(_ZN11CTournament11GetRunnerUpEv) extern int32_t uvria_CTournament_GetRunnerUp(void *);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t,bool);
UVRIA_JOGO(_Z22FESU_GetTournamentName18EScheduleMatchTypeb) extern const uvria_letra *uvria_FESU_GetTournamentName_partida(int32_t,bool);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern void uvria_FESU_GetTeamPositionText(uint16_t,uvria_letra *);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
static void resumo_equipe(uvria_letra *texto,int32_t id,int32_t rotulo)
{
    const uvria_letra *s=uvria_FTSstring(rotulo);
    const uvria_letra *nome=uvria_CDataBase_GetTeamName(id,2,true,-1);
    uvria_xsprintf_c(texto,"%s\n%s",s,nome);
}
/* _ZN17CFESSeasonSummary4InitEPvS0_ @0025ccac
*/
void uvria_CFESSeasonSummary_Init(uvria_ResumoObjetivos_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    este->extra=uvria_CSeason_GetSeasonSummaryInfo();
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x6dd,-1);
    este->pronto=false;
    uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,1.0f);
    bool unico=false;
    if(uvria_CSeason_GetIsManagerMode()&&!uvria_CSeason_GetIsInternational())
        unico=uvria_CSeason_GetLeagueTreeInfo(uvria_CSeason_GetSeasonID())->total<2;
    if(!unico) uvria_CFEPanelScreen_AddPanel(&este->tela,3,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,unico?15:12,1,1.0f);
    static const uvria_letra vazio[]={0};
    uvria_xstrcpy(este->resumo,vazio);
    if(uvria_CSeason_GetIsManagerMode()) {
        uvria_CFESSeasonSummary_SetupAndFillObjectivesTable(este);
        uvria_CFESSeasonSummary_SetupAndFillStatsTable(este);
        uvria_CFESSeasonSummary_SetupAndFillPromRelTable(este);
        return;
    }
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    int32_t mascara=uvria_CSeason_GetInitialCompMask();
    if(mascara==4) mascara=16;
    else if(mascara==8) mascara=32;
    else {int32_t t=uvria_CSeason_GetSeasonID();if(mascara==1&&t==8) mascara=0x800;}
    int32_t indice=uvria_MCU_GetTournamentIndex(mascara);
    void *torneio=uvria_CSeason_GetSpecificTournament(indice);
    este->id_campeao=uvria_CTournament_GetWinner(torneio);
    if(uvria_CTournament_DidTeamWin(torneio,uvria_CSeason_GetUserTeamID())) {
        este->id_adversario=uvria_CTournament_GetRunnerUp(torneio);
        uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x23d));
        const uvria_letra *fmt=uvria_FTSstring(0x129),*nome=uvria_FESU_GetTournamentName_indice(indice,false);
        uvria_xsprintf(este->resumo,fmt,nome);
        resumo_equipe(este->campeao,este->id_campeao,0x81d);
        resumo_equipe(este->adversario,este->id_adversario,0x977);
    } else {
        este->id_adversario=uvria_CSeason_GetUserTeamID();
        uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x23c));
        if(indice==0) {
            uvria_letra pos[32];
            uvria_FESU_GetTeamPositionText((uint16_t)(este->extra->posicao+1),pos);
            const uvria_letra *fmt=uvria_FTSstring(0x975),*nome=uvria_FESU_GetTournamentName_partida(1,false);
            if(uvria_MP_cMyProfile.idioma==5||uvria_MP_cMyProfile.idioma==8) uvria_xsprintf(este->resumo,fmt,nome,pos);
            else uvria_xsprintf(este->resumo,fmt,pos,nome);
            uvria_xsprintf_c(este->adversario,"%s",uvria_CDataBase_GetTeamName(este->id_adversario,2,true,-1));
        } else {
            const uvria_letra *fmt=uvria_FTSstring(0x12e),*nome=uvria_FESU_GetTournamentName_indice(indice,false);
            uvria_xsprintf(este->resumo,fmt,nome);
            if((uint32_t)indice-1u<5) uvria_xsprintf_c(este->adversario,"%s",uvria_CDataBase_GetTeamName(este->id_adversario,2,true,-1));
            else resumo_equipe(este->adversario,este->id_adversario,0x977);
        }
        resumo_equipe(este->campeao,este->id_campeao,0x81d);
    }
    este->outros=este->trofeus=NULL;
    uvria_CFESSeasonSummary_SetupAndFillUserStatsTable(este);
    uvria_CFESSeasonSummary_SetupAndFillTournamentStatsTable(este);
}

typedef struct {uint8_t desconhecido_0[16 + UVRIA_PONTEIROS(1)];uint8_t sobem,descem;uint8_t playoff_sobe,playoff_desce;uint8_t desconhecido_14[12 + UVRIA_PONTEIROS(1)];} uvria_TorneioFixoResumo_2;
UVRIA_TAMANHO32(uvria_TorneioFixoResumo_2,0x20);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern uvria_TorneioFixoResumo_2 uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(_ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi) extern int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t,int32_t);
UVRIA_JOGO(_ZN9CDataBase10IsTeamInDBEi) extern bool uvria_CDataBase_IsTeamInDB(int32_t);
/* _ZN17CFESSeasonSummary24SetupAndFillPromRelTableEv @0025dbe4
*/
void uvria_CFESSeasonSummary_SetupAndFillPromRelTable(uvria_ResumoObjetivos_2 *este)
{
    if(!uvria_CSeason_GetIsInternational()) {
        uvria_ArvoreResumo_2 *arvore=uvria_CSeason_GetLeagueTreeInfo(uvria_CSeason_GetSeasonID());
        if(arvore->total>1) {
            int32_t temporada=uvria_CSeason_GetSeasonID(),time=uvria_CSeason_GetUserTeamID();
            int32_t liga=uvria_CSeason_GetTeamLeagueInTree(temporada,time);
            const uvria_TorneioFixoResumo_2 *a=&uvria_MC_tTournamentHardCodedInfo[arvore->indices->itens[liga?liga:1]];
            const uvria_TorneioFixoResumo_2 *b=&uvria_MC_tTournamentHardCodedInfo[arvore->indices->itens[liga]];
            int32_t sobe=a->sobem+(a->playoff_sobe?1:0),desce=b->descem+(b->playoff_desce?1:0);
            uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,1);
            uvria_TabelaObjetivos_2 *t=uvria_novo(sizeof *t,0,0);
            este->promrel=uvria_CFETable_cria(t,sobe<desce?desce:sobe,6,0,0,NULL);
            float w=uvria_CFEComponent_GetDrawW(&p->peca);
            uvria_CFETable_SetColWidth(este->promrel,-2,20.0f);
            float metade=(w-120.0f)*0.5f;
            uvria_CFETable_SetColWidth(este->promrel,1,metade);
            uvria_CFETable_SetColWidth(este->promrel,2,10.0f);
            uvria_CFETable_SetColWidth(este->promrel,3,10.0f);
            uvria_CFETable_SetColWidth(este->promrel,4,metade);
            t=este->promrel;
            float h=uvria_CFEComponent_GetDrawH(&p->peca);
            uvria_CFETable_SetRowHeight(t,-2,(h-20.0f)/(float)este->promrel->base.linhas);
            uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x93d));
            for(int32_t i=0;i<sobe;++i,--desce) {
                int32_t id=este->extra->equipes[i];
                uvria_CFETable_SetCellImageOverride(este->promrel,0,i,0,NULL,id,20.0f,20.0f,-1);
                bool existe=uvria_CDataBase_IsTeamInDB(id);
                t=este->promrel;
                const uvria_letra *nome=existe?uvria_CDataBase_GetTeamName(id,2,true,-1):uvria_FTSstring(0x717);
                uvria_CFETable_SetCellLabel(t,1,i,nome,false,0);
                uvria_CFETable_SetCellImageOverride(este->promrel,2,i,0,"fe_table_up.png",-1,20.0f,20.0f,-1);
                if(desce>0) {
                    id=este->extra->equipes[desce+2];
                    uvria_CFETable_SetCellImageOverride(este->promrel,5,i,0,NULL,id,20.0f,20.0f,-1);
                    t=este->promrel;
                    nome=uvria_CDataBase_GetTeamName(id,2,true,-1);
                    uvria_CFETable_SetCellLabel(t,4,i,nome,false,0);
                    uvria_CFETable_SetCellImageOverride(este->promrel,3,i,0,"fe_table_down.png",-1,20.0f,20.0f,-1);
                }
            }
            uvria_CFEPanel_AddComponent(p,&este->promrel->base.peca,0,20.0f,0,true,false);
            return;
        }
    }
    este->promrel=NULL;
}
