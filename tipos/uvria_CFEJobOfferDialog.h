/* Oferta de emprego do modo carreira, copiada como registro de 0x400 bytes. */
#ifndef UVRIA_CFEJOBOFFERDIALOG_H
#define UVRIA_CFEJOBOFFERDIALOG_H
#include "uvria_CMessageBox.h"
typedef struct {
    int32_t tipo,time,temporada,torneio,posicao;
    uint8_t desconhecido_14[0x3f4-0x14];
    uint32_t objetivos;int32_t indice,extra;
} uvria_OfertaCarreira;
UVRIA_LAYOUT_FIXO(uvria_OfertaCarreira,time,4);
UVRIA_LAYOUT_FIXO(uvria_OfertaCarreira,objetivos,0x3f4);
UVRIA_TAMANHO_FIXO(uvria_OfertaCarreira,0x400);
typedef struct uvria_BotaoOferta uvria_BotaoOferta;
typedef struct {
    void (*destroi)(uvria_BotaoOferta *);void (*destroi_e_apaga)(uvria_BotaoOferta *);
    bool (*Process)(uvria_BotaoOferta *);void (*Render)(uvria_BotaoOferta *);
    void (*SetW)(uvria_BotaoOferta *,float);void (*SetH)(uvria_BotaoOferta *,float);
    float (*GetXOffset)(uvria_BotaoOferta *);float (*GetYOffset)(uvria_BotaoOferta *);
} uvria_BotaoOferta_vt;
struct uvria_BotaoOferta {const uvria_BotaoOferta_vt *vt;};
#endif
