/* Ações de passe, chute e pressão no jogador. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[4];
    uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[0xc];
    uint8_t equipe, numero;
    bool trava_estado;
    uint8_t desconhecido_2f;
    int32_t estado;
    int16_t queda, desconhecido_36;
    int32_t animacao, quadro;
    uint8_t desconhecido_40[0x58 - 0x40];
    uvria_TPoint destino;
    int16_t urgencia, urgencia_destino;
    uint8_t desconhecido_64[4];
    bool cabeca_presa;
    uint8_t desconhecido_69[0x78 - 0x69];
    uvria_TPoint pos_futura;
    uint8_t cansaco;
    uint8_t desconhecido_81[0xd0 - 0x81];
    uint32_t bola_distancia, avaliacao_passe;
    uint8_t desconhecido_d8[0x106 - 0xd8 + UVRIA_PONTEIROS(1)];
    uint8_t forca_corporal;
    uint8_t desconhecido_107[0x114 - 0x107];
    uvria_TPoint destino_pressao;
    uint8_t desconhecido_11c[4];
    int32_t ritmo;
    uint8_t desconhecido_124[8];
    int32_t acao;
    uint8_t desconhecido_130[6], receptor_passe;
    uint8_t desconhecido_137[0x15c - 0x137];
    uvria_TPoint3D chute, spin_chute;
} uvria_CPlayer_ACT_2;
UVRIA_LAYOUT32(uvria_CPlayer_ACT_2,chute,0x15c);
UVRIA_LAYOUT32(uvria_CPlayer_ACT_2,pos_futura,0x78);
UVRIA_LAYOUT32(uvria_CPlayer_ACT_2,destino_pressao,0x114);
UVRIA_LAYOUT32(uvria_CPlayer_ACT_2,acao,0x12c);
UVRIA_TAMANHO32(uvria_CPlayer_ACT_2,0x174);

typedef struct {
    uint8_t desconhecido_0[3], assistencia, desconhecido_4[3], equipe;
    uint8_t desconhecido_8[4];
    uvria_CPlayer_ACT_2 *jogador;
    int8_t numero;
    uint8_t desconhecido_11[3];
    uint8_t alvo;
    uint8_t desconhecido_15[3];
    uvria_TPoint pos_alvo;
    uint8_t desconhecido_20[0x35 - 0x20];
    uint8_t forca;
    uint8_t desconhecido_36[2];
    int16_t rotacao;
    uint8_t desconhecido_3a, forca_passe, desconhecido_3c;
    uint8_t passe_pressionado;     /* quadros que o botão fica apertado; a IA grava 30 */
    int16_t rot_passe;
    uint8_t desconhecido_40, forca_lob, desconhecido_42[2];
    int16_t rot_lob;
    uint8_t desconhecido_46[0x4c - 0x46];
    bool sprint;
    bool carrinho;
    bool pressao;
    uint8_t desconhecido_4f[0x74 - 0x4f];
    int32_t rot_pressao;
} uvria_TController_ACT_2;

typedef struct {
    int32_t quadro;
    uint8_t desconhecido_4[0x10 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer_ACT_2 *escalacao[2][11];
    uvria_CPlayer_ACT_2 *goleiro[2];
    uint8_t desconhecido_74[0x2840 - 0x74 + UVRIA_PONTEIROS(8)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8a00 - 0x4a30 + UVRIA_PONTEIROS(52)];
    int32_t fase;
    uint8_t desconhecido_8a04[0x8a3c - 0x8a04];
    int32_t cobrador, time_posse;
    uint8_t desconhecido_8a44[0x8c3c - 0x8a44 + UVRIA_PONTEIROS(2)];
    uvria_CPlayer_ACT_2 *marca_adversaria[2];
    uint8_t desconhecido_8c44[0x8c68 - 0x8c44 + UVRIA_PONTEIROS(4)];
    int32_t distancia_gol[2];
    uint8_t desconhecido_8c70[0x9170 - 0x8c70 + UVRIA_PONTEIROS(4)];
    int32_t espera_tackle;
} uvria_TGame_ACT_2;
UVRIA_LAYOUT32(uvria_TGame_ACT_2,times[0].jogadores,0x392c);
UVRIA_LAYOUT32(uvria_TGame_ACT_2,escalacao,0x14);
UVRIA_LAYOUT32(uvria_TGame_ACT_2,cobrador,0x8a3c);
UVRIA_LAYOUT32(uvria_TController_ACT_2,sprint,0x4c);
UVRIA_LAYOUT32(uvria_TController_ACT_2,rot_pressao,0x74);

typedef struct { uvria_TPoint posicao; int32_t z; uvria_TPoint3D passo; } uvria_CBall_ACT_2;
typedef struct { uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(2)], flags_a, flags_b; uint8_t desconhecido_e[0x84 - 0xe + UVRIA_PONTEIROS(2)]; } uvria_TAnimData_ACT_2;
UVRIA_JOGO(tGame) extern uvria_TGame_ACT_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_ACT_2 uvria_cBall;
UVRIA_JOGO(_ZN5CBall24s_iAirResistanceDistMultE) extern uint16_t uvria_CBall_s_iAirResistanceDistMult[321];
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *este);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *este,int tamanho);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_TAnimData_ACT_2 *uvria_CPlayer_GetAnimData(const uvria_CPlayer_ACT_2 *jogador);
UVRIA_JOGO(_Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi) extern void uvria_XMATH_LineIntersect(const uvria_TPoint *a, const uvria_TPoint *b, const uvria_TPoint *c, uvria_TPoint *intersecao, int *fracao);
UVRIA_JOGO(_Z33GC_ControllerGetControlFromPlayerii) extern uvria_TController_ACT_2 *uvria_GC_ControllerGetControlFromPlayer(int time,int jogador);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_ACT_2 *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer11IsSprintingEv) extern bool uvria_CPlayer_IsSprinting(const uvria_CPlayer_ACT_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer10GetRotDestEv) extern int uvria_CPlayer_GetRotDest(const uvria_CPlayer_ACT_2 *este);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int c,int d);
UVRIA_JOGO(_Z17XMATH_Interpolateiiiii) extern int uvria_XMATH_Interpolate(int x,int a,int b,int c,int d);
UVRIA_JOGO(_ZN5CBall9ApplySpinEP8TPoint3DS1_ii) extern void uvria_CBall_ApplySpin(uvria_CBall_ACT_2 *este,uvria_TPoint3D *a,uvria_TPoint3D *b,int c,int d);

