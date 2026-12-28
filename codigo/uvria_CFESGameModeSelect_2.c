#include "uvria_CFEPanelScreen.h"
typedef struct {uvria_CFEComponent peca;int32_t tipo;void *estatisticas;int32_t total;uvria_TRect area;int32_t direcao,indice;bool flag_a,flag_b;uint8_t desconhecido_ca[2];uvria_TRect limite;int32_t desconhecido_dc;} uvria_CaixaModo_2;
UVRIA_TAMANHO32(uvria_CaixaModo_2,0xe0);
typedef struct {uvria_CaixaModo_2 *itens[4];} uvria_CaixasModo_2;
typedef struct {uvria_CFEPanelScreen tela;uvria_CFEComponent *menu;intptr_t desconhecido;uvria_CaixasModo_2 *caixas;} uvria_TelaModo_2;
UVRIA_LAYOUT32(uvria_TelaModo_2,caixas,0xf4);
typedef struct {int32_t estilo;uvria_letra titulo[512];uvria_letra descricao[0x3c06];} uvria_CStatModo_2;
UVRIA_LAYOUT_FIXO(uvria_CStatModo_2,descricao,0x404);
UVRIA_TAMANHO_FIXO(uvria_CStatModo_2,0x7c10);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *,uvria_CFEComponent *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CaixaModo_2 *uvria_CFEStatsBox_cria(uvria_CaixaModo_2 *,uvria_TRect,bool);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CaixaModo_2 *,int32_t,int32_t,void *,int32_t);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t,bool);
UVRIA_JOGO(_ZN7CSeason4InitEv) extern void uvria_CSeason_Init(void);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_CStatModo_2 *uvria_CStat_cria_tipo(uvria_CStatModo_2 *,int32_t);
UVRIA_JOGO(_ZN18CFESGameModeSelect11GetSaveStatE9ESaveSlotR5CStati) extern bool uvria_CFESGameModeSelect_GetSaveStat(void *sem_uso,int32_t,uvria_CStatModo_2 *,int32_t);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CaixaModo_2 *,uvria_CStatModo_2 *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN18CFESGameModeSelect19InitTournamentStatsEv @0022a3c4
 * CFESGameModeSelect_GetSaveStat devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
void uvria_CFESGameModeSelect_InitTournamentStats(uvria_TelaModo_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    if(este->caixas->itens[1]) {
        uvria_CFEPanel_NullComponent(p,&este->caixas->itens[1]->peca);
        uvria_CaixaModo_2 *b=este->caixas->itens[1];
        if(b) b->peca.vt->destroi_e_apaga(&b->peca);
        este->caixas->itens[1]=NULL;
    }
    uvria_CaixaModo_2 *b=uvria_novo(sizeof *b,0,0);
    (void)uvria_CFEStatsBox_cria(b,uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p),true);
    este->caixas->itens[1]=b;uvria_CFEStatsBox_Setup(b,1,0,NULL,0);
    uvria_CDataBase_Init(0,false);uvria_CSeason_Init();
    uvria_CStatModo_2 stat;
    int32_t quantidade=1;
    for(int32_t slot=2;slot<=9;++slot) {
        uvria_CStatModo_2 *s=uvria_CStat_cria_tipo(&stat,5);
        int32_t r=uvria_CFESGameModeSelect_GetSaveStat(s,slot,&stat,quantidade);
        if((slot==3?r!=0:r==1)) {
            uvria_CFEStatsBox_AddStat(este->caixas->itens[1],&stat);++quantidade;
        } else if(slot==9&&quantidade==1) {
            (void)uvria_CStat_cria_tipo(&stat,0);
            uvria_xsprintf(stat.titulo,uvria_FTSstring(0x16f));
            uvria_xsprintf(stat.descricao,uvria_FTSstring(0x8d5));
            stat.estilo=2;uvria_CFEStatsBox_AddStat(este->caixas->itens[1],&stat);
        }
    }
    uvria_CFEPanel_AddComponent(p,&este->caixas->itens[1]->peca,0,-40.0f,7,false,false);
}
