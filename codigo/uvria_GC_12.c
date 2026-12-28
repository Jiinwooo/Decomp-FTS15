/* Controles dos jogadores: troca automática de atleta e o comando com a bola em jogo. */
#include "uvria_Partida_12.h"

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_Z21XCTRL_GetGameTouchPosi) extern uvria_TPoint uvria_XCTRL_GetGameTouchPos(int controle);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo, bool imediato, uvria_Controle_12 *controle, int numero);
UVRIA_JOGO(_ZN7CPlayer10GetTrueRotEv) extern uint16_t uvria_CPlayer_GetTrueRot(uvria_Atleta_12 *este);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_Trajetoria_12 *este, uvria_TPoint3D *saida, int tempo);
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(_Z17ACT_PassShortInitiP11TControllerP7CPlayer8TPoint3DS3_) extern int uvria_ACT_PassShortInit(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *j, uvria_TPoint3D origem, uvria_TPoint3D futuro);
UVRIA_JOGO(_Z19GC_LobControlActioniP11TControllerP7CPlayer8TPoint3DS3_) extern int uvria_GC_LobControlAction(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *este, uvria_TPoint3D origem, uvria_TPoint3D futuro);
UVRIA_JOGO(_Z20GC_KickControlActioniP11TControllerP7CPlayer8TPoint3DS3_) extern int uvria_GC_KickControlAction(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *este, uvria_TPoint3D origem, uvria_TPoint3D futuro);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_Atleta_12 *jogador);
UVRIA_JOGO(_Z34ACT_PressureConservativeTackleInitiP11TControllerP7CPlayerS2_) extern int uvria_ACT_PressureConservativeTackleInit(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *j, uvria_Atleta_12 *outro);
UVRIA_JOGO(_Z19ACT_SlideTackleInitiP11TControllerP7CPlayerS2_) extern int uvria_ACT_SlideTackleInit(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *j, uvria_Atleta_12 *adversario);
UVRIA_JOGO(_ZN14CPlayerManager14IsPlayerActionEi) extern bool uvria_CPlayerManager_IsPlayerAction(int tempo);
UVRIA_JOGO(_Z14GC_DeekControlP11TControlleriP7CPlayer) extern void uvria_GC_DeekControl(uvria_Controle_12 *controle, int a, uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_Atleta_12 *j, int ritmo);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_Controle_12 *controle, bool total);
UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool troca, uvria_Controle_12 *controle);
UVRIA_JOGO(_ZN7CPlayer11ClearActionEv) extern void uvria_CPlayer_ClearAction(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_Atleta_12 *j, int rot, bool direto);
UVRIA_JOGO(_Z29GC_SelectPlayerUserSelectionsP11TController) extern void uvria_GC_SelectPlayerUserSelections(uvria_Controle_12 *c);
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_EstadoAnim_12 *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Anim_12 *uvria_CPlayer_GetAnimData(uvria_Atleta_12 *j);
UVRIA_JOGO(_Z18GC_MovementOffBalliP11TControllerP7CPlayer) extern void uvria_GC_MovementOffBall(int time, uvria_Controle_12 *controle, uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer12SetStateLocoEv) extern void uvria_CPlayer_SetStateLoco(uvria_Atleta_12 *este);
UVRIA_JOGO(_Z19GC_DribblingControlP11TControlleriP7CPlayerS2_) extern void uvria_GC_DribblingControl(uvria_Controle_12 *controle, int time, uvria_Atleta_12 *este, uvria_Atleta_12 *rival);
UVRIA_JOGO(_Z25GC_PenaltyControlPlatformv) extern void uvria_GC_PenaltyControlPlatform(void);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time, int jogador);
UVRIA_JOGO(_Z26GU_FindBestInterceptPlayeriiib) extern int uvria_GU_FindBestInterceptPlayer(int time, int atual, int pula, bool considerar);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z20PM_OpenPlayCPUAIPlayi) extern void uvria_PM_OpenPlayCPUAIPlay(int t);
UVRIA_JOGO(_Z24GC_CheckExclusiveControlP11TControlleri) extern void uvria_GC_CheckExclusiveControl(uvria_Controle_12 *c, int i);

enum { UVRIA_JOGO_ABERTO_12 = 1, UVRIA_FALTA_12 = 3, UVRIA_ORIGEM_IA_12 = 4, UVRIA_SEM_CORTE_12 = 0x140 };

static int uvria_absoluto(int v)
{
    return v < 0 ? -v : v;
}

/* A alavanca está solta? O campo tem 32 bits, mas só os 16 de baixo valem. */
static bool uvria_eixo_solto(const uvria_Controle_12 *c)
{
    return (int16_t)c->eixo == -1;
}

