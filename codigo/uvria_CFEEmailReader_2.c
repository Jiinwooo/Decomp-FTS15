/* Segunda frente do leitor de mensagens do jogo. */
#include "uvria_CFETable.h"
typedef struct {
    int32_t equipe,jogador;
    uint8_t desconhecido_8[0x400-8];
    int32_t treinador;
    uint8_t assunto;                /* 0 estádio, 1 treinador, 2 finanças, 3 agente */
} uvria_EmailDados_2;
typedef struct {
    int32_t id,tipo;
    uint8_t desconhecido_8[4];
    bool lido;
    uint8_t desconhecido_d[0x2c-0xd + UVRIA_PONTEIROS(3)];
    uvria_EmailDados_2 *dados;
} uvria_EmailInfo_2;
UVRIA_LAYOUT32(uvria_EmailInfo_2,dados,0x2c);
typedef struct {
    uvria_CFEComponent peca;
    float altura;
    uvria_TRect painel;
    uvria_EmailInfo_2 *email;
    void *textura;
    uvria_CFEComponent *excluir,*aceitar,*recusar,*extra;
} uvria_CFEEmailReader_2;
UVRIA_LAYOUT32(uvria_CFEEmailReader_2,email,0xb8);
UVRIA_LAYOUT32(uvria_CFEEmailReader_2,excluir,0xc0);
UVRIA_LAYOUT32(uvria_CFEEmailReader_2,extra,0xcc);
UVRIA_JOGO(_ZTV14CFEEmailReader) extern const void *const uvria_vt_CFEEmailReader[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
static void apaga_botao(uvria_CFEComponent **botao)
{
    if(*botao) {
        (*botao)->vt->destroi_e_apaga(*botao);
        *botao=NULL;
    }
}
/* _ZN14CFEEmailReaderD1Ev @001e1798
*/
uvria_CFEEmailReader_2 *uvria_CFEEmailReader_destroi(uvria_CFEEmailReader_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEEmailReader+2);
    apaga_botao(&este->aceitar);
    apaga_botao(&este->recusar);
    apaga_botao(&este->excluir);
    apaga_botao(&este->extra);
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}
/* _ZN14CFEEmailReaderD0Ev @001e184c
*/
void uvria_CFEEmailReader_destroi_e_apaga(uvria_CFEEmailReader_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEEmailReader+2);
    apaga_botao(&este->aceitar);
    apaga_botao(&este->recusar);
    apaga_botao(&este->excluir);
    apaga_botao(&este->extra);
    uvria_CFEComponent_destroi(&este->peca);
    uvria_apaga(este);
}

typedef struct {
    uvria_CFEComponent peca;
    uvria_TRect clique;
    bool ativo,habilitado,selecionado,pressionado;
    uvria_letra texto[256];
    char imagem[257],imagem_interna[256];
    bool tem_texto,alternancia,repetir;
    uint32_t quadros,cor;
} uvria_EmailBotao_2;
UVRIA_TAMANHO32(uvria_EmailBotao_2,0x4c4);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_EmailBotao_2 *uvria_CFEButton_cria(uvria_EmailBotao_2 *);
UVRIA_JOGO(_ZN7CSeason12GetEmailInfoEi) extern uvria_EmailInfo_2 *uvria_CSeason_GetEmailInfo(int32_t);
static uvria_CFEComponent *novo_botao(void)
{
    return &uvria_CFEButton_cria(uvria_novo(sizeof(uvria_EmailBotao_2),0,0))->peca;
}
/* _ZN14CFEEmailReader16SetSelectedEmailEP8CFETable @001e1aa0
*/
void uvria_CFEEmailReader_SetSelectedEmail(uvria_CFEEmailReader_2 *este,uvria_CFETable *tabela)
{
    este->email=uvria_CSeason_GetEmailInfo((tabela->linhas-1)-tabela->selecao.y);
    este->email->lido=true;
    apaga_botao(&este->aceitar);
    apaga_botao(&este->extra);
    apaga_botao(&este->recusar);
    uint32_t tipo=(uint32_t)este->email->tipo;
    if(tipo<19 && ((0x62200u>>tipo)&1u || tipo==5)) {
        if(tipo==5) este->extra=novo_botao();
        este->aceitar=novo_botao();
        este->recusar=novo_botao();
    } else {
        este->aceitar=este->recusar=este->extra=NULL;
    }
}

typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_EmailImagem_2;
UVRIA_TAMANHO32(uvria_EmailImagem_2,0x18);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z19FETU_GetTrophyImageP6TImage13ETournamentID) extern bool uvria_FETU_GetTrophyImage(uvria_EmailImagem_2 *,int32_t);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_EmailImagem_2 *,float,float,float,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
/* _ZN14CFEEmailReader22RenderTournementHeaderERf5TRect13ETournamentID @001e7a74 */
void uvria_CFEEmailReader_RenderTournementHeader(uvria_CFEEmailReader_2 *este,float *y,uvria_TRect r,int32_t torneio)
{
    (void)este;
    float x=r.x+16.0f,w=r.largura-32.0f;
    uvria_FTS2D_DrawRectCol(x,*y+4.0f,w,16.0f,0xffe6293bu);
    uvria_EmailImagem_2 img;
    if(uvria_FETU_GetTrophyImage(&img,torneio))
        uvria_FTS2D_DrawTexScale_imagem(&img,x,*y,40.0f,40.0f);
    *y+=4.0f;
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xffffffffu,0);
    uvria_FESU_SetFont(2);
    float linha=*y;
    const uvria_letra *nome=uvria_FESU_GetTournamentName_id(torneio,false);
    uvria_XGSFont_PrintWrapfUnicode((r.x+w*0.5f)+16.0f,linha,2,w,r.altura,nome);
    *y+=20.0f;
}
UVRIA_JOGO(_ZN7CSeason13GetEmailCountEv) extern int32_t uvria_CSeason_GetEmailCount(void);
UVRIA_JOGO(_ZN7CSeason11DeleteEmailEib) extern void uvria_CSeason_DeleteEmail(int32_t,bool);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool,const char *);
UVRIA_JOGO(_Z22MCE_SaveEmailOperation10EEmailType) extern bool uvria_MCE_SaveEmailOperation(int32_t);
UVRIA_JOGO(_ZN7CSeason13GetEmailIndexEi) extern int32_t uvria_CSeason_GetEmailIndex(int32_t);
UVRIA_JOGO(_ZN14CFEEmailReader26DeletePlayerContractEmailsEi) extern void uvria_CFEEmailReader_DeletePlayerContractEmails(int32_t);
/* _ZN14CFEEmailReader23DeletePlayerOfferEmailsEii @001e7ba0
*/
void uvria_CFEEmailReader_DeletePlayerOfferEmails(int32_t jogador,int32_t equipe)
{
    if(uvria_CSeason_GetEmailCount()<1) return;
    bool salvar=false;
    int32_t i=0;
    do {
        uvria_EmailInfo_2 *email=uvria_CSeason_GetEmailInfo(i);
        if(email->tipo==5 && email->dados->jogador==jogador &&
           (equipe==-1 || email->dados->equipe==equipe)) {
            salvar=uvria_MCE_SaveEmailOperation(5);
            uvria_CSeason_DeleteEmail(email->id,false);
            --i;
        }
        ++i;
    } while(i<uvria_CSeason_GetEmailCount());
    if(salvar) uvria_CSeason_Save(false,NULL);
}
/* _ZN14CFEEmailReader19DeleteSelectedEmailEb @001e7f9c
*/
int32_t uvria_CFEEmailReader_DeleteSelectedEmail(uvria_CFEEmailReader_2 *este,bool todas)
{
    bool oferta=este->email->tipo==5;
    int32_t jogador=-1,equipe=-1;
    if(oferta) {
        jogador=este->email->dados->jogador;
        equipe=este->email->dados->equipe;
    }
    int32_t antes=uvria_CSeason_GetEmailCount();
    int32_t indice=uvria_CSeason_GetEmailIndex(este->email->id);
    uvria_CSeason_DeleteEmail(este->email->id,false);
    if(oferta) {
        if(todas) {
            uvria_CFEEmailReader_DeletePlayerOfferEmails(jogador,-1);
            uvria_CFEEmailReader_DeletePlayerContractEmails(jogador);
        } else uvria_CFEEmailReader_DeletePlayerOfferEmails(jogador,equipe);
    }
    int32_t rel=antes-indice;
    uvria_EmailInfo_2 *selecionado=NULL;
    if(uvria_CSeason_GetEmailCount()==0) rel-=1;
    else {
        rel-=2;
        if(rel<1) rel=0;
        selecionado=uvria_CSeason_GetEmailInfo(uvria_CSeason_GetEmailCount()-1-rel);
    }
    este->email=selecionado;
    return rel;
}