static float angulo_rad(int rotacao)
{
    float a = (float)(int32_t)((uint32_t)rotacao << 1) * 3.14159274f;
    return a * 0.00006103515625f;
}
static int32_t raiz_inteira(int32_t n)
{
    /* O ARM converte primeiro para float, e em seguida calcula a raiz em double. */
    double resultado = sqrt((double)(float)n);
    if (resultado != resultado) return 0;
    if (resultado >= (double)INT32_MAX) return INT32_MAX;
    return (int32_t)resultado;
}
static int32_t abs_act(int32_t x)
{
    return x < 0 ? (int32_t)(0u - (uint32_t)x) : x;
}
static int32_t produto_act(int32_t a,int32_t b)
{
    return (int32_t)((uint32_t)a*b);
}

/* _Z23ACT_GetPassTimeFromDest6TPoint @002992c0
 * A raiz de número negativo do ARM só acontece com transbordamento da soma dos quadrados, fora das velocidades válidas de passe.
*/
int uvria_ACT_GetPassTimeFromDest(uvria_TPoint destino)
{
    int distancia = uvria_XMATH_Distance(&destino,&uvria_cBall.posicao);
    int32_t x = uvria_cBall.passo.x, y = uvria_cBall.passo.y;
    int velocidade = raiz_inteira((int32_t)((uint32_t)x*x+(uint32_t)y*y));
    int tempo = velocidade ? distancia / velocidade : distancia > 0 ? INT32_MAX : 0;
    while (tempo < 120) {
        int d = produto_act(produto_act(velocidade,tempo),uvria_CBall_s_iAirResistanceDistMult[tempo]) / 2048;
        if (d >= distancia) break;
        ++tempo;
    }
    return tempo;
}

/* _Z27ACT_KickApplyErrorWrongFootP7CPlayer @00296910
 * Mutante > para >= na saturação equivale: no limite já é o mesmo valor.
*/
void uvria_ACT_KickApplyErrorWrongFoot(uvria_CPlayer_ACT_2 *este)
{
    if ((unsigned)este->acao <= 6 && (0x4cu & (1u << este->acao))) return;
    uvria_TPlayerInfo *j = &uvria_tGame.times[este->equipe].jogadores[este->numero];
    if (!((uvria_CPlayer_GetAnimData(este)->flags_b & 1) && j->desconhecido_54[3] == 1) &&
        !((uvria_CPlayer_GetAnimData(este)->flags_a & 128) && j->desconhecido_54[3] == 0)) return;
    int forca = uvria_XMATH_Mag((const uvria_TPoint *)(const void *)&este->chute);
    int amplitude = produto_act(forca,0x199) / 0x547b;
    int desvio = uvria_XSYS_Random((int32_t)(((uint32_t)amplitude << 1) | 1u)) - amplitude;
    int reducao = uvria_XSYS_Random(12);
    int rot = uvria_XMATH_ArcTan((int32_t)(0u-(uint32_t)este->chute.y),este->chute.x);
    float a = (float)(((uint32_t)rot + desvio) * 2u & 0x7ffe) * 3.14159274f * 0.00006103515625f;
    uvria_TPoint chute = {(int32_t)((double)sinf(a)*16384.0),-(int32_t)((double)cosf(a)*16384.0)};
    int f = produto_act(128-reducao,forca) / 128;
    if (f > 0x49eb) f = 0x49eb;
    uvria_XMATH_Normalize(&chute,f);
    este->chute.x = chute.x;
    este->chute.y = chute.y;
}

