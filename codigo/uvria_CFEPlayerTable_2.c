/* Geometria de células de tabela de jogadores, segunda frente. */
#include "uvria_CFETableCell.h"

struct uvria_CFETableCell_tabela {
    uvria_CFETableCell celula;
};
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, celula, 0);

UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFETable14HasColumnTitleEv) extern bool uvria_CFETable_HasColumnTitle(uvria_CFETable *este);
UVRIA_JOGO(_ZN12CFETableCell7IsEmptyEv) extern bool uvria_CFETableCell_IsEmpty(uvria_CFETableCell *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float y);

static uvria_CFETableCell *celula_player(uvria_CFETable *este,int32_t coluna,int32_t linha)
{
    int32_t indice=uvria_CFETable_GetCellIndex(este,coluna,linha);
    return &este->celulas[indice]->celula;
}

/* _ZN14CFEPlayerTable20RefreshCellPositionsEv @00202188
*/
void uvria_CFEPlayerTable_RefreshCellPositions(uvria_CFETable *este)
{
    (void)uvria_CFEComponent_GetDrawW(&este->peca);
    int32_t inicio_coluna=0;
    for(int32_t linha=-1;linha<este->linhas;++linha)
        if(!uvria_CFETableCell_IsEmpty(celula_player(este,-1,linha))) inicio_coluna=-1;
    bool titulo=uvria_CFETable_HasColumnTitle(este);
    (void)uvria_CFEComponent_GetDrawX(&este->peca);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    for(int32_t linha=titulo?-1:0;linha<este->linhas;++linha) {
        float x=uvria_CFEComponent_GetDrawX(&este->peca);
        for(int32_t coluna=inicio_coluna;coluna<este->colunas;++coluna) {
            uvria_CFEComponent *p=&celula_player(este,coluna,linha)->peca;
            uvria_CFEComponent_SetPosition(p,x,y,0,NULL);
            x+=uvria_CFEComponent_GetDrawW(p);
        }
        y+=uvria_CFEComponent_GetDrawH(&celula_player(este,0,linha)->peca);
    }
    (void)uvria_CFEComponent_GetDrawY(&este->peca);
    if(este->titulo.x!=-1.0f || este->titulo.y!=-1.0f ||
       este->titulo.largura!=-1.0f || este->titulo.altura!=-1.0f) {
        if(titulo) for(int32_t coluna=-1;coluna<este->colunas;++coluna) {
            uvria_CFEComponent *p=&celula_player(este,coluna,-1)->peca;
            if(este->titulo.largura!=-1.0f) p->vt->SetW(p,este->titulo.largura/(float)este->colunas);
            if(este->titulo.altura!=-1.0f) p->vt->SetH(p,este->titulo.altura);
            if(este->titulo.x!=-1.0f) {
                float w=uvria_CFEComponent_GetDrawW(&celula_player(este,coluna,-1)->peca);
                float x=este->titulo.x+(float)coluna*w+1.0f;
                uvria_CFEComponent_SetDrawX(p,x);
                uvria_CFEComponent_SetTouchX(p,x);
            }
            if(este->titulo.y!=-1.0f) {
                uvria_CFEComponent_SetDrawY(p,este->titulo.y);
                uvria_CFEComponent_SetTouchY(p,este->titulo.y);
            }
        }
        if(inicio_coluna==-1) for(int32_t linha=-1;linha<este->linhas;++linha) {
            uvria_CFEComponent *p=&celula_player(este,-1,linha)->peca;
            if(este->titulo.x!=-1.0f) { uvria_CFEComponent_SetDrawX(p,este->titulo.x); uvria_CFEComponent_SetTouchX(p,este->titulo.x); }
            if(este->titulo.y!=-1.0f) { uvria_CFEComponent_SetDrawY(p,este->titulo.y); uvria_CFEComponent_SetTouchY(p,este->titulo.y); }
            if(este->titulo.largura!=-1.0f) p->vt->SetW(p,este->titulo.largura);
            if(este->titulo.altura!=-1.0f) p->vt->SetH(p,este->titulo.altura);
        }
    }
    for(int32_t linha=titulo?-1:0;linha<este->linhas;++linha)
        celula_player(este,3,linha)->desvio_texto_y=-1.0f;
}

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0x14 + UVRIA_PONTEIROS(4)];
    uint32_t opcoes;
} uvria_CFETeamTable_player_2;
UVRIA_LAYOUT32(uvria_CFETeamTable_player_2, opcoes,0xb8);

