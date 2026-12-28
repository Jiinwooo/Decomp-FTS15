/* Aparência e geometria de tabelas, segunda frente. */
#include "uvria_CFETable.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    void *dados;
    int32_t parametro;
    uvria_letra *rotulo;
    uvria_CFETable *tabela;
    int32_t conteudo, opcoes;
    int32_t fonte;
    float tamanho_texto;
    float desvio_x, desvio_y;
    uint32_t cor_texto;
    uint32_t desconhecido_d4,cor_fundo;
    int32_t alinhamento;
    bool flag_e0;
    uint8_t desconhecido_e1[3];
    float escala;
    char *imagem;
    float largura_imagem, altura_imagem;
    int32_t modo_imagem, id_imagem;
} uvria_CFETableCell_2;
UVRIA_LAYOUT32(uvria_CFETableCell_2, opcoes, 0xbc);
UVRIA_LAYOUT32(uvria_CFETableCell_2, desvio_x, 0xc8);
UVRIA_LAYOUT32(uvria_CFETableCell_2, cor_texto, 0xd0);
UVRIA_LAYOUT32(uvria_CFETableCell_2, alinhamento, 0xdc);
UVRIA_LAYOUT32(uvria_CFETableCell_2, imagem, 0xe8);
UVRIA_LAYOUT32(uvria_CFETableCell_2, id_imagem, 0xf8);

typedef struct { int32_t valor; } uvria_ColunaAux_2;
typedef struct { uvria_CFETableCell_2 *p; } uvria_CelulaRef_2;

typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho, *pulso;
    int32_t colunas, linhas, total;
    uvria_CFETableCell_2 **celulas;
    uvria_ColunaAux_2 *auxiliar;
    int32_t tipo_selecao,tipo_destaque;
    uvria_TPoint selecao,destaque;
    int32_t anterior_coluna,anterior_linha,desconhecido_e0,desconhecido_e4;
    bool visivel;
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente,flag_f9,efeitos_iniciados,flag_fb;
    uvria_CFEPanel *painel;
    uvria_TRect titulo;
    int32_t desconhecido_110;
    uint32_t cor_114;
} uvria_CFETable_2;
UVRIA_TAMANHO32(uvria_CFETable_2,0x118);
UVRIA_LAYOUT32(uvria_CFETable_2, celulas, 0xb8);

static uvria_CFETableCell_2 *celula(uvria_CFETable_2 *este,int32_t coluna,int32_t linha)
{
    if (coluna==-1) coluna=este->colunas;
    if (linha==-1) linha=este->linhas;
    int32_t indice=(este->colunas+1)*linha+coluna;
    return este->celulas[indice>=0 && indice<este->total ? indice : 0];
}

/* _ZN8CFETable17SetColTextXOffsetEif @0021a374
*/
void uvria_CFETable_SetColTextXOffset(uvria_CFETable_2 *este,int32_t coluna,float x)
{
    /* O cabeçalho usa a linha de índice este->linhas diretamente. */
    int32_t c=coluna==-1 ? este->colunas : coluna;
    int32_t indice=(este->colunas+1)*este->linhas+c;
    este->celulas[indice>=0 && indice<este->total ? indice : 0]->desvio_x=x;
    for(int32_t linha=0;linha<este->linhas;++linha)
        celula(este,coluna,linha)->desvio_x=x;
}

/* _ZN8CFETable16SetRowTextColourEij @0021b464 : 0x21b4c8 inalcançável no ramo de todas as linhas: cabeçalhos se tornam índices não negativos.
*/
void uvria_CFETable_SetRowTextColour(uvria_CFETable_2 *este,int32_t linha,uint32_t cor)
{
    if(linha==-2) {
        for(int32_t l=-1;l<este->linhas;++l)
            for(int32_t c=-1;c<este->colunas;++c)
                celula(este,c,l)->cor_texto=cor;
    } else {
        for(int32_t c=-1;c<este->colunas;++c)
            celula(este,c,linha)->cor_texto=cor;
    }
}

