/* IA de quem tem a bola: drible e escolha de quem recebe o passe à frente, o seguro e o alto. */
#include "uvria_Partida_12.h"
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time, int jogador);
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_Z24GU_GetNearestPlayerInRoti6TPointiiiPP7CPlayeri) extern int uvria_GU_GetNearestPlayerInRot(int time, uvria_TPoint p, int rot, int distancia, int abertura, uvria_Atleta_12 **achado, int exclui);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z42AIPLAYER_EvaluateOffensiveDribbleGoalwardsP7CPlayerP11TController) extern int uvria_AIPLAYER_EvaluateOffensiveDribbleGoalwards(uvria_Atleta_12 *j, uvria_Controle_12 *controle);
UVRIA_JOGO(_Z36CTRL_ControllersCanRequestCPUActionsi) extern bool uvria_CTRL_ControllersCanRequestCPUActions(int time);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_Controle_12 *uvria_GC_GetPlayerControllerFromPlayer(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_Trajetoria_12 *este, uvria_TPoint *ponto, int tempo);
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z17ACT_PassCheckPathP7CPlayer6TPointS1_) extern bool uvria_ACT_PassCheckPath(uvria_Atleta_12 *este, uvria_TPoint origem, uvria_TPoint destino);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_Trajetoria_12 *este, uvria_TPoint3D *saida, int tempo);
UVRIA_JOGO(_Z24ACT_KickCheckInitialPathP7CPlayer6TPointS1_) extern bool uvria_ACT_KickCheckInitialPath(uvria_Atleta_12 *j, uvria_TPoint de, uvria_TPoint para);

enum { UVRIA_ACAO_DRIBLE_AO_GOL_12 = 6, UVRIA_ACAO_DRIBLE_12 = 7, UVRIA_ACAO_SEGURA_12 = 8, UVRIA_ACAO_FOGE_12 = 16 };

static int volta(int angulo) { return ((angulo + 0x2000) & 0x3fff) - 0x2000; }
static int abertura(int angulo) { const int v = volta(angulo); return v < 0 ? -v : v; }
static int maior(int a, int b) { return a > b ? a : b; }
static int menor(int a, int b) { return a < b ? a : b; }

/* _Z33AIPLAYER_EvaluateOffensiveDribbleP7CPlayer @002ada10
 * A avaliação do drible ao gol recebe um controle que não existe aqui (a original deixa o que estiver no registrador) e não o usa.
*/
void uvria_AIPLAYER_EvaluateOffensiveDribble(uvria_Atleta_12 *este)
{
    const int time = este->time;
    uvria_GC_SelectPlayerEnsurePlayerControlled(time, este->numero);
    if (!este->posse && este->espera_giro > 0x14) return;
    if ((uvria_tGame.transicao == 6 || uvria_tGame.transicao == 0xf) && uvria_tGame.tempo < 90) return;

    int32_t *acoes = uvria_tGame.ia[time].acoes;
    acoes[UVRIA_ACAO_DRIBLE_12] = uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[time] / 1024, 0x3c0, 0x780, 0x200, 0x600);

    uvria_Atleta_12 *achado = 0;
    const int distancia = uvria_GU_GetNearestPlayerInRot(1 - este->time, (uvria_TPoint){uvria_cBall.posicao.x, uvria_cBall.posicao.y},
                                                         este->rot, 0x14000, 0x800, &achado, -1);
    acoes[UVRIA_ACAO_FOGE_12] = achado && achado->numero != 0 ? uvria_XMATH_InterpolateClamp(distancia, 0x40000, 0x10000, 0, 0x1000) : 0;
    acoes[UVRIA_ACAO_DRIBLE_AO_GOL_12] = uvria_AIPLAYER_EvaluateOffensiveDribbleGoalwards(este, 0);
    const bool tranquilo = uvria_tGame.distancia_gol[este->time] >= 0x80000 && uvria_tGame.tempo_bola_equipe[1 - este->time] >= 60;
    acoes[UVRIA_ACAO_SEGURA_12] = tranquilo ? 0x200 : 0;
    if (este->numero != 0) return;
    acoes[UVRIA_ACAO_DRIBLE_AO_GOL_12] /= 2;         /* goleiro arrisca menos */
    acoes[UVRIA_ACAO_DRIBLE_12] /= 2;
    acoes[UVRIA_ACAO_SEGURA_12] /= 2;
    acoes[UVRIA_ACAO_FOGE_12] /= 2;
}