typedef struct {
    int32_t nota, posicao_geral, posicao;
    float condicao;
    uint8_t estado[9];
    uint8_t desconhecido_19[3];
} uvria_LinhaPlayer_2;
UVRIA_TAMANHO32(uvria_LinhaPlayer_2,0x1c);

typedef struct {
    uvria_CFETable base;
    int32_t desconhecido_110;
    uint32_t cor_114;
    uvria_CFETeamTable_player_2 *tabela_equipe;
    int32_t categoria;
    uvria_LinhaPlayer_2 *linhas;
    uvria_letra titulo[128];
    uint8_t desconhecido_224[4];
    uint16_t opcoes;
    uint8_t desconhecido_22a[2];
    float toque_x,toque_y;
    uint8_t desconhecido_234[8];
    void *equipe;
} uvria_CFEPlayerTable_2;
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,tabela_equipe,0x118);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,linhas,0x120);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,titulo,0x124);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,opcoes,0x228);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,toque_x,0x22c);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_2,equipe,0x23c);

#include "uvria_CTeamManagement.h"

typedef struct {
    uint16_t id;
    uint8_t desconhecido_2[0x53-2];
    int8_t posicao;
    uint8_t desconhecido_54;
    uint8_t camisa;
    uint8_t desconhecido_56[0x68-0x56];
    int32_t condicao;
    uint8_t desconhecido_6c[3];
    uint8_t alerta;
    uint8_t desconhecido_70[4];
} uvria_PlayerInfoTable_2;
UVRIA_TAMANHO_FIXO(uvria_PlayerInfoTable_2,0x74);
UVRIA_LAYOUT_FIXO(uvria_PlayerInfoTable_2,camisa,0x55);
UVRIA_LAYOUT_FIXO(uvria_PlayerInfoTable_2,condicao,0x68);
UVRIA_LAYOUT_FIXO(uvria_PlayerInfoTable_2,alerta,0x6f);
typedef struct {
    uint8_t desconhecido_0[0x2c];
    uint8_t estado;
    uint8_t desconhecido_2d[7];
    uint8_t situacao;
    uint8_t indisponivel;
    uint8_t desconhecido_36[10];
} uvria_SeasonStateTable_2;
UVRIA_TAMANHO_FIXO(uvria_SeasonStateTable_2,0x40);

UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool maiuscula,int32_t modo);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *este,int32_t coluna,int32_t linha,const char *fmt,...);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *este,int32_t posicao);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_PlayerInfoTable_2 *uvria_CTeam_GetPlayerInfoByID(uvria_CTeam *este,int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement7GetTypeEv) extern int32_t uvria_CTeamManagement_GetType(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_SeasonStateTable_2 *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este,int32_t id);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(uvria_PlayerInfoTable_2 *info);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t id);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int32_t uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float valor,float minimo,float maximo,float inicio,float fim);
UVRIA_JOGO(_ZN5CTeam22GetPlayerStateFlagByIDEi) extern uint32_t uvria_CTeam_GetPlayerStateFlagByID(uvria_CTeam *este,int32_t id);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern void uvria_FESU_GetPlayerName(uvria_letra *destino,uvria_PlayerInfoTable_2 *info,float largura);
UVRIA_JOGO(_ZN8CFETable18SetCellTextYOffsetEiif) extern void uvria_CFETable_SetCellTextYOffset(uvria_CFETable *este,int32_t coluna,int32_t linha,float y);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable *este,int32_t coluna,int32_t linha,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,uint32_t opcoes,float escala);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(FS_iFormationPlayerPos) extern int32_t uvria_FS_iFormationPlayerPos[20][11];

