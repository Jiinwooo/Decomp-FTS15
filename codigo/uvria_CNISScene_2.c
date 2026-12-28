/* Cena: escolha de participantes, atualização, câmera e restauração. */
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"

typedef struct uvria_CNISScene_2 uvria_CNISScene_2;
typedef struct uvria_CameraCena_2 uvria_CameraCena_2;
typedef struct {
    void (*Init)(uvria_CameraCena_2 *, uvria_CameraCena_2 *, uvria_CNISScene_2 *);
    int (*Process)(uvria_CameraCena_2 *, int);
} uvria_CameraCenaVT_2;
struct uvria_CameraCena_2 {
    const uvria_CameraCenaVT_2 *vt;
    uvria_CNISScene_2 *cena;
    uint8_t desconhecido_8[4];
    uvria_CameraCena_2 *seguinte;
};
typedef struct { uint8_t desconhecido_0[20]; } uvria_CNISSound_2;
typedef struct { uvria_CNISSound_2 *faixa[4]; } uvria_SonsCena_2;
typedef struct { uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(1)]; } uvria_TController_2;
typedef struct { uint8_t desconhecido_0[0xe4]; } uvria_CBall_cena_2;
typedef struct { uint8_t desconhecido_0[0x200]; } uvria_CamerasGuardadas_2;
struct uvria_CNISScene_2 {
    uvria_CNISAct *ato;
    int32_t desconhecido_4;
    int16_t tempo, duracao;
    uint8_t total, principais, desconhecido_e[2];
    void *sequencias;
    void *acoes[33];
    uvria_CPlayer **atores;
    uvria_CameraCena_2 *camera, *camera_inicial;
    bool camera_ativa;
    uint8_t desconhecido_a5[3];
    uint32_t reserva_area[2], reserva_outros[2];
    uint8_t desconhecido_b8[8];
    uvria_CNISRelVariable fogos, fontes[2], podio;
    uvria_CNISDirection direcao_podio;
    uvria_CNISRelVariable confete;
    uvria_CNISDirection direcao_base;
    uvria_CNISRelVariable base;
    uint8_t desconhecido_110[4];
    uvria_CNISRelVariable *centro_area;
    uint8_t raio_area, lados_outros[5], total_outros;
    uint8_t desconhecido_11f[5];
    int8_t direcao;
    bool calcula_direcao, termina_se_seguindo, herda_camera;
    uint8_t modo;
    bool restaura_bola;
    uint8_t desconhecido_12a[2];
    uvria_SonsCena_2 *sons;
    int32_t total_sons[4];
};
UVRIA_LAYOUT32(uvria_CNISScene_2, acoes, 0x14);
UVRIA_LAYOUT32(uvria_CNISScene_2, atores, 0x98);
UVRIA_LAYOUT32(uvria_CNISScene_2, reserva_area, 0xa8);
UVRIA_LAYOUT32(uvria_CNISScene_2, centro_area, 0x114);
UVRIA_LAYOUT32(uvria_CNISScene_2, calcula_direcao, 0x125);
UVRIA_LAYOUT32(uvria_CNISScene_2, sons, 0x12c);
UVRIA_LAYOUT32(uvria_CameraCena_2, seguinte, 0xc);

typedef struct {
    uint8_t desconhecido_0[8];
    /* Lista contígua: três oficiais, escalações, dois lugares auxiliares e oito suplentes de cena. */
    uvria_CPlayer *inscritos[35];
    uint8_t desconhecido_94[0x4a30 - 0x94 + UVRIA_PONTEIROS(6)];
    uvria_CPlayer jogadores[33];
    uint8_t desconhecido_7a24[0x8644 - 0x7a24 + UVRIA_PONTEIROS(1)];
    uvria_TController_2 controles[4];
    uint8_t desconhecido_8894[0x8aab - 0x8644 - 4 * 0x94 + UVRIA_PONTEIROS(14)];
    bool lados_invertidos;
    uint8_t desconhecido_8aac[0x8f24 - 0x8aac + UVRIA_PONTEIROS(11)];
    uvria_CamerasGuardadas_2 cameras;
    uint8_t desconhecido_9124[0x9158 - 0x9124];
    uvria_CPlayer *jogador_bola;
} uvria_TGame_cena_2;
UVRIA_LAYOUT32(uvria_TGame_cena_2, inscritos, 8);
UVRIA_LAYOUT32(uvria_TGame_cena_2, jogadores, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_cena_2, controles, 0x8644);
UVRIA_LAYOUT32(uvria_TGame_cena_2, lados_invertidos, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_cena_2, cameras, 0x8f24);
UVRIA_LAYOUT32(uvria_TGame_cena_2, jogador_bola, 0x9158);