/* _Z30ACT_PassGetTargetPlayerFromRotii6TPointiib @00297dc0
 * A igualdade entre a variável local e o campo do jogador assume alias de pilha com objeto; não ocorre em casos válidos. A raiz de soma negativa é o fallback do transbordamento, não de posições normais.
*/
int uvria_ACT_PassGetTargetPlayerFromRot(int time,int jogador,uvria_TPoint origem,int rot,int alcance,bool tolera)
{
    float a = angulo_rad(rot);
    int sx = (int)((double)sinf(a)*16384.0)/16, sy = (int)((double)cosf(a)*16384.0)/16;
    uvria_TPoint fim = {(int32_t)((uint32_t)origem.x+sx*1024),(int32_t)((uint32_t)origem.y-sy*1024)};
    int melhor = -1, menor = INT32_MAX;
    for (int i = 0; i < 11; ++i) {
        if (i == jogador) continue;
        uvria_CPlayer_ACT_2 *j = uvria_tGame.escalacao[time][i];
        if (j->trava_estado || j->avaliacao_passe < 0x2400) continue;
        uvria_TPoint p = j->pos_futura;
        int d = uvria_XMATH_ArcTan((int32_t)((uint32_t)uvria_cBall.posicao.y-p.y),(int32_t)((uint32_t)p.x-uvria_cBall.posicao.x));
        int erro = abs_act((int32_t)((0x2000u-(uint32_t)rot+(uint32_t)d)&0x3fffu)-0x2000);
        int custo = 0;
        if (erro >= 320) {
            if (erro >= 576 || !tolera) continue;
            custo = erro * 0x6aa;
        }
        uvria_TPoint perto;
        int fracao;
        uvria_XMATH_LineIntersect(&origem,&fim,&p,&perto,&fracao);
        if ((unsigned)(fracao-1) > 4094) continue;
        int dx = (int32_t)((uint32_t)p.x-perto.x)/1024, dy = (int32_t)((uint32_t)p.y-perto.y)/1024;
        int dist = raiz_inteira((int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy));
        custo = (int32_t)((uint32_t)custo+abs_act((int32_t)((uint32_t)fracao*1024-alcance))+(uint32_t)dist*2048);
        if (custo < menor) { menor = custo; melhor = i; }
    }
    return melhor;
}

/* _Z27ACT_PressureDribblerProcessP7CPlayerii @0029b25c
*/
void uvria_ACT_PressureDribblerProcess(uvria_CPlayer_ACT_2 *este,int time,int jogador)
{
    uvria_TController_ACT_2 *c = uvria_GC_ControllerGetControlFromPlayer(time,jogador);
    uvria_CPlayer_SetMoveDest_ponto(este,este->destino_pressao);
    if (uvria_tGame.time_posse == 1-time) {
        uvria_CPlayer_ACT_2 *adversario = uvria_tGame.escalacao[1-time][uvria_tGame.cobrador];
        if (este->ritmo < (int32_t)((uint32_t)adversario->ritmo-15)) adversario = NULL;
        if (c && adversario && (c->sprint || uvria_CPlayer_IsSprinting(adversario) || este->bola_distancia > 0x30000))
            c->sprint = true;
    }
    c->pressao = true;
    c->rot_pressao = (int16_t)uvria_CPlayer_GetRotDest(este);
}

/* _Z13ACT_PassToLobP8TPoint3DS0_ii @00297330
*/
void uvria_ACT_PassToLob(uvria_TPoint3D *passo,uvria_TPoint3D *origem,int rot,int intensidade)
{
    int forca = uvria_XMATH_InterpolateClamp(intensidade,0,30,0x14dc,0x4902);
    passo->z = uvria_XMATH_Interpolate(intensidade,0,30,0xc84,0x16f2);
    float a = angulo_rad(rot);
    int x = (int)((double)sinf(a)*16384.0)/16, y = (int)((double)cosf(a)*16384.0)/16;
    passo->x = produto_act(x,forca)/1024;
    passo->y = produto_act(-y,forca)/1024;
    uvria_CBall_ApplySpin(&uvria_cBall,origem,passo,-0x300,0);
}