/* _ZN14CFEPlayerTable9FillTableE16eFETeamTableTypeP5CTeam @002037f4
*/
void uvria_CFEPlayerTable_FillTable(uvria_CFEPlayerTable_2 *este,uint32_t categoria,uvria_CTeam *equipe)
{
    este->categoria=(int32_t)categoria;
    int32_t n=este->base.linhas;
    este->equipe=equipe;
    static const int32_t inicio[]={0,11,18};
    int32_t primeiro=categoria<3?inicio[categoria]:0;
    if(uvria_xstrlen(este->titulo)) uvria_CFETable_SetCellLabel(&este->base,0,-1,este->titulo,false,0);
    for(int32_t i=0;i<n;++i) {
        uvria_CTeamManagement *man=uvria_CTeam_GetTeamMan(equipe);
        uvria_CTeamLineup *escalacao=uvria_CTeamManagement_GetLineup(man);
        int32_t id=uvria_CTeamLineup_GetID(escalacao,primeiro+i);
        uvria_PlayerInfoTable_2 *info=uvria_CTeam_GetPlayerInfoByID(equipe,id);
        man=uvria_CTeam_GetTeamMan(equipe);
        uvria_SeasonStateTable_2 *estado=NULL;
        if(uvria_CTeamManagement_GetType(man)==1) {
            man=uvria_CTeam_GetTeamMan(equipe);
            estado=uvria_CTeamManagement_GetSeasonPlayerStateByID(man,id);
        }
        (void)uvria_PU_GetPlayerRating_ficha(info);
        uvria_LinhaPlayer_2 *l=&este->linhas[i];
        l->posicao=categoria==0?uvria_FS_iFormationPlayerPos[equipe->formacao][i]:info->posicao;
        l->nota=uvria_XNET_bAreLinked?uvria_PU_GetPlayerRating_ficha(info):uvria_PU_GetPlayerRating_id(info->id);
        l->posicao_geral=uvria_PU_GetGeneralPosFromPos(l->posicao);
        l->condicao=uvria_XMATH_InterpolateClampFloat((float)info->condicao,18374.0f,37500.0f,0.0f,1.0f);
        uint32_t flags=uvria_XNET_bAreLinked?0:uvria_CTeam_GetPlayerStateFlagByID(equipe,info->id);
        l->estado[0]=(flags&0x30)!=0;
        l->estado[1]=(flags&6)!=0 || info->alerta!=0;
        l->estado[2]=flags&1;
        l->estado[3]=(flags>>3)&1;
        l->estado[4]=(flags&8)?(flags>>1)&1:0;
        l->estado[5]=(flags>>4)&1;
        l->estado[7]=l->estado[8]=0;
        if(estado) {
            l->estado[6]=estado->situacao;
            if(estado->indisponivel) l->estado[8]=1;
            else if(estado->estado<2) l->estado[7]=1;
        }
        uvria_letra nome[128];
        uvria_FESU_GetPlayerName(nome,info,500.0f);
        uvria_CFETable_SetCellLabel_formato(&este->base,1,i,"%d",(uint32_t)info->camisa);
        uvria_CFETable_SetCellLabel_formato(&este->base,3,i,"%s",nome);
        if((uint8_t)este->opcoes!=0) uvria_CFETable_SetCellTextYOffset(&este->base,3,i,-2.0f);
    }
    uvria_CFETable_SetCellTextAttr(&este->base,1,-2,2,0,1.0f,UINT32_MAX,0,-1.0f);
    uvria_CFETable_SetCellTextAttr(&este->base,3,-2,0,1,1.0f,UINT32_MAX,0,-1.0f);
    uvria_CFETable_SetCellTextAttr(&este->base,-2,-1,0,0,1.0f,UINT32_MAX,0,-1.0f);
}
