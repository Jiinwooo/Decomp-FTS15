#ifndef UVRIA_CTEAMROLES_H
#define UVRIA_CTEAMROLES_H
#include "uvria_fts15_tipos.h"
typedef struct { int16_t responsaveis[5]; } uvria_CTeamRoles;
UVRIA_TAMANHO_FIXO(uvria_CTeamRoles, 10);
#endif