/* _ZN8CFETable13SetTextColourEiij @0021af8c : 0x21aff4 inalcançável no ramo de todas as células: cabeçalhos se tornam índices não negativos.
*/
void uvria_CFETable_SetTextColour(uvria_CFETable_2 *este,int32_t coluna,int32_t linha,uint32_t cor)
{
    if(coluna==-2 && linha==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            for(int32_t l=-1;l<este->linhas;++l)
                celula(este,c,l)->cor_texto=cor;
    } else if(coluna==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            celula(este,c,linha)->cor_texto=cor;
    } else if(linha==-2) {
        for(int32_t l=-1;l<este->linhas;++l)
            celula(este,coluna,l)->cor_texto=cor;
    } else celula(este,coluna,linha)->cor_texto=cor;
}

/* _ZN8CFETable11SetCellFlagEiii @0021a924 : 0x21a98c inalcançável no ramo de todas as células: cabeçalhos se tornam índices não negativos.
*/
void uvria_CFETable_SetCellFlag(uvria_CFETable_2 *este,int32_t coluna,int32_t linha,int32_t flag)
{
    if(coluna==-2 && linha==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            for(int32_t l=-1;l<este->linhas;++l)
                celula(este,c,l)->opcoes=flag;
    } else if(coluna==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            celula(este,c,linha)->opcoes=flag;
    } else if(linha==-2) {
        for(int32_t l=-1;l<este->linhas;++l)
            celula(este,coluna,l)->opcoes=flag;
    } else celula(este,coluna,linha)->opcoes=flag;
}

static void atributos(uvria_CFETableCell_2 *c,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,float escala)
{
    c->fonte=fonte;
    c->alinhamento=alinhamento;
    c->tamanho_texto=tamanho;
    c->escala=escala;
    c->cor_texto=cor;
}

/* _ZN8CFETable15SetCellTextAttrEiiiifjjf @00217ff0 : 0x218068 inalcançável no laço de todas as células: cabeçalhos são índices não negativos.
*/
void uvria_CFETable_SetCellTextAttr(uvria_CFETable_2 *este,int32_t coluna,int32_t linha,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,uint32_t nao_usado,float escala)
{
    (void)nao_usado;
    if(coluna==-2 && linha==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            for(int32_t l=-1;l<este->linhas;++l)
                atributos(celula(este,c,l),alinhamento,fonte,tamanho,cor,escala);
    } else if(coluna==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            atributos(celula(este,c,linha),alinhamento,fonte,tamanho,cor,escala);
    } else if(linha==-2) {
        for(int32_t l=-1;l<este->linhas;++l)
            atributos(celula(este,coluna,l),alinhamento,fonte,tamanho,cor,escala);
    } else atributos(celula(este,coluna,linha),alinhamento,fonte,tamanho,cor,escala);
}

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);

/* _ZN8CFETable20SetCellImageOverrideEiiiPKciffi @0021a600
*/
void uvria_CFETable_SetCellImageOverride(uvria_CFETable_2 *este,int32_t coluna,int32_t linha,int32_t flag,const char *nome,int32_t id,float largura,float altura,int32_t modo)
{
    uvria_CFETableCell_2 *c=celula(este,coluna,linha);
    c->conteudo=3;
    c->modo_imagem=modo;
    c->largura_imagem=largura;
    c->altura_imagem=altura;
    c->opcoes=flag;
    if(c->imagem) {
        uvria_apaga_vetor(c->imagem);
        c->imagem=NULL;
    }
    if(nome) {
        size_t n=strlen(nome);
        if(n>0) {
            c->imagem=uvria_novo_vetor((uint32_t)n+1u,0,0);
            strcpy(c->imagem,nome);
        }
    }
    if(id!=-1) {
        c->conteudo=2;
        c->id_imagem=id;
    }
}

UVRIA_JOGO(_ZTV8CFETable) extern const void *const uvria_vt_CFETable[];
UVRIA_JOGO(_ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim) extern void uvria_CFEEffects_StopHorizontalPulseAnimation(void *pulso);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);

