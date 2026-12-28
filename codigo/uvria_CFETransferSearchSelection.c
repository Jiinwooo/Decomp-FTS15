/* Seletor de atributos do jogador na pesquisa de transferências. */
#include "uvria_CFETransferSearchSelection.h"
UVRIA_JOGO(_ZTV26CFETransferSearchSelection) extern const void *const uvria_vt_CFETransferSearchSelection[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEButtonD2Ev) extern uvria_CFEButton *uvria_CFEButton_destroi(uvria_CFEButton *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
/* _ZN26CFETransferSearchSelectionC2Ev @00223904 */
uvria_CFETransferSearchSelection *uvria_CFETransferSearchSelection_cria(uvria_CFETransferSearchSelection *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETransferSearchSelection+2);
    este->opcoes=NULL;este->multipla=false;este->indice=0;este->mascara=0;este->total=0;return este;
}
static void desmontar(uvria_CFETransferSearchSelection *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETransferSearchSelection+2);
    if(este->opcoes){
        uvria_VetorOpcoesBusca *vetor=UVRIA_DONO_DE(este->opcoes,uvria_VetorOpcoesBusca,opcoes);
        for(uint32_t n=vetor->quantos;n>0;--n)uvria_CFEButton_destroi((uvria_CFEButton *)&este->opcoes[n-1]);
        uvria_apaga_vetor(vetor);este->opcoes=NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN26CFETransferSearchSelectionD1Ev @00223948
*/
uvria_CFETransferSearchSelection *uvria_CFETransferSearchSelection_destroi(uvria_CFETransferSearchSelection *este){desmontar(este);return este;}
/* _ZN26CFETransferSearchSelectionD0Ev @002239c4
*/
void uvria_CFETransferSearchSelection_destroi_e_apaga(uvria_CFETransferSearchSelection *este){desmontar(este);uvria_apaga(este);}
/* _ZN26CFETransferSearchSelection12GetSelectionEv @00223e80 */
int32_t uvria_CFETransferSearchSelection_GetSelection(const uvria_CFETransferSearchSelection *este)
{return este->multipla?(int32_t)este->mascara:este->indice;}
/* _ZN26CFETransferSearchSelection6RenderEv @00223fd4
*/
void uvria_CFETransferSearchSelection_Render(uvria_CFETransferSearchSelection *este)
{
    for(int32_t i=0; i < este->total; ++i){
        uvria_CFEPanel *painel=este->peca.painel;
        if(painel){
            uvria_CFEComponent *b=&este->opcoes[i].peca;
            float x=painel->peca.vt->GetXOffset(&painel->peca);
            uvria_CFEComponent_SetManualOffset(b,x,0);
        }
        uvria_CFEComponent *b=&este->opcoes[i].peca;
        b->vt->Render(b);
    }
}
static uint32_t bit_da_opcao(uint32_t indice)
{
    /* O deslocamento variável do ARM usa o byte baixo; 32..255 dão zero. */
    unsigned pos=(uint8_t)indice;
    return pos<32?(UINT32_C(1)<<pos):0;
}
/* _ZN26CFETransferSearchSelection7ProcessEv @00223e98
*/
bool uvria_CFETransferSearchSelection_Process(uvria_CFETransferSearchSelection *este)
{
    bool mudou=false;
    for(int32_t i=0; i < este->total; ++i){
        uvria_OpcaoDaBusca *b=&este->opcoes[i];
        const uvria_OpcaoDaBusca_vt *vt=(const uvria_OpcaoDaBusca_vt *)b->peca.vt;
        bool pressionada=vt->Process(b);
        if(!mudou && pressionada){
            if(este->multipla)este->mascara^=bit_da_opcao((uint32_t)i);
            else este->indice=i;
            for(int32_t j=0; j < este->total; ++j)
                este->opcoes[j].marcada=este->multipla?(este->mascara & bit_da_opcao((uint32_t)j))!=0:i == j;
            mudou=true;
        }
    }
    return mudou;
}