typedef struct { uint16_t selecao; int16_t numero; } uvria_TSeqPlayerData_2;
UVRIA_JOGO(tGame) extern uvria_TGame_cena_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_cena_2 uvria_cBall;
UVRIA_JOGO(_ZN7CNISAct14ms_tStoredBallE) extern uvria_CBall_cena_2 uvria_CNISAct_ms_tStoredBall;
UVRIA_JOGO(_ZN9CNISScene17ms_tStoredCamerasE) extern uvria_CamerasGuardadas_2 uvria_CNISScene_ms_tStoredCameras;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z17CTRL_ButtonsClearP11TController) extern void uvria_CTRL_ButtonsClear(uvria_TController_2 *controle);
UVRIA_JOGO(_ZNK7CNISAct14GetTriggerTeamEi) extern unsigned uvria_CNISAct_GetTriggerTeam(const uvria_CNISAct *ato, int adversario);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor, const uvria_CNISScene_2 *cena);
UVRIA_JOGO(_ZN6TPoint9MagnitudeEv) extern int uvria_TPoint_Magnitude(const uvria_TPoint *este);
UVRIA_JOGO(_ZN6TPoint9NormalizeEi) extern void uvria_TPoint_Normalize(uvria_TPoint *este, int tamanho);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN9CNISScene14SetUserPlayersEv) extern void uvria_CNISScene_SetUserPlayers(uvria_CNISScene_2 *este);
UVRIA_JOGO(_ZN9CNISScene17SetClosestPlayersEv) extern void uvria_CNISScene_SetClosestPlayers(uvria_CNISScene_2 *este);
UVRIA_JOGO(_ZN9CNISScene23SetSimilarHeightPlayersEv) extern void uvria_CNISScene_SetSimilarHeightPlayers(uvria_CNISScene_2 *este);
UVRIA_JOGO(_ZN9CNISScene16SetRandomPlayersEv) extern void uvria_CNISScene_SetRandomPlayers(uvria_CNISScene_2 *este);
UVRIA_JOGO(_ZN13CNISPlayerSeq4InitEP7CPlayer) extern int uvria_CNISPlayerSeq_Init(void *sequencia, uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN13CNISPlayerSeq7ProcessEi) extern int uvria_CNISPlayerSeq_Process(void *sequencia, int quadros);
UVRIA_JOGO(_Z18NIS_GetFollowingOnv) extern uint8_t uvria_NIS_GetFollowingOn(void);
UVRIA_JOGO(_ZN9CNISSound7ProcessEi) extern void uvria_CNISSound_Process(uvria_CNISSound_2 *som, int quadros);

/* _ZN9CNISScene3EndEv @002e3464
*/
void uvria_CNISScene_End(uvria_CNISScene_2 *este)
{
    if (este->restaura_bola) {
        uvria_cBall = uvria_CNISAct_ms_tStoredBall;
        uvria_tGame.jogador_bola = NULL;
    }
    uvria_tGame.cameras = uvria_CNISScene_ms_tStoredCameras;
    uvria_CTRL_ButtonsClear(&uvria_tGame.controles[uvria_XNET_iLinkNumber]);
}

static unsigned jogador_do_gatilho(const uvria_CNISAct *ato, int grupo, int numero)
{
    /* Os seletores inválidos da original lêem os seis bytes que precedem os grupos. */
    if (grupo == -1) {
        if (numero < 4) return ato->desconhecido_0[numero];
        return numero == 4 ? ato->total : ato->atual;
    }
    return numero == 0 ? ato->grupos[grupo].primeiro : ato->grupos[grupo].demais[numero - 1];
}

