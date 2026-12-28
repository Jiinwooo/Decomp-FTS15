/* Estádio: varredura das pastas de modelos, que monta o catálogo de arquibancadas. */
#include "uvria_CGfxEnv_3.h"
#define UVRIA_CATALOGO_DECORACAO 5
#define UVRIA_MAX_OPCOES 128

/* A mesma tabela fixa, com o nome do arquivo em palavras de quatro letras. */
typedef struct {
    uint32_t tipo, nome_0, nome_1, nome_2, nome_3, nome_4[4]; uint8_t desconhecido_24[0x44 - 0x24];
    int32_t ordem, capacidade; bool na_loja, ao_sol; uint8_t desconhecido_4e[6];
} uvria_DescricaoPalavras_3;
UVRIA_TAMANHO_FIXO(uvria_DescricaoPalavras_3, 0x54);

typedef struct uvria_PercorrePasta_3 uvria_PercorrePasta_3;
typedef struct {
    void *(*destroi)(uvria_PercorrePasta_3 *);
    void (*destroi_e_apaga)(uvria_PercorrePasta_3 *);
    int32_t (*Valido)(uvria_PercorrePasta_3 *);
    int32_t (*Pasta)(uvria_PercorrePasta_3 *);
    void *posicao_4;
    char *(*Nome)(uvria_PercorrePasta_3 *);
    int32_t (*Proximo)(uvria_PercorrePasta_3 *);
} uvria_PercorrePasta_3_vt;
struct uvria_PercorrePasta_3 { const uvria_PercorrePasta_3_vt *vt; };
typedef struct uvria_SistemaEnv_3 uvria_SistemaEnv_3;
typedef struct { void *posicoes[7]; int32_t (*Percorre)(uvria_SistemaEnv_3 *, const char *pasta, uvria_PercorrePasta_3 **saida); } uvria_SistemaEnv_3_vt;
struct uvria_SistemaEnv_3 { const uvria_SistemaEnv_3_vt *vt; };

UVRIA_JOGO(_ZN7CGfxEnv22ms_bDirectoriesScannedE) extern bool uvria_CGfxEnv_diretorios_lidos;
UVRIA_JOGO(_ZN7CGfxEnv22ms_pConstructionModelsE) extern uvria_DescricaoEnv_3 *uvria_CGfxEnv_obras[UVRIA_CATALOGOS];
UVRIA_JOGO(_ZN7CGfxEnv19ms_tAvailableModelsE) extern uvria_CatalogoEnv_3 uvria_CGfxEnv_catalogos[UVRIA_CATALOGOS];
UVRIA_JOGO(dado_006c006c) extern uvria_DescricaoPalavras_3 uvria_descricoes_env[UVRIA_DESCRICOES];
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_SistemaEnv_3 *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN7CGfxEnv26GetSectionTypeFromFileNameEPKc) extern int uvria_CGfxEnv_GetSectionTypeFromFileName(const char *nome);
UVRIA_JOGO(_Z6strlwrPc) extern char *uvria_strlwr(char *texto);
UVRIA_JOGO(sscanf) extern int uvria_sscanf(const char *texto, const char *formato, ...);

static int32_t catalogo_do_arquivo(const char *arquivo)
{
    int32_t pelo_nome = uvria_CGfxEnv_GetSectionTypeFromFileName(arquivo);
    if (strstr(arquivo, "corner")) return 0;
    if (strstr(arquivo, "end")) return 1;
    if (strstr(arquivo, "side")) return 2;
    if (strstr(arquivo, "exterior")) return 3;
    if (strstr(arquivo, "surround")) return 4;
    return pelo_nome;
}

static uvria_DescricaoEnv_3 *descricao_do_arquivo(const char *arquivo)
{
    for (int32_t i = 0; i < UVRIA_DESCRICOES; i++) {
        uvria_DescricaoEnv_3 *descricao = (uvria_DescricaoEnv_3 *)&uvria_descricoes_env[i];
        if (!strcmp(arquivo, descricao->nome)) return descricao;
    }
    return NULL;
}

