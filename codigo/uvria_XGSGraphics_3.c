/* Reconhece a placa de vídeo do aparelho e entrega ao OpenGL o formato dos vértices. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint8_t estencil, vertices_do_cliente, tem_mapbuffer, sem_descarte, usa_vbo_dinamico, sem_mipmap, anisotropia, reserva;
    int32_t largura, altura; float tamanho_tela; int32_t nivel_vertices;
} uvria_PlacaVideo_3;
UVRIA_LAYOUT_FIXO(uvria_PlacaVideo_3, nivel_vertices, 0x14);
UVRIA_JOGO(dado_00890800) extern uvria_PlacaVideo_3 uvria_tem_stencil;
UVRIA_JOGO(dado_00890818) extern int32_t uvria_bits_de_estencil;
UVRIA_JOGO(dado_0089081c) extern const char *uvria_identidade_da_placa[3];
UVRIA_JOGO(dado_00890828) extern uint32_t uvria_atributos_ligados[5];
UVRIA_JOGO(iShaderTexLookUps) extern int32_t uvria_iShaderTexLookUps;
UVRIA_JOGO(dado_006cffb8) extern const char *const uvria_nomes_de_placa[20];      /* cinco listas seguidas; cada uma acaba em "" */
UVRIA_JOGO(glGetString) extern const char *uvria_glGetString(uint32_t qual);
UVRIA_JOGO(glGetIntegerv) extern void uvria_glGetIntegerv(uint32_t qual, int32_t *valor);
UVRIA_JOGO(glVertexAttribPointer) extern void uvria_glVertexAttribPointer(uint32_t atributo, int32_t partes, uint32_t tipo, uint8_t normaliza, int32_t passo, const uint8_t *dados);
UVRIA_JOGO(glEnableVertexAttribArray) extern void uvria_glEnableVertexAttribArray(uint32_t atributo);
UVRIA_JOGO(glDisableVertexAttribArray) extern void uvria_glDisableVertexAttribArray(uint32_t atributo);
enum { UVRIA_NOMES_MALI = 0, UVRIA_NOMES_VIVANTE = 2, UVRIA_NOMES_TEGRA = 4, UVRIA_NOMES_ADRENO = 8, UVRIA_NOMES_FABRICANTE = 13 };
enum { UVRIA_NVIDIA = 1, UVRIA_BROADCOM, UVRIA_ARM, UVRIA_QUALCOMM, UVRIA_VIVANTE };
enum { UVRIA_BYTE = 0x1400, UVRIA_BYTE_SEM_SINAL = 0x1401, UVRIA_CURTO = 0x1402, UVRIA_REAL = 0x1406 };

static int32_t procura(const char *texto, int32_t lista)            /* posição do primeiro nome contido no texto, ou o tamanho da lista */
{
    int32_t i = 0;
    while (*uvria_nomes_de_placa[lista + i] && !strstr(texto, uvria_nomes_de_placa[lista + i])) i++;
    return i;
}

/* _Z33XGSGraphicsAndroid_AssessHardwarev @0039d3c4
 * : defeito da original: a lista das Mali não tem o "" do fim e continua na das Vivante.

 *        ret(uvria_glGetString)@0x1f00=texto:NVIDIA~Corporation|NVIDIA~Corporation|Broadcom|ARM|ARM|Qualcomm|Qualcomm|Vivante~Corporation|Vivante~Corporation|Imagination~Technologies|Outra
 *        ret(uvria_glGetString)@0x1f01=texto:NVIDIA~Tegra~3|NVIDIA~Tegra~2|NVIDIA~Tegra|Mali-400~MP|Mali-400|Mali-T604|GC1000~core|GC2000|Adreno~(TM)~320|Adreno~205|Adreno~(TM)~205|Adreno~(TM)~203|Adreno~(TM)~330
 *        ret(uvria_glGetString)@0x1f02=texto:OpenGL~ES~3.0|OpenGL~ES~4.0|OpenGL~ES~2.0 */