/* _ZN8CFETableD1Ev @0021820c
*/
uvria_CFETable_2 *uvria_CFETable_destroi(uvria_CFETable_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETable+2);
    uvria_CFEEffects_StopHorizontalPulseAnimation(este->pulso);
    if(este->auxiliar) {
        uvria_apaga_vetor(este->auxiliar);
        este->auxiliar=NULL;
    }
    for(int32_t i=0;i<este->total;++i) {
        if(este->celulas[i]) {
            uvria_CFEComponent *c=&este->celulas[i]->peca;
            c->vt->destroi_e_apaga(c);
            este->celulas[i]=NULL;
        }
    }
    if(este->celulas) {
        uvria_apaga_vetor(este->celulas);
        este->celulas=NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_CFETable_2 *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawWEf) extern void uvria_CFEComponent_SetDrawW(uvria_CFEComponent *este,float largura);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchWEf) extern void uvria_CFEComponent_SetTouchW(uvria_CFEComponent *este,float largura);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawHEf) extern void uvria_CFEComponent_SetDrawH(uvria_CFEComponent *este,float altura);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchHEf) extern void uvria_CFEComponent_SetTouchH(uvria_CFEComponent *este,float altura);

/* _ZN8CFETable11SetColWidthEif @00217acc : 0x217b60 inalcançáveis: índices produzidos pelos laços com dimensões válidas são não negativos.
*/
void uvria_CFETable_SetColWidth(uvria_CFETable_2 *este,int32_t coluna,float largura)
{
    float diferenca=0;
    if(coluna==-2) {
        float desejada=(float)este->colunas*largura;
        diferenca=desejada-uvria_CFEComponent_GetDrawW(&este->peca);
        for(int32_t l=-1;l<este->linhas;++l)
            for(int32_t c=-1;c<este->colunas;++c) {
                uvria_CFEComponent *p=&celula(este,c,l)->peca;
                p->vt->SetW(p,largura);
            }
    } else if(este->linhas>=0) {
        float anterior=0;
        for(int32_t l=-1;l<este->linhas;++l) {
            uvria_CFEComponent *p=&celula(este,coluna,l)->peca;
            anterior=uvria_CFEComponent_GetDrawW(p);
            p->vt->SetW(p,largura);
        }
        diferenca=largura-anterior;
    }
    if(diferenca!=0.0f) {
        float w=diferenca+uvria_CFEComponent_GetDrawW(&este->peca);
        uvria_CFEComponent_SetDrawW(&este->peca,w);
        uvria_CFEComponent_SetTouchW(&este->peca,w);
    }
    uvria_CFETable_RefreshCellPositions(este);
}

/* _ZN8CFETable12SetRowHeightEif @00217c74 : 0x217d0c inalcançáveis: índices produzidos pelos laços com dimensões válidas são não negativos.
*/
void uvria_CFETable_SetRowHeight(uvria_CFETable_2 *este,int32_t linha,float altura)
{
    altura=(float)(int32_t)altura;
    float diferenca=0;
    if(linha==-2) {
        float desejada=altura*(float)este->linhas;
        diferenca=desejada-uvria_CFEComponent_GetDrawH(&este->peca);
        for(int32_t l=-1;l<este->linhas;++l)
            for(int32_t c=-1;c<este->colunas;++c) {
                uvria_CFEComponent *p=&celula(este,c,l)->peca;
                p->vt->SetH(p,altura);
            }
    } else if(este->colunas>=0) {
        float anterior=0;
        for(int32_t c=-1;c<este->colunas;++c) {
            uvria_CFEComponent *p=&celula(este,c,linha)->peca;
            anterior=uvria_CFEComponent_GetDrawH(p);
            p->vt->SetH(p,altura);
        }
        diferenca=altura-anterior;
    }
    if(diferenca!=0.0f) {
        float h=diferenca+uvria_CFEComponent_GetDrawH(&este->peca);
        uvria_CFEComponent_SetDrawH(&este->peca,h);
        uvria_CFEComponent_SetTouchH(&este->peca,h);
    }
    uvria_CFETable_RefreshCellPositions(este);
}

