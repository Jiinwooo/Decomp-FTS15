/* Animação: entrega ao modelo a lista de quadros e a hierarquia guardadas na animação. */
#include "uvria_CXGSAnim_3.h"
typedef struct {
    uint8_t desconhecido_00[0x38 + UVRIA_PONTEIROS(2)]; uvria_CabecalhoAnim_3 **animacoes; uint8_t desconhecido_3c[4 + UVRIA_PONTEIROS(1)]; int32_t duracao; float inverso; /* 0x38 */
    bool um_por_quadro; uint8_t desconhecido_49[3]; int32_t escala, quadros_por_segundo, quadros; float quadro;     /* 0x48 */
    uint8_t desconhecido_5c[0xc + UVRIA_PONTEIROS(3)]; bool dono_animacoes; uint8_t desconhecido_69[7 + UVRIA_PONTEIROS(1)];
    uvria_HierarquiaAnim_3 **hierarquia; void *mistura; uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)]; uint16_t malhas;                /* 0x70 */
} uvria_ModeloAnim_3;
UVRIA_LAYOUT32(uvria_ModeloAnim_3, quadro, 0x58);
UVRIA_LAYOUT32(uvria_ModeloAnim_3, hierarquia, 0x70);
UVRIA_LAYOUT32(uvria_ModeloAnim_3, malhas, 0x80);
typedef struct { uvria_ModeloAnim_3 *modelo; } uvria_CXGSAnim_3;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

static void solta(void *memoria) { if (memoria) uvria_apaga_vetor(memoria); }

static void solta_osso(const uvria_OssoAnim_3 *osso)
{
    for (int32_t i = 0; i < 4; i++) solta(osso->indices[i]);
    solta(osso->posicoes);
    solta(osso->rotacoes);
    solta(osso->escalas);
    solta(osso->amostra);
}

static void solta_animacoes(const uvria_ModeloAnim_3 *modelo)
{
    if (!modelo->animacoes) return;
    for (int32_t i = 0; i < modelo->malhas; i++) {
        uvria_CabecalhoAnim_3 *cabecalho = modelo->animacoes[i];
        if (!cabecalho) continue;
        if (cabecalho->tipo == 2 || cabecalho->tipo == 3) {
            if (!cabecalho->ossos) solta_osso(cabecalho->lista);
            for (int32_t j = 0; j < cabecalho->ossos; j++) solta_osso(&cabecalho->lista[j]);
        }
        solta(cabecalho->lista);
        uvria_apaga(cabecalho);
    }
    uvria_apaga_vetor(modelo->animacoes);
}

static void solta_hierarquia(const uvria_ModeloAnim_3 *modelo)
{
    if (!modelo->hierarquia) return;
    for (int32_t i = 0; i < modelo->malhas; i++) {
        if (!modelo->hierarquia[i]) continue;
        solta(modelo->hierarquia[i]->nos);
        uvria_apaga(modelo->hierarquia[i]);
    }
    uvria_apaga_vetor(modelo->hierarquia);
}

/* _ZN8CXGSAnim11AssignToXGSEP9CXGSModel @003913dc
*/
int uvria_CXGSAnim_AssignToXGS(uvria_CXGSAnim_3 *este, uvria_ModeloAnim_3 *modelo)
{
    const uvria_ModeloAnim_3 *origem = este->modelo;
    if (!origem) return 2;
    if (modelo->dono_animacoes) {
        solta_animacoes(modelo);
        solta_hierarquia(modelo);
    }
    modelo->mistura = NULL;
    modelo->animacoes = origem->animacoes;
    modelo->hierarquia = origem->hierarquia;
    modelo->quadro = -1.0f;
    modelo->quadros = origem->quadros;
    modelo->duracao = origem->duracao;
    modelo->inverso = origem->inverso;
    modelo->escala = origem->escala;
    modelo->quadros_por_segundo = origem->quadros_por_segundo;
    modelo->dono_animacoes = false;
    const uvria_CabecalhoAnim_3 *primeiro = modelo->inverso == 1.0f && modelo->animacoes ? modelo->animacoes[0] : NULL;
    if (primeiro && (primeiro->tipo == 1 || primeiro->tipo == 4)) modelo->um_por_quadro = true;
    return 0;
}
