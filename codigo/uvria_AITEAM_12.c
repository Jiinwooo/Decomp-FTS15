/* Tática da IA: zonas da formação, áreas a evitar, bola parada e marcação. */
#include "uvria_Partida_12.h"

typedef struct { int32_t indice, valor; } uvria_Classificado_12;     /* Um atleta e o número pelo qual a lista é ordenada. */

UVRIA_JOGO(_Z29AITEAM_SetPieceKickOffProcessii) extern void uvria_AITEAM_SetPieceKickOffProcess(int time, int posse);
UVRIA_JOGO(_Z28AITEAM_SetPieceCornerProcessii) extern void uvria_AITEAM_SetPieceCornerProcess(int time, int posse);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_Classificado_12 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_Classificado_12 *, const uvria_Classificado_12 *));
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(_Z24AITEAM_FormationAvoidAddi6TPointi) extern void uvria_AITEAM_FormationAvoidAdd(int time, uvria_TPoint ponto, int raio);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p, int tamanho);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem, int rot, int distancia);
UVRIA_JOGO(_ZN7CPlayer18NewPlayerStateDataEiiii) extern void uvria_CPlayer_NewPlayerStateData(uvria_Atleta_12 *este, int estado, int tipo, int fase, int mascara);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_Atleta_12 *j, int estado, int rot, int c);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_Atleta_12 *j, uvria_TPoint3D p);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_Atleta_12 *j, int rot, bool direto);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int de, int ate, int minimo, int maximo);
UVRIA_JOGO(_Z22AITEAM_PlayerIsForwardii) extern bool uvria_AITEAM_PlayerIsForward(int lado, int numero);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time, int numero);
UVRIA_JOGO(_Z23AITEAM_PlayerIsDefenderii) extern bool uvria_AITEAM_PlayerIsDefender(int lado, int numero);

enum { UVRIA_EM_CAMPO_12 = 11, UVRIA_SEM_DONO_12 = 0xff, UVRIA_ZONA_FIXA_12 = 4, UVRIA_ZONA_MARCANDO_12 = 2, UVRIA_EVITAR_MAX_12 = 10, UVRIA_MARCACOES_12 = 10 };

void uvria_AITEAM_SetPieceFreeKickProcess(int time, int posse);
void uvria_AITEAM_FormationZoneAdd(int time, uvria_TPoint ponto, int estado, int espera, int prioridade, int jogador);

static int uvria_quadrado_em_passos(uvria_TPoint a, uvria_TPoint b)
{
    const int dx = (a.x - b.x) / 1024, dy = (a.y - b.y) / 1024;
    return dx * dx + dy * dy;
}

static int uvria_distancia_curta(uvria_TPoint a, uvria_TPoint b)
{
    const int dx = (a.x - b.x) / 256, dy = (a.y - b.y) / 256;
    return (int)__builtin_sqrt((float)(dx * dx + dy * dy));
}

static uvria_TPoint uvria_chao(uvria_TPoint3D p)
{
    return (uvria_TPoint){p.x, p.y};
}

static uvria_TPoint uvria_menos(uvria_TPoint a, uvria_TPoint b)
{
    return (uvria_TPoint){a.x - b.x, a.y - b.y};
}

static uvria_TPoint uvria_mais(uvria_TPoint a, uvria_TPoint b)
{
    return (uvria_TPoint){a.x + b.x, a.y + b.y};
}

/* _Z23AITEAM_SetPiecesProcessii @002aa7dc
 * Encaminha a formação de bola parada: falta, lateral, saída, escanteio e tiro de meta.
*/
void uvria_AITEAM_SetPiecesProcess(int time, int posse)
{
    const int sentido = 1 - 2 * time;
    switch (uvria_tGame.modo) {
    case 4:
        uvria_AITEAM_SetPieceFreeKickProcess(time, posse);
        break;
    case 5: {
        uvria_AITEAM_FormationAvoidAdd(time, uvria_chao(uvria_cBall.posicao), 0x58000);
        const bool nosso = uvria_tGame.lado == time;
        const uvria_TPoint apoio = {nosso ? -0x40000 : 0x40000, sentido * (nosso ? 0x124000 : -0x124000)};
        uvria_AITEAM_FormationZoneAdd(time, apoio, UVRIA_ZONA_FIXA_12, 60, 120, -1);
        break;
    }
    case 6: case 15:
        uvria_AITEAM_SetPieceKickOffProcess(time, posse);
        break;
    case 7:
        uvria_AITEAM_SetPieceCornerProcess(time, posse);
        break;
    case 8:
        uvria_AITEAM_FormationAvoidAdd(time, uvria_tGame.bola_parada, uvria_tGame.lado == time ? 0x28000 : 0x50000);
        break;
    default:
        break;
    }
}