/* _ZN8CFETable4SetWEf @002187c4 : 0x218804, 0x218868 inalcançáveis: índices produzidos pelos laços com dimensões válidas são não negativos.
*/
void uvria_CFETable_SetW(uvria_CFETable_2 *este,float largura)
{
    float soma=0.0f;
    for(int32_t c=0;c<este->colunas;++c)
        soma+=uvria_CFEComponent_GetDrawW(&celula(este,c,0)->peca);
    if(este->colunas>0) {
        float proporcao=largura/soma;
        if(proporcao!=1.0f) {
            for(int32_t c=0;c<este->colunas;++c) {
                float w=uvria_CFEComponent_GetDrawW(&celula(este,c,0)->peca);
                uvria_CFETable_SetColWidth(este,c,proporcao*w);
            }
        }
    }
}

/* _ZN8CFETable4SetHEf @002188ec : 0x218944, 0x218980, 0x2189cc, 0x218a38, 0x218a74 inalcançáveis: índices produzidos pelos laços com dimensões válidas são não negativos.
*/
void uvria_CFETable_SetH(uvria_CFETable_2 *este,float altura)
{
    for(int32_t c=-1;c<este->colunas;++c) {
        if(celula(este,c,-1)->rotulo) {
            altura-=uvria_CFEComponent_GetDrawH(&celula(este,0,-1)->peca);
            break;
        }
    }
    float soma=0.0f;
    for(int32_t l=0;l<este->linhas;++l)
        soma+=uvria_CFEComponent_GetDrawH(&celula(este,0,l)->peca);
    if(este->linhas>0 && altura/soma!=1.0f) {
        for(int32_t l=0;l<este->linhas;++l) {
            float h=uvria_CFEComponent_GetDrawH(&celula(este,0,l)->peca);
            float anterior=uvria_CFEComponent_GetDrawH(&celula(este,0,l)->peca);
            float nova=(altura/soma)*h;
            if(l==este->linhas-1) nova=altura;
            nova=(float)(int32_t)nova;
            uvria_CFETable_SetRowHeight(este,l,nova);
            altura-=nova;
            soma-=anterior;
        }
    }
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x,float y,float largura,float altura,uint32_t cor,bool arredonda,float raio,int32_t estilo,float escala,bool contorno,uint32_t cor_contorno);

/* _ZN8CFETable19GetRowHighlightRectEi @00219fdc
*/
uvria_TRect uvria_CFETable_GetRowHighlightRect(uvria_CFETable_2 *este,int32_t linha)
{
    uvria_CFEComponent *c=&celula(este,0,linha)->peca;
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(c);
    float deslocamento=linha>0 ? 1.0f : 0.0f;
    float margem=linha<este->linhas-1 ? deslocamento : 0.0f;
    float y=uvria_CFEComponent_GetDrawY(c);
    float h=uvria_CFEComponent_GetDrawH(c);
    y=deslocamento+y;
    h=h-margem;
    if(este->peca.painel && !este->peca.rolagem) {
        uvria_CFEComponent *painel=(uvria_CFEComponent *)este->peca.painel;
        float py=uvria_CFEComponent_GetDrawY(painel);
        float ph=uvria_CFEComponent_GetDrawH(painel);
        if(py+ph-1.0f<y+h) {
            py=uvria_CFEComponent_GetDrawY(painel);
            ph=uvria_CFEComponent_GetDrawH(painel);
            h=(py+ph-1.0f)-y;
        }
    }
    r.y=y; r.altura=h;
    r.largura=uvria_CFEComponent_GetDrawW(&este->peca);
    return r;
}

