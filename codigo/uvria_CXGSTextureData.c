/* Dados de imagem e escolha do escritor normal ou com descarte de níveis mip. */
#include "uvria_fts15_tipos.h"
typedef struct { uint16_t largura,largura_original,altura,altura_original; } uvria_DadosTextura_escritor;
typedef struct uvria_EscritorTextura uvria_EscritorTextura;
typedef struct {
    uvria_EscritorTextura *(*destroi)(uvria_EscritorTextura *);
    void (*destroi_e_apaga)(uvria_EscritorTextura *);
    void (*define_pixel)(uvria_EscritorTextura *, uint32_t, int32_t, int32_t);
    uint32_t *(*linha)(uvria_EscritorTextura *,int32_t);
    uvria_DadosTextura_escritor *(*finaliza)(uvria_EscritorTextura *);
} uvria_VtEscritorTextura;
struct uvria_EscritorTextura { const uvria_VtEscritorTextura *vt; uvria_DadosTextura_escritor *dados; };
UVRIA_TAMANHO32(uvria_EscritorTextura,8);

/* _ZN15CXGSTextureData20ReleaseTextureWriterEP17CXGSTextureWriter @003ce9b4 : o teste de nulo após a primeira chamada virtual não tem caminho válido. */
uvria_DadosTextura_escritor *uvria_CXGSTextureData_ReleaseTextureWriter(uvria_EscritorTextura *escritor)
{
    uvria_DadosTextura_escritor *dados=escritor->vt->finaliza(escritor);
    if (escritor) escritor->vt->destroi_e_apaga(escritor);
    return dados;
}
