/* Remove os fluxos descartáveis do modelo, preservando a malha principal. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t cabecalho[12];void *dados;} uvria_FluxoModelo;
typedef struct {uint8_t cabecalho[0x9c + UVRIA_PONTEIROS(2)];void *dados;} uvria_PlataformaModelo;
typedef struct {void *vt;uint8_t inicio[8];uvria_PlataformaModelo **malhas;uint8_t desconhecido[0x38-0x10];
 uvria_FluxoModelo **fluxos;void **extras;uint8_t separador[0x80-0x40 + UVRIA_PONTEIROS(8)];uint16_t total;} uvria_ModeloRedundante;
UVRIA_LAYOUT32(uvria_ModeloRedundante,fluxos,0x38);
UVRIA_LAYOUT32(uvria_ModeloRedundante,total,0x80);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
/* _Z18StripRedundantDataP9CXGSModelb @00185444
*/
void uvria_StripRedundantData(uvria_ModeloRedundante *m,bool limpar_plataforma)
{
    if(m->extras)for(unsigned i=0;i<m->total;i++){if(m->extras[i])uvria_apaga_vetor(m->extras[i]);m->extras[i]=NULL;}
    if(m->fluxos){
        for(unsigned i=0;i<m->total;i++){
            uvria_FluxoModelo *f=m->fluxos[i];if(!f)continue;
            if(f->dados){uvria_apaga_vetor(f->dados);f=m->fluxos[i];}
            if(f)uvria_apaga(f);
        }
        if(m->fluxos)uvria_apaga_vetor(m->fluxos);
    }
    m->fluxos=NULL;
    if(limpar_plataforma && m->malhas)for(unsigned i=0;i<m->total;i++){
        if(m->malhas[i]->dados)uvria_apaga_vetor(m->malhas[i]->dados);
        m->malhas[i]->dados=NULL;
    }
}