/* _Z28AITEAM_FormationProcessAvoidii @002a5784 : guarda: com as dez áreas ocupadas a original grava a décima primeira por cima do contador; aqui ela é ignorada.
 * Empurra para fora as zonas que caíram dentro de uma área a evitar. Quando o controlado tem a bola, a volta do foco também é evitada.
*/
void uvria_AITEAM_FormationProcessAvoid(int time, int posse)
{
    (void)posse;
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    if (uvria_tGame.modo == 1 && uvria_tGame.grupos[time].lista[0]->jogador->posse && plano->total_evitar < UVRIA_EVITAR_MAX_12)
        plano->evitar[plano->total_evitar++] = (uvria_Obstaculo_12){plano->foco, 0x18000, 0x2400};
    for (int e = 0; e < plano->total_evitar; e++) {
        const uvria_Obstaculo_12 *area = &plano->evitar[e];
        for (int z = 0; z < plano->total_zonas; z++) {
            uvria_Zona_12 *zona = &plano->zonas[z];
            if (zona->estado == UVRIA_ZONA_FIXA_12 || uvria_XMATH_DistanceSq(&zona->p, &area->p) >= area->quadrado)
                continue;
            uvria_TPoint saida = uvria_menos(zona->p, area->p);
            if (!saida.x && !saida.y)
                saida = uvria_menos(uvria_G_vGoalPos[time], area->p);
            uvria_XMATH_Normalize(&saida, area->raio + 0x4000);
            zona->p = uvria_mais(area->p, saida);
        }
    }
}

/* Nas cobranças, quem está na zona fixa só troca de lugar por outra zona fixa. */
static bool uvria_bola_parada_agora(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == 12)
        return true;
    return uvria_tGame.fase >= 1 && (uvria_tGame.modo == 1 || uvria_tGame.modo == 4 || uvria_tGame.modo == 7);
}

/* _Z24AITEAM_FormationFinalizei @002a5b18
 * Passa a cada atleta de linha ativo a zona que lhe coube, dentro do campo, e a distância até ela.
 * O trecho morto trata a zona e o atleta como o mesmo pedaço de memória.
*/
void uvria_AITEAM_FormationFinalize(int time)
{
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    uvria_tGame.jogadores[time][0]->ativo_ia = 0;
    const bool parada = uvria_bola_parada_agora();
    for (int i = 1; i < UVRIA_EM_CAMPO_12; i++) {
        if (!plano->ativos[i])
            continue;
        uvria_Atleta_12 *j = uvria_tGame.jogadores[time][i];
        uvria_Zona_12 *zona = &plano->zonas[plano->zona_de_jogador[i]];
        if (!parada || j->estado_ia != UVRIA_ZONA_FIXA_12 || zona->estado == UVRIA_ZONA_FIXA_12) {
            j->pos_formacao = zona->p;
            j->estado_ia = zona->estado;
            j->espera_ia = zona->espera;
            j->pos_formacao.x = uvria_XMATH_Clamp(j->pos_formacao.x, -0x120000, 0x120000);
            j->pos_formacao.y = uvria_XMATH_Clamp(j->pos_formacao.y, -0x1b4000, 0x1b4000);
        }
        j->situacao = zona;
        j->dist_formacao = uvria_distancia_curta(j->pos_formacao, uvria_chao(j->posicao)) * 256;
        j->ativo_ia = (uint8_t)zona->ativo;
    }
}

typedef struct { int zona, distancia; } uvria_Candidata_12;

/* Zona de quem está mais perto do ponto, entre as menos importantes que o pedido. */
static uvria_Candidata_12 uvria_zona_do_mais_perto(int time, uvria_TPoint ponto, int prioridade)
{
    const uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    uvria_Candidata_12 melhor = {-1, INT32_MAX};
    for (int i = 1; i < UVRIA_EM_CAMPO_12; i++) {
        const int zona = plano->zona_de_jogador[i];
        if (!plano->ativos[i] || plano->zonas[zona].prioridade >= prioridade)
            continue;
        const int distancia = uvria_quadrado_em_passos(ponto, uvria_chao(uvria_tGame.jogadores[time][i]->posicao));
        if (distancia < melhor.distancia)
            melhor = (uvria_Candidata_12){zona, distancia};
    }
    return melhor;
}