/* _Z18ACT_ClearanceSetupP11TControllerP7CPlayerP8TPoint3Di @00294a90
*/
void uvria_ACT_ClearanceSetup(uvria_TController_ACT_2 *controle,uvria_CPlayer_ACT_2 *este,uvria_TPoint3D *bola,int rot)
{
    (void)bola;
    int forca;
    if (controle) {
        forca = uvria_XMATH_InterpolateClamp(controle->forca,0,30,0x2a3d,0x547b);
        rot = controle->rotacao;
    } else {
        forca = uvria_XMATH_InterpolateClamp(20,0,30,0x2a3d,0x547b);
    }
    if (rot == -1) rot = este->rot;
    int altura = uvria_XMATH_InterpolateClamp(forca,0x2a3d,0x547b,0xc00,0x1c00);
    este->chute.z = altura;
    int plano = raiz_inteira((int32_t)((uint32_t)forca*forca-(uint32_t)altura*altura));
    float a = angulo_rad(rot);
    int x = (int)((double)sinf(a)*16384.0)/16, y = (int)((double)cosf(a)*16384.0)/16;
    este->chute.x = produto_act(x,plano)/1024;
    este->chute.y = produto_act(-y,plano)/1024;
    uvria_CBall_ApplySpin(&uvria_cBall,&este->spin_chute,&este->chute,-0x400,0);
}

UVRIA_JOGO(_Z37GM_GetPlayerFutureNearestLineWeightediiP7CPlayer6TPointS1_iiPiS2_) extern void uvria_GM_GetPlayerFutureNearestLineWeighted(int time,int num,uvria_CPlayer_ACT_2 *este,uvria_TPoint a,uvria_TPoint b,int x,int y,int *distancia,int *peso);
UVRIA_JOGO(_Z29GM_GetPlayerFutureNearestLineiP7CPlayer6TPointS1_PiS2_) extern void uvria_GM_GetPlayerFutureNearestLine(int time,uvria_CPlayer_ACT_2 *este,uvria_TPoint a,uvria_TPoint b,int *distancia,int *outro);

/* _Z17ACT_PassCheckPathP7CPlayer6TPointS1_ @00298c14
*/
bool uvria_ACT_PassCheckPath(uvria_CPlayer_ACT_2 *este,uvria_TPoint origem,uvria_TPoint destino)
{
    int distancia = uvria_XMATH_Distance(&origem,&destino);
    int divisor = distancia/4096;
    if (divisor < 1) divisor = 1;
    uvria_TPoint a = {(int32_t)((uint32_t)origem.x+(int32_t)(((uint32_t)destino.x-origem.x)*16u)/divisor),
                     (int32_t)((uint32_t)origem.y+(int32_t)(((uint32_t)destino.y-origem.y)*16u)/divisor)};
    int livre, peso;
    uvria_GM_GetPlayerFutureNearestLineWeighted(1-este->equipe,15,este,a,destino,0x400,0x100,&livre,&peso);
    int margem = produto_act((int32_t)((uint32_t)peso+256),(int32_t)((uint32_t)(distancia/3)+0x8000))/0x500;
    if (margem < 0x10000) margem = 0x10000;
    if (livre <= margem) return false;
    int d = uvria_XMATH_Distance(&origem,&destino);
    int escala = d ? 0x2000000/d : INT32_MAX;
    uvria_TPoint v = {produto_act((int32_t)((uint32_t)destino.x-origem.x),escala)/1024,
                     produto_act((int32_t)((uint32_t)destino.y-origem.y),escala)/1024};
    a = (uvria_TPoint){(int32_t)((uint32_t)origem.x+v.x),(int32_t)((uint32_t)origem.y+v.y)};
    uvria_TPoint b = {(int32_t)((uint32_t)a.x+3u*v.x),(int32_t)((uint32_t)a.y+3u*v.y)};
    int outra;
    uvria_GM_GetPlayerFutureNearestLine(-1,este,a,b,&livre,&outra);
    return livre > 0x8000;
}

UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer_ACT_2 *este,int atributo,int de,int ate,int minimo,int maximo,int valor);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
static int delta_rot(int a,int b)
{
    return (int32_t)(((uint32_t)a+0x2000u-(uint32_t)b)&0x3fffu)-0x2000;
}

/* _Z17ACT_KickCheckShotP11TControllerP8TPoint3DPiS3_ @002970fc
*/
bool uvria_ACT_KickCheckShot(uvria_TController_ACT_2 *controle,uvria_TPoint3D *origem,int *potencia,int *rot)
{
    int adversario = 1-controle->equipe;
    if (uvria_tGame.distancia_gol[adversario] >= 0xa0000 || *potencia < 0x2482) return false;
    int sinal = 1-2*controle->equipe;
    int r1 = *rot;
    int a = uvria_XMATH_ArcTan((int32_t)((uint32_t)origem->y - (uint32_t)sinal*0x1b8000u),(int32_t)(0xfffd8000u-(uint32_t)origem->x));
    int r2 = *rot;
    int b = uvria_XMATH_ArcTan((int32_t)((uint32_t)origem->y - (uint32_t)sinal*0x1b8000u),(int32_t)(0x28000u-(uint32_t)origem->x));
    uvria_CPlayer_ACT_2 *g = uvria_tGame.goleiro[adversario];
    int r3 = *rot;
    int c = uvria_XMATH_ArcTan((int32_t)((uint32_t)origem->y-g->posicao.y),(int32_t)((uint32_t)g->posicao.x-origem->x));
    int da = delta_rot(r1,a), db = delta_rot(r2,b), dc = delta_rot(r3,c);
    if (da*db >= 0 || origem->z >= 0x4000) return false;
    int chance = uvria_CPlayer_AttributeInterpolate_Internal(controle->jogador,7,33,66,-1,-1,-1);
    if (abs_act(dc) < 0x400 && uvria_XSYS_Random(100) >= chance) {
        int d = abs_act(da) < abs_act(db) ? da : db;
        if (abs_act(dc) < abs_act(d)) d = dc;
        d = uvria_XMATH_Clamp(d,-0x30,0x30);
        *rot = (int32_t)((uint32_t)*rot - d);
    }
    return true;
}

UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_Z30GU_GetFutureNearestPlayerInRoti6TPointiiPP7CPlayeri) extern int uvria_GU_GetFutureNearestPlayerInRot(int time,uvria_TPoint origem,int rot,int largura,uvria_CPlayer_ACT_2 **jogador,int exclui);

UVRIA_JOGO(_Z18ACT_ProcessKickRotP7CPlayerP8TPoint3DPi) extern bool uvria_ACT_ProcessKickRot(uvria_CPlayer_ACT_2 *este,uvria_TPoint3D *origem,int *rot);

UVRIA_JOGO(_Z23GM_GetPassOutOfPlayTime6TPointii) extern int uvria_GM_GetPassOutOfPlayTime(uvria_TPoint origem,int rot,int forca);
UVRIA_JOGO(_Z23GM_GetPassInterceptTimeP7CPlayer6TPointiiPS1_i) extern int uvria_GM_GetPassInterceptTime(uvria_CPlayer_ACT_2 *este,uvria_TPoint origem,int rot,int forca,uvria_TPoint *destino,int limite);

/* _Z21ACT_PassGetBestPlayerii6TPointiiPiPS_ @00298eb4
*/
int uvria_ACT_PassGetBestPlayer(int time,int jogador,uvria_TPoint origem,int rot,int forca,int *tempo,uvria_TPoint *destino)
{
    int menor = uvria_GM_GetPassOutOfPlayTime(origem,rot,forca), melhor = -1;
    for (int i=0;i<11;++i) {
        uvria_CPlayer_ACT_2 *j=uvria_tGame.escalacao[time][i];
        if (i==jogador || j->trava_estado) continue;
        int ang = uvria_XMATH_ArcTan((int32_t)((uint32_t)origem.y-j->pos_futura.y),(int32_t)((uint32_t)j->pos_futura.x-origem.x));
        if (abs_act(delta_rot(rot,ang)) > 0xa00) continue;
        uvria_TPoint alvo;
        int t=uvria_GM_GetPassInterceptTime(j,origem,rot,forca,&alvo,menor);
        if (i==0) t=(int32_t)((uint32_t)t << 1);
        if (t>=0 && t<menor) {
            menor=t; melhor=i; *destino=alvo;
        }
    }
    *tempo=menor;
    return melhor;
}

UVRIA_JOGO(_Z22GM_GetLobOutOfPlayTime6TPointii) extern int uvria_GM_GetLobOutOfPlayTime(uvria_TPoint origem,int rot,int forca);
UVRIA_JOGO(_Z22GM_GetLobInterceptTimeP7CPlayer6TPointiiPS1_i) extern int uvria_GM_GetLobInterceptTime(uvria_CPlayer_ACT_2 *este,uvria_TPoint origem,int rot,int forca,uvria_TPoint *destino,int limite);

/* _Z20ACT_LobGetBestPlayerii6TPointiiPiPS_ @0029793c
*/
int uvria_ACT_LobGetBestPlayer(int time,int jogador,uvria_TPoint origem,int rot,int forca,int *tempo,uvria_TPoint *destino)
{
    int menor=uvria_GM_GetLobOutOfPlayTime(origem,rot,forca), melhor=-1;
    for (int i=0;i<11;++i) {
        uvria_CPlayer_ACT_2 *j=uvria_tGame.escalacao[time][i];
        if (i==jogador || j->trava_estado) continue;
        int ang=uvria_XMATH_ArcTan((int32_t)((uint32_t)origem.y-j->pos_futura.y),(int32_t)((uint32_t)j->pos_futura.x-origem.x));
        if (abs_act(delta_rot(rot,ang))>0xa00) continue;
        uvria_TPoint alvo;
        int t=uvria_GM_GetLobInterceptTime(j,origem,rot,forca,&alvo,menor);
        if (i==0) t=(int32_t)((uint32_t)t<<1);
        if (t>=0 && t<menor) { menor=t; melhor=i; *destino=alvo; }
    }
    *tempo=menor;
    return melhor;
}