static void cataloga_estadio(char *arquivo)
{
    uvria_strlwr(arquivo);
    if (!strstr(arquivo, ".xgm")) return;
    int32_t qual = catalogo_do_arquivo(arquivo);
    if (qual == -1) return;
    uvria_CatalogoEnv_3 *catalogo = &uvria_CGfxEnv_catalogos[qual];
    if (catalogo->total >= UVRIA_MAX_OPCOES) return;
    uvria_OpcaoEnv_3 *opcao = &catalogo->opcoes[catalogo->total];
    strcpy(opcao->nome, uvria_strlwr(arquivo));
    opcao->descricao = descricao_do_arquivo(opcao->nome);
    opcao->capacidade = opcao->descricao ? opcao->descricao->capacidade : -1;
    if (!uvria_CGfxEnv_obras[qual] && opcao->descricao && strstr(opcao->descricao->nome, "construction")) uvria_CGfxEnv_obras[qual] = opcao->descricao;
    catalogo->total++;
}

static void cataloga_decoracao(char *arquivo)
{
    uvria_CatalogoEnv_3 *catalogo = &uvria_CGfxEnv_catalogos[UVRIA_CATALOGO_DECORACAO];
    if ((!strstr(arquivo, ".xgm") && !strstr(arquivo, ".XGM")) || catalogo->total >= UVRIA_MAX_OPCOES) return;
    strcpy(catalogo->opcoes[catalogo->total].nome, uvria_strlwr(arquivo));
    catalogo->total++;
}

static void varre_pasta(const char *pasta, void (*cataloga)(char *))
{
    uvria_PercorrePasta_3 *item = NULL;
    uvria_SistemaEnv_3 *sistema = uvria_CXGSFileSystem_FindFileSystem("PKG");
    sistema->vt->Percorre(sistema, pasta, &item);
    if (item->vt->Valido(item) == 1) {
        do {
            if (!item->vt->Pasta(item)) cataloga(item->vt->Nome(item));
        } while (!item->vt->Proximo(item) && item->vt->Valido(item));
    }
    if (item) item->vt->destroi_e_apaga(item);
}

static uvria_EstiloSecao_3 *estilo_da_letra(uvria_CatalogoEnv_3 *catalogo, char letra)
{
    int32_t i = 0;
    while (i < catalogo->total_estilos && catalogo->estilos[i].letra != letra) i++;
    if (i >= catalogo->total_estilos) i = catalogo->total_estilos++;
    catalogo->estilos[i].letra = letra;
    return &catalogo->estilos[i];
}

static uvria_NumeroSecao_3 *numero_do_estilo(uvria_EstiloSecao_3 *estilo, int32_t numero)
{
    int32_t i = 0;
    while (i < estilo->quantos && estilo->numeros[i].numero != numero) i++;
    if (i >= estilo->quantos) i = estilo->quantos++;
    estilo->numeros[i].numero = numero;
    return &estilo->numeros[i];
}

/* O nome do arquivo é "peça_letra_número_variante.xgm". */
static void agrupa_estilos(uvria_CatalogoEnv_3 *catalogo, char *peca, char *letra, int32_t *numero, char *variante)
{
    memset(&catalogo->total_estilos, 0, sizeof catalogo->total_estilos + sizeof catalogo->estilos);
    for (int32_t i = 0; i < catalogo->total; i++) {
        const char *nome = catalogo->opcoes[i].nome;
        char texto[68];
        uint32_t letras = strlen(nome);
        for (uint32_t j = 0; j < letras; j++) texto[j] = nome[j] == '_' ? ' ' : nome[j];
        texto[letras] = '\0';
        uvria_sscanf(texto, "%s %c %i %c.xgm", peca, letra, numero, variante);
        uvria_NumeroSecao_3 *grupo = numero_do_estilo(estilo_da_letra(catalogo, *letra), *numero);
        grupo->letras[grupo->quantas++] = *variante;
    }
}

