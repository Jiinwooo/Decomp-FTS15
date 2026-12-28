/* Geometria de menus, segunda frente. */
#include "uvria_CFEMenu.h"

typedef struct {
    int32_t tipo, id;
    bool linha_inteira, ativo;
    uint8_t desconhecido_a[2];
    float escala;
    int32_t *valores;
    uvria_letra **textos;
    int32_t valor, quantidade;
    int32_t *auxiliar;
    int32_t selecao, mascara, passo;
    bool repetir;
    uint8_t desconhecido_31[3];
    uint32_t cor_texto, cor_seta;
    int32_t desconhecido_3c;
} uvria_Opcao_menu_2;
UVRIA_LAYOUT32(uvria_Opcao_menu_2, textos, 0x14);
UVRIA_LAYOUT32(uvria_Opcao_menu_2, auxiliar, 0x20);
UVRIA_TAMANHO32(uvria_Opcao_menu_2, 0x40);

typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    int32_t linhas_inteiras, colunas;
    int32_t estilo;
    float altura, largura, espaco;
    int32_t selecao,anterior;
    uint8_t desconhecido_c8[8];
    uvria_Mudanca_menu *mudancas;
    bool tem_ids;
    uint8_t desconhecido_d5[7];
    uvria_Opcao_menu_2 *opcoes;
    int32_t desconhecido_e0, contador;
    bool flag;
    uint8_t desconhecido_e9[3];
    int32_t modo;
} uvria_CFEMenu_2;
UVRIA_LAYOUT32(uvria_CFEMenu_2, altura, 0xb4);
UVRIA_LAYOUT32(uvria_CFEMenu_2, largura, 0xb8);
UVRIA_LAYOUT32(uvria_CFEMenu_2, mudancas, 0xd0);
UVRIA_LAYOUT32(uvria_CFEMenu_2, opcoes, 0xdc);
UVRIA_LAYOUT32(uvria_CFEMenu_2, modo, 0xec);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);

/* _ZN7CFEMenu11RenderTableEv @001f2994
*/
void uvria_CFEMenu_RenderTable(uvria_CFEMenu_2 *este)
{
    for (int32_t i=0; i<este->total; ++i) {
        float x = uvria_CFEComponent_GetDrawX(&este->peca);
        float y = uvria_CFEComponent_GetDrawY(&este->peca);
        uvria_FTS2D_DrawRectCol(x, y+(float)i*este->altura, este->largura-2.0f,
                               este->altura-1.0f, (i&1) ? 0x55000000u : 0x55555555u);
    }
}

/* _ZN7CFEMenu13GetOptionRectEi @001f33b8
*/
uvria_TRect uvria_CFEMenu_GetOptionRect(uvria_CFEMenu_2 *este,int32_t indice)
{
    uvria_TRect r;
    if (este->estilo==1) {
        r.x=uvria_CFEComponent_GetDrawX(&este->peca);
        r.y=uvria_CFEComponent_GetDrawY(&este->peca)+(float)(int32_t)((float)indice*este->altura);
        r.largura=este->largura;
        r.altura=este->altura;
        return r;
    }
    uvria_Opcao_menu_2 *opcao=&este->opcoes[indice];
    if (opcao->linha_inteira) {
        r.x=uvria_CFEComponent_GetDrawX(&este->peca);
        float y=uvria_CFEComponent_GetDrawY(&este->peca);
        r.y=y+((float)indice*10.0f+(float)((int32_t)este->altura*indice));
        r.largura=este->largura;
    } else {
        r.largura=(este->largura-10.0f)*0.5f;
        if (opcao->auxiliar && opcao->id==-1) r.largura=r.largura+r.largura+10.0f;
        int32_t deslocamento=indice-este->linhas_inteiras;
        r.x=uvria_CFEComponent_GetDrawX(&este->peca);
        if (este->colunas!=1 && (deslocamento&1)) r.x=r.x+r.largura+10.0f;
        float y=uvria_CFEComponent_GetDrawY(&este->peca);
        float passo=este->altura+10.0f;
        r.y=(y+(float)este->linhas_inteiras*passo)+(float)(deslocamento/este->colunas)*passo;
    }
    if (opcao->tipo==2 && r.largura>230.0f) {
        r.x=(r.largura-230.0f)*0.5f+r.x;
        r.largura=230.0f;
    }
    r.altura=este->altura;
    return r;
}

