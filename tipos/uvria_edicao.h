/* O que as telas do Modo Editar têm em comum. */
#ifndef UVRIA_EDICAO_H
#define UVRIA_EDICAO_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_tela.h"
#include "uvria_CFEKeyboard.h"
#include "uvria_CCustomData.h"
#include "uvria_CMessageBox.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"

typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_edicao;   /* direcao 2: voltando a uma tela já montada */
UVRIA_LAYOUT32(uvria_Contexto_edicao, direcao, 0x84);
#endif