/* ---- Pedido de passe feito por quem joga ---- */
enum { UVRIA_PEDE_PASSE_12 = 0, UVRIA_PEDE_ALTO_12 = 2 };

/* O primeiro controle do time que pede esse tipo de passe. */
static uvria_Controle_12 *controle_que_pede(int time, int tipo)
{
    const uvria_Grupo_12 *grupo = &uvria_tGame.grupos[time];
    for (int i = 0; i < grupo->total && i < 5; ++i)
        if (grupo->lista[i]->direcoes[tipo]) return grupo->lista[i];
    return 0;
}

/* Quem pediu, se ele ainda controla um atleta e mantém o pedido. */
static uvria_Atleta_12 *atleta_que_pede(int time, int tipo)
{
    if (!uvria_CTRL_ControllersCanRequestCPUActions(time)) return 0;
    const uvria_Controle_12 *controle = controle_que_pede(time, tipo);
    if (!controle) return 0;
    uvria_Atleta_12 *atleta = controle->jogador;
    const uvria_Controle_12 *dele = uvria_GC_GetPlayerControllerFromPlayer(atleta);
    return dele && dele->direcoes[tipo] ? atleta : 0;
}

/* Onde ele vai estar quando a bola chegar; a CPU já vira para lá. */
static uvria_TPoint ponto_do_pedido(uvria_Atleta_12 *este, int time, const uvria_Atleta_12 *atleta)
{
    const int tempo = uvria_XMATH_Clamp((int)(atleta->tempo_bola / 10922), 10, 60) + 10;
    const uvria_TPoint ponto = {atleta->posicao.x + atleta->velocidade.x * tempo, atleta->posicao.y + atleta->velocidade.y * tempo};
    uvria_tGame.grupos[time].cpu->rot_controle_anterior = (uint16_t)uvria_CPlayer_GetRotPoint(este, ponto);
    return ponto;
}

/* Atrás da linha de impedimento? */
static bool em_jogo(const uvria_Atleta_12 *atleta, int time)
{
    const int sinal = 1 - 2 * time;
    return atleta->posicao.y * sinal < uvria_tGame.linha[time] * sinal;
}

static bool longe_ou_livre(const uvria_Atleta_12 *atleta, int time, int i)
{
    return uvria_tGame.gol_proprio[time][i] >= 0x38400 || atleta->ajuste_disputa >= 0xa0000;
}

static int nota_sorteada(int nota) { return nota + uvria_XSYS_Random(0x200) - 0x100; }

/* _Z36AIPLAYER_OffensiveGetForwardPassInfoP7CPlayer @002aebb0
 * No fim a original limita a nota do passe seguro, e não a que acabou de calcular; fica igual.
 * Trecho morto 0x2aeec4..0x2aeec8: copiar o ponto só é pulado se ele e a cópia na pilha forem o mesmo endereço.
*/
void uvria_AIPLAYER_OffensiveGetForwardPassInfo(uvria_Atleta_12 *este)
{
    const int time = este->time, rot = este->rot, numero = este->numero;
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    uvria_GC_SelectPlayerEnsurePlayerControlled(time, numero);
    if (uvria_CTRL_ControllersCanRequestCPUActions(time)) {
        const uvria_Controle_12 *controle = controle_que_pede(time, UVRIA_PEDE_PASSE_12);
        if (controle) uvria_GC_GetPlayerControllerFromPlayer(controle->jogador);
        plano->numero_a_frente = 0;
        plano->nota_a_frente = 0;
        return;
    }
    uvria_TPoint bola, melhor = {0, 0};
    uvria_CBallProj_GetTimePos(&uvria_cBallProj, &bola, 12);
    const uvria_TPoint *gol = &uvria_G_vGoalPos[1 - time];
    const int bola_ao_gol = uvria_XMATH_Distance((const uvria_TPoint *)&uvria_cBall.posicao, gol);
    int nota = plano->espaco[numero].peso / 2, escolhido = -1;
    for (int i = 0; i < 11; ++i) {
        uvria_Atleta_12 *outro = uvria_tGame.jogadores[time][i];
        const uvria_Espaco_12 *espaco = &plano->espaco[i];
        if (!uvria_PLY_ACT_OK(outro) || !longe_ou_livre(outro, time, i)) continue;
        const int ao_gol = uvria_XMATH_Distance(&espaco->alvo, gol);
        if (i == este->numero || !em_jogo(outro, time) || outro->tempo_bola - 0x28001 > 0xd7ffe) continue;
        const int desvio = abertura(rot - uvria_XMATH_ArcTan(bola.y - espaco->alvo.y, espaco->alvo.x - bola.x));
        const int ganho = uvria_XMATH_InterpolateClamp(bola_ao_gol - ao_gol, -0xa0000, 0x28000, 0, 0x1000);
        const int nova = espaco->peso * ganho / 0x1000 * (0x3000 - maior(desvio - 0x1800, 0)) / 0x3000;
        if (nova <= nota || !uvria_ACT_PassCheckPath(este, bola, espaco->alvo)) continue;
        melhor = espaco->alvo;
        escolhido = i;
        nota = nova;
    }
    plano->numero_a_frente = (uint8_t)escolhido;
    if (escolhido == -1) {
        plano->nota_a_frente = 0;
        return;
    }
    plano->nota_a_frente = nota_sorteada(nota);
    plano->ponto_a_frente = melhor;
    plano->nota_segura = menor(plano->nota_segura, 0x1000);
}

