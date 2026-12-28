/* Texto guardado em triângulos: seis vértices por letra, agrupados pela página de textura. */
#include "uvria_CXGSFont2D_3.h"
typedef struct { float x, y; uint32_t cor; float u, v; } uvria_VerticeLetra_3;
typedef struct { int32_t inicio, letras, material; } uvria_LoteLetras_3;
typedef struct {
    const void *const *vt;
    uvria_Fonte_3 *fonte;
    int32_t letras, paginas;
    uvria_LoteLetras_3 *lotes;
    uvria_VerticeLetra_3 *vertices;
} uvria_BufferLetras_3;
UVRIA_TAMANHO_FIXO(uvria_VerticeLetra_3, 20);
UVRIA_LAYOUT32(uvria_BufferLetras_3, vertices, 0x14);
UVRIA_JOGO(_ZTV16CXGSFontBuffer2D) extern const void *const uvria_vt_CXGSFontBuffer2D[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z36XGS2D_AdjustTexturedVertsForViewportP19CXGS2D_TexturedVerti) extern void uvria_XGS2D_AdjustTexturedVertsForViewport(uvria_VerticeLetra_3 *vertices, int32_t total);
extern float cosf(float); extern float sinf(float);

static inline uint32_t bytes_de(uint32_t quantos, uint32_t tamanho)
{
    uint64_t bytes = (uint64_t)quantos * tamanho;
    return bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes;
}

/* _ZN16CXGSFontBuffer2DC1EP10TXGSStringffff @00396670
*/
uvria_BufferLetras_3 *uvria_CXGSFontBuffer2D_cria(uvria_BufferLetras_3 *este, const uvria_Texto_3 *texto, float angulo, float centro_x, float centro_y, float desloc_u)
{
    static const float canto_x[6] = {0, 0, 1, 1, 0, 1}, canto_y[6] = {1, 0, 0, 1, 1, 0};
    este->vt = &uvria_vt_CXGSFontBuffer2D[2];
    este->fonte = texto->fonte;
    este->letras = 0;
    este->paginas = este->fonte->paginas;
    este->lotes = uvria_novo_vetor(bytes_de((uint32_t)este->paginas, sizeof *este->lotes), 0, 0);
    for (int i = 0; i < este->paginas; i++) este->lotes[i] = (uvria_LoteLetras_3){0, 0, -1};
    for (; texto->letras[este->letras].glifo; este->letras++) {
        int pagina = texto->letras[este->letras].glifo->pagina;
        if (pagina < este->paginas - 1) este->lotes[pagina + 1].inicio += 6;
    }
    este->vertices = uvria_novo_vetor(bytes_de((uint32_t)este->letras * 6u, sizeof *este->vertices), 0, 0);
    for (int i = 0; i < este->letras; i++) {
        const uvria_LugarLetra_3 *lugar = &texto->letras[i];
        const uvria_Glifo_3 *g = lugar->glifo;
        float x = lugar->x + g->desloc_x * texto->escala_x, y = lugar->y + g->desloc_y * texto->escala_y;
        float largura = texto->escala_x * (g->largura - g->desloc_x), altura = texto->escala_y * g->altura;
        uvria_LoteLetras_3 *lote = &este->lotes[g->pagina];
        uvria_VerticeLetra_3 *v = &este->vertices[lote->inicio + lote->letras * 6];
        for (int k = 0; k < 6; k++) {
            v[k].cor = texto->cor;
            v[k].u = g->u + canto_x[k] * g->du;
            if (g->especial) v[k].u += desloc_u;
            v[k].v = g->v + canto_y[k] * g->dv;
            v[k].x = x + largura * canto_x[k];
            v[k].y = y + altura * canto_y[k];
        }
        if (angulo != 0.0f) {
            float c = cosf(angulo), s = sinf(angulo);
            for (int k = 0; k < 6; k++) {
                float dx = v[k].x - centro_x, dy = v[k].y - centro_y;
                v[k].x = (c * dx - s * dy) + centro_x;
                v[k].y = (s * dx + c * dy) + centro_y;
            }
        }
        if (!g->especial && este->fonte->tem_material) este->lotes[g->pagina].material = texto->material;
        este->lotes[g->pagina].letras++;
    }
    uvria_XGS2D_AdjustTexturedVertsForViewport(este->vertices, este->letras * 6);
    return este;
}