static int custo_assist(int a,int b,int ta,int tb)
{
    if (a==-1) return b==-1 ? -0x200 : (int32_t)((uint32_t)tb-0x400u);
    if (b==-1) return (int32_t)(0x400u-(uint32_t)ta);
    return (int32_t)((uint32_t)tb-ta);
}
static int proximo_desvio(int desvio)
{
    return desvio>0 ? -desvio : 0x180-desvio;
}

/* _Z18ACT_LobApplyAssistP11TControllerP8TPoint3DPiS3_ @00297668
 * Mutante valor inicial de melhor -1 para -2 equivale: somente melhor >= 0 escreve o alvo.
 * A largura +0x200/-0x200 ou +0x400/-0x400 sempre é positiva; a saída 0x297868 após o teste de largura só ocorreria se essa conta fosse diferente.
*/
void uvria_ACT_LobApplyAssist(uvria_TController_ACT_2 *este,uvria_TPoint3D *origem,int *forca,int *rot)
{
    if (!este->assistencia) return;
    int time=este->equipe;
    if (uvria_ACT_KickCheckShot(este,origem,forca,rot)) return;
    int amplitude=este->assistencia==1 ? 0x200 : 0x400;
    int limite=amplitude*2/0x180, melhor_rot=*rot, atual=*rot;
    int melhor_custo=0, melhor=-1, desvio=0x180;
    uvria_TPoint melhor_alvo;
    for (int i=0;i<=limite;++i) {
        int ta,tb;
        uvria_TPoint a,b;
        uvria_TPoint o={origem->x,origem->y};
        int amigo=uvria_ACT_LobGetBestPlayer(time,este->numero,o,atual,*forca,&ta,&a);
        int rival=uvria_ACT_LobGetBestPlayer(1-time,-1,o,atual,*forca,&tb,&b);
        int custo=custo_assist(amigo,rival,ta,tb);
        if (custo>melhor_custo) {
            melhor_custo=custo; melhor_rot=atual; melhor=amigo; melhor_alvo=a;
        }
        if (i>=2 && melhor_custo>9) break;
        atual=((uint32_t)*rot+desvio)&0x3fff;
        desvio=proximo_desvio(desvio);
    }
    if (melhor>=0) {
        este->alvo=melhor;
        este->pos_alvo=melhor_alvo;
        *rot=melhor_rot;
    }
}

/* _Z19ACT_PassApplyAssistP11TControllerP8TPoint3DPiS3_ @0029902c
 * A largura da janela é 0x400 ou 0x800, portanto a saída por largura negativa não ocorre.
*/
void uvria_ACT_PassApplyAssist(uvria_TController_ACT_2 *este,uvria_TPoint3D *origem,int *forca,int *rot)
{
    if (!este->assistencia) return;
    int time=este->equipe, forca_inicial=*forca;
    if (uvria_ACT_KickCheckShot(este,origem,forca,rot)) return;
    int amplitude=este->assistencia==1 ? 0x200 : 0x400;
    int limite=amplitude*2/0x180+1, melhor_rot=*rot, atual=*rot;
    int melhor_custo=-0x400, melhor=-1, desvio=0x180;
    uvria_TPoint melhor_alvo;
    for (int i=0;i<limite;++i) {
        int ta,tb;
        uvria_TPoint a,b;
        uvria_TPoint o={origem->x,origem->y};
        int amigo=uvria_ACT_PassGetBestPlayer(time,este->numero,o,atual,*forca,&ta,&a);
        int rival=uvria_ACT_PassGetBestPlayer(1-time,-1,o,atual,*forca,&tb,&b);
        int custo=custo_assist(amigo,rival,ta,tb);
        if (custo>melhor_custo) {
            melhor_custo=custo; melhor_rot=atual; melhor=amigo; melhor_alvo=a;
        }
        if (limite>=4 && i>=2) {
            if (melhor_custo>9) break;
            if (melhor==-1) {
                i=0; limite=3;
                *forca=produto_act(*forca,7)/8; desvio=0x180;
            }
        }
        atual=((uint32_t)*rot+desvio)&0x3fff;
        desvio=proximo_desvio(desvio);
    }
    if (melhor>=0) {
        este->alvo=melhor; este->pos_alvo=melhor_alvo; *rot=melhor_rot;
    } else *forca=forca_inicial;
}

UVRIA_JOGO(_ZN7CPlayer4TripEii) extern int uvria_CPlayer_Trip(uvria_CPlayer_ACT_2 *jogador,int tipo,int rot);

static void verifica_tropeço(uvria_CPlayer_ACT_2 *j,uvria_CPlayer_ACT_2 *outro)
{
    if (j->cabeca_presa || j->cansaco<=65) return;
    int x=(int32_t)((uint32_t)outro->velocidade.x-j->velocidade.x)+(int32_t)((uint32_t)outro->velocidade.x+j->velocidade.x)/2;
    int y=(int32_t)((uint32_t)outro->velocidade.y-j->velocidade.y)+(int32_t)((uint32_t)outro->velocidade.y+j->velocidade.y)/2;
    int rot=uvria_XMATH_ArcTan((int32_t)(0u-(uint32_t)y),x);
    uvria_CPlayer_Trip(j,10,rot);
}

