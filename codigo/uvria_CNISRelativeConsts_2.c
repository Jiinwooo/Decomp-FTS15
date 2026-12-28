/* Coordenadas e constantes relativas em cenas. */
#include "uvria_pontos.h"

typedef struct { uint32_t id; const char *nome; } uvria_ConstanteRelativa_2;
UVRIA_TAMANHO32(uvria_ConstanteRelativa_2,8);
UVRIA_JOGO(_ZN18CNISRelativeConsts10ms_cConstsE) extern uvria_ConstanteRelativa_2 uvria_CNISRelativeConsts_ms_cConsts[17];
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);

/* _ZN18CNISRelativeConsts15IsConstInStringEPKc @002f2b0c
*/
bool uvria_CNISRelativeConsts_IsConstInString(const char *texto)
{
    for(size_t i=0;i<sizeof(uvria_CNISRelativeConsts_ms_cConsts)/sizeof(uvria_CNISRelativeConsts_ms_cConsts[0]);i++)
        if (strstr(texto,uvria_CNISRelativeConsts_ms_cConsts[i].nome)) return true;
    return false;
}

/* _ZN18CNISRelativeConsts5GetIDEPKcRj @002f2578
 * Prova complementar com hash 99 e todos os ids 0: 252 casos iguais; o mutante que pula o primeiro item reprova (16 chamadas em vez de 17).
*/
bool uvria_CNISRelativeConsts_GetID(const char *texto,uint32_t *id)
{
    *id=0;
    for(size_t i=0;i<sizeof(uvria_CNISRelativeConsts_ms_cConsts)/sizeof(uvria_CNISRelativeConsts_ms_cConsts[0]);i++) {
        uint32_t h=uvria_XGSHash(texto);
        if (h==uvria_CNISRelativeConsts_ms_cConsts[i].id) { *id=h; return true; }
    }
    return false;
}

typedef struct {
    uint8_t desconhecido_0[4];
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c-0x10],equipe,numero;
} uvria_JogadorConstanteRelativa_2;
UVRIA_LAYOUT32(uvria_JogadorConstanteRelativa_2,equipe,0x2c);

typedef struct {
    uint8_t desconhecido_0[0x8ac4 + UVRIA_PONTEIROS(93)];
    uvria_TPoint olhar;
} uvria_GameConstanteRelativa_2;
UVRIA_LAYOUT32(uvria_GameConstanteRelativa_2,olhar,0x8ac4);
typedef struct { uvria_TPoint3D posicao; } uvria_BolaConstanteRelativa_2;
UVRIA_JOGO(tGame) extern uvria_GameConstanteRelativa_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaConstanteRelativa_2 uvria_cBall;

/* _ZN18CNISRelativeConsts8GetConstEjP7CPlayer @002f2dcc
 * Prova ampliada em 600 casos; os mutantes de sinal/limiar que alteram o resultado foram rejeitados. Limite 11->12 é equivalente nas expressões de aquecimento e índice relativo, pois n=11 dá o mesmo resultado nos dois lados.
*/
uvria_TPoint3D uvria_CNISRelativeConsts_GetConst(uint32_t id,uvria_JogadorConstanteRelativa_2 *jogador)
{
    uvria_TPoint3D p={0,0,0};
    if (uvria_XGSHash("REL_VEC_CORNER_LEFT")==id) {
        p.x=-0x128000; p.y=jogador->posicao.y>0?0x1b8000:-0x1b8000;
    } else if (uvria_XGSHash("REL_VEC_CORNER_RIGHT")==id) {
        p.x=0x128000; p.y=jogador->posicao.y>0?0x1b8000:-0x1b8000;
    } else if (uvria_XGSHash("REL_VEC_NEAREST_CORNER")==id) {
        p.x=jogador->posicao.x>0?0x128000:-0x128000;
        p.y=jogador->posicao.y>0?0x1b8000:-0x1b8000;
    } else if (uvria_XGSHash("REL_VEC_NEAREST_SIDELINE")==id) {
        p.x=jogador->posicao.x>0?0x128000:-0x128000;
        p.y=jogador->posicao.y>0?0xdc000:-0xdc000;
    } else if (uvria_XGSHash("REL_VEC_PITCH_DIR")==id) {
        p.x=jogador->posicao.x>0?0x8000:-0x8000;
        p.y=jogador->posicao.y>0?0x8000:-0x8000;
    } else if (uvria_XGSHash("REL_VEC_TECHAREA_CORNER_FAR0")==id) {
        p.x=0x138000; p.y=jogador->equipe==0?0x70000:-0x70000;
    } else if (uvria_XGSHash("REL_VEC_TECHAREA_CORNER_FAR1")==id) {
        p.x=0x158000; p.y=jogador->equipe==0?0x70000:-0x70000;
    } else if (uvria_XGSHash("REL_VEC_TECHAREA_CORNER_CLOSE0")==id) {
        p.x=0x138000; p.y=jogador->equipe==0?0x10000:-0x10000;
    } else if (uvria_XGSHash("REL_VEC_TECHAREA_CORNER_CLOSE1")==id) {
        p.x=0x158000; p.y=jogador->equipe==0?0x10000:-0x10000;
    } else if (uvria_XGSHash("REL_VEC_KICKOFF_DIR")==id) {
        p.x=0x8000; p.z=0x8000; p.y=jogador->equipe==0?0x8000:-0x8000;
    } else if (uvria_XGSHash("REL_VEC_SUB_START_POS")==id) {
        int n=jogador->numero<11?0:jogador->numero-11;
        p.x=0x148000; p.y=(jogador->equipe==0?1:-1)*(0x70000-n*0x8000);
    } else if (uvria_XGSHash("REL_VEC_MANAGER_START_POS")==id) {
        p.x=0x168000; p.y=jogador->equipe==0?0x48000:-0x48000;
    } else if (uvria_XGSHash("REL_VEC_SUB_WARMUP_START_POS")==id) {
        p.x=jogador->numero<11?0x130000:0xd8000+jogador->numero*0x8000;
        p.y=(jogador->equipe==0?1:-1)*(0xe0000+uvria_XSYS_Random(4)*0x8000);
    } else if (uvria_XGSHash("REL_VEC_SUB_WARMUP_END_POS")==id) {
        p.x=jogador->numero<11?0x130000:0xd8000+jogador->numero*0x8000;
        p.y=(jogador->equipe==0?1:-1)*(0x150000+uvria_XSYS_Random(4)*0x8000);
    } else if (uvria_XGSHash("REL_VEC_SUB_STRECH_POS")==id) {
        int n=jogador->numero<11?0:jogador->numero-11;
        if (n>2) n=2;
        static const int32_t lugares[]={0xe8000,0x110000,0x138000};
        p.x=0x130000+n*0x8000;
        p.y=(jogador->equipe==0?1:-1)*lugares[n];
    } else if (uvria_XGSHash("REL_VEC_LOOK_AT_POINT")==id) {
        p.x=uvria_tGame.olhar.x; p.y=uvria_tGame.olhar.y;
    } else if (uvria_XGSHash("REL_VEC_BALL")==id) {
        p.x=uvria_cBall.posicao.x; p.y=uvria_cBall.posicao.y;
    }
    return p;
}