/* _Z33AIPLAYER_OffensiveGetSafePassInfoP7CPlayer @002ae638
 * Trechos mortos 0x2aeb10..0x2aeb24 e 0x2ae9a0..0x2ae9a4: só valem se o ponto do plano e a cópia na pilha forem o mesmo endereço.
*/
void uvria_AIPLAYER_OffensiveGetSafePassInfo(uvria_Atleta_12 *este)
{
    const int time = este->time, rot = este->rot, numero = este->numero, sinal = 1 - 2 * time;
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    uvria_GC_SelectPlayerEnsurePlayerControlled(time, numero);
    const uvria_Atleta_12 *pediu = atleta_que_pede(time, UVRIA_PEDE_PASSE_12);
    if (pediu) {
        plano->numero_seguro = pediu->numero;
        plano->nota_segura = 0x2000;
        plano->ponto_seguro = ponto_do_pedido(este, time, pediu);
        return;
    }
    uvria_TPoint bola, melhor = {0, 0};
    uvria_CBallProj_GetTimePos(&uvria_cBallProj, &bola, 12);
    int nota = plano->espaco[numero].apoio / 2, escolhido = -1;
    for (int i = 0; i < 11; ++i) {
        uvria_Atleta_12 *outro = uvria_tGame.jogadores[time][i];
        const uvria_Espaco_12 *espaco = &plano->espaco[i];
        if (!uvria_PLY_ACT_OK(outro) || !longe_ou_livre(outro, time, i) || i == este->numero || !em_jogo(outro, time)) continue;
        if (outro->ajuste_disputa <= 0x9000 || outro->tempo_bola - 0x30001 > 0xcfffe) continue;
        const int desvio = maior(abertura(rot - uvria_XMATH_ArcTan(bola.y - espaco->previsao.y, espaco->previsao.x - bola.x)), 0x100);
        const int fator = desvio > 0x800 ? 0x2800 - desvio : 0x2000, valor = fator * menor(espaco->apoio, 0x1000) / 0x2000;
        const int recuo = uvria_XMATH_InterpolateClamp((espaco->previsao.y - bola.y) * sinal / 1024, -160, -800, 0x400, 0x200);
        const int nova = recuo * valor / 1024;
        if (nova <= nota || (desvio >= 0x1400 && outro->tempo_bola >> 15 > 14)) continue;
        if (!uvria_ACT_PassCheckPath(este, bola, espaco->previsao)) continue;
        melhor = espaco->previsao;
        escolhido = i;
        nota = nova;
    }
    plano->numero_seguro = (uint8_t)escolhido;
    if (escolhido == -1) {
        plano->nota_segura = 0;
        return;
    }
    plano->nota_segura = nota_sorteada(nota);
    plano->ponto_seguro = melhor;
    uvria_XMATH_Distance(&este->ponto_tomada, &uvria_G_vGoalPos[1 - time]);
    const int peso = uvria_XMATH_InterpolateClamp(0, 480, 0, 0, 0x1000);
    plano->nota_segura = menor(plano->nota_segura * peso / 0x1000, 0x1000);
}

