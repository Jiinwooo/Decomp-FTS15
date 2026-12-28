extern float uvria_rodape_ios;
/* Ciclo de painéis, dimensões e composição da tela. */
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEComponent peca;
    uint32_t opcoes;
    uint8_t desconhecido_a8[4];
    uvria_CFEComponent_painel *itens[32];
    int32_t total;
    int32_t desconhecido_130,coluna;
    int32_t ordem_primeira_coluna,aberto[3],mascara_colunas;
    float peso_altura;
    uvria_letra *titulo;
    bool vip;
    uint8_t desconhecido_155[7];
    uint32_t quadro;
    uint8_t desconhecido_160[4];
    void *contorno;
    uvria_Particula_painel *particulas[2];
    void *brilhos[2];
} uvria_PainelScreen_2;
UVRIA_LAYOUT32(uvria_PainelScreen_2,coluna,0x134);
UVRIA_LAYOUT32(uvria_PainelScreen_2,peso_altura,0x14c);
typedef struct {
    uvria_CFEScreen tela;
    uvria_PainelScreen_2 *paineis[4][10];
    int32_t totais[4];
    float espacos[4];
} uvria_CFEPanelScreen_2;
UVRIA_TAMANHO32(uvria_CFEPanelScreen_2,0xec);
UVRIA_LAYOUT32(uvria_CFEPanelScreen_2,totais,0xcc);
UVRIA_JOGO(_ZN8CFEPanel16RenderComponentsEv) extern void uvria_CFEPanel_RenderComponents(uvria_PainelScreen_2 *este);
UVRIA_JOGO(_ZN8CFEPanel16RenderForegroundEv) extern void uvria_CFEPanel_RenderForeground(uvria_PainelScreen_2 *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen11DeletePanelEii) extern void uvria_CFEPanelScreen_DeletePanel(uvria_CFEPanelScreen_2 *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel5SetupEiib) extern int32_t uvria_CFEPanel_Setup(uvria_PainelScreen_2 *este,int32_t y,int32_t altura,bool refazer);

/* _ZN14CFEPanelScreen7ProcessEv @001fac78 */
void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen_2 *este)
{
    for(int32_t c=0;c<(int32_t)(sizeof este->paineis/sizeof este->paineis[0]);++c)
        for(int32_t i=0;i<este->totais[c];++i)
            if(este->paineis[c][i]) {
                uvria_CFEComponent *p=&este->paineis[c][i]->peca;
                p->vt->Process(p);
            }
}

/* _ZN14CFEPanelScreen16RenderComponentsEv @001faecc */
void uvria_CFEPanelScreen_RenderComponents(uvria_CFEPanelScreen_2 *este)
{
    for(int32_t c=0;c<(int32_t)(sizeof este->paineis/sizeof este->paineis[0]);++c)
        for(int32_t i=0;i<este->totais[c];++i) {
            uvria_PainelScreen_2 *p=este->paineis[c][i];
            if(p->coluna==c) uvria_CFEPanel_RenderComponents(p);
        }
}

/* _ZN14CFEPanelScreen15CalcPanelHeightEii @001faa34 */
int32_t uvria_CFEPanelScreen_CalcPanelHeight(uvria_CFEPanelScreen_2 *este,int32_t coluna,int32_t ordem)
{
    int32_t total=este->totais[coluna];
    float intervalos=(float)(total+1);
    float h=uvria_CContext_s_fViewportHeight-22.0f-uvria_rodape_ios;
    float sobra=(float)este->tela.desconhecido_10;
    int32_t ocupado=0;
    for(int32_t i=0;i<ordem;++i)
        ocupado=(int32_t)((float)ocupado+uvria_CFEComponent_GetDrawH(&este->paineis[coluna][i]->peca));
    float peso=0.0f;
    for(int32_t i=ordem;i<este->totais[coluna];++i)
        peso+=este->paineis[coluna][i]->peso_altura;
    int32_t livre=(int32_t)(((h-22.0f)+intervalos*-2.0f)-sobra)-ocupado;
    return (int32_t)((float)livre*(este->paineis[coluna][ordem]->peso_altura/peso));
}

/* _ZN14CFEPanelScreen15DeleteAllPanelsEv @001fb0a8
 * a dimensão do vetor define a fronteira; não existe quinta coluna. */