static uvria_Candidata_12 uvria_zona_mais_perto(int time, uvria_TPoint ponto, int prioridade)
{
    const uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    uvria_Candidata_12 melhor = {-1, INT32_MAX};
    for (int z = 1; z < plano->total_zonas; z++) {
        if (plano->zonas[z].prioridade >= prioridade)
            continue;
        const int distancia = uvria_XMATH_DistanceSq(&plano->zonas[z].p, &ponto);
        if (distancia < melhor.distancia)
            melhor = (uvria_Candidata_12){z, distancia};
    }
    return melhor;
}

/* Escolhe a zona que vai receber o pedido, ou -1 quando nenhuma serve. */
static int uvria_zona_para_o_pedido(int time, uvria_TPoint ponto, int prioridade, int jogador)
{
    const uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    if (jogador != -1) {
        const int zona = plano->zona_de_jogador[jogador];
        if (zona < 0)
            return -1;
        return plano->zonas[zona].dono == UVRIA_SEM_DONO_12 || plano->zonas[zona].prioridade <= prioridade ? zona : -1;
    }
    const uvria_Candidata_12 melhor = uvria_tGame.manual ? uvria_zona_do_mais_perto(time, ponto, prioridade) : uvria_zona_mais_perto(time, ponto, prioridade);
    return melhor.distancia >= 0xe1000 && uvria_tGame.manual ? -1 : melhor.zona;
}

/* _Z23AITEAM_FormationZoneAddi6TPointiiii @002a5f6c : guarda: um atleta sem zona (-1) faz a original ler antes da lista de zonas; aqui o pedido é ignorado.
 * Coloca um pedido na zona do atleta ou na mais próxima; o que estava lá, se tinha importância, procura outro lugar.
*/
void uvria_AITEAM_FormationZoneAdd(int time, uvria_TPoint ponto, int estado, int espera, int prioridade, int jogador)
{
    const int indice = uvria_zona_para_o_pedido(time, ponto, prioridade, jogador);
    if (indice < 0)
        return;
    uvria_Zona_12 *zona = &uvria_tGame.ia[time].zonas[indice];
    const uvria_Zona_12 antes = *zona;
    zona->prioridade = prioridade;
    zona->estado = estado;
    zona->espera = espera;
    zona->p = ponto;
    zona->dono = (uint8_t)jogador;
    if (antes.estado && antes.prioridade >= 1 && antes.dono == UVRIA_SEM_DONO_12)
        uvria_AITEAM_FormationZoneAdd(time, antes.p, antes.estado, antes.espera, antes.prioridade, -1);
}

/* O quanto cada atleta passou do limite de distância da própria zona. */
static void uvria_mede_folgas(int time, int folga[UVRIA_EM_CAMPO_12], uvria_TPoint nova[UVRIA_EM_CAMPO_12])
{
    const uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    for (int z = 1; z < plano->total_zonas; z++) {
        const int i = plano->jogador_de_zona[z];
        folga[i] = 0;
        const int quadrado = plano->ativos[i] ? uvria_quadrado_em_passos(plano->zonas[z].p, uvria_chao(uvria_tGame.jogadores[time][i]->posicao)) : 0;
        if (quadrado > 0x10000) {
            const int passou = (int)__builtin_sqrt((float)quadrado) * 1024 - 0x40000;
            folga[i] = passou < 0x50000 ? passou : 0x50000;
        }
        nova[z] = plano->zonas[z].p;
    }
}

/* Puxa as outras zonas para perto da que está com o atleta longe. */
static void uvria_fecha_em_volta(const uvria_Plano_12 *plano, int longe, int folga, uvria_TPoint nova[UVRIA_EM_CAMPO_12])
{
    const uvria_Zona_12 *centro = &plano->zonas[longe];
    for (int z = 1; z < plano->total_zonas; z++) {
        if (z == longe)
            continue;
        const uvria_Zona_12 *zona = &plano->zonas[z];
        const int distancia = uvria_XMATH_Distance(&centro->p, &zona->p);
        if (distancia < 0x400 || distancia > 0xa0000)
            continue;
        int puxada = folga * 320 / (distancia / 1024);
        if (puxada > distancia / 2)
            puxada = distancia / 2;
        const int escala = (puxada > 0x40000 ? 0x40000 : puxada) * 1024 / distancia;
        nova[z].x += (centro->p.x - zona->p.x) * escala / 1024;
        nova[z].y += (centro->p.y - zona->p.y) * escala / 1024;
        uvria_XMATH_Distance(&nova[z], &zona->p);
    }
}

