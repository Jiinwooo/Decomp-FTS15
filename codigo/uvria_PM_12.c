/* A CPU na partida: o que fazer com a bola e as cobranças de lateral, falta e tiro de meta. */
#include "uvria_Partida_12.h"
UVRIA_JOGO(func_002ab11c) extern bool uvria_FUN_002bb11c(uvria_Atleta_12 *este);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z30AIPLAYER_EvaluateOffensiveShotP7CPlayer) extern int uvria_AIPLAYER_EvaluateOffensiveShot(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z35AIPLAYER_EvaluateDefensiveClearanceP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensiveClearance(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z33AIPLAYER_EvaluateOffensivePassingP7CPlayer) extern void uvria_AIPLAYER_EvaluateOffensivePassing(uvria_Atleta_12 *este);
UVRIA_JOGO(_Z33AIPLAYER_EvaluateOffensiveDribbleP7CPlayer) extern void uvria_AIPLAYER_EvaluateOffensiveDribble(uvria_Atleta_12 *este);
UVRIA_JOGO(_Z30AIPLAYER_EvaluateOffensiveDeekP7CPlayerP11TController) extern void uvria_AIPLAYER_EvaluateOffensiveDeek(uvria_Atleta_12 *este, uvria_Controle_12 *controle);
UVRIA_JOGO(_Z26AIPLAYER_EvaluateLooseBallP7CPlayerP11TController) extern void uvria_AIPLAYER_EvaluateLooseBall(uvria_Atleta_12 *j, uvria_Controle_12 *c);
UVRIA_JOGO(_Z38CTRL_GetControllerRequestingCPUActionsi) extern uvria_Controle_12 *uvria_CTRL_GetControllerRequestingCPUActions(int t);
UVRIA_JOGO(_Z36CTRL_ControllersCanRequestCPUActionsi) extern bool uvria_CTRL_ControllersCanRequestCPUActions(int time);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_Atleta_12 *j, int rot, bool direto);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z14CPUAI_IsActivei) extern int uvria_CPUAI_IsActive(int t);
UVRIA_JOGO(_Z31LOG_SetPieceMarkerSetRotFromPos6TPoint) extern void uvria_LOG_SetPieceMarkerSetRotFromPos(uvria_TPoint p);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z26LOG_SetPieceMarkerValidatev) extern void uvria_LOG_SetPieceMarkerValidate(void);

enum { UVRIA_BOTAO_CHUTE_12 = 0, UVRIA_BOTAO_PASSE_12 = 1, UVRIA_BOTAO_ALTO_12 = 2 };
enum { UVRIA_PEDE_PASSE_12 = 0, UVRIA_PEDE_ALTO_12 = 2 };
enum { UVRIA_DISPUTA_ACADEMIA_12 = 7 };             /* ms_tInfo.modo em que só o time 0 recebe */

/* O índice -1 (ninguém escolhido) cai no atleta que vem antes na lista da partida: o segundo assistente, ou o último do outro time.
 * A original lê esse vizinho e segue; aqui ele é lido pelo nome. */
static uvria_Atleta_12 *atleta_ou_vizinho(int time, int numero)
{
    if (numero >= 0 && numero < 11) return uvria_tGame.jogadores[time][numero];
    return time ? uvria_tGame.jogadores[0][10] : uvria_tGame.oficiais[1];
}

static int rumo_da_bola(uvria_TPoint3D ate)
{
    return uvria_XMATH_ArcTan(uvria_cBall.posicao.y - ate.y, ate.x - uvria_cBall.posicao.x);
}

static int modulo(int v) { return v < 0 ? -v : v; }

/* _Z31PM_OpenPlayCPUAI_EvaluateAttackP11TController @002ab018
*/
void uvria_PM_OpenPlayCPUAI_EvaluateAttack(uvria_Controle_12 *controle)
{
    const int time = controle->lado;
    uvria_Atleta_12 *atleta = controle->jogador;
    int32_t *acoes = uvria_tGame.ia[time].acoes;
    const bool pode_agir = uvria_FUN_002bb11c(atleta);
    for (int i = 0; i < 17; ++i) acoes[i] = 0;
    if (uvria_tGame.goleiros[time]->estado == 0x12) {        /* o goleiro está com ela nas mãos */
        acoes[0] = 0x1000;
        return;
    }
    if (pode_agir) {
        acoes[5] = uvria_AIPLAYER_EvaluateOffensiveShot(atleta);
        acoes[11] = uvria_AIPLAYER_EvaluateDefensiveClearance(atleta);
        uvria_AIPLAYER_EvaluateOffensivePassing(atleta);
    }
    uvria_AIPLAYER_EvaluateOffensiveDribble(atleta);
    uvria_AIPLAYER_EvaluateOffensiveDeek(atleta, controle);
    uvria_AIPLAYER_EvaluateLooseBall(atleta, controle);
}