void uvria_CFEPanelScreen_DeleteAllPanels(uvria_CFEPanelScreen_2 *este)
{
    for(int32_t c=0;c<(int32_t)(sizeof este->paineis/sizeof este->paineis[0]);++c)
        for(int32_t i=0;i<(int32_t)(sizeof este->paineis[c]/sizeof este->paineis[c][0]);++i)
            if(este->paineis[c][i]) uvria_CFEPanelScreen_DeletePanel(este,c,i);
}

/* _ZN14CFEPanelScreen11SetupPanelsEib @001fa948 */
void uvria_CFEPanelScreen_SetupPanels(uvria_CFEPanelScreen_2 *este,int32_t coluna,bool refazer)
{
    for(int32_t i=0;i<este->totais[coluna];++i) {
        int32_t ocupado=0;
        for(int32_t j=0;j<i;++j)
            ocupado=(int32_t)((float)ocupado+uvria_CFEComponent_GetDrawH(&este->paineis[coluna][j]->peca));
        int32_t y=este->tela.desconhecido_10+ocupado+22;
        int32_t h=uvria_CFEPanelScreen_CalcPanelHeight(este,coluna,i);
        float ord=(float)(i+1);
        (void)uvria_CFEPanel_Setup(este->paineis[coluna][i],(int32_t)(ord+ord+(float)y),h,refazer);
    }
}

/* _ZN14CFEPanelScreen12RenderTitlesEv @001fafb8 */
void uvria_CFEPanelScreen_RenderTitles(uvria_CFEPanelScreen_2 *este)
{
    for(int32_t c=0;c<(int32_t)(sizeof este->paineis/sizeof este->paineis[0]);++c)
        for(int32_t i=0;i<este->totais[c];++i) {
            uvria_PainelScreen_2 *p=este->paineis[c][i];
            if(p->coluna==c) uvria_CFEPanel_RenderForeground(p);
        }
}

/* _ZN14CFEPanelScreen6RenderEbbPFvPvES0_ @001fad74 */
void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen_2 *este,bool componentes,bool depois,void (*desenha)(void *),void *dados)
{
    for(int32_t c=0;c<(int32_t)(sizeof este->paineis/sizeof este->paineis[0]);++c)
        for(int32_t i=0;i<este->totais[c];++i) {
            uvria_PainelScreen_2 *p=este->paineis[c][i];
            if(p->coluna==c) p->peca.vt->Render(&p->peca);
        }
    if(desenha) desenha(dados);
    if(componentes&&!depois) uvria_CFEPanelScreen_RenderComponents(este);
    uvria_CFEPanelScreen_RenderTitles(este);
    if(componentes&&depois) uvria_CFEPanelScreen_RenderComponents(este);
}

UVRIA_TAMANHO32(uvria_PainelScreen_2,0x178);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanelC2Ev) extern uvria_PainelScreen_2 *uvria_CFEPanel_cria(uvria_PainelScreen_2 *);
UVRIA_JOGO(_ZN8CFEPanel9SetIntialEiiif) extern void uvria_CFEPanel_SetIntial(uvria_PainelScreen_2 *,int32_t,int32_t,int32_t,float);
/* _ZN14CFEPanelScreen8AddPanelEiif @001fa668 */
void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen_2 *este,int32_t mascara,int32_t quantidade,float peso)
{
    float espaco=peso-1.0f;
    for(int32_t i=0;i<quantidade;++i) {
        int32_t primeiro=-1;
        for(int32_t c=0;c<4;++c) {
            if(!(mascara&(1<<c))) continue;
            este->espacos[c]=espaco+este->espacos[c];
            uvria_PainelScreen_2 *p;
            if(primeiro<0) {
                p=uvria_CFEPanel_cria(uvria_novo(sizeof *p,0,0));
                primeiro=c;
            } else p=este->paineis[primeiro][este->totais[primeiro]-1];
            este->paineis[c][este->totais[c]]=p;
            uvria_CFEPanel_SetIntial(p,mascara,c,este->totais[c],peso);
            ++este->totais[c];
        }
        if(i==quantidade-1) for(int32_t c=0;c<4;++c)
            if(mascara&(1<<c)) uvria_CFEPanelScreen_SetupPanels(este,c,false);
    }
}
