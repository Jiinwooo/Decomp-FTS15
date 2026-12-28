/* Comparação dos atributos dos jogadores de uma equipe. */
#include "uvria_CFEPlayerStatsTable.h"
UVRIA_JOGO(_ZTV19CFEPlayerStatsTable) extern const void *const uvria_vt_CFEPlayerStatsTable[];
UVRIA_JOGO(_ZN8CFETableD1Ev) extern uvria_CFETable *uvria_CFETable_destroi(uvria_CFETable *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void desmontar(uvria_CFEPlayerStatsTable *este)
{
    este->tabela.peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEPlayerStatsTable+2);
    if(este->valores){uvria_apaga_vetor(este->valores);este->valores=NULL;}
    if(este->comparacao){uvria_apaga_vetor(este->comparacao);este->comparacao=NULL;}
    uvria_CFETable_destroi((uvria_CFETable *)&este->tabela);
}
/* _ZN19CFEPlayerStatsTableD2Ev @00200e34 */
uvria_CFEPlayerStatsTable *uvria_CFEPlayerStatsTable_destroi(uvria_CFEPlayerStatsTable *este){desmontar(este);return este;}
/* _ZN19CFEPlayerStatsTableD0Ev @00200e98 */
void uvria_CFEPlayerStatsTable_destroi_e_apaga(uvria_CFEPlayerStatsTable *este){desmontar(este);uvria_apaga(este);}
/* _ZN19CFEPlayerStatsTable29SetFirstSelectionIsGoalkeeperEb @00201990 */
void uvria_CFEPlayerStatsTable_SetFirstSelectionIsGoalkeeper(uvria_CFEPlayerStatsTable *este,bool goleiro)
{este->primeiro_goleiro=goleiro;}

UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *tab,int32_t c,float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *tab,int32_t coluna,int32_t linha,const char *formato,...);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
/* _ZN19CFEPlayerStatsTableC1EP12CFETeamTablei10EGroupTypeS2_b @00200c80 */
uvria_CFEPlayerStatsTable *uvria_CFEPlayerStatsTable_cria(uvria_CFEPlayerStatsTable *este,uvria_CFETeamTable *time,int32_t linhas,int32_t grupo,int32_t outro,bool resumida)
{
    uvria_CFETable *tab=(uvria_CFETable *)&este->tabela;
    uvria_CFETable_cria(tab,linhas,resumida?3:5,grupo,outro,NULL);
    este->tabela.peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEPlayerStatsTable+2);
    este->time=time;
    uvria_CFETable_SetColWidth(tab,0,5.0f);
    if(resumida){
        uvria_CFETable_SetColWidth(tab,1,72.0f);uvria_CFETable_SetColWidth(tab,2,35.0f);
    }else{
        uvria_CFETable_SetColWidth(tab,1,35.0f);uvria_CFETable_SetColWidth(tab,2,72.0f);
        uvria_CFETable_SetColWidth(tab,3,35.0f);uvria_CFETable_SetColWidth(tab,4,5.0f);
    }
    uint32_t n=(uint32_t)linhas;
    uint32_t bytes=n>UINT32_MAX/sizeof(int32_t)?UINT32_MAX:n*sizeof(int32_t);
    este->valores=uvria_novo_vetor(bytes,0,0);este->comparacao=uvria_novo_vetor(bytes,0,0);
    uvria_CFETable_SetCellLabel_formato(tab,-2,-2,"");uvria_CFETable_SetCellLabel_formato(tab,-1,-2,"");
    este->resumida=resumida;este->tabela.sinalizador_e8=false;este->primeiro_goleiro=false;
    for(unsigned i=0; i < 8; ++i)este->selecoes[i]=-1;
    return este;
}
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z23PU_GetStatValueFromEnumPK11TPlayerInfo15EPlayerStatTypeRi) extern int32_t uvria_PU_GetStatValueFromEnum(const uvria_TPlayerInfo *jogador,int32_t qual,int32_t *rotulo);
UVRIA_JOGO(dado_00606d50) extern const int32_t uvria_atributos_goleiro_tabela[11];
UVRIA_JOGO(dado_00606d7c) extern const int32_t uvria_atributos_resumidos_tabela[4];
/* _ZN19CFEPlayerStatsTable20GetPlayerStatFromRowE15EPlayerStatsRowPK11TPlayerInfobbR15TPlayerStatInfo @002017fc
*/
void uvria_CFEPlayerStatsTable_GetPlayerStatFromRow(uvria_CFEPlayerStatsTable *este,int32_t linha,const uvria_FichaEstatistica *ficha,bool goleiro,bool completa,uvria_InfoEstatistica *saida)
{
    (void)este;saida->valor=0;
    if(linha == 0){
        saida->rotulo=0x31;if(ficha)saida->valor=uvria_PU_GetPlayerRating_id(ficha->id);return;
    }
    if(linha == (completa?12:5)){
        saida->rotulo=0x19b;if(ficha)saida->valor=ficha->posicao;return;
    }
    if(completa && linha == 13){
        saida->rotulo=0x21;if(ficha)saida->valor=ficha->atributo_57;return;
    }
    /* A linha de posição já saiu: i=11 na lista completa, i=4 na resumida. */
    uint32_t i=(uint32_t)linha-1u;
    int32_t atributo=-1;
    if(completa){
        if(i < 11)atributo=goleiro?uvria_atributos_goleiro_tabela[i]:(int32_t)i;
    }else{
        if(!ficha)return;
        if(i < 4)atributo=uvria_atributos_resumidos_tabela[i];
    }
    saida->valor=uvria_PU_GetStatValueFromEnum((const uvria_TPlayerInfo *)ficha,atributo,&saida->rotulo);
}