bool uvria_CNISScene_GetPlayer(const uvria_CNISScene_2 *este, const uvria_TSeqPlayerData_2 *dados, int *time, int *numero)
{
    unsigned tipo = (dados->selecao >> 5) & 63, seletor = dados->selecao & 31;
    if (tipo == 3) {
        *numero = dados->numero;
        *time = 2;
        return true;
    }
    if (tipo == 1) {
        *numero = dados->numero;
        switch (seletor) {
        case 0: *time = uvria_CNISAct_GetTriggerTeam(este->ato, 0); break;
        case 1: *time = 1u - uvria_CNISAct_GetTriggerTeam(este->ato, 0); break;
        case 2: *time = 2; break;
        case 3: *time = 0; break;
        case 4: *time = 1; break;
        default: *time = -1; break;
        }
    } else if (tipo == 0 && (uint16_t)dados->numero < 6) {
        int grupo = -1;
        if (seletor < 2) grupo = seletor;
        else if (seletor == 3) grupo = uvria_CNISAct_GetTriggerTeam(este->ato, 0);
        else if (seletor == 4) grupo = 1u - uvria_CNISAct_GetTriggerTeam(este->ato, 0);
        *time = uvria_CNISAct_GetTriggerTeam(este->ato, grupo);
        *numero = jogador_do_gatilho(este->ato, grupo, dados->numero);
        if (*time == -1) return false;
    } else return false;
    /* A original carrega o jogador mesmo quando numero > 10. */
    bool livre = !uvria_tGame.inscritos[3 + *time * 11 + *numero]->trava_estado;
    return *numero > 10 || livre;
}

static bool reservado(const uint32_t mascara[2], unsigned indice)
{
    return (mascara[indice / 32] & (UINT32_C(1) << (indice % 32))) != 0;
}

static uvria_CPlayer *jogador_de_cena(unsigned time, unsigned numero)
{
    if (time == 2 && numero < 3) return uvria_tGame.inscritos[numero];
    if (time > 1 || numero > 14) return NULL;
    if (numero < 11) return uvria_tGame.inscritos[3 + 11 * time + numero];
    return uvria_tGame.inscritos[27 + 4 * time + numero - 11];
}

/* _ZN9CNISScene15SetOtherPlayersEv @002e2568
 * Cobertura: 0x2e272c/30 e 0x2e2734/38 são guardas de time/índice fora da lista; time 2 já entra pelo ramo dos oficiais e o laço termina em 14. 0x2e27b0 repete a guarda de índice já rejeitada.
*/
void uvria_CNISScene_SetOtherPlayers(uvria_CNISScene_2 *este)
{
    unsigned posicao = este->principais, limite = 15;
    for (int k = 0; k < este->total_outros; ++k) {
        int time;
        switch (este->lados_outros[k]) {
        case 0: time = uvria_CNISAct_GetTriggerTeam(este->ato, 0); break;
        case 1: time = 1u - uvria_CNISAct_GetTriggerTeam(este->ato, 0); break;
        case 2: time = 2; break;
        case 3: time = 0; break;
        case 4: time = 1; break;
        default: continue;
        }
        if (time == -1) continue;
        if (time == 2) limite = 3;
        for (unsigned n = 0; n < limite; ++n) {
            unsigned indice = time * 15 + n;
            if (reservado(este->reserva_outros, indice)) continue;
            uvria_CPlayer *jogador = jogador_de_cena(time, n);
            if (jogador) {
                unsigned i = 0;
                while (i < posicao && este->atores[i] != jogador) ++i;
                if (i == posicao) este->atores[posicao] = jogador;
            }
            ++posicao; /* também avança quando ausente ou repetido */
        }
    }
}