/* _Z22ACT_PressureJostleMoveP7CPlayerS0_ @0029b760
*/
void uvria_ACT_PressureJostleMove(uvria_CPlayer_ACT_2 *este,uvria_CPlayer_ACT_2 *outro)
{
    int d=este->forca_corporal-outro->forca_corporal+uvria_XSYS_Random(7)-3;
    if (!d) d=uvria_XSYS_Random(2)*2-1;
    int limite=abs_act(d/2);
    if (limite>=4) limite=4;
    int acrescimo=uvria_XSYS_Random(limite)+2;
    if (d<0) este->cansaco += acrescimo;
    else outro->cansaco += acrescimo;
    verifica_tropeço(este,outro);
    verifica_tropeço(outro,este);
}

/* _Z12ACT_LobSetupP11TControllerP8TPoint3DbP7EACTION @00297478
*/
void uvria_ACT_LobSetup(uvria_TController_ACT_2 *este,uvria_TPoint3D *origem,bool assistido,int *acao)
{
    uvria_CPlayer_ACT_2 *j=este->jogador;
    int forca=uvria_XMATH_InterpolateClamp(este->forca_lob,0,30,0x14dc,0x4902);
    int altura=uvria_XMATH_Interpolate(este->forca_lob,0,30,0xc84,0x16f2);
    int rot=este->rot_lob;
    if (rot==-1) rot=j->rot;
    if (este->alvo==255) {
        if (acao && assistido && *acao!=6) uvria_ACT_LobApplyAssist(este,origem,&forca,&rot);
        if (este->alvo==255) {
            bool mudou=uvria_ACT_ProcessKickRot(j,origem,&rot);
            if (acao && mudou) *acao=6;
        }
    }
    j->chute.z=altura;
    float a=angulo_rad(rot);
    int x=(int)((double)sinf(a)*16384.0)/16, y=(int)((double)cosf(a)*16384.0)/16;
    j->chute.x=produto_act(x,forca)/1024;
    j->chute.y=produto_act(-y,forca)/1024;
    uvria_CBall_ApplySpin(&uvria_cBall,&j->spin_chute,&j->chute,-0x300,0);
}

/* _Z13ACT_PassSetupP11TControllerP8TPoint3DbP7EACTION @00297ab8
*/
void uvria_ACT_PassSetup(uvria_TController_ACT_2 *este,uvria_TPoint3D *origem,bool assistido,int *acao)
{
    uvria_CPlayer_ACT_2 *j=este->jogador;
    int intensidade=uvria_XMATH_InterpolateClamp(este->forca_passe,0,30,0xa6e,0x43cb);
    int forca=uvria_XMATH_Clamp(intensidade,0x1b1e,0x43cb);
    int rot=este->rot_passe;
    if (rot==-1) rot=j->rot;
    if (este->alvo==255) {
        if (acao && assistido && *acao!=6) uvria_ACT_PassApplyAssist(este,origem,&forca,&rot);
        if (este->alvo==255) {
            bool mudou=uvria_ACT_ProcessKickRot(j,origem,&rot);
            if (acao && mudou) *acao=6;
        }
    }
    float a=angulo_rad(rot);
    int x=(int)((double)sinf(a)*16384.0)/16, y=(int)((double)cosf(a)*16384.0)/16;
    j->chute.x=produto_act(x,forca)/1024;
    j->chute.y=produto_act(-y,forca)/1024;
    j->chute.z=produto_act(forca,96)/1024-origem->z/128+128;
    uvria_CBall_ApplySpin(&uvria_cBall,&j->spin_chute,&j->chute,0,0);
}

UVRIA_JOGO(_ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii) extern int uvria_CPlayer_NewPlayerStateXFKick(uvria_CPlayer_ACT_2 *este,uvria_TPoint3D passo,int ritmo,int tipo,uvria_TActionSetup *preparo,int a,int b);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_CPlayer_ACT_2 *este,uvria_TActionSetup *preparo,int tipo);
UVRIA_JOGO(_ZN12CPassManager13SetPrePassRunEii6TPoint) extern void uvria_CPassManager_SetPrePassRun(int jogador,int time,uvria_TPoint posicao);