void uvria_XGSGraphicsAndroid_AssessHardware(void)
{
    uvria_PlacaVideo_3 *placa = &uvria_tem_stencil;
    int32_t bits_de_profundidade;
    const char *extensoes = uvria_glGetString(0x1f03);
    placa->usa_vbo_dinamico = true;
    placa->vertices_do_cliente = false;
    placa->tem_mapbuffer = strstr(extensoes, "GL_OES_mapbuffer") != 0;
    placa->anisotropia = strstr(extensoes, "GL_EXT_texture_filter_anisotropic") != 0;
    uvria_glGetIntegerv(0xd57, &uvria_bits_de_estencil);
    uvria_glGetIntegerv(0xd56, &bits_de_profundidade);
    uvria_glGetIntegerv(0x8872, &uvria_iShaderTexLookUps);
    placa->nivel_vertices = 2;
    uvria_identidade_da_placa[0] = uvria_glGetString(0x1f00);
    uvria_identidade_da_placa[1] = uvria_glGetString(0x1f01);
    uvria_identidade_da_placa[2] = uvria_glGetString(0x1f02);
    const char *modelo = uvria_identidade_da_placa[1], *versao = uvria_identidade_da_placa[2];
    int32_t fabricante = procura(uvria_identidade_da_placa[0], UVRIA_NOMES_FABRICANTE), qual;
    bool moderna = !strncmp(versao, "OpenGL ES 3.", 12) || !strncmp(versao, "OpenGL ES 4.", 12);

    switch (fabricante) {
    case UVRIA_NVIDIA:
        qual = procura(modelo, UVRIA_NOMES_TEGRA);
        if (qual == 0) placa->nivel_vertices = 2;
        else if (qual == 1) placa->nivel_vertices = 1;
        else if (qual == 2 && !moderna) placa->nivel_vertices = 0;
        break;
    case UVRIA_BROADCOM:
        placa->nivel_vertices = 0;
        placa->tem_mapbuffer = false;
        break;
    case UVRIA_ARM:
        placa->nivel_vertices = procura(modelo, UVRIA_NOMES_MALI) ? 1 : 2;
        break;
    case UVRIA_QUALCOMM:
        qual = procura(modelo, UVRIA_NOMES_ADRENO);
        placa->vertices_do_cliente = true;
        if (qual >= 1 && qual <= 3) {                    /* a família 20x */
            placa->sem_descarte = true;
            placa->nivel_vertices = 0;
            placa->usa_vbo_dinamico = false;
        }
        break;
    case UVRIA_VIVANTE:
        if (procura(modelo, UVRIA_NOMES_VIVANTE)) placa->nivel_vertices = 0;
        else {
            placa->nivel_vertices = 1;
            placa->tem_mapbuffer = false;
            placa->usa_vbo_dinamico = false;
            placa->vertices_do_cliente = true;
        }
        break;
    }
}

typedef struct { uint32_t codigo; int32_t partes; uint32_t tipo; bool normaliza; int32_t bytes; } uvria_FormatoAtributo_3;
static const uvria_FormatoAtributo_3 UVRIA_POSICOES_3[] = {{1, 3, UVRIA_REAL, false, 12}, {2, 3, UVRIA_CURTO, false, 8}, {3, 3, UVRIA_BYTE, false, 4}, {4, 2, UVRIA_REAL, false, 8}, {5, 4, UVRIA_CURTO, false, 8}, {0}};
static const uvria_FormatoAtributo_3 UVRIA_DIRECOES_3[] = {{1, 3, UVRIA_REAL, false, 12}, {2, 3, UVRIA_CURTO, true, 8}, {3, 3, UVRIA_BYTE, true, 4}, {0}};
static const uvria_FormatoAtributo_3 UVRIA_CORES_3[] = {{1, 4, UVRIA_BYTE_SEM_SINAL, true, 4}, {0}};
static const uvria_FormatoAtributo_3 UVRIA_TEXTURAS_3[] = {{1, 2, UVRIA_REAL, false, 8}, {2, 2, UVRIA_CURTO, false, 4}, {0}};
static const struct { const uvria_FormatoAtributo_3 *formatos; uint32_t bit; } UVRIA_ATRIBUTOS_3[6] = {{UVRIA_POSICOES_3, 0}, {UVRIA_DIRECOES_3, 12}, {UVRIA_CORES_3, 4}, {UVRIA_TEXTURAS_3, 8}, {UVRIA_TEXTURAS_3, 8}, {UVRIA_DIRECOES_3, 20}};

static uint32_t campo_do_formato(uint32_t fvf, uint32_t atributo)   /* a segunda textura repete o tipo da primeira */
{
    if (atributo == 4 && (fvf & 0xf000000) != 0x2000000) return 0;
    return fvf & (0xfu << UVRIA_ATRIBUTOS_3[atributo].bit);
}
static const uvria_FormatoAtributo_3 *formato_do_atributo(uint32_t fvf, uint32_t atributo)
{
    uint32_t codigo = campo_do_formato(fvf, atributo) >> UVRIA_ATRIBUTOS_3[atributo].bit;
    const uvria_FormatoAtributo_3 *f = UVRIA_ATRIBUTOS_3[atributo].formatos;
    while (f->codigo && f->codigo != codigo) f++;
    return f;                                                        /* tipo desconhecido: bytes = 0 */
}

/* _Z20XGSGraphics_SetupFVFjPvi @0039df6c
 * : passo -1 = vértices sem folga entre si.
*/
void uvria_XGSGraphics_SetupFVF(uint32_t fvf, const uint8_t *dados, int32_t passo)
{
    if (passo == -1) {
        passo = 0;
        for (uint32_t i = 0; i < 6; i++) passo += formato_do_atributo(fvf, i)->bytes;
    }
    for (uint32_t i = 0; i < 6; i++) {
        uint32_t campo = campo_do_formato(fvf, i);
        const uvria_FormatoAtributo_3 *f = formato_do_atributo(fvf, i);
        if (i && !campo != !uvria_atributos_ligados[i - 1]) (campo ? uvria_glEnableVertexAttribArray : uvria_glDisableVertexAttribArray)(i);
        if (f->codigo) uvria_glVertexAttribPointer(i, f->partes, f->tipo, f->normaliza, passo, dados);
        dados += f->bytes;
        if (i) uvria_atributos_ligados[i - 1] = campo;
    }
}