/* O controle humano que pede a bola nesta cobrança. */
static const uvria_Controle_12 *pedido_de_passe(int time)
{
    const uvria_Controle_12 *controle = uvria_CTRL_GetControllerRequestingCPUActions(time);
    return controle && (controle->direcoes[UVRIA_PEDE_PASSE_12] || controle->direcoes[UVRIA_PEDE_ALTO_12]) ? controle : 0;
}

/* Nota de quem pode receber o lateral: livre, perto da distância boa e, longe do fundo, mais à frente. */
static int nota_do_lateral(const uvria_Atleta_12 *atleta, const uvria_Atleta_12 *cobrador, int sinal)
{
    const int espaco = (int)__builtin_sqrt((float)atleta->ajuste_disputa);
    int nota = (espaco > 0x140 ? 0xa0000 : espaco * 0x800) + 0x78000 - modulo((int)atleta->tempo_bola - 0x78000);
    if (modulo(uvria_cBall.posicao.y) < 0x128000) nota += (atleta->posicao.y - cobrador->posicao.y) / 2 * sinal;
    return nota;
}

static void arma_botao(uvria_BotaoControle_12 *botao, int forca, int ativo)
{
    botao->tipo = (uint8_t)forca;
    botao->ativo = (uint8_t)ativo;
}

/* _Z19PM_ThrowInCPUAITakev @002b231c
*/
void uvria_PM_ThrowInCPUAITake(void)
{
    const int time = uvria_tGame.lado;
    uvria_Controle_12 *cpu = uvria_tGame.grupos[time].cpu;
    const bool humano_pede = uvria_CTRL_ControllersCanRequestCPUActions(time);
    if (!cpu || uvria_tGame.fase != 1 || uvria_tGame.tempo != (humano_pede ? 120 : 60)) return;

    const uvria_Controle_12 *pedido = humano_pede ? pedido_de_passe(time) : 0;
    if (pedido) {
        const uvria_Atleta_12 *atleta = atleta_ou_vizinho(uvria_tGame.lado, pedido->numero);
        arma_botao(&cpu->botoes[UVRIA_BOTAO_PASSE_12], uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0, 0x140000, 1, 30), 1);
        const int16_t rumo = (int16_t)rumo_da_bola(atleta->posicao);
        cpu->rot_na_tela = rumo;
        uvria_tGame.angulo_chute = rumo;
        cpu->botoes[UVRIA_BOTAO_PASSE_12].angulo = rumo;
        cpu->alvo = (uint8_t)pedido->numero;
        return;
    }
    int escolhido = -1, melhor = 0;
    for (int i = 0; i < 11; ++i) {
        const uvria_Atleta_12 *atleta = uvria_tGame.jogadores[time][i];
        if (atleta == cpu->jogador || atleta->dist_bola >> 12 > 0xe0) continue;
        const int nota = nota_do_lateral(atleta, cpu->jogador, 1 - 2 * time);
        if (nota > melhor) {
            escolhido = i;
            melhor = nota;
        }
    }
    cpu->alvo = (uint8_t)escolhido;
    const uvria_Atleta_12 *atleta = atleta_ou_vizinho(time, escolhido);
    uvria_tGame.angulo_chute = rumo_da_bola(atleta->posicao);
    cpu->eixo = (int16_t)uvria_tGame.angulo_chute;
    cpu->rot_na_tela = (int16_t)uvria_tGame.angulo_chute;
    arma_botao(&cpu->botoes[UVRIA_BOTAO_PASSE_12], uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0, 0xf0000, 1, 30), 1);
    cpu->botoes[UVRIA_BOTAO_PASSE_12].angulo = (int16_t)uvria_tGame.angulo_chute;
}

/* ---- Goleiro com a bola nas mãos ---- */
enum { UVRIA_SEM_PEDIDO_12 = -1 };

