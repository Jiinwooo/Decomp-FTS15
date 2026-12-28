/* Dimensionamento e repetição das estatísticas na rolagem vertical. */
#include "uvria_CFEStatsBox.h"
UVRIA_JOGO(_ZN11CFEStatsBox23CalculateStatDimensionsEP5CStati) extern void uvria_CFEStatsBox_CalculateStatDimensions(uvria_CFEStatsBox *este,uvria_Estatistica_caixa *itens,int32_t total);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);

static void aumenta_lista(uvria_CFEStatsBox *este, int32_t total) {
    uvria_Estatistica_caixa *antigos=este->itens;
    uint32_t n=(uint32_t)total;
    uint32_t bytes=n>UINT32_MAX/sizeof(*antigos)?UINT32_MAX:n*(uint32_t)sizeof(*antigos);
    uvria_Estatistica_caixa *novos=uvria_novo_vetor(bytes,0,0);
    for(int32_t i=0;i<total;i++) {
        novos[i].tipo=0;
        memset(novos[i].conteudo,0,sizeof novos[i].conteudo);
    }
    este->itens=novos;
    if(antigos) {
        memcpy(novos,antigos,este->total*sizeof(*antigos));
        uvria_apaga_vetor(antigos);
    }
}
/* _ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection @0020e628
*/
void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este,int32_t tipo,int32_t total,uvria_Estatistica_caixa *entrada,int32_t direcao) {
    este->tipo=tipo;
    if(tipo==1) este->direcao=direcao;
    if(entrada) uvria_CFEStatsBox_CalculateStatDimensions(este,entrada,total);
    if(este->total<total) aumenta_lista(este,total);
    este->total=total;
    for(int32_t i=0;i<este->total;i++) {
        uvria_CFEStatsBox_CalculateStatDimensions(este,&entrada[i],1);
        memcpy(&este->itens[i],&entrada[i],sizeof entrada[i]);
        este->peca.vt->Process(&este->peca);
    }
    este->peca.vt->Process(&este->peca);
}
/* _ZN11CFEStatsBox15ShouldDuplicateEP5CStat @002105d8
*/
bool uvria_CFEStatsBox_ShouldDuplicate(uvria_CFEStatsBox *este,const uvria_Estatistica_caixa *item) {
    if(este->tipo!=1 || este->direcao!=0) return false;
    float soma=0;
    for(int32_t i=0;i<este->total;i++){
        soma+=este->itens[i].altura;
        if(i) soma+=14.0f;
    }
    if(!(soma>este->area.altura-8.0f)) return false;
    float ciclo=0, y=este->y;
    bool encontrado=false;
    for(int32_t i=0;i<este->total;i++){
        ciclo=ciclo+este->itens[i].altura+14.0f;
        if(&este->itens[i]==item) encontrado=true;
        if(!encontrado) y=y+este->itens[i].altura+14.0f;
    }
    if(este->total>0 && y+item->altura<este->area.y) y+=ciclo;
    uvria_CFEComponent *pai=(uvria_CFEComponent *)este->peca.painel;
    float borda=uvria_CFEComponent_GetDrawY(pai);
    float altura=uvria_CFEComponent_GetDrawH((const uvria_CFEComponent *)este->peca.painel);
    return ciclo+y < borda+altura;
}