/* _Z26AITEAM_FormationProcessOOPii @002a46c8
 * Quando alguém está fora de posição, o resto da formação fecha o buraco, sem andar mais que um limite.
*/
void uvria_AITEAM_FormationProcessOOP(int time, int posse)
{
    (void)posse;
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    int folga[UVRIA_EM_CAMPO_12];
    uvria_TPoint nova[UVRIA_EM_CAMPO_12];
    if (!uvria_tGame.manual)
        return;
    uvria_mede_folgas(time, folga, nova);
    for (int z = 1; z < plano->total_zonas; z++)
        if (folga[plano->jogador_de_zona[z]])
            uvria_fecha_em_volta(plano, z, folga[plano->jogador_de_zona[z]], nova);
    for (int z = 1; z < plano->total_zonas; z++) {
        uvria_Zona_12 *zona = &plano->zonas[z];
        const int andou = uvria_XMATH_Distance(&zona->p, &nova[z]);
        if (andou > 0x40000) {
            const int escala = 0x10000000 / andou;
            nova[z].x = zona->p.x + (nova[z].x - zona->p.x) * escala / 1024;
            nova[z].y = zona->p.y + (nova[z].y - zona->p.y) * escala / 1024;
        }
        zona->p = nova[z];
    }
}

/* Uma linha da formação: defesa, meio ou ataque. */
typedef struct { int inicio, total, profundidade, base, tipo; uvria_TPoint largura; } uvria_Linha_12;
typedef struct { int jogador, vaga; } uvria_Escalacao_12;

/* Espalha a linha pela largura e escala nela os próximos atletas ativos. */
static bool uvria_monta_linha(int time, uvria_Linha_12 linha, uvria_Escalacao_12 *e)
{
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    const int abertura = linha.largura.y - linha.largura.x, divisor = linha.total - 1 > 1 ? linha.total - 1 : 1;
    for (int i = linha.inicio; i < linha.inicio + linha.total && i < UVRIA_EM_CAMPO_12; i++) {
        uvria_Zona_12 *zona = &plano->zonas[i];
        const int k = i - linha.inicio, fora = 2 * k + 1 - linha.total;
        zona->p.x = linha.largura.x - k * (abertura < 0 ? -abertura : abertura) / divisor * (1 - 2 * time);
        zona->p.y = linha.profundidade;
        zona->prioridade = linha.base + linha.total - 1 - (fora < 0 ? -fora : fora);
        zona->ativo = linha.tipo;
        do
            e->jogador++;
        while (e->jogador < UVRIA_EM_CAMPO_12 && !plano->ativos[e->jogador]);
        if (e->jogador >= UVRIA_EM_CAMPO_12)
            return false;
        plano->jogador_de_zona[e->vaga] = (int8_t)e->jogador;
        plano->zona_de_jogador[e->jogador] = (int8_t)e->vaga++;
    }
    return true;
}

/* _Z24AITEAM_FormationZonesSetii @002a4b3c : guarda: com menos atletas ativos que vagas, a original procura além da lista; aqui a escalação para.
 * Monta as zonas da defesa, do meio e do ataque a partir da largura e da altura de cada linha, com a importância conforme quem tem a bola.
*/
void uvria_AITEAM_FormationZonesSet(int time, int posse)
{
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    const int recuo = posse == -1 ? 0 : posse == 1 ? 5 : 10;
    const uvria_Linha_12 linhas[3] = {
        {plano->inicio_defesa, plano->defesas, plano->linha_atras, recuo, 1, plano->largura[0]},
        {plano->inicio_meio, plano->meias, plano->linha_meio, 5, 2, plano->largura[1]},
        {plano->inicio_ataque, plano->atacantes, plano->linha_frente, 10 - recuo, 3, plano->largura[2]},
    };
    uvria_Escalacao_12 escalacao = {0, 1};
    for (int l = 0; l < 3; l++)
        if (!uvria_monta_linha(time, linhas[l], &escalacao))
            return;
    for (int z = plano->defesas + plano->meias + plano->atacantes; z >= 1; z--) {
        plano->zonas[z].estado = 0;
        plano->zonas[z].espera = 0;
        plano->zonas[z].dono = UVRIA_SEM_DONO_12;
    }
}