/* Entre 16 e 30 quadros antes do fim da espera, caminha até a beira da área. */
static void goleiro_caminha(uvria_Controle_12 *cpu, int time, int espera)
{
    if (uvria_tGame.tempo < 16 || uvria_tGame.tempo >= espera - 30) return;
    const uvria_TPoint ponto = {uvria_XMATH_Clamp(cpu->jogador->posicao.x, -0x30000, 0x30000), time * 0x290000 - 0x148000};
    uvria_Atleta_12 *goleiro = cpu->jogador;
    const int dx = (ponto.x - goleiro->posicao.x) / 1024, dy = (ponto.y - goleiro->posicao.y) / 1024;
    if (dx * dx + dy * dy > 0x400) cpu->eixo = (int16_t)uvria_CPlayer_GetRotPoint(goleiro, ponto);
}

static int numero_que_pede(int time)
{
    int pedido = UVRIA_SEM_PEDIDO_12;
    for (int i = 0; i < uvria_tGame.grupos[time].total; ++i) {
        const uvria_Controle_12 *controle = uvria_CTRL_GetControllerRequestingCPUActions(time);
        if (controle) pedido = (int8_t)controle->fixo;
    }
    return pedido;
}

/* Na disputa, o companheiro do time 0 cuja distância chega mais perto da ideal. */
static int companheiro_na_disputa(void)
{
    int escolhido = -1, menor = 0x7fffffff;
    for (int i = 1; i < 11; ++i) {
        const int falta = modulo((int)uvria_tGame.jogadores[0][i]->tempo_bola - 0xa0000);
        if (falta < menor) {
            menor = falta;
            escolhido = i;
        }
    }
    return escolhido;
}

/* O companheiro livre mais perto, para sair jogando com a mão. */
static int companheiro_perto(int time)
{
    int escolhido = -1;
    uint32_t menor = 0xf0000;
    for (int i = 1; i < 11; ++i) {
        uvria_Atleta_12 *atleta = uvria_tGame.jogadores[time][i];
        if (atleta->expulso || atleta->tempo_bola >= menor || atleta->ajuste_disputa <= 0x1e400 || !uvria_PLY_ACT_OK(atleta)) continue;
        menor = atleta->tempo_bola;
        escolhido = i;
    }
    return escolhido;
}

static void goleiro_joga_com_a_mao(uvria_Controle_12 *cpu, int time, int numero, int longe)
{
    const uvria_Atleta_12 *atleta = atleta_ou_vizinho(time, numero);
    arma_botao(&cpu->botoes[UVRIA_BOTAO_PASSE_12], uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0, longe, 3, 30), 30);
    const uvria_TPoint ponto = {atleta->posicao.x, atleta->posicao.y};
    cpu->botoes[UVRIA_BOTAO_PASSE_12].angulo = (int16_t)uvria_CPlayer_GetRotPoint(cpu->jogador, ponto);
}

static void goleiro_chuta(uvria_Controle_12 *cpu, int time, int pedido)
{
    int forca;
    if (pedido == UVRIA_SEM_PEDIDO_12) {
        uvria_tGame.angulo_chute = ((time ? 0x3c00 : 0x1c00) + uvria_XSYS_Random(0x800)) & 0x3fff;
        forca = 30 - uvria_XSYS_Random(4);
    } else {
        const uvria_Atleta_12 *atleta = atleta_ou_vizinho(time, pedido);
        uvria_tGame.angulo_chute = rumo_da_bola(atleta->posicao);
        forca = uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0, 0x280000, 1, 30);
    }
    arma_botao(&cpu->botoes[UVRIA_BOTAO_CHUTE_12], forca, 30);
    cpu->botoes[UVRIA_BOTAO_CHUTE_12].angulo = (int16_t)uvria_tGame.angulo_chute;
    uvria_CPlayer_SetRot(cpu->jogador, uvria_tGame.angulo_chute, true);
}

/* Chute (true) ou bola na mão, antes de olhar quem recebe. */
static bool prefere_chutar(int time, int pedido)
{
    const bool sorteio = uvria_XSYS_Random(5) != 0 && uvria_CMatchSetup_ms_tInfo.modo != UVRIA_DISPUTA_ACADEMIA_12;
    return pedido == 0 ? sorteio : atleta_ou_vizinho(time, pedido)->tempo_bola > 0xc8000;
}