typedef struct { uvria_CFETable base; uint8_t desconhecido_110[8]; } uvria_EmailTabela_2;
UVRIA_TAMANHO32(uvria_EmailTabela_2,0x118);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_EmailTabela_2 *uvria_CFETable_cria(uvria_EmailTabela_2 *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable16SetHighlightTypeE10EGroupType) extern void uvria_CFETable_SetHighlightType(uvria_CFETable *,int32_t);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable17SetColTextXOffsetEif) extern void uvria_CFETable_SetColTextXOffset(uvria_CFETable *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable *,int32_t,int32_t,int32_t,int32_t,float,uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN8CFETable16SetSelectionTypeE10EGroupType) extern void uvria_CFETable_SetSelectionType(uvria_CFETable *,int32_t);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable *,int32_t,void *,int32_t);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *,int32_t,int32_t);
/* _ZN14CFEEmailReader14InitEmailTableEi @001e1908
*/
uvria_CFETable *uvria_CFEEmailReader_InitEmailTable(uvria_CFEEmailReader_2 *este,int32_t selecao)
{
    int32_t total=uvria_CSeason_GetEmailCount();
    uvria_EmailTabela_2 *alocado=uvria_novo(sizeof *alocado,0,0);
    uvria_CFETable_cria(alocado,total,3,0,0,NULL);
    uvria_CFETable *t=&alocado->base;
    uvria_CFETable_SetColWidth(t,0,20.0f);
    uvria_CFETable_SetColWidth(t,1,118.0f);
    uvria_CFETable_SetColWidth(t,2,98.0f);
    uvria_CFETable_SetHighlightType(t,2);
    uvria_CFETable_SetRowHeight(t,-2,32.0f);
    uvria_CFETable_SetColTextXOffset(t,0,16.0f);
    uvria_CFETable_SetCellTextAttr(t,1,-2,0,1,1.0f,UINT32_MAX,0,-1.0f);
    uvria_CFETable_SetCellTextAttr(t,2,-2,0,1,1.0f,UINT32_MAX,0,-1.0f);
    uvria_CFETable_SetSelectionType(t,2);
    for(int32_t i=0;i<t->linhas;++i)
        uvria_CFETable_SetCustomRowRenderData(t,i,uvria_CSeason_GetEmailInfo(t->linhas-1-i),2);
    if(t->linhas!=0) {
        if(selecao<0) selecao=0;
        uvria_CFETable_SetSelection(t,0,selecao);
        este->email=uvria_CSeason_GetEmailInfo(t->linhas-1-selecao);
    }
    return t;
}
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN12CCompCoaches35GetAvailableCoachInfoFromExactIndexEi) extern void *uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(void *,int32_t);
UVRIA_JOGO(_ZN12CCompCoaches7IsEqualEP10TCoachInfoS1_) extern bool uvria_CCompCoaches_IsEqual(void *,void *);
/* _ZN14CFEEmailReader21DeleteCoachOfferEmailEP10TCoachInfo @001e7df0
*/
void uvria_CFEEmailReader_DeleteCoachOfferEmail(void *treinador)
{
    if(uvria_CSeason_GetEmailCount()<1) return;
    bool salvar=false;
    int32_t i=0;
    do {
        uvria_EmailInfo_2 *email=uvria_CSeason_GetEmailInfo(i);
        if(email->tipo==13 && email->dados->assunto==1) {
            void *coaches=uvria_CSeason_GetCoaches();
            void *oferta=uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(coaches,email->dados->treinador);
            if(uvria_CCompCoaches_IsEqual(treinador,oferta)) {
                salvar=uvria_MCE_SaveEmailOperation(email->tipo);
                uvria_CSeason_DeleteEmail(email->id,true);
                --i;
            }
        }
        ++i;
    } while(i<uvria_CSeason_GetEmailCount());
    if(salvar) uvria_CSeason_Save(false,NULL);
}

UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t,bool,const uvria_letra *,const uvria_letra *);
/* _ZN14CFEEmailReader23DeleteAllJobOfferEmailsEv @001e7d24
*/
void uvria_CFEEmailReader_DeleteAllJobOfferEmails(void)
{
    if(uvria_CSeason_GetEmailCount()<1) return;
    bool salvar=false;
    int32_t i=0;
    do {
        uvria_EmailInfo_2 *email=uvria_CSeason_GetEmailInfo(i);
        if(email->tipo==9) {
            uvria_letra msg[256];
            uvria_xsprintf_c(msg,"%i",email->dados->jogador);
            uvria_FootballAnalytics_LogEvent_valor(0x54,false,msg,uvria_aEvents[84]);
            salvar=uvria_MCE_SaveEmailOperation(email->tipo);
            uvria_CSeason_DeleteEmail(email->id,false);
            --i;
        }
        ++i;
    } while(i<uvria_CSeason_GetEmailCount());
    if(salvar) uvria_CSeason_Save(false,NULL);
}
