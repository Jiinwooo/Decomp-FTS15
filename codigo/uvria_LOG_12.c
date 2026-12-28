/* Cobrança rápida de bola parada. */
#include "uvria_Partida_12.h"

typedef struct { int32_t desconhecido_0, b, a, rot; uvria_TPoint3D destino, velocidade; } uvria_AjusteAcao_12;
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p, int tamanho);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_Atleta_12 *j, int ritmo);
UVRIA_JOGO(_ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii) extern int uvria_CPlayer_NewPlayerStateXFKick(uvria_Atleta_12 *jogador, uvria_TPoint3D ponto, int angulo, int tipo, uvria_AjusteAcao_12 *acao, int lado, int outro);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_Atleta_12 *j, uvria_AjusteAcao_12 *ajuste, int tipo);

enum { UVRIA_ESTADO_CHUTANDO_12 = 0xd, UVRIA_REINICIO_RAPIDO_12 = 6, UVRIA_PERTO_DA_BOLA_12 = 0x500, UVRIA_ACAO_CHUTE_12 = 2 };

/* _Z25LOG_SetPieceTakeQuickKickv @002ca130 : defeito da original: com o cobrador longe da bola, o destino sai de uma variável que nunca recebeu valor; aqui vai o centro do campo.
 * Manda o cobrador correr até a bola e chutar logo. Devolve verdadeiro quando o chute já começou.
*/
bool uvria_LOG_SetPieceTakeQuickKick(void)
{
    const int lado = uvria_tGame.lado, numero = uvria_tGame.numero;
    uvria_Atleta_12 *cobrador = uvria_tGame.jogadores[lado][numero];
    uvria_tGame.excluido = 1;
    uvria_tGame.excluido_lado = (uint8_t)lado;
    uvria_tGame.excluido_numero = (uint8_t)numero;
    uvria_tGame.lado_posse = lado;
    uvria_tGame.comentario = 0;
    uvria_tGame.fala_reinicio = 0;
    if (cobrador->estado == UVRIA_ESTADO_CHUTANDO_12) {
        if (cobrador->acao.bloqueada)
            return false;
        uvria_tGame.modo_reinicio = UVRIA_REINICIO_RAPIDO_12;
        uvria_tGame.indice_reinicio = (int16_t)lado;
        uvria_tGame.quadros_reinicio = (int16_t)numero;
        return true;
    }
    uvria_TPoint destino = {0, 0};
    const int dx = (uvria_cBall.posicao.x - cobrador->posicao.x) / 256, dy = (uvria_cBall.posicao.y - cobrador->posicao.y) / 256;
    if ((int)__builtin_sqrt((float)(dx * dx + dy * dy)) < UVRIA_PERTO_DA_BOLA_12) {
        uvria_TPoint passo = {uvria_cBall.posicao.x - cobrador->posicao.x, uvria_cBall.posicao.y - cobrador->posicao.y};
        uvria_XMATH_Normalize(&passo, 0x50000);
        destino.x = uvria_cBall.posicao.x + passo.x;
        destino.y = uvria_cBall.posicao.y + passo.y;
    }
    const uvria_Controle_12 *controle = uvria_tGame.grupos[uvria_tGame.lado].lista[0];
    uvria_CPlayer_SetMoveDest_ponto(cobrador, destino);
    uvria_CPlayer_SetUrgency(cobrador, 0x800);
    cobrador->acao.receptor = controle->alvo;
    uvria_AjusteAcao_12 ajuste;
    if (uvria_CPlayer_NewPlayerStateXFKick(cobrador, cobrador->acao.vel, cobrador->espera_giro, UVRIA_ACAO_CHUTE_12, &ajuste, 8, 0x200) == 1)
        uvria_CPlayer_ActionTendSetup(cobrador, &ajuste, UVRIA_ACAO_CHUTE_12);
    else
        uvria_CPlayer_SetMoveDest_ponto(cobrador, destino);
    return false;
}