typedef struct { uvria_TPoint centro; int rot, total; } uvria_Barreira_12;

/* Onde a barreira começa e para que lado ela cresce, olhando da bola para o gol. */
static uvria_Barreira_12 uvria_lugar_da_barreira(void)
{
    uvria_Barreira_12 b = {{0, 0}, 0, uvria_tGame.barreira};
    const uvria_TPoint bola = uvria_tGame.bola_parada;
    const int rot = uvria_XMATH_ArcTan(bola.y - uvria_G_vGoalPos[1 - uvria_tGame.lado].y, (bola.x < 0 ? -0x20000 : 0x20000) - bola.x);
    b.centro = uvria_XMATH_PointProject(bola, rot, 0x54000);
    b.rot = (rot + (uvria_tGame.bola_parada.x < 0 ? 0x3000 : 0x1000) * (uvria_tGame.bola_parada.y < 0 ? -1 : 1)) & 0x3fff;
    if (uvria_tGame.bola_parada.x > -0x20000 && uvria_tGame.bola_parada.x < 0x20000)
        b.rot = b.rot < 0x2000 ? 0x1000 : 0x3000;
    return b;
}

/* O time que cobra abre espaço na barreira e deixa um homem na ponta dela. */
static void uvria_ataque_na_barreira(int time, uvria_Barreira_12 b)
{
    for (int k = 0; k < b.total; k++)
        uvria_AITEAM_FormationAvoidAdd(time, uvria_XMATH_PointProject(b.centro, b.rot, k * 0x5000), 0x10000);
    if (!b.total || !uvria_tGame.passo_barreira)
        return;
    int i = 8;
    while (i >= 0 && (i == uvria_tGame.numero || uvria_tGame.jogadores[time][i]->expulso))
        i--;
    if (i < 0)
        return;
    uvria_AITEAM_FormationZoneAdd(time, uvria_XMATH_PointProject(b.centro, b.rot, b.total * 0x5000), UVRIA_ZONA_FIXA_12, 45, 120, i);
    uvria_Atleta_12 *j = uvria_tGame.jogadores[time][i];
    if (!j->estado && j->queda != 5)
        uvria_CPlayer_NewPlayerStateData(j, 0, 5, 1, b.rot < 0x2000 ? 0x80 : 0x100);
}

/* Quem já chegou ao lugar vira para a bola; quem ainda anda segue andando. */
static void uvria_ajeita_na_barreira(uvria_Atleta_12 *j, uvria_TPoint lugar)
{
    if (j->estado)
        return;
    if (uvria_distancia_curta(lugar, uvria_chao(j->posicao)) > 0) {
        if (j->queda == 2)
            uvria_CPlayer_NewPlayerStateX(j, 0, -2, 0);
        return;
    }
    const int rot = uvria_CPlayer_GetRotPoint_3d(j, uvria_cBall.posicao);
    if (j->queda == 2) {
        uvria_CPlayer_SetRot(j, rot, true);
        return;
    }
    const int giro = ((j->rot + 0x2000 - rot) & 0x3fff) - 0x2000;
    if ((giro < 0 ? -giro : giro) <= 0xe2)
        uvria_CPlayer_NewPlayerStateData(j, 0, 2, uvria_XSYS_Random(4), 0);
}

/* _Z30AITEAM_SetPieceFreeKickProcessii @002aa1bc : guarda: sem ninguém para a ponta da barreira a original procura antes da escalação; aqui a ponta fica vazia.
 * Falta: afasta todos da bola e, no chute direto, monta a barreira de quem defende e a marcação dela.
*/
void uvria_AITEAM_SetPieceFreeKickProcess(int time, int posse)
{
    (void)posse;
    uvria_AITEAM_FormationAvoidAdd(time, uvria_chao(uvria_cBall.posicao), uvria_tGame.lado == time ? 0x28000 : 0x50000);
    if (!uvria_tGame.direto)
        return;
    const uvria_Barreira_12 b = uvria_lugar_da_barreira();
    if (uvria_tGame.lado == time) {
        uvria_ataque_na_barreira(time, b);
        return;
    }
    int i = UVRIA_EM_CAMPO_12 - 1;
    for (int k = 0; k < b.total; k++) {
        do
            i--;
        while (i > 0 && uvria_tGame.jogadores[time][i]->expulso);
        if (i <= 0)
            return;
        const uvria_TPoint lugar = uvria_XMATH_PointProject(b.centro, b.rot, k * 0x5000);
        uvria_AITEAM_FormationZoneAdd(time, lugar, UVRIA_ZONA_FIXA_12, 45, 120, i);
        uvria_ajeita_na_barreira(uvria_tGame.jogadores[time][i], lugar);
    }
}