/* _ZN9CNISScene9ClearAreaEv @002e2e40
*/
void uvria_CNISScene_ClearArea(uvria_CNISScene_2 *este)
{
    if (!este->centro_area) return;
    int raio = este->raio_area * 0x8000;
    uvria_TPoint3D centro = uvria_CNISRelVariable_Get3D(este->centro_area, este);
    for (unsigned time = 0; time < 3; ++time) {
        unsigned limite = time == 2 ? 3 : 15;
        for (unsigned n = 0; n < limite; ++n) {
            if (reservado(este->reserva_area, time * 15 + n)) continue;
            uvria_CPlayer *j = jogador_de_cena(time, n);
            uvria_TPoint deslocamento = {(int32_t)((uint32_t)j->posicao.x - centro.x), (int32_t)((uint32_t)j->posicao.y - centro.y)};
            if (uvria_TPoint_Magnitude(&deslocamento) < raio) {
                int aleatorio = uvria_XSYS_Random(5);
                uvria_TPoint_Normalize(&deslocamento, raio + aleatorio * 0x8000);
                int32_t x = (int32_t)((uint32_t)centro.x + deslocamento.x);
                int32_t y = (int32_t)((uint32_t)centro.y + deslocamento.y);
                if ((uint32_t)x + 0x130000 > 0x260000 || (uint32_t)y + 0x1c0000 > 0x380000) {
                    x = (int32_t)((uint32_t)centro.x - deslocamento.x);
                    y = (int32_t)((uint32_t)centro.y - deslocamento.y);
                }
                uvria_CPlayer_SetPos(j, x, y, j->posicao.z);
            }
        }
    }
}

/* _ZN9CNISScene4InitEv @002e3164
*/
int uvria_CNISScene_Init(uvria_CNISScene_2 *este)
{
    este->tempo = 0;
    if (!este->herda_camera) este->camera = este->camera_inicial;
    if (este->calcula_direcao)
        este->direcao = (uvria_tGame.lados_invertidos ^ uvria_CNISAct_GetTriggerTeam(este->ato, 0)) ? -1 : 1;
    if (este->modo & 2) {
        for (int i = este->herda_camera ? 25 : 0; i <= 32; ++i) {
            uvria_CPlayer_Reset(&uvria_tGame.jogadores[i]);
            if (i >= 26) uvria_tGame.jogadores[i].trava_estado = true;
        }
    }
    uvria_CNISScene_SetUserPlayers(este);
    uvria_CNISScene_SetClosestPlayers(este);
    uvria_CNISScene_SetSimilarHeightPlayers(este);
    uvria_CNISScene_SetRandomPlayers(este);
    uvria_CNISScene_SetOtherPlayers(este);
    bool terminou = true;
    for (int i = 0; i < este->total; ++i)
        if (este->acoes[i] && este->atores[i] && uvria_CNISPlayerSeq_Init(este->acoes[i], este->atores[i]) == 1)
            terminou &= i >= este->principais;
    if (este->camera) este->camera->vt->Init(este->camera, NULL, este);
    uvria_CNISScene_ClearArea(este);
    uvria_CNISScene_ms_tStoredCameras = uvria_tGame.cameras;
    return terminou;
}

/* _ZN9CNISScene7ProcessEi @002e3590
*/
int uvria_CNISScene_Process(uvria_CNISScene_2 *este, int quadros)
{
    if (este->termina_se_seguindo && uvria_NIS_GetFollowingOn()) return 1;
    bool terminou = quadros != 0;
    if (quadros >= 1 && !este->herda_camera) {
        este->camera_ativa = true;
        if (este->camera && este->camera->vt->Process(este->camera, quadros) == 1) {
            do {
                uvria_CameraCena_2 *anterior = este->camera;
                este->camera = anterior->seguinte;
                if (!este->camera) break;
                este->camera->vt->Init(este->camera, anterior, este);
                if (!este->camera) break;
            } while (este->camera->vt->Process(este->camera, 0));
        }
        if (!este->camera) este->camera_ativa = false;
        terminou = quadros != 0 && !este->camera_ativa;
    }
    for (int i = 0; i < este->total; ++i)
        if (este->acoes[i] && uvria_CNISPlayerSeq_Process(este->acoes[i], quadros) == 0)
            terminou &= i >= este->principais;
    for (unsigned canal = 0; canal != sizeof este->total_sons / sizeof *este->total_sons; ++canal)
        for (int i = 0; i < este->total_sons[canal]; ++i)
            uvria_CNISSound_Process(&este->sons->faixa[canal][i], este->tempo);
    int16_t tempo = este->tempo;
    este->tempo = (int16_t)((uint16_t)tempo + (uint16_t)quadros);
    return este->duracao == -1 ? terminou : tempo >= este->duracao;
}
