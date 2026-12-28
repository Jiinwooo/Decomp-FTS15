/* Segunda frente de opções distribuídas pelos painéis. */
#include "uvria_CFEPanel.h"

typedef struct {
    int32_t estilo;
    intptr_t id_texto;
    uint8_t desconhecido_8;
    bool bloqueado;
    uint8_t desconhecido_a[2];
    float escala;
    int32_t *valor;
    uvria_letra **textos;
    int32_t minimo,maximo;
    int32_t *valores;
    int32_t alinhamento;
    bool repetir,flag_29;
    uint8_t desconhecido_2a[2];
    int32_t passo;
    const char *imagem;
    bool inicial;
    uint8_t desconhecido_35[3];
} uvria_OpcaoPainel_2;
UVRIA_LAYOUT32(uvria_OpcaoPainel_2,textos,0x14);
UVRIA_LAYOUT32(uvria_OpcaoPainel_2,alinhamento,0x24);
UVRIA_LAYOUT32(uvria_OpcaoPainel_2,inicial,0x34);
UVRIA_TAMANHO32(uvria_OpcaoPainel_2,0x38);
typedef struct { uint8_t valor; } uvria_AlteradaPainel_2;
typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    float altura,largura,espaco;
    int32_t anterior;
    uint8_t desconhecido_b8[4];
    uvria_AlteradaPainel_2 *alteradas;
    bool usa_ids;
    uint8_t desconhecido_c1[7];
    uvria_OpcaoPainel_2 *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecao;
    bool tem_selecao,tem_texto;
    uint8_t desconhecido_d6[2];
} uvria_CFEPanelMenu_2;
UVRIA_LAYOUT32(uvria_CFEPanelMenu_2,opcoes,0xc8);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_2,tem_selecao,0xd4);
UVRIA_TAMANHO32(uvria_CFEPanelMenu_2,0xd8);

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZTV12CFEPanelMenu) extern const void *const uvria_vt_CFEPanelMenu[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);

/* _ZN12CFEPanelMenu17GetOptionSettingXEi @001fa40c
*/
float uvria_CFEPanelMenu_GetOptionSettingX(uvria_CFEPanelMenu_2 *este,int32_t indice)
{
    uvria_OpcaoPainel_2 *o=&este->opcoes[indice];
    int32_t id=(int32_t)o->id_texto;
    uvria_CFEComponent *p=&este->paineis[indice]->peca;
    float x=uvria_CFEComponent_GetDrawX(p);
    (void)uvria_CFEComponent_GetDrawY(&este->peca);
    (void)uvria_CFEComponent_GetDrawY(p);
    (void)uvria_CFEComponent_GetDrawH(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    if(o->estilo==1) return x+(id==-1?w*0.5f:(w*3.0f)*0.25f);
    return x+w*0.5f+1.0f;
}

/* _ZN12CFEPanelMenu12GetTouchRectEi @001f988c
*/
uvria_TRect uvria_CFEPanelMenu_GetTouchRect(uvria_CFEPanelMenu_2 *este,int32_t indice)
{
    uvria_CFEComponent *p=&este->paineis[indice]->peca;
    uvria_TRect r;
    r.x=uvria_CFEComponent_GetDrawX(p);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    float py=uvria_CFEComponent_GetDrawY(p);
    float h=uvria_CFEComponent_GetDrawH(p);
    r.y=((y+py)+h)-este->altura;
    r.largura=uvria_CFEComponent_GetDrawW(p);
    r.altura=este->altura;
    if(((uint32_t)este->opcoes[indice].estilo-1u)>1u) {
        r.y=uvria_CFEComponent_GetDrawY(p);
        r.altura=uvria_CFEComponent_GetDrawH(p);
        r.x=uvria_CFEComponent_GetDrawX(p);
        r.largura=uvria_CFEComponent_GetDrawW(p);
    }
    return r;
}

/* _ZN12CFEPanelMenu5SetupEii @001f8ae8
*/
void uvria_CFEPanelMenu_Setup(uvria_CFEPanelMenu_2 *este,int32_t total,int32_t largura)
{
    este->total=total;
    este->selecao=(int32_t)(int8_t)((int32_t)este->tem_selecao-1);
    uint64_t bytes=(uint64_t)(uint32_t)total*sizeof(uvria_OpcaoPainel_2);
    este->opcoes=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
    __builtin_memset(este->opcoes,0,(size_t)este->total*sizeof *este->opcoes);
    este->largura=(float)largura;este->altura=20.0f;este->espaco=10.0f;
    uvria_CFEComponent_SetPosition(&este->peca,0.0f,0.0f,0,NULL);
    uvria_CFEComponent_SetDrawDimensions(&este->peca,0.0f,0.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca,0.0f,0.0f);
    este->anterior=-1;
    este->alteradas=uvria_novo_vetor(este->total<0?UINT32_MAX:(uint32_t)este->total,0,0);
    __builtin_memset(este->alteradas,0,(size_t)este->total);
}

/* _ZN12CFEPanelMenuD1Ev @001f8f20
*/
void uvria_CFEPanelMenu_destroi(uvria_CFEPanelMenu_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEPanelMenu+2);
    if(este->opcoes) {
        for(int32_t i=0;i<este->total;++i) {
            uvria_OpcaoPainel_2 *o=&este->opcoes[i];
            if(o->textos) {
                for(int32_t j=0;j<o->maximo-o->minimo;++j)
                    if(o->textos[j]) { uvria_apaga_vetor(o->textos[j]);o->textos[j]=NULL; }
                if(o->textos) uvria_apaga_vetor(o->textos);
                o->textos=NULL;
            }
        }
        if(este->opcoes) { uvria_apaga_vetor(este->opcoes);este->opcoes=NULL; }
    }
    if(este->paineis) { uvria_apaga_vetor(este->paineis);este->paineis=NULL; }
    if(este->alteradas) { uvria_apaga_vetor(este->alteradas);este->alteradas=NULL; }
    uvria_CFEComponent_destroi(&este->peca);
}