/* O alvo da corrida vale quando ele está solto; senão, a previsão. */
static bool solto(const uvria_Espaco_12 *espaco) { return espaco->livre > 0x78000 || espaco->livre > espaco->perto; }

static bool hora_do_alto(int time, const uvria_TPoint3D *bola)
{
    return bola->z <= 0x5555 && uvria_cBall.rapidez_plana <= 0x1f4a && uvria_tGame.posse_equipe[time] >= 16
        && uvria_tGame.distancia_gol[1 - time] >= 0x90000;
}

static int modulo(int v) { return v < 0 ? -v : v; }

/* _Z28AIPLAYER_OffensiveLobGetInfoP7CPlayer @002adc30
 * O caminho do chute é conferido até o melhor ponto anterior (na primeira vez, o centro), e não até o candidato: a original é assim.
 * Trecho morto 0x2ae30c..0x2ae320: só vale se o ponto do plano e a cópia na pilha forem o mesmo endereço.
*/
void uvria_AIPLAYER_OffensiveLobGetInfo(uvria_Atleta_12 *este)
{
    const int time = este->time, rot = este->rot, numero = este->numero;
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    const uvria_Atleta_12 *pediu = atleta_que_pede(time, UVRIA_PEDE_ALTO_12);
    if (pediu && pediu->tempo_bola > 0x50000) {
        plano->numero_alto = pediu->numero;
        plano->nota_alta = 0x2000;
        plano->ponto_alto = ponto_do_pedido(este, time, pediu);
        return;
    }
    uvria_TPoint3D bola;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj, &bola, 12);
    plano->nota_alta = 0;
    plano->numero_alto = -1;
    if (!hora_do_alto(time, &bola)) return;

    const uvria_TPoint *gol = &uvria_G_vGoalPos[1 - time], *na_bola = (const uvria_TPoint *)&uvria_cBall.posicao;
    uvria_TPoint melhor = {0, 0};
    int nota = (plano->espaco[numero].apoio + plano->espaco[numero].peso) / 2 * 105 / 100, escolhido = -1;
    bool no_espaco = false;
    const int longe_do_gol = maior(uvria_XMATH_Distance(na_bola, gol) - 0x28000, 0xf0000);
    const int perto_da_bola = uvria_XMATH_InterpolateClamp(uvria_cBall.posicao.y * (1 - 2 * time) / 1024, 0, 0x4a0, 0xa0000, 0x60000);
    for (int i = 0; i < 11; ++i) {
        uvria_Atleta_12 *outro = uvria_tGame.jogadores[time][i];
        const uvria_Espaco_12 *espaco = &plano->espaco[i];
        if (!uvria_PLY_ACT_OK(outro) || uvria_tGame.gol_proprio[time][i] < 0x190000) continue;
        const int ao_gol = uvria_XMATH_Distance(&espaco->alvo, gol), a_bola = uvria_XMATH_Distance(&espaco->alvo, na_bola);
        if (i == este->numero || ao_gol >= longe_do_gol || !em_jogo(outro, time) || a_bola <= perto_da_bola || a_bola >= 0x1e0000) continue;
        const uvria_TPoint ponto = solto(espaco) ? espaco->alvo : espaco->previsao;
        const int desvio = abertura(rot - uvria_XMATH_ArcTan(bola.y - ponto.y, ponto.x - bola.x));
        const int nova = (0x2000 - maior(desvio - 0x1000, 0)) * maior(espaco->peso, espaco->apoio) / 0x2000;
        if (nova <= nota || !uvria_ACT_KickCheckInitialPath(este, (uvria_TPoint){bola.x, bola.y}, melhor)) continue;
        no_espaco = solto(espaco);
        melhor = ponto;
        escolhido = i;
        nota = nova;
    }
    if (escolhido == -1) return;
    const bool no_canto = modulo(uvria_cBall.posicao.x) > 0xb0000 && modulo(uvria_cBall.posicao.y) > 0x128000;
    plano->numero_alto = escolhido;
    plano->nota_alta = 0x100 - uvria_XSYS_Random(0x200) + nota * (no_canto ? 825 : 640) / 1024;
    plano->ponto_alto = melhor;
    plano->alto_no_espaco = no_espaco;
}