/* _Z21GC_ControlsRotateTeami @002bdb90 : guarda: lista vazia não faz nada (a original escreve o ponteiro por cima do total)
*/
void uvria_GC_ControlsRotateTeam(int time)
{
    uvria_Grupo_12 *grupo = &uvria_tGame.grupos[time];
    uvria_Controle_12 *primeiro = grupo->lista[0];
    if (grupo->total == 0) return;
    for (int i = 0; i < grupo->total - 1; i++) grupo->lista[i] = grupo->lista[i + 1];
    grupo->lista[grupo->total - 1] = primeiro;
}

/* Quantos quadros a mais custa virar para o ponto onde o atleta toma a bola, contra o rumo da alavanca. */
static int uvria_desvio_do_rumo(uvria_Atleta_12 *j, int eixo)
{
    int longe = (int)j->tempo_bola, giro;
    if (eixo == -1) return 0;
    giro = uvria_absoluto(((0x2000 - eixo + uvria_CPlayer_GetRotPoint(j, j->ponto_tomada)) & 0x3fff) - 0x2000);
    if (longe > 0x28000) longe = 0x28000;
    return giro * longe / 0x28000;
}

/* A troca automática pode acontecer agora? Com a bola, em ação ou logo depois de outra troca, não. */
static bool uvria_troca_liberada(const uvria_Controle_12 *c, bool toque)
{
    const uvria_Atleta_12 *j = c->jogador;
    if (uvria_tGame.selecao || uvria_tGame.disputa || !c->opcoes[1] || j->posse) return false;
    if (j->acao.bloqueada && j->acao.tipo != 0x10) return false;
    if (uvria_tGame.reinicio[c->lado].ativo) return false;
    if (uvria_tGame.modo == UVRIA_JOGO_ABERTO_12) {
        if (uvria_tGame.tempo >= 0x2e && (uint32_t)uvria_tGame.quadro - c->quadro_troca < 0x2d) return false;
        if (uvria_tGame.tempo >= 0x79 && (uint32_t)uvria_tGame.quadro - c->quadro_toque < 0x78) return false;
    }
    if (uvria_tGame.idade < 5) return false;
    return toque || c->opcoes[0] != 1 || c->espera_troca == 0;
}

/* Quem não pode ser escolhido: expulsos, os de outros controles, o excluído do lance e o goleiro longe do gol. */
static void uvria_marca_indisponiveis(const uvria_Controle_12 *c, bool outro, uint8_t *fora)
{
    int lado = c->lado;
    const uvria_Grupo_12 *grupo = &uvria_tGame.grupos[lado];
    for (int k = 0; k < 11; k++) fora[k] = uvria_tGame.jogadores[lado][k]->expulso;
    for (int i = 0; i < grupo->total; i++)
        if (grupo->lista[i] != c && grupo->lista[i]->numero != -1) fora[grupo->lista[i]->numero] = 1;
    if (uvria_tGame.excluido && uvria_tGame.excluido_lado == lado) fora[uvria_tGame.excluido_numero] = 1;
    if (uvria_absoluto(uvria_tGame.goleiros[lado]->posicao.y) > 0x128000) fora[0] = 1;
    if (outro && c->numero >= 0) fora[c->numero] = 1;
}

/* O atleta mais perto do dedo. */
static int uvria_perto_do_toque(const uvria_Controle_12 *c, uint8_t *fora)
{
    uvria_TPoint dedo = uvria_XCTRL_GetGameTouchPos(c->origem);
    int melhor = -1, menor = INT32_MAX;
    if (c->numero > 0) fora[c->numero] = 0;
    for (int k = 0; k < 11; k++)
        if (!fora[k]) {
            const uvria_Atleta_12 *j = uvria_tGame.jogadores[c->lado][k];
            int dx = (dedo.x * 256 - j->posicao.x) / 1024, dy = (dedo.y * 256 - j->posicao.y) / 1024;
            if (dx * dx + dy * dy < menor) { menor = dx * dx + dy * dy; melhor = k; }
        }
    return melhor;
}