/* LAB_002b8d38 @002a8d38
 * Ordem da ameaça: a maior primeiro. */
int uvria_ameaca_maior_antes(const uvria_Classificado_12 *a, const uvria_Classificado_12 *b)
{
    return b->valor - a->valor;
}

/* LAB_002b8d48 @002a8d48
 * Ordem da distância: a menor primeiro. */
int uvria_mais_perto_antes(const uvria_Classificado_12 *a, const uvria_Classificado_12 *b)
{
    return a->valor - b->valor;
}

/* O que não muda durante uma rodada de marcação. */
typedef struct { int time, posse, sentido, distancia, antecipa, limite, ao_gol; } uvria_Marcacao_do_time_12;
typedef struct { uvria_Classificado_12 lista[UVRIA_EM_CAMPO_12]; uvria_TPoint ponto[UVRIA_EM_CAMPO_12]; bool medido[UVRIA_EM_CAMPO_12]; } uvria_Ameacas_12;

/* Até onde a marcação recua: o último homem ou a bola; com a bola disparada para o gol, a linha de fundo. */
static int uvria_limite_da_marcacao(int time, int sentido)
{
    if (uvria_cBall.velocidade.y * sentido > 0xfa5)
        return sentido * 0x1b8000;
    int limite = 0;
    for (int i = 1; i < UVRIA_EM_CAMPO_12; i++) {
        const int y = uvria_tGame.jogadores[time][i]->posicao.y;
        if (y * sentido > limite * sentido)
            limite = y;
    }
    return uvria_cBall.posicao.y * sentido > limite * sentido ? uvria_cBall.posicao.y : limite;
}

/* Ponto entre o adversário (ou a bola) e o nosso gol, já contando para onde ele corre. */
static uvria_TPoint uvria_ponto_de_marcacao(const uvria_Marcacao_do_time_12 *m, const uvria_Atleta_12 *j, uvria_TPoint origem, bool na_bola)
{
    uvria_TPoint v = uvria_menos(uvria_G_vGoalPos[m->time], origem);
    uvria_XMATH_Normalize(&v, na_bola ? uvria_XMATH_Clamp(m->ao_gol / 6, m->distancia, 0x40000) : m->distancia);
    v.x += j->velocidade.x * m->antecipa;
    v.y += j->velocidade.y * m->antecipa;
    return uvria_mais(origem, v);
}

static bool uvria_na_zona_da_cobranca(const uvria_Plano_12 *plano, const uvria_Atleta_12 *j)
{
    for (int z = 1; z < UVRIA_EM_CAMPO_12; z++)
        if (plano->zonas[z].estado == UVRIA_ZONA_FIXA_12 && uvria_quadrado_em_passos(plano->zonas[z].p, uvria_chao(j->posicao)) < 0x2400)
            return true;
    return false;
}

static int uvria_maior(int a, int b)
{
    return a > b ? a : b;
}

