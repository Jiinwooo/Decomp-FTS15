/* Buffer circular de projeção da bola (FTS15). */
#include "uvria_CPlayer.h"
#include "uvria_fts15_libc.h"

typedef struct {
    uvria_TPoint3D posicao, passo, spin;
    int32_t velocidade_plana;
} uvria_RegistroBolaProj_2;
UVRIA_TAMANHO32(uvria_RegistroBolaProj_2,40);
typedef struct {
    uvria_RegistroBolaProj_2 registro;
    int32_t velocidade;
    uvria_TPoint3D rotacao_impacto;
    uint8_t desconhecido_38[0x70-0x38];
    bool presa;
    uint8_t desconhecido_71[0x84-0x71];
    uvria_TPoint3D anterior;
    uint8_t desconhecido_90[0xc8-0x90];
    int32_t espera;
    uint8_t desconhecido_cc[0xe4-0xcc];
} uvria_BolaProjEstado_2;
UVRIA_TAMANHO32(uvria_BolaProjEstado_2,0xe4);
typedef struct {
    uvria_BolaProjEstado_2 bola;
    int32_t quantidade, ultimo, primeiro;
    uvria_RegistroBolaProj_2 registros[320];
} uvria_ProjecaoBola_2;
UVRIA_LAYOUT32(uvria_ProjecaoBola_2,quantidade,0xe4);
UVRIA_LAYOUT32(uvria_ProjecaoBola_2,ultimo,0xe8);
UVRIA_LAYOUT32(uvria_ProjecaoBola_2,primeiro,0xec);
UVRIA_LAYOUT32(uvria_ProjecaoBola_2,registros,0xf0);
UVRIA_TAMANHO32(uvria_ProjecaoBola_2,0x32f0);
typedef struct {
    uint8_t desconhecido_0[0x9190 + UVRIA_PONTEIROS(105)];
    int32_t tempo_proj;
    uint8_t desconhecido_9194[0x91d4-0x9194];
    int32_t limite_proj;
} uvria_Game_BolaProj_2;
UVRIA_LAYOUT32(uvria_Game_BolaProj_2,tempo_proj,0x9190);
UVRIA_LAYOUT32(uvria_Game_BolaProj_2,limite_proj,0x91d4);

UVRIA_JOGO(cBall) extern uvria_BolaProjEstado_2 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_ProjecaoBola_2 uvria_cBallProj;
UVRIA_JOGO(tGame) extern uvria_Game_BolaProj_2 uvria_tGame;
UVRIA_JOGO(_ZN9CBallProj7IterateEP5CBall) extern void uvria_CBallProj_Iterate(uvria_ProjecaoBola_2 *este,uvria_BolaProjEstado_2 *bola);

static void salva_proj_2(bool avanca)
{
    if (uvria_cBallProj.quantidade>318) return;
    if (avanca) {
        uvria_cBallProj.ultimo=(uvria_cBallProj.ultimo+1)%320;
        uvria_cBallProj.quantidade++;
    }
    uvria_cBallProj.registros[uvria_cBallProj.ultimo]=uvria_cBallProj.bola.registro;
}

static void limpa_proj_2(void)
{
    uvria_cBallProj.quantidade=0;
    uvria_cBallProj.ultimo=0;
    uvria_cBallProj.primeiro=0;
    uvria_tGame.tempo_proj=0;
    uvria_tGame.limite_proj=9999;
    uvria_cBallProj.bola=uvria_cBall;
    uvria_cBallProj.registros[0]=uvria_cBallProj.bola.registro;
}

/* _ZN9CBallProj13StoreBallProjEb @002b91e0
*/
void uvria_CBallProj_StoreBallProj(uvria_ProjecaoBola_2 *este,bool avanca)
{
    (void)este;
    salva_proj_2(avanca);
}

/* _ZN9CBallProj9ClearProjEv @002b92a4 */
void uvria_CBallProj_ClearProj(void)
{
    limpa_proj_2();
}

/* _ZN9CBallProj13GetHeightTimeEii @002b8d3c
*/
int uvria_CBallProj_GetHeightTime(uvria_ProjecaoBola_2 *este,int altura,int sentido)
{
    (void)este;
    int ant=uvria_cBallProj.registros[uvria_cBallProj.primeiro%320].posicao.z;
    for (int i=1;i<=uvria_cBallProj.quantidade;i++) {
        const uvria_RegistroBolaProj_2 *r=&uvria_cBallProj.registros[(uvria_cBallProj.primeiro+i)%320];
        int atual=r->posicao.z;
        if (((ant<altura && altura<=atual)||(altura<ant && atual<=altura)) &&
            (sentido==0 || (int32_t)((uint32_t)r->passo.z*sentido)>0)) return i;
        ant=atual;
    }
    return 320;
}

/* _ZN9CBallProj10EnsureProjEi @002b87f8
 * Iterate não usa r0 (receptor) e opera exclusivamente sobre bola, tGame, cBall e suas auxiliares; nunca modifica a contagem do buffer. Logo não alcança o retorno de proteção após a sua chamada, pois o laço só entra com quantidade<=318.
*/
void uvria_CBallProj_EnsureProj(uvria_ProjecaoBola_2 *este,int tempo)
{
    (void)este;
    if (memcmp(&uvria_cBall.registro,&uvria_cBallProj.registros[uvria_cBallProj.primeiro],sizeof(uvria_RegistroBolaProj_2))!=0)
        limpa_proj_2();
    while (uvria_cBallProj.quantidade<tempo && uvria_cBallProj.quantidade<=318) {
        uvria_CBallProj_Iterate(&uvria_cBallProj,&uvria_cBallProj.bola);
        if (uvria_cBallProj.quantidade>318) return;
        salva_proj_2(true);
    }
}