/* _Z27PM_GoalkeepersBallCPUAITakev @002b0ac8
*/
void uvria_PM_GoalkeepersBallCPUAITake(void)
{
    const int time = uvria_tGame.lado;
    uvria_Controle_12 *cpu = uvria_tGame.grupos[time].cpu;
    const bool humano_pede = uvria_CTRL_ControllersCanRequestCPUActions(time);
    const int espera = humano_pede ? 120 : 60;
    if (!cpu || (!uvria_CPUAI_IsActive(uvria_tGame.lado) && uvria_tGame.grupos[cpu->lado].individual != 1)) return;

    const int pedido = humano_pede ? numero_que_pede(time) : UVRIA_SEM_PEDIDO_12;
    if (pedido == UVRIA_SEM_PEDIDO_12 && uvria_tGame.tempo < espera * 3) {
        goleiro_caminha(cpu, time, espera * 3);
        return;
    }
    if (pedido == 0 && uvria_tGame.tempo < espera) return;
    const bool chute = prefere_chutar(time, pedido);
    if (cpu->jogador->estado == 0xf) return;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_DISPUTA_ACADEMIA_12) {
        cpu->alvo = 0xff;
        goleiro_joga_com_a_mao(cpu, 0, companheiro_na_disputa(), 0x140000);
        return;
    }
    int destino = pedido;
    if (pedido != UVRIA_SEM_PEDIDO_12) {
        const uvria_Atleta_12 *atleta = atleta_ou_vizinho(uvria_tGame.lado, pedido);
        const bool longe = chute && atleta->tempo_bola >= 0xf0000;
        if (longe || atleta->posicao.y * (2 * time - 1) < 1) destino = 0;        /* longe ou já no ataque: vai com o pé */
    } else {
        destino = chute ? 0 : companheiro_perto(time);
    }
    if (destino < 1) {
        goleiro_chuta(cpu, time, pedido);
        return;
    }
    cpu->alvo = (uint8_t)destino;
    goleiro_joga_com_a_mao(cpu, uvria_tGame.lado, destino, 0xf0000);
}

/* ---- Falta ---- */
static void falta_no_pedido(uvria_Controle_12 *cpu, const uvria_Controle_12 *pedido)
{
    const bool rasteiro = pedido->direcoes[UVRIA_PEDE_PASSE_12] != 0;
    const uvria_Atleta_12 *atleta = atleta_ou_vizinho(uvria_tGame.lado, pedido->numero);
    const int forca = uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0, rasteiro ? 0xf0000 : 0x190000, 1, 30);
    arma_botao(&cpu->botoes[rasteiro ? UVRIA_BOTAO_PASSE_12 : UVRIA_BOTAO_ALTO_12], forca, 1);
    uvria_tGame.angulo_chute = rumo_da_bola(atleta->posicao);
    cpu->alvo = (uint8_t)pedido->numero;
}

/* Quem está à frente da bola, perto e com mais espaço. */
static int recebedor_da_falta_curta(int sinal)
{
    int escolhido = -1;
    uint32_t espaco = 0x6400;
    for (int i = 1; i < 11; ++i) {
        if (i == uvria_tGame.numero) continue;
        uvria_Atleta_12 *atleta = uvria_tGame.jogadores[uvria_tGame.lado][i];
        if (!uvria_PLY_ACT_OK(atleta) || atleta->expulso || atleta->tempo_bola >> 17 > 4) continue;
        if (atleta->posicao.y * sinal <= uvria_cBall.posicao.y * sinal || atleta->ajuste_disputa <= espaco) continue;
        espaco = atleta->ajuste_disputa;
        escolhido = i;
    }
    return escolhido;
}

static bool cobra_curto(uvria_Controle_12 *cpu, int sinal)
{
    if (uvria_tGame.direto ? uvria_XSYS_Random(80) >= 10 : uvria_XSYS_Random(100) >= 40) return false;
    const int numero = recebedor_da_falta_curta(sinal);
    if (numero < 0) return false;
    const uvria_Atleta_12 *atleta = uvria_tGame.jogadores[uvria_tGame.lado][numero];
    arma_botao(&cpu->botoes[UVRIA_BOTAO_PASSE_12], uvria_XMATH_InterpolateClamp((int)atleta->tempo_bola, 0x50000, 0x140000, 10, 24), 1);
    uvria_tGame.angulo_chute = rumo_da_bola(atleta->posicao);
    cpu->botoes[UVRIA_BOTAO_PASSE_12].angulo = (int16_t)uvria_tGame.angulo_chute;
    return true;
}

