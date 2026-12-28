/* Leitor de modelos: um quadro da animação de um ajudante. */
#include "uvria_pontos.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
/* Ajudante do modelo: três listas com um item por quadro da animação. */
typedef struct { float v; } uvria_NumeroXGM_3;
typedef struct { float v[4]; } uvria_Quatro_XGM_3;
typedef struct {
    uint8_t desconhecido_00[0x40];
    uint32_t quadros, desconhecido_44;
    uvria_CXGSVector32 *posicoes;                                       /* 0x48 */
    uvria_Quatro_XGM_3 *giros;
    uvria_CXGSVector32 *escalas;
    uint32_t desconhecido_54;
} uvria_AjudanteXGM_3;
UVRIA_LAYOUT32(uvria_AjudanteXGM_3, posicoes, 0x48);
UVRIA_TAMANHO32(uvria_AjudanteXGM_3, 0x58);
typedef struct { uint16_t quadro; bool tem_posicao, tem_giro, tem_escala; uint8_t desconhecido_05[3]; } uvria_QuadroXGM_3;
UVRIA_TAMANHO_FIXO(uvria_QuadroXGM_3, 8);
typedef struct uvria_ArquivoXGM_3 uvria_ArquivoXGM_3;
typedef struct {
    void *destrutores[2];
    int64_t (*Read)(uvria_ArquivoXGM_3 *, void *destino, int64_t bytes);
    void *Write, *posicao;
    int64_t (*buscar)(uvria_ArquivoXGM_3 *, int64_t, int);
} uvria_ArquivoXGM_vt_3;
struct uvria_ArquivoXGM_3 { const uvria_ArquivoXGM_vt_3 *vt; };
typedef struct { int32_t versao; uvria_ArquivoXGM_3 *arquivo; } uvria_LeitorAjudante_3;

/* new[] com a proteção do compilador: conta que não cabe em 32 bits vira -1. */
static inline uvria_NumeroXGM_3 *lista_zerada(uint32_t floats)
{
    uvria_NumeroXGM_3 *lista = uvria_novo_vetor(floats > UINT32_MAX / 4 ? UINT32_MAX : floats * 4, 0, 0);
    memset(lista, 0, floats * 4);
    return lista;
}
/* Quadro além do fim da animação é pulado, não é erro. */
static inline bool le_quadro(uvria_ArquivoXGM_3 *arquivo, void *destino, uint32_t bytes, bool cabe)
{
    if (cabe) return arquivo->vt->Read(arquivo, destino, bytes) == bytes;
    return arquivo->vt->buscar(arquivo, bytes, 1) >= 0;
}

/* _ZN14CXGS_XGMLoader18LoadHelperBlock_01EP10TXGSHelper @0038d53c
*/
bool uvria_CXGS_XGMLoader_LoadHelperBlock_01(uvria_LeitorAjudante_3 *este, uvria_AjudanteXGM_3 *ajudante)
{
    uvria_QuadroXGM_3 q;
    uvria_ArquivoXGM_3 *arquivo = este->arquivo;
    if (arquivo->vt->Read(arquivo, &q, sizeof q) != sizeof q) return false;
    if (q.tem_posicao) {
        if (!ajudante->posicoes) ajudante->posicoes = (uvria_CXGSVector32 *)lista_zerada(ajudante->quadros * 3);
        if (!le_quadro(este->arquivo, &ajudante->posicoes[q.quadro], sizeof *ajudante->posicoes, q.quadro < ajudante->quadros)) return false;
    }
    if (q.tem_giro) {
        if (!ajudante->giros) ajudante->giros = (uvria_Quatro_XGM_3 *)lista_zerada(ajudante->quadros * 4);
        if (!le_quadro(este->arquivo, &ajudante->giros[q.quadro], sizeof *ajudante->giros, q.quadro < ajudante->quadros)) return false;
    }
    if (q.tem_escala) {
        if (!ajudante->escalas) ajudante->escalas = (uvria_CXGSVector32 *)lista_zerada(ajudante->quadros * 3);
        if (!le_quadro(este->arquivo, &ajudante->escalas[q.quadro], sizeof *ajudante->escalas, q.quadro < ajudante->quadros)) return false;
    }
    return true;
}