/* _ZN8CFETable21RenderTitleBackgroundEv @0021a110
*/
void uvria_CFETable_RenderTitleBackground(uvria_CFETable_2 *este)
{
    for(int32_t c=-1;c<este->colunas;++c) {
        if(celula(este,c,-1)->rotulo) {
            uvria_CFEComponent *primeira=&celula(este,0,-1)->peca;
            float y=uvria_CFEComponent_GetDrawY(&este->peca);
            if(este->peca.rolagem) y-=este->peca.rolagem->desvio_y;
            float x=uvria_CFEComponent_GetDrawX(&este->peca);
            float w=uvria_CFEComponent_GetDrawW(&este->peca);
            float h=uvria_CFEComponent_GetDrawH(primeira);
            uvria_FEBU_RoundedBox_coordenadas(x,y,w,h,0xffe6293bu,true,0.0f,0,1.0f,false,0xff000000u);
            return;
        }
    }
}

UVRIA_JOGO(_ZN12CFETableCell8SetLabelEPKwbi) extern void uvria_CFETableCell_SetLabel(uvria_CFETableCell_2 *este,const uvria_letra *texto,bool maiusculas,int32_t opcoes);

/* _ZN8CFETable12SetCellLabelEiiPKwbi @0021a6d0 : 0x21a754 inalcançável no ramo de todas as células: cabeçalhos são índices não negativos.
*/
void uvria_CFETable_SetCellLabel(uvria_CFETable_2 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool maiusculas,int32_t opcoes)
{
    if(coluna==-2 && linha==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            for(int32_t l=-1;l<este->linhas;++l)
                uvria_CFETableCell_SetLabel(celula(este,c,l),texto,maiusculas,opcoes);
    } else if(coluna==-2) {
        for(int32_t c=-1;c<este->colunas;++c)
            uvria_CFETableCell_SetLabel(celula(este,c,linha),texto,maiusculas,opcoes);
    } else if(linha==-2) {
        for(int32_t l=-1;l<este->linhas;++l)
            uvria_CFETableCell_SetLabel(celula(este,coluna,l),texto,maiusculas,opcoes);
    } else {
        if(coluna==-1 || linha==-1) {
            uvria_CFETableCell_SetLabel(celula(este,coluna,linha),texto,true,opcoes);
            uvria_CFETable_RefreshCellPositions(este);
        } else uvria_CFETableCell_SetLabel(celula(este,coluna,linha),texto,maiusculas,opcoes);
    }
}

static int32_t indice_troca(const uvria_CFETable_2 *este,int32_t coluna,int32_t linha)
{
    if(coluna==-1) coluna=este->colunas;
    if(linha==-1) linha=este->linhas;
    int32_t i=(este->colunas+1)*linha+coluna;
    return i>=0 && i<este->total?i:0;
}
static void troca_coordenada(uvria_TPoint *p,int32_t c1,int32_t l1,int32_t c2,int32_t l2)
{
    if(p->x==c1 && p->y==l1) {p->x=c2;p->y=l2;}
    else if(p->x==c2 && p->y==l2) {p->x=c1;p->y=l1;}
}
static void troca_celulas(uvria_CFETable_2 *este,int32_t c1,int32_t l1,int32_t c2,int32_t l2)
{
    int32_t a=indice_troca(este,c1,l1),b=indice_troca(este,c2,l2);
    troca_coordenada(&este->selecao,c1,l1,c2,l2);
    troca_coordenada(&este->destaque,c1,l1,c2,l2);
    uvria_CFETableCell_2 *temp=este->celulas[b];
    este->celulas[b]=este->celulas[a];
    este->celulas[a]=temp;
}
/* _ZN8CFETable4SwapEiiii10EGroupType @0021b930
*/
void uvria_CFETable_Swap(uvria_CFETable_2 *este,int32_t coluna1,int32_t linha1,int32_t coluna2,int32_t linha2,int32_t grupo)
{
    if(grupo==1) troca_celulas(este,coluna1,linha1,coluna2,linha2);
    else if(grupo==2) {
        for(int32_t c=-1;c<este->colunas;++c) troca_celulas(este,c,linha1,c,linha2);
    } else if(grupo==3) {
        for(int32_t l=-1;l<este->linhas;++l) troca_celulas(este,coluna1,l,coluna2,l);
    }
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV12CFETableCell) extern const void *const uvria_vt_CFETableCell[];
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);