/* Quem corta a bola primeiro, contando o giro. O atleta atual leva uma folga, para não trocar à toa. */
static int uvria_primeiro_a_cortar(const uvria_Controle_12 *c, bool mantem, const uint8_t *fora)
{
    int melhor = -1, menor = INT32_MAX, eixo = c->origem != UVRIA_ORIGEM_IA_12 ? (int16_t)c->eixo : -1;
    if (mantem && c->jogador->espera_giro < UVRIA_SEM_CORTE_12) {
        int desvio = uvria_desvio_do_rumo(c->jogador, eixo), quando = c->jogador->espera_giro;
        bool assistida = c->opcoes[1] == 1;
        int folga = quando - (assistida ? 0x5a : 0x3c), parte = quando / (assistida ? 4 : 2), teto = quando - (assistida ? 0x28 : 0x14);
        menor = parte > folga ? parte : folga;
        if (menor > teto) menor = teto;
        menor += desvio * (assistida ? 30 : 90) / 8192;
        melhor = c->numero;
    }
    for (int k = 0; k < 11; k++)
        if (!fora[k]) {
            uvria_Atleta_12 *j = uvria_tGame.jogadores[c->lado][k];
            int desvio = uvria_desvio_do_rumo(j, eixo), quando = j->espera_giro + desvio * 90 / 8192;
            if (j->espera_giro < UVRIA_SEM_CORTE_12 && quando < menor) { menor = quando; melhor = k; }
        }
    return melhor;
}

static int uvria_mais_perto_da_bola(int lado, const uint8_t *fora)
{
    int melhor = -1, menor = INT32_MAX;
    for (int k = 0; k < 11; k++) {
        int longe = (int)uvria_tGame.jogadores[lado][k]->tempo_bola;
        if (!fora[k] && longe < menor) { menor = longe; melhor = k; }
    }
    return melhor;
}

/* _Z19GC_AutoSelectPlayerP11TControllerbbb @0029a8b8 : guarda: controle sem atleta (-1) não escreve fora da lista de indisponíveis
*/
void uvria_GC_AutoSelectPlayer(uvria_Controle_12 *c, bool forca, bool outro, bool toque)
{
    uint8_t fora[11];
    int melhor;
    bool vazio = c->jogador == NULL;
    if (toque && ((uint32_t)uvria_tGame.quadro - c->quadro_troca < 0xf || (uint32_t)uvria_tGame.quadro - c->quadro_toque < 0xf)) return;
    if (!vazio && !forca && !uvria_troca_liberada(c, toque)) return;
    uvria_marca_indisponiveis(c, outro, fora);
    if (uvria_tGame.modo != UVRIA_JOGO_ABERTO_12) melhor = uvria_mais_perto_da_bola(c->lado, fora);
    else if (toque && c->opcoes[0] == 1) melhor = uvria_perto_do_toque(c, fora);
    else melhor = uvria_primeiro_a_cortar(c, !vazio && !forca && !outro, fora);
    if (melhor == -1 || melhor == c->numero) {
        if (c->numero == -1) uvria_GC_SelectPlayerControlSetToPlayer(4, true, c, 0);
        return;
    }
    uvria_GC_SelectPlayerControlSetToPlayer(4, vazio, c, melhor);
    if (toque) c->quadro_toque = (uint32_t)uvria_tGame.quadro;
    else c->quadro_troca = (uint32_t)uvria_tGame.quadro;
}


enum { UVRIA_ANIM_TRAVA_RUMO_12 = 2, UVRIA_ANIM_SEM_DRIBLE_12 = 4 };

/* O atleta ainda está virado para onde vai? Diferença de menos de 45 graus. */
static bool uvria_quase_no_rumo(uvria_Atleta_12 *j)
{
    int giro = ((uvria_CPlayer_GetTrueRot(j) + 0x2000 - j->rot) & 0x3fff) - 0x2000;
    return uvria_absoluto(giro) < 0x800;
}

/* Já pode passar ou chutar? Livre, ou num estado que aceita emendar a ação. */
static bool uvria_pode_emendar(uvria_Atleta_12 *j)
{
    if (uvria_PLY_ACT_OK(j) || j->estado == 2) return true;
    if (j->estado == 6) return j->queda == 0 || j->queda == 2 || uvria_quase_no_rumo(j);
    return (j->estado == 5 || j->estado == 1) && uvria_quase_no_rumo(j);
}

/* Passe, lançamento e chute, nessa ordem: 0 se nenhum foi pedido, 2 se o lance já começou. */
static int uvria_passe_ou_chute(int lado, uvria_Controle_12 *c, uvria_Atleta_12 *j, const uvria_Controle_12 *antes, const uvria_Acao_12 *acao_antes)
{
    uvria_TPoint3D bola, vel;
    int fez;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj, &bola, 0xc);
    vel = uvria_cBallProj.amostras[(uvria_cBallProj.primeiro + 0xc) % 320].velocidade;
    fez = uvria_ACT_PassShortInit(lado, c, j, bola, vel);
    if (fez != 0) return fez;
    fez = uvria_GC_LobControlAction(lado, c, j, bola, vel);
    if (fez != 0) return fez;
    fez = uvria_GC_KickControlAction(lado, c, j, bola, vel);
    if (fez != 0 && fez != 2) {
        *c = *antes;
        j->acao = *acao_antes;
    }
    return fez;
}

