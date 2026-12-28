/* TPlayerInfo (FTS15): a ficha do jogador carregada na memória. */
#ifndef UVRIA_TPLAYERINFO_H
#define UVRIA_TPLAYERINFO_H
#include "uvria_fts15_tipos.h"

enum { UVRIA_SUB_JOGOU = 8, UVRIA_SUB_PENDENTE = 16 };
typedef struct {
    uint16_t id;
    uvria_letra nomes[2][17];           /* 2 */
    uint8_t desconhecido_46[0x52 - 0x46];
    int8_t setor;                       /* 0x52: 0 goleiro, 1 defesa, 2 meio, 3 ataque */
    int8_t posicao;                     /* 0x53: EPlayerPosition, 0..22 */
    uint8_t desconhecido_54[4];
    uint8_t aceleracao, velocidade, folego, forca;                      /* 0x58 */
    uint8_t desarme, dominio, chute, cruzamento, passe, bola_parada;    /* 0x5c */
    uint8_t cabeceio, defesa, maos, presenca;                           /* 0x62 */
    uint8_t desconhecido_66[2];
    int32_t condicao;                   /* 0x68 */
    uint8_t desconhecido_6c[4];         /* zerados a cada partida; [2] maior que 1 = expulso */
    uint8_t substituicao;               /* 0x70 */
    uint8_t desconhecido_71;            /* editável: vai para uvria_TCustomPlayerData */
    uint8_t desconhecido_72[2];
} uvria_TPlayerInfo;
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo, posicao, 0x53);
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo, aceleracao, 0x58);
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo, presenca, 0x65);
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo, condicao, 0x68);
UVRIA_LAYOUT_FIXO(uvria_TPlayerInfo, substituicao, 0x70);
UVRIA_TAMANHO_FIXO(uvria_TPlayerInfo, 0x74);
#endif
