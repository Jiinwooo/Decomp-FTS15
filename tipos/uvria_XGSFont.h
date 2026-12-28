/* Estado de fontes 2D e protocolo das operações virtuais utilizadas pelo módulo. */
#ifndef UVRIA_XGSFONT_H
#define UVRIA_XGSFONT_H
#include "uvria_CXGSTexture.h"
typedef struct uvria_Fonte_texto uvria_Fonte_texto;
typedef struct uvria_EstiloFonte uvria_EstiloFonte;
typedef struct { float largura, altura; } uvria_MedidasFonte;
typedef struct {
    void (*destruir)(uvria_Fonte_texto *); void (*apagar)(uvria_Fonte_texto *);
    void (*imprimir)(uvria_Fonte_texto *,uvria_EstiloFonte *,float,float,int,float,float,float,float,float,const uvria_letra *);
    void (*desconhecida)(void);
    uvria_MedidasFonte (*medir)(uvria_Fonte_texto *,uvria_EstiloFonte *,bool,int,float,const uvria_letra *);
    float (*largura)(uvria_Fonte_texto *,uvria_EstiloFonte *,uvria_letra);
    bool (*excluir_volateis)(uvria_Fonte_texto *),(*excluir_geridos)(uvria_Fonte_texto *);
    bool (*criar_volateis)(uvria_Fonte_texto *),(*criar_geridos)(uvria_Fonte_texto *);
    const void *(*glifo)(uvria_Fonte_texto *,unsigned);
    unsigned (*achar)(uvria_Fonte_texto *,uvria_letra);
} uvria_VirtualFonte_texto;
struct uvria_Fonte_texto { const uvria_VirtualFonte_texto *vt; uint8_t dados_04[16]; int32_t proprio; };
struct uvria_EstiloFonte {
    uvria_Fonte_texto *fonte; uint16_t alinhamento,reservado;
    uint32_t cor,cor2; float escala_x,escala_y,escala_z; int32_t shader;
};
typedef int (*uvria_ComparadorFonte)(uvria_letra,uvria_letra);
typedef struct {
    uint8_t inicializado,reservado; uint16_t total; uvria_Fonte_texto **catalogo;
    uvria_EstiloFonte *atual; uvria_ComparadorFonte comparador;
} uvria_EstadoFontes;
UVRIA_LAYOUT32(uvria_EstadoFontes,total,2);
UVRIA_LAYOUT32(uvria_EstadoFontes,catalogo,4);
UVRIA_LAYOUT32(uvria_EstadoFontes,atual,8);
UVRIA_LAYOUT32(uvria_EstadoFontes,comparador,12);
UVRIA_LAYOUT32(uvria_Fonte_texto,proprio,0x14);
UVRIA_LAYOUT32(uvria_EstiloFonte,alinhamento,4);
UVRIA_LAYOUT32(uvria_EstiloFonte,cor,8);
UVRIA_LAYOUT32(uvria_EstiloFonte,escala_x,0x10);
UVRIA_LAYOUT32(uvria_EstiloFonte,shader,0x1c);
#endif
