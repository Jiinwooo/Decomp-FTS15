/* Arquivos de imagem lidos da memória (BMP, JPEG, PNG, PVR, TGA) e a textura que sai deles. */
#ifndef UVRIA_IMAGEM_12_H
#define UVRIA_IMAGEM_12_H
#include "uvria_fts15_tipos.h"

typedef struct {
    uint16_t largura, sobra_x, altura, sobra_y;
    float largura_real, altura_real;
    int32_t niveis, formato;
    uint8_t desconhecido_18[8], estado;
    void *dados;
    uint8_t desconhecido_28[4 + UVRIA_PONTEIROS(1)];
    uint32_t nome;
    uint8_t desconhecido_30[8];
    uint32_t marcas;
    int32_t minimo, maximo;
} uvria_Textura_12;
UVRIA_LAYOUT32(uvria_Textura_12, dados, 0x24);
UVRIA_TAMANHO32(uvria_Textura_12, 0x44);

typedef struct {
    int32_t desconhecido_00, desconhecido_04; intptr_t desconhecido_08; int32_t descartar_niveis;
    bool usa_niveis;
    uint8_t desconhecido_11[7];
    int32_t minimo, maximo;
} uvria_OpcoesTextura_12;
UVRIA_LAYOUT32(uvria_OpcoesTextura_12, minimo, 0x18);

typedef struct uvria_Escritor_12 uvria_Escritor_12;
typedef struct {
    void (*destroi)(uvria_Escritor_12 *este);
    void (*apaga)(uvria_Escritor_12 *este);
    void (*pixel)(uvria_Escritor_12 *este, uint32_t cor, int32_t linha, int32_t coluna);
    uint32_t *(*linha)(uvria_Escritor_12 *este, int32_t linha);
} uvria_VtEscritor_12;
struct uvria_Escritor_12 { const uvria_VtEscritor_12 *vt; };

/* Cabeçalho PVR (versão 2). O deslocamento só existe quando o cabeçalho tem 0x38 bytes. */
typedef struct {
    uint32_t cabecalho;
    int32_t altura, largura, niveis;
    uint32_t marcas, bytes_dados, bits, vermelho, verde, azul, alfa, assinatura, superficies;
    uint16_t sobra_x, sobra_y;
    uint8_t dados[64];
} uvria_ArquivoPvr_12;
UVRIA_LAYOUT32(uvria_ArquivoPvr_12, sobra_x, 0x34);

/* O BMP e o TGA não alinham os números: ficam em metades de 16 bits ou em bytes. */
typedef struct {
    uint8_t assinatura_b, assinatura_m;
    uint16_t desconhecido_02[4], inicio, inicio_alto, bytes_info, bytes_info_alto;
    uint16_t largura, largura_alta, altura, altura_alta, planos, bits, compressao, compressao_alta;
    uint16_t desconhecido_22[6], cores, cores_altas, desconhecido_32[2];
    uint16_t mascara_1, mascara_1_alta, mascara_2, mascara_2_alta, mascara_3, mascara_3_alta;
    uint8_t resto[1214];
} uvria_ArquivoBmp_12;
UVRIA_LAYOUT32(uvria_ArquivoBmp_12, inicio, 0xa);
UVRIA_LAYOUT32(uvria_ArquivoBmp_12, bits, 0x1c);
UVRIA_LAYOUT32(uvria_ArquivoBmp_12, cores, 0x2e);

typedef struct {
    uint8_t bytes_nome, tem_paleta, tipo, inicio_paleta, inicio_paleta_alto, cores, cores_altas, bits_paleta;
    uint16_t origem_x, origem_y, largura, altura;
    uint8_t bits, descricao, resto[1262];
} uvria_ArquivoTga_12;
UVRIA_LAYOUT32(uvria_ArquivoTga_12, origem_x, 8);
UVRIA_LAYOUT32(uvria_ArquivoTga_12, bits, 0x10);

/* libjpeg versão 62, com boolean de um byte. */
typedef struct {
    void *funcoes[5];
    int32_t codigo, parametros[20], nivel_aviso;
    void *avisos; /* long: só o tamanho importa */
    const void *mensagens;
    int32_t ultima_mensagem;
    const void *mensagens_extras;
    int32_t primeira_extra, ultima_extra;
} uvria_ErrosJpeg_12;
UVRIA_TAMANHO32(uvria_ErrosJpeg_12, 0x84);

typedef struct {
    uvria_ErrosJpeg_12 *erros;
    void *memoria, *progresso, *dados_do_cliente;
    uint8_t descomprime;
    int32_t estado;
    void *fonte;
    uint32_t largura, altura;
    int32_t componentes, cores_do_arquivo, cores_da_saida;
    uint32_t escala_num, escala_den;
    double gama;
    uint8_t saida_em_etapas, saida_crua;
    int32_t metodo_dct;
    uint8_t suaviza_cor, suaviza_blocos, usa_paleta;
    int32_t pontilhado;
    uint8_t duas_passadas;
    int32_t cores_desejadas;
    uint8_t paleta_uma, paleta_externa, paleta_duas;
    uint32_t largura_saida, altura_saida;
    int32_t componentes_de_cor, componentes_saida, linhas_por_vez, cores_na_paleta;
    uint8_t **paleta;
    uint32_t linha_saida;
    int32_t varredura_entrada;
    uint32_t faixa_entrada;
    int32_t varredura_saida;
    uint32_t faixa_saida;
    void *precisao_coeficientes, *quantizacao[4], *huffman_dc[4], *huffman_ac[4];
    int32_t precisao;
    void *info_componentes;
    uint8_t progressivo, aritmetico, dc_l[16], dc_u[16], ac_k[16];
    uint32_t reinicio;
    uint8_t tem_jfif, jfif_maior, jfif_menor, unidade;
    uint16_t densidade_x, densidade_y;
    uint8_t tem_adobe, transformacao_adobe, ccir601;
    void *marcadores;
    int32_t amostra_max_h, amostra_max_v, dct_minimo;
    uint32_t faixas;
    uint8_t *limites;
    int32_t componentes_na_varredura;
    void *componentes_atuais[4];
    uint32_t mcus_por_linha, linhas_de_mcu;
    int32_t blocos_no_mcu, membros_do_mcu[10], ss, se, ah, al, marcador_pendente;
    void *modulos[11];
} uvria_LeitorJpeg_12;
UVRIA_LAYOUT32(uvria_LeitorJpeg_12, largura_saida, 0x5c);
UVRIA_LAYOUT32(uvria_LeitorJpeg_12, paleta, 0x74);
UVRIA_TAMANHO32(uvria_LeitorJpeg_12, 0x1b0);
/* O que a libpng devolve: até 256 cores e uma lista de linhas. */
typedef struct { uint8_t vermelho, verde, azul; } uvria_CorPng_12;
typedef struct { uvria_CorPng_12 cores[256]; } uvria_PaletaPng_12;
typedef struct { uint8_t pontos[64]; } uvria_LinhaPng_12;        /* o tamanho verdadeiro é png_get_rowbytes */
typedef struct { const void *atual; } uvria_FontePng_12;
typedef struct { uint32_t palavras[16]; } uvria_ArquivoPng_12;
#endif