/* Nota de perigo de um adversário, de 0 a 0x1000, e o ponto de onde marcá-lo. */
static int uvria_mede_ameaca(const uvria_Marcacao_do_time_12 *m, uvria_Atleta_12 *j, int ao_gol, uvria_TPoint *ponto)
{
    *ponto = uvria_ponto_de_marcacao(m, j, uvria_chao(j->posicao), false);
    if (ponto->y * m->sentido > m->limite * m->sentido)
        ponto->y = m->limite;
    int nota = uvria_XMATH_InterpolateClamp((uvria_tGame.linha[1 - m->time] - j->posicao.y) * m->sentido, 0x140000, 0x10000, 0, 0x1000);
    nota += uvria_XMATH_InterpolateClamp(ao_gol, 0x1e0000, 0x50000, -0x800, 0x800);
    nota = uvria_XMATH_Clamp(nota, 0, 0x1000);
    if (m->posse == -1)
        nota = nota * 3 / 4;
    if (j->posse) {
        *ponto = uvria_ponto_de_marcacao(m, j, uvria_chao(uvria_cBall.posicao), true);
        if (m->ao_gol < 0x140000)
            nota = 0x1000;
    }
    if (!m->posse && uvria_tGame.modo == 8) {
        nota = uvria_maior(nota, uvria_XMATH_InterpolateClamp((int)j->tempo_bola, 0x140000, 0x28000, 0, 0x1000));
        nota = uvria_maior(nota, uvria_XMATH_InterpolateClamp(ao_gol, 0x140000, 0x50000, 0, 0x1000));
    }
    if (!m->posse && uvria_tGame.modo == 4 && uvria_na_zona_da_cobranca(&uvria_tGame.ia[m->time], j))
        nota = 0;
    j->ameaca = (int16_t)nota;
    return nota;
}

static void uvria_mede_ameacas(const uvria_Marcacao_do_time_12 *m, uvria_Ameacas_12 *a)
{
    const int outro = 1 - m->time;
    for (int i = 0; i < UVRIA_EM_CAMPO_12; i++) {
        uvria_Atleta_12 *j = uvria_tGame.jogadores[outro][i];
        const int ao_gol = (int)__builtin_sqrt((float)uvria_tGame.gol_adversario[outro][i]) * 1024;
        a->lista[i].valor = 0;
        if (j->expulso || (uvria_tGame.marcador_visivel && uvria_tGame.lado != m->time && i == uvria_tGame.numero))
            continue;
        a->lista[i].valor = uvria_mede_ameaca(m, j, ao_gol, &a->ponto[i]);
        a->medido[i] = true;
    }
    uvria_qsort(a->lista, UVRIA_EM_CAMPO_12, sizeof a->lista[0], uvria_ameaca_maior_antes);
}

/* Nossos atletas de linha do mais perto ao mais longe do ponto; atacante conta quatro vezes a distância. */
static void uvria_ordena_marcadores(int time, uvria_TPoint ponto, uvria_Classificado_12 lista[UVRIA_MARCACOES_12])
{
    for (int k = 0; k < UVRIA_MARCACOES_12; k++) {
        const uvria_Atleta_12 *j = uvria_tGame.jogadores[time][k + 1];
        lista[k].indice = k + 1;
        if (j->expulso) {
            lista[k].valor = INT32_MAX;
            continue;
        }
        lista[k].valor = uvria_quadrado_em_passos(ponto, uvria_chao(j->posicao));
        if (uvria_AITEAM_PlayerIsForward(time, k + 1))
            lista[k].valor *= 4;
    }
    uvria_qsort(lista, UVRIA_MARCACOES_12, sizeof lista[0], uvria_mais_perto_antes);
}

static uvria_Marcacao_12 *uvria_marcacao_de(uvria_Plano_12 *plano, int jogador)
{
    for (int m = 0; m < UVRIA_MARCACOES_12; m++)
        if (plano->marcacoes[m].tempo && plano->marcacoes[m].jogador == jogador)
            return &plano->marcacoes[m];
    return NULL;
}

static int uvria_ameaca_do_alvo(const uvria_Classificado_12 *lista, int alvo)
{
    for (int i = 0; i < UVRIA_EM_CAMPO_12; i++)
        if (lista[i].indice == alvo)
            return lista[i].valor;
    return 0;
}

/* O marcador para esta ameaça: livre, ou preso a alguém bem menos perigoso. Zero quando ela já está coberta. */
static int uvria_escolhe_marcador(uvria_Plano_12 *plano, const uvria_Classificado_12 *ameacas, int n, const uvria_Classificado_12 marcadores[UVRIA_MARCACOES_12])
{
    for (int k = 0; k < UVRIA_MARCACOES_12; k++) {
        if (marcadores[k].valor == INT32_MAX)
            return 0;
        uvria_Marcacao_12 *presa = uvria_marcacao_de(plano, marcadores[k].indice);
        if (!presa)
            return marcadores[k].indice;
        if (presa->alvo == ameacas[n].indice)
            return 0;
        if (uvria_ameaca_do_alvo(ameacas, presa->alvo) + 0x80 < ameacas[n].valor) {
            presa->tempo = 0;
            return marcadores[k].indice;
        }
    }
    return marcadores[UVRIA_MARCACOES_12 - 1].indice;
}