/* _Z17ACT_PassShortInitiP11TControllerP7CPlayer8TPoint3DS3_ @00297cf0
 * Mutante do tipo de passe local 2 para 3 equivale no corpo chamado: ACT_PassSetup só distingue 6 de outros tipos de passe; depois essa variável local não é lida.
*/
int uvria_ACT_PassShortInit(int time,uvria_TController_ACT_2 *controle,uvria_CPlayer_ACT_2 *j,uvria_TPoint3D origem,uvria_TPoint3D futuro)
{
    (void)time; (void)futuro;
    if (!controle->passe_pressionado) return 0;
    int acao=2;
    uvria_ACT_PassSetup(controle,&origem,true,&acao);
    uvria_TActionSetup preparo;
    if (!uvria_CPlayer_NewPlayerStateXFKick(j,j->chute,j->ritmo,2,&preparo,-1,-1)) {
        controle->alvo=255;
        return 1;
    }
    uvria_CPlayer_ActionTendSetup(j,&preparo,2);
    uvria_CPassManager_SetPrePassRun((int8_t)controle->alvo,controle->equipe,controle->pos_alvo);
    j->receptor_passe=controle->alvo;
    return 2;
}

UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_ACT_2 *jogador);
UVRIA_JOGO(_Z24ACT_TackleSetPlayerStateP7CPlayeriii7EACTIONP12TActionSetup) extern bool uvria_ACT_TackleSetPlayerState(uvria_CPlayer_ACT_2 *este,int estado,int a,int tempo,int acao,uvria_TActionSetup *preparo);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_TController_ACT_2 *controle,bool a);
UVRIA_JOGO(_Z16STAT_TackleStartiih) extern void uvria_STAT_TackleStart(int time,int jogador,uint8_t tipo);
UVRIA_JOGO(_Z18COMM_SetTackleInfoiii) extern void uvria_COMM_SetTackleInfo(int quadro,int time,int jogador);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int som,bool b);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;

/* _Z19ACT_SlideTackleInitiP11TControllerP7CPlayerS2_ @0029b8ac
*/
int uvria_ACT_SlideTackleInit(int time,uvria_TController_ACT_2 *controle,uvria_CPlayer_ACT_2 *j,uvria_CPlayer_ACT_2 *adversario)
{
    (void)adversario;
    if (controle && !controle->carrinho) return 0;
    if (uvria_PLY_ACT_OK(j)!=1 || uvria_cBall.z>=0x8000) return 0;
    uvria_TPoint vel={j->velocidade.x,j->velocidade.y};
    int tempo=uvria_XMATH_Mag(&vel)<0x555?18:10;
    uvria_TActionSetup preparo;
    if (uvria_ACT_TackleSetPlayerState(j,9,0,tempo,9,&preparo)!=1) return 0;
    if (controle) uvria_GC_ControllerZero(controle,false);
    uvria_STAT_TackleStart(time,j->numero,1);
    uvria_COMM_SetTackleInfo(uvria_tGame.quadro,time,j->numero);
    switch (uvria_CMatchSetup_ms_tInfo.clima) {
    case 0: uvria_SNDGAME_PlaySFX(0x1c,false); break;
    case 1: uvria_SNDGAME_PlaySFX(0x1f,false); break;
    case 2: uvria_SNDGAME_PlaySFX(0x20,false); break;
    default: break;
    }
    return 2;
}

UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *ponto);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_CPlayer_ACT_2 *este,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer4FellEib) extern bool uvria_CPlayer_Fell(uvria_CPlayer_ACT_2 *este,int rot,bool b);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);

/* _Z33ACT_TackleCheckPlayerDispossessedP7CPlayer @0029c180
*/
void uvria_ACT_TackleCheckPlayerDispossessed(uvria_CPlayer_ACT_2 *este)
{
    if (este->avaliacao_passe>=1024) {
        uvria_CPlayer_Trip(este,0,-1);
        uvria_tGame.espera_tackle=30;
        return;
    }
    uvria_TPoint3D vel=este->velocidade;
    int ritmo=uvria_XMATH_Mag3D(&vel);
    uvria_CPlayer_ACT_2 *adversario=uvria_tGame.marca_adversaria[1-este->equipe];
    int rot=uvria_CPlayer_GetRotPoint(adversario,(uvria_TPoint){este->posicao.x,este->posicao.y});
    if ((este->estado==4||este->estado==5)&&ritmo>=0xfa6) {
        if (uvria_CPlayer_Fell(este,rot,false)==1) uvria_SNDGAME_PlaySFX(0x21,false);
    } else {
        int d=delta_rot(rot,adversario->rot);
        if (abs_act(d)<0x800) d=d<0?-0x800:0x800;
        if (uvria_CPlayer_Trip(este,0,((uint32_t)adversario->rot+d)&0x3fff)==1) uvria_SNDGAME_PlaySFX(0x22,false);
    }
    int r=uvria_XSYS_Random(5);
    if (r==3) uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2)+4);
    else if (r==2) uvria_SNDGAME_Crowd_PlayReaction(uvria_XSYS_Random(2)+6);
    else if ((unsigned)r<2) uvria_SNDGAME_Crowd_PlayReaction(8);
    else uvria_SNDGAME_Crowd_PlayReaction(3);
    uvria_tGame.espera_tackle=30;
}