UVRIA_JOGO(_ZTV7CFEMenu) extern const void *const uvria_vt_CFEMenu[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);

/* _ZN7CFEMenuD1Ev @001f1bc4 : os endereços 0x1f1c0c e 0x1f1c60 não são alcançáveis com vetores válidos.
*/
uvria_CFEMenu_2 *uvria_CFEMenu_destroi(uvria_CFEMenu_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEMenu+2);
    if (este->opcoes) {
        for (int32_t i=0; i<este->total; ++i) {
            uvria_Opcao_menu_2 *opcao=&este->opcoes[i];
            if (opcao->textos) {
                for (int32_t j=0; j<opcao->quantidade; ++j) {
                    if (opcao->textos[j]) {
                        uvria_apaga_vetor(opcao->textos[j]);
                        opcao->textos[j]=NULL;
                    }
                }
                uvria_apaga_vetor(opcao->textos);
                opcao->textos=NULL;
            }
        }
        uvria_apaga_vetor(este->opcoes);
        este->opcoes=NULL;
    }
    if (este->mudancas) {
        uvria_apaga_vetor(este->mudancas);
        este->mudancas=NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);

/* _ZN7CFEMenu5SetupEiii @001f1778
*/
void uvria_CFEMenu_Setup(uvria_CFEMenu_2 *este,int32_t total,int32_t colunas,int32_t inteiras)
{
    este->total=total;
    este->desconhecido_e0=-1;
    este->anterior=-1;
    este->linhas_inteiras=inteiras;
    este->colunas=colunas;
    uvria_Opcao_menu_2 *p=uvria_novo_vetor((uint32_t)(total*sizeof *p),0,0);
    for(int32_t i=0;i<total;++i) {
        uvria_Opcao_menu_2 *o=&p[i];
        o->linha_inteira=true;
        o->ativo=false;
        o->desconhecido_a[0]=0;
        o->escala=0.0f;
        o->valores=NULL;
        o->textos=NULL;
        o->valor=0;
        o->quantidade=0;
        o->auxiliar=NULL;
        o->selecao=2;
        o->mascara=0;
        o->passo=0;
        o->tipo=0;
        o->repetir=false;
        o->cor_texto=UINT32_MAX;
        o->cor_seta=UINT32_MAX;
        o->desconhecido_3c=0;
    }
    este->opcoes=p;
    if(este->estilo==1) {
        este->largura=uvria_CContext_s_fViewportWidth+uvria_CContext_s_fViewportWidth*-0.25f;
        float h=(uvria_CContext_s_fViewportHeight-22.0f)-22.0f;
        este->altura=h*0.125f;
        este->espaco=10.0f;
        uvria_CFEComponent_SetPosition(&este->peca,0.0f,0.0f,0,NULL);
        float w=este->largura;
        uvria_CFEComponent_SetDrawDimensions(&este->peca,w,h);
        uvria_CFEComponent_SetTouchDimensions(&este->peca,w,h);
    } else if(este->estilo==0) {
        este->altura=20.0f;
        este->largura=316.0f;
        este->espaco=10.0f;
        float h=0.0f;
        if(colunas==1) h=(float)total*20.0f+(float)(total-1)*10.0f;
        else {
            if(inteiras>0) h=((float)(inteiras-1)*10.0f+(float)inteiras*20.0f)+(inteiras<total?10.0f:0.0f);
            int32_t pares=total-inteiras;
            if(pares>0) {
                int32_t q=(pares+1)/2;
                h+=((float)(q-1)*10.0f+(float)q*20.0f);
            }
        }
        float x=(inteiras==0 && colunas==1)?-76.5f:-158.0f;
        uvria_CFEComponent_SetPosition(&este->peca,x,h*-0.5f,3,NULL);
        float w=este->largura;
        uvria_CFEComponent_SetDrawDimensions(&este->peca,w,h);
        uvria_CFEComponent_SetTouchDimensions(&este->peca,w,h);
    }
    este->selecao=-1;
    este->mudancas=uvria_novo_vetor((uint32_t)(este->total*sizeof *este->mudancas),0,0);
    __builtin_memset(este->mudancas,0,(size_t)este->total*sizeof *este->mudancas);
}