static void ordena_por_capacidade(uvria_CatalogoEnv_3 *catalogo)
{
    for (int32_t i = 1; i < catalogo->total; i++) {
        uvria_OpcaoEnv_3 atual = catalogo->opcoes[i];
        int32_t j = i;
        for (; j > 0 && catalogo->opcoes[j - 1].descricao->capacidade > atual.descricao->capacidade; j--) catalogo->opcoes[j] = catalogo->opcoes[j - 1];
        catalogo->opcoes[j] = atual;
    }
}

static void fecha_catalogo(int32_t qual)
{
    uvria_CatalogoEnv_3 *catalogo = &uvria_CGfxEnv_catalogos[qual];
    ordena_por_capacidade(catalogo);
    for (int32_t i = 0, ordem = 0; i < catalogo->total; i++)
        if (catalogo->opcoes[i].descricao->na_loja) catalogo->opcoes[i].descricao->ordem = ordem++;
    for (int32_t i = 0; i < catalogo->total; i++) {
        catalogo->menor_capacidade = catalogo->opcoes[i].capacidade;
        if (catalogo->menor_capacidade) break;
    }
    catalogo->maior_capacidade = catalogo->total ? catalogo->opcoes[catalogo->total - 1].capacidade : uvria_CGfxEnv_catalogos[qual - 1].menor_capacidade;
}

/* _ZN7CGfxEnv26ScanStadiumModelsDirectoryEv @00162f8c
 * : defeito da original: num catálogo vazio, a maior capacidade é lida antes do começo da lista, onde fica a menor do catálogo anterior.
 * : um arquivo sem descrição derruba a original logo depois, no fecha_catalogo, então esse caminho nunca termina.

 *        ret(vt.Valido)=! ret(vt.Pasta)=! ret(vt.Proximo)=! ret(vt.Nome)=! ret(vt.destroi_e_apaga)=! ret(vt.Valido))=1,1,1,0 ret(vt.Pasta))=0,0,1 ret(vt.Proximo))=0,0,1
 *        ret(vt.Nome))=texto:corner_a_1_b.xgm|end_b_2_a.xgm|side_c_1_a.xgm|exterior_a.xgm|surround_1.xgm|a_1.xgm|b.XGM|leia.txt ret(uvria_CGfxEnv_GetSectionTypeFromFileName)=-1..5 ret(uvria_strlwr)=texto:construction|construction|constructio
 *        uvria_CGfxEnv_catalogos.total=0,0,1,1,2,2,3,4,127,128 uvria_CGfxEnv_catalogos.opcoes.nome=0,95,97,98 uvria_CGfxEnv_catalogos.opcoes.descricao=! uvria_CGfxEnv_catalogos.opcoes.capacidade=0,0,1,5000 capacidade=0..9
 *        uvria_descricoes_env.nome_0=0x736e6f63 uvria_descricoes_env.nome_1=0x63757274 uvria_descricoes_env.nome_2=0x6e6f6974,0x006f6974 uvria_descricoes_env.nome_3=0 */
void uvria_CGfxEnv_ScanStadiumModelsDirectory(void)
{
    if (uvria_CGfxEnv_diretorios_lidos) return;
    memset(uvria_CGfxEnv_obras, 0, sizeof uvria_CGfxEnv_obras);
    varre_pasta("PKG:/Data/env/stadium/", cataloga_estadio);
    varre_pasta("PKG:/Data/env/dressing/", cataloga_decoracao);
    char peca[64], letra, variante;
    int32_t numero;
    for (int32_t i = 0; i < 3; i++) agrupa_estilos(&uvria_CGfxEnv_catalogos[i], peca, &letra, &numero, &variante);
    for (int32_t i = 0; i < UVRIA_CATALOGO_DECORACAO; i++) fecha_catalogo(i);
    uvria_CGfxEnv_diretorios_lidos = true;
}