static void estilo_celula(uvria_CFETableCell_2 *c)
{
    c->fonte=2;
    c->alinhamento=2;
    c->tamanho_texto=1.0f;
    c->escala=-1.0f;
    c->cor_texto=UINT32_MAX;
}

/* _ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel @002176d8 : 0x217948 0x2179c8 0x217a50 são fallbacks de índice negativo; dimensões válidas produzem índices não negativos.
*/
uvria_CFETable_2 *uvria_CFETable_cria(uvria_CFETable_2 *este,int32_t linhas,int32_t colunas,int32_t grupo1,int32_t grupo2,uvria_CFEPanel *painel)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETable+2);
    este->brilho=NULL;este->pulso=NULL;
    este->colunas=colunas;este->linhas=linhas;
    este->celulas=NULL;
    este->tipo_selecao=grupo1;este->tipo_destaque=grupo2;
    este->selecao=(uvria_TPoint){-2,-2};
    este->destaque=(uvria_TPoint){-2,-2};
    este->anterior_coluna=-2;este->anterior_linha=-2;
    este->desconhecido_e0=0;este->desconhecido_e4=0;
    este->visivel=true;este->efeitos_iniciados=false;
    este->painel=painel;
    este->cor_114=0xff2171bbu;
    este->total=(linhas+1)*(colunas+1);
    uvria_XMATH_SetupRect(&este->titulo,-1.0f,-1.0f,-1.0f,-1.0f);
    este->auxiliar=uvria_novo_vetor((uint32_t)(colunas*sizeof(uvria_ColunaAux_2)),0,0);
    __builtin_memset(este->auxiliar,0,(size_t)colunas*sizeof(uvria_ColunaAux_2));
    uvria_CelulaRef_2 *refs=uvria_novo_vetor((uint32_t)(este->total*sizeof *refs),0,0);
    este->celulas=(uvria_CFETableCell_2 **)refs;
    for(int32_t i=0;i<este->total;++i) {
        uvria_CFETableCell_2 *c=uvria_novo(sizeof *c,0,0);
        c=(uvria_CFETableCell_2 *)uvria_CFEComponent_cria(&c->peca);
        c->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETableCell+2);
        c->conteudo=0;c->opcoes=0;c->fonte=0;
        __builtin_memset(c->desconhecido_a4,0,sizeof c->desconhecido_a4);
        c->dados=NULL;c->parametro=0;c->rotulo=NULL;
        c->tamanho_texto=0.85f;c->desvio_x=0.0f;c->desvio_y=0.0f;
        c->cor_texto=UINT32_MAX;c->desconhecido_d4=0;c->cor_fundo=UINT32_MAX;
        c->alinhamento=2;c->flag_e0=true;c->escala=-1.0f;c->imagem=NULL;
        c->tabela=(uvria_CFETable *)este;
        refs[i].p=c;
    }
    static const uvria_letra amostra[]={' ','1','2','3','4','5',' ',0};
    uvria_FESU_SetFont(3);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(amostra);
    uvria_CFETable_SetColWidth(este,-2,dim.x);
    dim=uvria_XGSFont_GetUnicodeTextDimensions(amostra);
    uvria_CFETable_SetRowHeight(este,-2,dim.y);
    for(int32_t c=-1;c<este->colunas;++c) celula(este,c,-1)->cor_fundo=0xffffc233u;
    for(int32_t c=-1;c<este->colunas;++c)
        for(int32_t l=-1;l<este->linhas;++l) estilo_celula(celula(este,c,l));
    for(int32_t c=-1;c<este->colunas;++c) estilo_celula(celula(este,c,-1));
    este->coluna_ordenada=-3;
    este->crescente=true;este->flag_f9=true;este->flag_fb=false;
    este->desconhecido_110=0;
    return este;
}
