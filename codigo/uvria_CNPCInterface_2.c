/* Controle das sequências dos personagens que não são jogadores ativos. */
#include "uvria_CNISAct.h"
#include "uvria_CPlayer.h"

typedef struct uvria_CNPCInterface_2 uvria_CNPCInterface_2;
typedef struct {
    void (*Process)(uvria_CNPCInterface_2 *,float);
    void (*Render)(uvria_CNPCInterface_2 *);
    uvria_CNPCInterface_2 *(*destroi)(uvria_CNPCInterface_2 *);
    void (*destroi_e_apaga)(uvria_CNPCInterface_2 *);
    void (*ProcessAct)(uvria_CNPCInterface_2 *);
    bool (*Start)(uvria_CNPCInterface_2 *,int,int);
    void (*ProcessInput)(uvria_CNPCInterface_2 *);
} uvria_CNPCInterface_vt_2;
struct uvria_CNPCInterface_2 {
    const uvria_CNPCInterface_vt_2 *vt;
    uint8_t **textos[5];
    uint8_t quantidade[5],desconhecido_1d[3];
    uvria_CNISAct **atos[5];
    uint32_t ativos[5],ocupados;
};
UVRIA_LAYOUT32(uvria_CNPCInterface_2,quantidade,0x18);
UVRIA_LAYOUT32(uvria_CNPCInterface_2,atos,0x20);
UVRIA_LAYOUT32(uvria_CNPCInterface_2,ocupados,0x48);

UVRIA_JOGO(_ZTV13CNPCInterface) extern const void *const uvria_vt_CNPCInterface[];
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CNISActD1Ev) extern uvria_CNISAct *uvria_CNISAct_destroi(uvria_CNISAct *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CNISAct3EndEv) extern void uvria_CNISAct_End(uvria_CNISAct *este);
UVRIA_JOGO(_ZN7CNISAct7ProcessEi) extern int uvria_CNISAct_Process(uvria_CNISAct *este,int quadros);
UVRIA_JOGO(_ZNK7CNISAct14GetTriggerTeamEi) extern unsigned uvria_CNISAct_GetTriggerTeam(const uvria_CNISAct *ato,int adversario);

static uint32_t mascara_npc(unsigned i)
{
    return i<32?1u<<i:0;
}

/* _ZN13CNPCInterface12ProcessLogicEv @002f3e20
*/
void uvria_CNPCInterface_ProcessLogic(uvria_CNPCInterface_2 *este)
{
    if (uvria_XSYS_Random(100)!=0 || !este->quantidade[1]) return;
    int livres=0;
    for (unsigned i=0;i<este->quantidade[1];++i)
        if (!(este->ativos[1]&mascara_npc(i)) && este->atos[1][i]) ++livres;
    if (!livres || este->ativos[1]) return;
    int sorte=uvria_XSYS_Random((!(este->ocupados&128))+(!(este->ocupados&8)));
    int pos=0;
    if (!(este->ocupados&8)) {
        if (sorte==0) { este->vt->Start(este,1,3);return; }
        pos=1;
    }
    if (!(este->ocupados&128) && sorte==pos) este->vt->Start(este,1,7);
}

/* _ZN13CNPCInterfaceD1Ev @002f3b0c
*/
uvria_CNPCInterface_2 *uvria_CNPCInterface_destroi(uvria_CNPCInterface_2 *este)
{
    este->vt=(const uvria_CNPCInterface_vt_2 *)(uvria_vt_CNPCInterface+2);
    for (size_t t=0;t<sizeof este->atos/sizeof *este->atos;++t) {
        if (este->atos[t]) {
            for (unsigned i=0;i<este->quantidade[t];++i) {
                if (este->atos[t][i]) {
                    uvria_apaga(uvria_CNISAct_destroi(este->atos[t][i]));
                    este->atos[t][i]=NULL;
                }
                if (este->textos[t][i]) {
                    uvria_apaga_vetor(este->textos[t][i]);
                    este->textos[t][i]=NULL;
                }
            }
            if (este->atos[t]) uvria_apaga_vetor(este->atos[t]);
        }
        este->atos[t]=NULL;
        if (este->textos[t]) uvria_apaga_vetor(este->textos[t]);
        este->textos[t]=NULL;
    }
    return este;
}

/* _ZN13CNPCInterface6EndAllEv @002f3c90
*/
void uvria_CNPCInterface_EndAll(uvria_CNPCInterface_2 *este)
{
    for (size_t t=0;t<sizeof este->atos/sizeof *este->atos;++t)
        for (unsigned i=0;i<este->quantidade[t];++i) {
            uint32_t m=mascara_npc(i);
            if (este->ativos[t]&m) {
                este->ativos[t]&=~m;
                uvria_CNISAct_End(este->atos[t][i]);
            }
        }
    este->ocupados=0;
}

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    /* 22 escalados, dois goleiros, oito personagens extras. */
    uvria_CPlayer *referencias_jogadores[32];
} uvria_TGame_NPC_2;
UVRIA_LAYOUT32(uvria_TGame_NPC_2,referencias_jogadores[24],0x74);
UVRIA_JOGO(tGame) extern uvria_TGame_NPC_2 uvria_tGame;