static void uvria_anota_marcacao(uvria_Plano_12 *plano, int alvo, int jogador)
{
    for (int m = 0; m < UVRIA_MARCACOES_12; m++)
        if (plano->marcacoes[m].tempo && plano->marcacoes[m].alvo == alvo)
            plano->marcacoes[m].tempo = 0;
    for (int m = 0; m < UVRIA_MARCACOES_12; m++)
        if (!plano->marcacoes[m].tempo) {
            plano->marcacoes[m] = (uvria_Marcacao_12){(int16_t)alvo, (int16_t)jogador, 30, 110};
            return;
        }
}

/* Transforma cada marcação viva em um pedido de zona; o defensor não larga a linha por quem está à frente dela. */
static void uvria_aplica_marcacoes(const uvria_Marcacao_do_time_12 *m, const uvria_Ameacas_12 *a)
{
    uvria_Plano_12 *plano = &uvria_tGame.ia[m->time];
    for (int i = 0; i < UVRIA_MARCACOES_12; i++) {
        uvria_Marcacao_12 *marca = &plano->marcacoes[i];
        if (!marca->tempo)
            continue;
        if (uvria_GC_PlayerIsControlled(m->time, marca->jogador) || !a->medido[marca->alvo]) {
            marca->tempo = 0;
            continue;
        }
        if (m->posse == -1 && marca->tempo > 15)
            marca->tempo = 15;
        uvria_TPoint ponto = a->ponto[marca->alvo];
        if (uvria_AITEAM_PlayerIsDefender(m->time, marca->jogador)) {
            const int linha = plano->zonas[plano->zona_de_jogador[marca->jogador]].p.y;
            if (linha * m->sentido < 0x128000 && linha * m->sentido > ponto.y * m->sentido) {
                ponto.y = linha;
                marca->peso = 100;
            }
        }
        uvria_AITEAM_FormationZoneAdd(m->time, ponto, UVRIA_ZONA_MARCANDO_12, -1, marca->peso, marca->jogador);
        marca->tempo--;
    }
}

static bool uvria_sem_marcacao(int modo)
{
    switch (modo) {
    case 0: case 2: case 3: case 5: case 6: case 15:
        return true;
    default:
        return false;
    }
}

/* _Z21AITEAM_MarkingProcessii @002a7ac8 : guarda: uma marcação antiga de um adversário que não foi medido agora (expulso ou cobrador) usa na original um ponto que nunca recebeu valor; aqui a marcação cai.
 * Marcação: mede o perigo de cada adversário, dá a cada um o marcador mais próximo que possa largar o seu e vira isso em zonas.
 * O trecho morto copia um ponto sobre ele mesmo.
*/
void uvria_AITEAM_MarkingProcess(int time, int posse)
{
    uvria_Plano_12 *plano = &uvria_tGame.ia[time];
    if (!uvria_tGame.fase || uvria_sem_marcacao(uvria_tGame.modo)) {
        for (int m = 0; m < UVRIA_MARCACOES_12; m++)
            plano->marcacoes[m].tempo = 0;
        return;
    }
    const int sentido = 2 * time - 1;
    const uvria_Marcacao_do_time_12 m = {
        time, posse, sentido, uvria_tGame.modo == 8 ? plano->dist_marcacao * 2 / 3 : plano->dist_marcacao, plano->antecipacao,
        uvria_limite_da_marcacao(time, sentido), uvria_tGame.distancia_gol[time],
    };
    uvria_Ameacas_12 a = {0};
    for (int i = 0; i < UVRIA_EM_CAMPO_12; i++)
        a.lista[i].indice = i;
    uvria_mede_ameacas(&m, &a);
    for (int n = 0; n < UVRIA_EM_CAMPO_12 && a.lista[n].valor >= plano->nota_minima; n++) {
        if (!a.medido[a.lista[n].indice])
            continue;
        uvria_Classificado_12 marcadores[UVRIA_MARCACOES_12];
        uvria_ordena_marcadores(time, a.ponto[a.lista[n].indice], marcadores);
        const int jogador = uvria_escolhe_marcador(plano, a.lista, n, marcadores);
        if (jogador)
            uvria_anota_marcacao(plano, a.lista[n].indice, jogador);
    }
    uvria_aplica_marcacoes(&m, &a);
}