/* Trata os pedidos com a bola. Devolve se o controle ainda deve mover o atleta. */
static bool uvria_acoes_com_a_bola(int lado, uvria_Controle_12 *c, uvria_Atleta_12 *j, uvria_Atleta_12 *rival, const uvria_Controle_12 *antes, const uvria_Acao_12 *acao_antes)
{
    const uvria_Reinicio_12 *reinicio = &uvria_tGame.reinicio[lado];
    if (uvria_PLY_RUN_OK(j) && !j->posse && uvria_tGame.modo != UVRIA_FALTA_12) {
        if (uvria_ACT_PressureConservativeTackleInit(lado, c, j, rival)) return false;
        if (uvria_ACT_SlideTackleInit(lado, c, j, rival)) return false;
    }
    if (uvria_CPlayerManager_IsPlayerAction(4)) return true;
    if (uvria_pode_emendar(j)) {
        if (j->espera_giro < 0x1e || (reinicio->tempo >= 1 && reinicio->ativo && j->dist_bola < 0x4000)) {
            int fez = uvria_passe_ou_chute(lado, c, j, antes, acao_antes);
            if (fez != 0) return fez != 2;
        }
        if (c->acao) uvria_GC_DeekControl(c, lado, j);
    }
    if ((int8_t)c->fixo >= 0) c->movimento = 1;
    return true;
}

/* A ação em andamento prende o atleta? Só os tipos da máscara deixam seguir. */
static bool uvria_preso_na_acao(const uvria_Atleta_12 *j, uint32_t livres)
{
    if ((int8_t)j->acao.bloqueada < 1) return false;
    return (uint32_t)j->acao.tipo > 0xf || !(livres >> j->acao.tipo & 1);
}

/* Sem a alavanca e longe da bola, o atleta vai sozinho ao ponto onde ela chega. Devolve se foi. */
static bool uvria_vai_sozinho(uvria_Controle_12 *c, uvria_Atleta_12 *j)
{
    uvria_TPoint3D ponto;
    if (c->movimento || j->tempo_bola <= 0x78000 || uvria_tGame.tipo_toque == 0xb) return false;
    ponto = uvria_cBallProj.amostras[(uvria_cBallProj.primeiro + j->espera_giro) % 320].posicao;
    j->ponto_tomada.x = ponto.x;
    j->ponto_tomada.y = ponto.y;
    j->dist_tomada = ponto.z;
    uvria_CPlayer_SetMoveDest_ponto(j, j->ponto_tomada);
    uvria_CPlayer_SetUrgency(j, 0x800);
    return true;
}

static void uvria_conta_posse(int lado)
{
    if (uvria_tGame.posse_equipe[lado] != 0) uvria_tGame.posse_equipe[lado]++;
}

/* O goleiro da IA largado longe da bola volta à seleção automática. */
static bool uvria_solta_goleiro(int lado, const uvria_Controle_12 *c, const uvria_Atleta_12 *j)
{
    if (c->numero != 0 || c->origem != UVRIA_ORIGEM_IA_12 || j->dist_bola <= 0x6400 || uvria_tGame.selecao) return false;
    return uvria_tGame.reinicio[lado].numero != 0 || !uvria_tGame.reinicio[lado].ativo;
}

static void uvria_ajusta_urgencia(const uvria_Controle_12 *c, uvria_Atleta_12 *j)
{
    if (j->posse) {
        if (c->contato) uvria_CPlayer_SetUrgency(j, 0x1000);
    } else if (c->movimento) uvria_CPlayer_SetUrgency(j, uvria_eixo_solto(c) ? 0 : c->contato ? 0x1000 : 0x800);
}

/* Caído, levantando ou comemorando: o controle zera. Devolve se o atleta está assim. */
static bool uvria_fora_de_acao(uvria_Controle_12 *c, uvria_Atleta_12 *j)
{
    if ((uint32_t)j->estado > 0xb || !(0xe80u >> j->estado & 1)) return false;
    uvria_GC_ControllerZero(c, false);
    if (j->estado == 0xb && j->queda == 0xa) {
        if ((int8_t)c->fixo < 0) uvria_GC_SelectPlayerReSelect(false, c);
        else j->espera = j->espera > 0xf ? 0xf : j->espera;
    }
    return true;
}