static int abertura(int angulo)
{
    return modulo(((angulo + 0x2000) & 0x3fff) - 0x2000);
}

/* Bate direto, num dos cantos; quem bate melhor mira mais perto da trave. */
static void falta_ao_gol(uvria_Controle_12 *cpu, const uvria_Atleta_12 *cobrador, int time)
{
    arma_botao(&cpu->botoes[UVRIA_BOTAO_CHUTE_12], uvria_XSYS_Random(10) + 17, 1);
    const int canto = uvria_XMATH_InterpolateClamp(cobrador->atributos[5], 50, 100, 0x8000, 0) + 0x1aaaa;
    const int lado = uvria_XSYS_Random(2) == 0 ? canto : -canto;
    uvria_LOG_SetPieceMarkerSetRotFromPos((uvria_TPoint){lado, uvria_G_vGoalPos[1 - uvria_tGame.lado].y});
    uvria_tGame.angulo_chute &= 0x3fff;
    const int erro = uvria_XMATH_InterpolateClamp(uvria_tGame.ia[time].precisao_falta, 0, 400, 0x222, 0);
    uvria_tGame.angulo_chute += uvria_XSYS_Random(erro) - erro / 2;
    cpu->botoes[UVRIA_BOTAO_CHUTE_12].angulo = (int16_t)uvria_tGame.angulo_chute;
}

/* O companheiro mais avançado que não está colado na lateral direita; -1 se ninguém passou do meio. */
static int companheiro_avancado(int time, int cobrador)
{
    int escolhido = -1, frente = 0;
    for (int i = 1; i < 11; ++i) {
        const uvria_Atleta_12 *atleta = uvria_tGame.jogadores[time][i];
        const int y = atleta->posicao.y * (1 - 2 * time);
        if (i == cobrador || atleta->expulso || atleta->posicao.x >= 0x94000 || y <= frente) continue;
        escolhido = i;
        frente = y;
    }
    return escolhido;
}

static void falta_ao_ataque(uvria_Controle_12 *cpu, int time)
{
    const int numero = companheiro_avancado(time, cpu->numero);
    const uvria_Atleta_12 *atleta = atleta_ou_vizinho(time, numero);
    const uvria_TPoint gol = uvria_G_vGoalPos[1 - time];
    uvria_tGame.angulo_chute = rumo_da_bola(numero < 1 ? (uvria_TPoint3D){gol.x, gol.y, 0} : atleta->posicao);
    uvria_LOG_SetPieceMarkerValidate();
    const int tempo = (int)atleta->tempo_bola;
    const bool rasteiro = atleta->tempo_bola >> 15 <= 14;
    uvria_BotaoControle_12 *botao = &cpu->botoes[rasteiro ? UVRIA_BOTAO_PASSE_12 : UVRIA_BOTAO_ALTO_12];
    arma_botao(botao, rasteiro ? uvria_XMATH_InterpolateClamp(tempo, 0x78000, 0xf0000, 15, 30) : uvria_XMATH_InterpolateClamp(tempo, 0xc8000, 0x190000, 15, 30), 30);
    botao->angulo = (int16_t)uvria_tGame.angulo_chute;
}

/* _Z20PM_FreeKickCPUAITakev @002b0114
*/
void uvria_PM_FreeKickCPUAITake(void)
{
    const int time = uvria_tGame.lado;
    uvria_Controle_12 *cpu = uvria_tGame.grupos[time].cpu;
    const bool humano_pede = uvria_CTRL_ControllersCanRequestCPUActions(time);
    if (!cpu || uvria_CPUAI_IsActive(time) != 1 || uvria_tGame.fase != 1 || uvria_tGame.tempo < (humano_pede ? 120 : 60)) return;

    const uvria_Atleta_12 *cobrador = cpu->jogador;
    const uvria_Controle_12 *pedido = humano_pede ? pedido_de_passe(time) : 0;
    if (pedido) {
        falta_no_pedido(cpu, pedido);
        return;
    }
    if (cobra_curto(cpu, 1 - 2 * time)) return;
    const uvria_TPoint gol = uvria_G_vGoalPos[1 - time];
    const int rumo = rumo_da_bola((uvria_TPoint3D){gol.x, gol.y, 0});
    if (uvria_tGame.direto && uvria_XSYS_Random(0x1000) > abertura(0x2000 - time * 0x2000 - rumo)) falta_ao_gol(cpu, cobrador, time);
    else falta_ao_ataque(cpu, time);
}