/* _ZN13CNPCInterface10ProcessActEv @002f40b8
*/
void uvria_CNPCInterface_ProcessAct(uvria_CNPCInterface_2 *este)
{
    uvria_CNPCInterface_ProcessLogic(este);
    for (size_t t=0;t<sizeof este->atos/sizeof *este->atos;++t)
        for (unsigned i=0;i<este->quantidade[t];++i) {
            uint32_t m=mascara_npc(i);
            if (!(este->ativos[t]&m)) continue;
            uvria_CNISAct *a=este->atos[t][i];
            if (uvria_CNISAct_Process(a,1)!=1) continue;
            int jogador=a->grupos[0].primeiro;
            unsigned time=uvria_CNISAct_GetTriggerTeam(a,0);
            uvria_CNISAct_End(a);
            este->ativos[t]&=~m;
            int32_t npc=(int32_t)((uint32_t)jogador+time*4u-11u);
            este->ocupados&=~mascara_npc(npc);
            uvria_tGame.referencias_jogadores[24+npc]->trava_estado=true;
        }
}

typedef struct {
    uint8_t equipe,jogadores[2][6],quantos_a,quantos_b;
} uvria_NPCInitParams_2;
UVRIA_LAYOUT_FIXO(uvria_NPCInitParams_2,quantos_a,13);
UVRIA_JOGO(_Z14NISTEST_Activev) extern bool uvria_NISTEST_Active(void);
UVRIA_JOGO(_ZN7CNISAct4InitERNS_11TInitParamsE) extern int uvria_CNISAct_Init(uvria_CNISAct *este,const uvria_NPCInitParams_2 *parametros);

/* _ZN13CNPCInterface5StartENS_8ENPCTypeE6ENPCID @002f4278
 * Mutante do sentinela indice=-1 para -2 é equivalente, pois todo índice negativo significa sem escolha. O ramo sem escolha de índice exige que Random devolva valor fora de [0, livres), impossível no jogo.
*/
bool uvria_CNPCInterface_Start(uvria_CNPCInterface_2 *este,int tipo,int npc)
{
    uint32_t n=mascara_npc(npc);
    if ((este->ocupados&n) || uvria_NISTEST_Active()) return false;
    int livres=0;
    for (unsigned i=0;i<este->quantidade[tipo];++i)
        if (!(este->ativos[tipo]&mascara_npc(i)) && este->atos[tipo][i]) ++livres;
    if (!livres) return false;
    int busca=uvria_XSYS_Random(livres)+1,indice=-1;
    for (unsigned i=0;i<este->quantidade[tipo];++i)
        if (!(este->ativos[tipo]&mascara_npc(i)) && este->atos[tipo][i] && --busca==0) { indice=i;break; }
    if (indice<0 || !este->atos[tipo][indice]) return false;
    uvria_NPCInitParams_2 p;
    p.equipe=(uint8_t)(npc/4);
    p.jogadores[0][0]=(uint8_t)(npc%4+11);
    p.quantos_a=1;p.quantos_b=0;
    uvria_tGame.referencias_jogadores[24+npc]->trava_estado=false;
    uvria_CNISAct_Init(este->atos[tipo][indice],&p);
    este->ocupados|=n;
    este->ativos[tipo]|=mascara_npc(indice);
    return true;
}

UVRIA_JOGO(s_uKeyStates) extern uint8_t uvria_s_uKeyStates[343];
UVRIA_JOGO(_ZN13CNPCInterface13ms_bDebugModeE) extern uint8_t uvria_CNPCInterface_ms_bDebugMode;
UVRIA_JOGO(dado_0076ce44) extern int32_t uvria_quadros_tecla_cena;
enum { UVRIA_TECLA_DEPURA_CENA = 0x109 };

/* _ZN13CNPCInterface12ProcessInputEv @002f41c4 : segurar a tecla por 32 quadros liga ou desliga a depuração das cenas
*/
void uvria_CNPCInterface_ProcessInput(uvria_CNPCInterface_2 *este)
{
    (void)este;
    if (!uvria_NISTEST_Active()) return;
    if (uvria_s_uKeyStates[UVRIA_TECLA_DEPURA_CENA] < 32) {
        uvria_quadros_tecla_cena = 0;
        return;
    }
    if (uvria_quadros_tecla_cena > 30) {
        uvria_CNPCInterface_ms_bDebugMode ^= 1;
        uvria_quadros_tecla_cena = 0;
    }
    uvria_quadros_tecla_cena++;
}