/* Um controle, um quadro. */
static void uvria_processa_controle(int lado, uvria_Controle_12 *c, uvria_Atleta_12 *rival)
{
    uvria_Atleta_12 *j = c->jogador;
    uvria_Controle_12 antes = *c;
    uvria_Acao_12 acao_antes = j->acao;
    const uvria_Anim_12 *anim;
    int marcas;
    if (j->expulso) {
        uvria_CPlayer_ClearAction(j);
        uvria_CPlayer_SetRot(j, uvria_eixo_solto(c) ? j->rot : (int16_t)c->eixo, false);
        uvria_GC_SelectPlayerReSelect(false, c);
        return;
    }
    if (uvria_solta_goleiro(lado, c, j)) {
        uvria_GC_SelectPlayerReSelect(false, c);
        return;
    }
    uvria_ajusta_urgencia(c, j);
    if (uvria_tGame.fase == 2) return;
    uvria_GC_SelectPlayerUserSelections(c);
    uvria_tGame.grupos[lado].sem_ataque = c->sem_ataque >= 0xf && uvria_tGame.distancia_gol[lado] < 0x140000;
    if (uvria_tGame.grupos[lado].sem_ataque) uvria_GC_ControllerZero(c, false);
    if (uvria_fora_de_acao(c, j)) return;
    if (uvria_preso_na_acao(j, 0x9081)) {
        uvria_conta_posse(lado);
        return;
    }
    marcas = uvria_CAnimManager_StateInfoGet(j->estado)->marcas;
    anim = uvria_CPlayer_GetAnimData(j);
    if (marcas & UVRIA_ANIM_TRAVA_RUMO_12) uvria_CPlayer_SetRot(j, j->rot, false);
    else {
        if (!uvria_acoes_com_a_bola(lado, c, j, rival, &antes, &acao_antes)) return;
        if (uvria_tGame.reinicio[lado].ativo && c->numero == uvria_tGame.reinicio[lado].numero) return;
        if (uvria_preso_na_acao(j, 0x9001) || uvria_vai_sozinho(c, j)) return;
        uvria_GC_MovementOffBall(lado, c, j);
        if (c->origem != UVRIA_ORIGEM_IA_12) c->movimento = 1;
        else if (!c->movimento) return;
    }
    uvria_conta_posse(lado);
    if (marcas & UVRIA_ANIM_SEM_DRIBLE_12) return;
    if (!uvria_PLY_ACT_OK(j) && j->estado != 2 && j->estado != 5) return;
    if (j->posse && j->estado == 4 && anim->rot_corrida != 0) uvria_CPlayer_SetStateLoco(j);
    uvria_GC_DribblingControl(c, lado, j, rival);
}

/* _Z18GC_OpenPlayControlv @002d66ec : guarda: controle sem atleta (-1) deixa o rival nulo, em vez de ler antes do elenco
*/
void uvria_GC_OpenPlayControl(void)
{
    int lado;
    if (uvria_tGame.selecao) {
        uvria_GC_PenaltyControlPlatform();
        if (uvria_tGame.disputa || uvria_tGame.modo != UVRIA_JOGO_ABERTO_12) return;
    }
    if (uvria_tGame.evento == 0)
        for (int t = 0; t < 2; t++)
            if (t == 0 || uvria_CMatchSetup_ms_tInfo.modo != 7)
                uvria_GC_SelectPlayerEnsurePlayerControlled(t, uvria_GU_FindBestInterceptPlayer(t, uvria_tGame.grupos[t].lista[0]->numero, -1, false));
    lado = uvria_XSYS_Random(2);
    for (int volta = 0; volta < 2; volta++) {
        uvria_Controle_12 *outro = uvria_tGame.grupos[lado].lista[0];
        const uvria_Atleta_12 *pressao;
        int rival = lado;
        lado = 1 - lado;
        uvria_PM_OpenPlayCPUAIPlay(lado);
        pressao = uvria_tGame.pressao[lado];
        if (!pressao->posse && pressao->tempo_bola > 0x8000 && pressao->estado != 0x14) uvria_tGame.posse_equipe[lado] = 0;
        outro->jogador = outro->numero >= 0 ? uvria_tGame.jogadores[rival][outro->numero] : NULL;
        uvria_tGame.grupos[lado].desconhecido_3 = 0;
        for (int i = 0; i < uvria_tGame.grupos[lado].total; i++) {
            uvria_Controle_12 *c = uvria_tGame.grupos[lado].lista[i];
            uvria_GC_CheckExclusiveControl(c, i);
            uvria_processa_controle(lado, c, outro->jogador);
        }
    }
}
