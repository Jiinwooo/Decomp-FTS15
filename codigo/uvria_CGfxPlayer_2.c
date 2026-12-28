/* Jogadores gráficos: uniformes, adereços, mãos e lotes de renderização. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
typedef struct {
    void *modelo,*partes[15];uvria_CXGSVector32x2 *uvs[15];
    int detalhe,detalhe_atual,detalhe_destino,id,equipe,tipo,jogador_id;
    uvria_CPlayer *jogador;int atlas;bool goleiro;uint8_t desconhecido_a1[3];
    uint32_t props;uint8_t desconhecido_a8[0xd8-0xa8];
    uvria_CXGSMatrix32 transformacao;uint8_t desconhecido_118[0xa1c-0x118];
    int troca_kit;uint8_t desconhecido_a20[16];
} uvria_CharGfxPlayer_2;
typedef struct {
    void *anim,*referencia;int8_t estado;uint8_t desconhecido_09[4],flags,desconhecido_0e[2];
    int32_t tempo;uint8_t desconhecido_14[8];int16_t rot_inicial;uint8_t desconhecido_1e[2];
    uint16_t quadro_acao;uint8_t desconhecido_22[0x2c-0x22];
    uint16_t quadro_final;uint8_t desconhecido_2e[0x54-0x2e];
    void *raiz;uint8_t desconhecido_58[0x84-0x58 + UVRIA_PONTEIROS(1)];
} uvria_AnimGfxPlayer_2;
typedef struct {uint8_t desconhecido_0[4];void *lista[6]; int32_t individual;} uvria_ControlesGfxPlayer_2;
typedef struct {
    uint32_t quadro;int total_jogadores;
    uvria_CPlayer *oficiais[3],*escalacao[2][11],*goleiro[2],*extras[2][4];
    uint8_t desconhecido_94[0x2840-0x94];
    uvria_CTeam times[2];
    uvria_CPlayer jogadores[33];
    uint8_t desconhecido_7a24[0x863c-0x7a24];
    uint8_t time_controle,desconhecido_863d[3];void *controle;
    uint8_t desconhecido_8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];
    uvria_ControlesGfxPlayer_2 controles_time[2];
    uint8_t desconhecido_89fc[0x8aa1-0x89fc];
    uint8_t area_saida,desconhecido_8aa2[9];bool lados_invertidos;
} uvria_GameGfxPlayer_2;
typedef struct {
    uvria_CTeam *equipe;int tamanho,perfis;
    uvria_CXGSTexture *logo,*liga,*patrocinador,*fabricante;
} uvria_KitGfxPlayer_2;
typedef struct { uint32_t desconhecido;uvria_OpcoesTextura opcoes; } uvria_OptGlobGfxPlayer_2;
typedef struct {
    bool tangentes;uint8_t desconhecido_01[3];uint32_t passo;void **lotes;int total,capacidade;
    uvria_CXGSMatrix32 matriz;int max_vertices,total_vertices,total_indices,vertices_anteriores,indices_anteriores,pico_vertices,pico_indices,atual;
    bool ativo;uint8_t desconhecido_75[3];uvria_CXGSVertexList *listas[3];uint8_t *destinos[3];
    void (*matriz_skin)(const uvria_CXGSMatrix32 *);
    void (*adiciona_peso)(void *,const uvria_CXGSVector32 *,const float *,const uvria_CXGSMatrix32 *);
    void (*skin_tan)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *,unsigned,uint32_t);
    void (*copia_tan)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *);
    void (*skin)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *,unsigned,uint32_t);
    void (*copia)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *);
} uvria_BatchGfxPlayer_2;
UVRIA_LAYOUT32(uvria_CharGfxPlayer_2,props,0xa4);
UVRIA_LAYOUT32(uvria_CharGfxPlayer_2,troca_kit,0xa1c);
UVRIA_LAYOUT32(uvria_AnimGfxPlayer_2,quadro_acao,0x20);
UVRIA_LAYOUT32(uvria_AnimGfxPlayer_2,quadro_final,0x2c);
UVRIA_TAMANHO32(uvria_AnimGfxPlayer_2,0x84);
UVRIA_LAYOUT32(uvria_GameGfxPlayer_2,times,0x2840);
UVRIA_LAYOUT32(uvria_GameGfxPlayer_2,area_saida,0x8aa1);
UVRIA_LAYOUT32(uvria_GameGfxPlayer_2,lados_invertidos,0x8aab);
UVRIA_TAMANHO32(uvria_KitGfxPlayer_2,0x1c);
UVRIA_TAMANHO32(uvria_BatchGfxPlayer_2,0xa8);
UVRIA_JOGO(tGame) extern uvria_GameGfxPlayer_2 uvria_tGame;
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_CharGfxPlayer_2 *uvria_placar_jogadores[33];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimGfxPlayer_2 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(GFXPLAYER_iKitTextureID) extern int uvria_GFXPLAYER_iKitTextureID[7];
UVRIA_JOGO(GFXPLAYER_tGameKitTextures) extern uvria_KitGfxPlayer_2 uvria_GFXPLAYER_tGameKitTextures[2];
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OptGlobGfxPlayer_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXPLAYER_pBatch) extern uvria_BatchGfxPlayer_2 *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(GFXPLAYER_spBatchBins) extern void *uvria_GFXPLAYER_spBatchBins[6];
UVRIA_JOGO(GFXPLAYER_iNumCharacters) extern int uvria_GFXPLAYER_iNumCharacters;
UVRIA_JOGO(GFXPLAYER_bPlayerVisible) extern bool uvria_GFXPLAYER_bPlayerVisible[33];
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(cBall) extern uvria_TPoint uvria_cBall;
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z22NIS_GetCurrentSequencev) extern int32_t uvria_NIS_GetCurrentSequence(void);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_CPlayer *);
UVRIA_JOGO(_ZN10CGfxPlayer15GetBonePositionEP8TPoint3DP7CPlayeri) extern void uvria_CGfxPlayer_GetBonePosition(uvria_TPoint3D *saida,uvria_CPlayer *,int);
UVRIA_JOGO(_Z16XMATH_Distance3DPK8TPoint3DS1_) extern int uvria_XMATH_Distance3D(const uvria_TPoint3D *,const uvria_TPoint3D *);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *,const uvria_TPoint *);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int);
UVRIA_JOGO(_ZN13CGfxCharacter9SetTeamIDEi) extern void uvria_CGfxCharacter_SetTeamID(uvria_CharGfxPlayer_2 *,int);
UVRIA_JOGO(_ZN13CGfxCharacter6SetKitEi) extern void uvria_CGfxCharacter_SetKit(uvria_CharGfxPlayer_2 *,int);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_CharGfxPlayer_2 *,uvria_TPlayerInfo *,bool,int);
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern void uvria_CGfxKits_BeginBuildKit(int);
UVRIA_JOGO(_ZN8CGfxKits17ms_tBuildKitSetupE) extern uint8_t uvria_CGfxKits_ms_tBuildKitSetup;
UVRIA_JOGO(_ZN8CGfxKits10GetTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions) extern void uvria_CGfxKits_GetTexture(int *,uvria_KitGfxPlayer_2 *,int,int,const uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(uvria_CTeam *,uvria_KitGfxPlayer_2 *,const uvria_OpcoesTextura *,int,int,bool);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *,int,bool);
UVRIA_JOGO(_ZN13CGfxCharacter11RenderBatchEv) extern void uvria_CGfxCharacter_RenderBatch(uvria_CharGfxPlayer_2 *);
UVRIA_JOGO(_ZN13CGfxCharacter11RenderPropsER12CXGSMatrix32) extern void uvria_CGfxCharacter_RenderProps(uvria_CharGfxPlayer_2 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z22XDBG_RenderPlayerDebugv) extern void uvria_XDBG_RenderPlayerDebug(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN21CXGSBatchModelManagerC2Eibi) extern uvria_BatchGfxPlayer_2 *uvria_CXGSBatchModelManager_cria(uvria_BatchGfxPlayer_2 *,int,bool,int);
UVRIA_JOGO(_ZN21CXGSBatchModelManager6AddBinEP17CXGSBatchModelBiniPKcS3_b) extern void *uvria_CXGSBatchModelManager_AddBin(uvria_BatchGfxPlayer_2 *,void *,int,const char *,const char *,bool);

/* _ZN10CGfxPlayer11UpdatePropsEv @00187924
 * Fixture complementar com bits 0/4 independentes: 800 casos, mutante &17 rejeitado.
*/
void uvria_CGfxPlayer_UpdateProps(void)
{
    bool nis=uvria_NIS_Active(false);
    uvria_CPlayer *p=uvria_tGame.oficiais[0];
    uvria_placar_jogadores[22]->props=0;
    uint32_t props=nis&&uvria_NIS_GetCurrentSequence()==0?2:1;
    uvria_placar_jogadores[23]->props|=props;uvria_placar_jogadores[24]->props|=props;
    if(!nis||p->estado!=15)return;
    p=uvria_tGame.oficiais[0];
    int anim=p->animacao;
    if(anim==503||anim==504||anim==647){
        uvria_AnimGfxPlayer_2 *a=&uvria_CAnimManager_s_tAnimData[anim];
        if(p->quadro>=a->quadro_acao&&p->quadro<a->quadro_final)
            uvria_placar_jogadores[22]->props=(uvria_tGame.area_saida&16)?0x40:0x20;
    }else if(anim==646){
        uvria_AnimGfxPlayer_2 *a=&uvria_CAnimManager_s_tAnimData[646];
        if(p->quadro>=a->quadro_final)uvria_placar_jogadores[22]->props=0x10;
        else if(p->quadro>=a->quadro_acao)uvria_placar_jogadores[22]->props=0x20;
    }
}
/* _ZN10CGfxPlayer8FreeKitsEv @001877a8
*/
void uvria_CGfxPlayer_FreeKits(void)
{
    for(int i=0;i<7;i++)if(uvria_GFXPLAYER_iKitTextureID[i]>=0){
        int id=uvria_GFXPLAYER_iKitTextureID[i];
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,id,true);
        for(int j=i+1;j<7;j++)if(uvria_GFXPLAYER_iKitTextureID[j]==id)uvria_GFXPLAYER_iKitTextureID[j]=-1;
        uvria_GFXPLAYER_iKitTextureID[i]=-1;
    }
}
static int media_maos(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b)/2;}
/* _ZN10CGfxPlayer16GetHandsPositionEP7CPlayeri @0018839c
*/
uvria_TPoint3D uvria_CGfxPlayer_GetHandsPosition(uvria_CPlayer *jogador,int maos)
{
    uvria_TPoint3D a,b;
    uvria_CAnimManager_ApplyBoneAnimation(jogador);
    uvria_CGfxPlayer_GetBonePosition(&a,jogador,10);
    uvria_CGfxPlayer_GetBonePosition(&b,jogador,26);
    int dist=uvria_XMATH_Distance3D(&a,&b);
    if(maos==3&&(float)dist>16384.0f){
        int da=uvria_XMATH_DistanceSq((const uvria_TPoint *)&a,&uvria_cBall);
        int db=uvria_XMATH_DistanceSq((const uvria_TPoint *)&b,&uvria_cBall);
        maos=da<db?2:1;
    }
    if(maos==3)return (uvria_TPoint3D){media_maos(a.x,b.x),media_maos(a.y,b.y),media_maos(a.z,b.z)};
    if(maos&2)return a;
    if(maos&1)return b;
    return (uvria_TPoint3D){0,0,0};
}
static void muda_time(int i,int time,int j)
{
    uvria_CTeam *t=&uvria_tGame.times[time];
    uvria_CGfxCharacter_SetTeamID(uvria_placar_jogadores[i],t->id);
    uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[i],&t->jogadores[j],false,time);
}
/* _ZN10CGfxPlayer12SwapTeamKitsEv @001884fc
*/
void uvria_CGfxPlayer_SwapTeamKits(void)
{
    uvria_XGSThread_Sleep(17);
    for(int time=0;time<2;time++){
        uvria_CTeam *t=&uvria_tGame.times[time];
        int i=time*11;
        uvria_CGfxCharacter_SetTeamID(uvria_placar_jogadores[i],t->id);
        uvria_CGfxCharacter_SetKit(uvria_placar_jogadores[i],uvria_GFXPLAYER_iKitTextureID[2+time]);
        uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[i],t->jogadores,false,time);
    }
    for(int i=1;i<11;i++)muda_time(i,0,i);
    for(int i=1;i<11;i++)muda_time(11+i,1,i);
    for(int i=0;i<3;i++)muda_time(25+i,0,11+i);
    uvria_CharGfxPlayer_2 *casa=uvria_placar_jogadores[28],*fora=uvria_placar_jogadores[32];
    int aux=casa->troca_kit;casa->troca_kit=fora->troca_kit;
    uvria_CGfxCharacter_SetupPlayer(casa,uvria_tGame.times[0].desconhecido_10f0,false,0);
    for(int i=0;i<3;i++)muda_time(29+i,1,11+i);
    fora->troca_kit=aux;
    uvria_CGfxCharacter_SetupPlayer(fora,uvria_tGame.times[1].desconhecido_10f0,false,1);
}
static void kit_texture(int i,uvria_KitGfxPlayer_2 *kit,int escolha,int tipo)
{
    uvria_CGfxKits_GetTexture(&uvria_GFXPLAYER_iKitTextureID[i],kit,escolha,tipo,NULL);
}
/* _ZN10CGfxPlayer8InitKitsEi @00186e1c
*/
void uvria_CGfxPlayer_InitKits(int passo)
{
    if((unsigned)passo>5)return;
    unsigned lado=uvria_tGame.lados_invertidos;
    uvria_KitGfxPlayer_2 *a=&uvria_GFXPLAYER_tGameKitTextures[lado],*b=&uvria_GFXPLAYER_tGameKitTextures[lado^1];
    uvria_TMatchSetupInfo *m=&uvria_CMatchSetup_ms_tInfo;
    switch(passo){
        case 0:uvria_CGfxKits_BeginBuildKit(0);return;
        case 1:kit_texture(0,a,m->uniformes[0],0);return;
        case 2:kit_texture(1,b,m->uniformes[1],0);return;
        case 3:kit_texture(2,a,m->uniformes_goleiro[0],1);kit_texture(3,b,m->uniformes_goleiro[1],1);return;
        case 4:kit_texture(4,NULL,m->uniforme_juiz,2);kit_texture(5,a,m->uniformes[0],3);return;
        case 5:kit_texture(6,b,m->uniformes[1],4);
            /* O salto final do inventário (0x187024) termina em EndBuildKit,
             * que apenas zera este byte se não for zero (0x183938..0x183950). */
            if(uvria_CGfxKits_ms_tBuildKitSetup)uvria_CGfxKits_ms_tBuildKitSetup=0;
            return;
    }
}
/* _ZN10CGfxPlayer13RenderPlayersEv @0018766c
*/
void uvria_CGfxPlayer_RenderPlayers(void)
{
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    for(int i=0;i<uvria_GFXPLAYER_iNumCharacters;i++)if(uvria_GFXPLAYER_bPlayerVisible[i])uvria_CGfxCharacter_RenderBatch(uvria_placar_jogadores[i]);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch,-1,true);
    for(int i=0;i<uvria_GFXPLAYER_iNumCharacters;i++)if(uvria_GFXPLAYER_bPlayerVisible[i])uvria_CGfxCharacter_RenderProps(uvria_placar_jogadores[i],&uvria_matriz_identidade);
    uvria_XDBG_RenderPlayerDebug();
}
/* _ZN10CGfxPlayer16InitBatchManagerEv @00187050
*/
void uvria_CGfxPlayer_InitBatchManager(void)
{
    /* Os seis descritores do original, tabela de 0x5f3290, campos 0/4/8/0x88.
     * O pai do lote atlas (i=4) é ignorado, portanto o mutante -1 por -2
     * nessa linha é equivalente. */
    static const struct {int pai,tamanho;const char *nome;} bins[]={
        {-1,20480,"suit"},{0,67584,"kit"},{1,32768,"kit_a"},{1,32768,"atlas_a"},{-1,131072,"atlas"},{-1,65536,"hair"}
    };
    uvria_BatchGfxPlayer_2 *g=uvria_novo(sizeof(*g),0,0);
    uvria_GFXPLAYER_pBatch=uvria_CXGSBatchModelManager_cria(g,6,true,0x10000);
    for(int i=0;i<6;i++){
        void *pai=i>=1&&i<=3?uvria_GFXPLAYER_spBatchBins[bins[i].pai]:NULL;
        uvria_GFXPLAYER_spBatchBins[i]=uvria_CXGSBatchModelManager_AddBin(uvria_GFXPLAYER_pBatch,pai,bins[i].tamanho,bins[i].nome,"",i>=3);
    }
}
/* _ZN10CGfxPlayer20LoadBuildKitTexturesEv @00186cec
*/
void uvria_CGfxPlayer_LoadBuildKitTextures(void)
{
    int flags[2];unsigned lado=uvria_tGame.lados_invertidos;
    uvria_TMatchSetupInfo *m=&uvria_CMatchSetup_ms_tInfo;
    for(int i=0;i<2;i++)flags[lado^(unsigned)i]=(m->uniformes[i]==0?1:4)|(m->uniformes_goleiro[i]==0?2:8);
    for(int i=0;i<2;i++)uvria_CGfxKits_LoadKitTeamTextures(&uvria_tGame.times[i],&uvria_GFXPLAYER_tGameKitTextures[i],&uvria_g_tGlobalTexLoadOptions.opcoes,0,flags[i],false);
}
