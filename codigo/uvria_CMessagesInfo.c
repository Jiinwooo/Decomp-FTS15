/* Avisos do menu principal: um por vez, no canto de baixo, com endereço que abre ao tocar. */
#include "uvria_CMessagesInfo.h"
#include "uvria_CXmlUtil.h"
#include "uvria_XGSFont.h"
#include "uvria_pontos.h"
int sprintf(char *destino, const char *formato, ...);

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente, uint32_t fundo);
UVRIA_JOGO(_Z29XGSFont_GetTextDimensionsWrap13EFontWrapTypefPKc) extern uvria_MedidasFonte uvria_XGSFont_GetTextDimensionsWrap(int modo, float largura, const char *texto);
UVRIA_JOGO(_Z18XGSFont_PrintWrapfff13EFontWrapTypeffPKcz) extern void uvria_XGSFont_PrintWrapf(float x, float y, int modo, float largura, float altura, const char *formato, ...);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float fator);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x, float y, float largura, float altura, uint32_t cor, bool lisa, float raio, int32_t cantos, float mistura, bool extra, uint32_t cor_extra);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z10XMATH_Wrapiii) extern int uvria_XMATH_Wrap(int valor, int inicio, int fim);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *posicao);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN8CXmlUtil12GetChildNodeE17CXGSXmlReaderNodePKc) extern uvria_CXGSXmlReaderNode uvria_CXmlUtil_GetChildNode(uvria_CXGSXmlReaderNode pai, const char *nome);
UVRIA_JOGO(_ZN8CXmlUtil7GetTextE17CXGSXmlReaderNodePKc) extern const char *uvria_CXmlUtil_GetText_filho(uvria_CXGSXmlReaderNode no, const char *nome);

enum { UVRIA_FONTE_DO_AVISO = 2, UVRIA_QUEBRA_DO_AVISO = 2 };
enum { UVRIA_AVISO_APARECEU = 100, UVRIA_AVISO_SOME = 400, UVRIA_AVISO_ACABOU = 500 };      /* em quadros */

static float largura_do_aviso(void) { return uvria_CContext_s_fViewportWidth * 0.48f; }
static uvria_MedidasFonte mede(const char *texto) { return uvria_XGSFont_GetTextDimensionsWrap(UVRIA_QUEBRA_DO_AVISO, largura_do_aviso(), texto); }

/* _ZN13CMessagesInfo8ShutDownEv @0018f740
*/
void uvria_CMessagesInfo_ShutDown(uvria_CMessagesInfo *este)
{
    if (!este->mensagens) return;
    for (int32_t i = 0; i < este->total; i++) {
        uvria_Mensagem *mensagem = este->mensagens[i].mensagem;
        if (!mensagem) continue;
        for (int32_t p = 0; p < 3; p++) if (mensagem->partes[p].texto) uvria_apaga_vetor(mensagem->partes[p].texto);
        uvria_apaga_vetor(mensagem);
        este->mensagens[i].mensagem = NULL;
    }
    uvria_apaga_vetor(este->mensagens);
    este->mensagens = NULL;
}

/* _ZN13CMessagesInfo21InitialiseTextMessageEv @00191d30 : no canto direito de baixo, uma parte sob a outra
*/
void uvria_CMessagesInfo_InitialiseTextMessage(uvria_CMessagesInfo *este)
{
    uvria_FESU_SetFont(UVRIA_FONTE_DO_AVISO);
    for (int32_t i = 0; i < este->total; i++) {
        uvria_ParteDaMensagem *partes = este->mensagens[i].mensagem->partes;
        int32_t altura = 16, largura = 0;
        for (int32_t p = 0; p < 3; p++) {
            if (!partes[p].texto) continue;
            uvria_MedidasFonte medidas = mede(partes[p].texto);
            altura = (int32_t)((float)altura + medidas.altura);
            if (medidas.largura > (float)largura) largura = (int32_t)medidas.largura;
        }
        float x = (float)(int32_t)(uvria_CContext_s_fViewportWidth - 8.0f - (float)largura - 4.0f);
        int32_t y = (int32_t)(uvria_CContext_s_fViewportHeight - 20.0f - 20.0f - (float)altura - 5.0f);
        for (int32_t p = 0; p < 3; p++) {
            if (!partes[p].texto) continue;
            uvria_MedidasFonte medidas = mede(partes[p].texto);
            partes[p].x = x;
            partes[p].y = (float)y;
            partes[p].largura = (float)(int32_t)medidas.largura;
            partes[p].altura = (float)(int32_t)medidas.altura;
            y = (int32_t)(partes[p].y + partes[p].altura);
        }
    }
    este->tempo = 0;
}

/* _ZN13CMessagesInfo23ProcessHyperLinkTouchesERb @001920c4 : o endereço tocado, ou NULL
*/
const char *uvria_CMessagesInfo_ProcessHyperLinkTouches(uvria_CMessagesInfo *este, bool *segurando)
{
    *segurando = false;
    if (!este->mensagens) return NULL;
    for (int32_t p = 0; p < 3; p++) {
        const uvria_ParteDaMensagem *parte = este->mensagens[este->atual].mensagem->partes + p;
        if (!parte->endereco) continue;
        float x = parte->x, y = parte->y, direita = x + parte->largura, baixo = y + parte->altura;
        uvria_TPoint toque;
        uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&toque);
        if ((float)toque.x < x || (float)toque.x > direita || (float)toque.y < y || (float)toque.y > baixo) continue;
        if (uvria_CFETouchPointer_HeldDown()) *segurando = true;
        if (uvria_CFETouchPointer_Released()) return parte->texto;
    }
    return NULL;
}

/* _ZN13CMessagesInfo14RenderMessagesEv @001922c8
 * Defeito original: o tempo anda uma vez por parte (três por quadro) e a mensagem pode trocar no meio do desenho.
*/
void uvria_CMessagesInfo_RenderMessages(uvria_CMessagesInfo *este)
{
    bool segurando;
    int32_t altura = 0, largura = 0, opacidade = 255;
    if (!este->total) return;
    uvria_FESU_SetFont(UVRIA_FONTE_DO_AVISO);
    uvria_XGSFont_SetAlign(0);
    uvria_CMessagesInfo_ProcessHyperLinkTouches(este, &segurando);
    for (int32_t p = 0; p < 3; p++) {
        const uvria_ParteDaMensagem *parte = este->mensagens[este->atual].mensagem->partes + p;
        if (!parte->texto) continue;
        float altura_da_parte = parte->altura;
        uvria_MedidasFonte medidas = mede(parte->texto);
        altura = (int32_t)((float)altura + altura_da_parte);
        if (medidas.largura > (float)largura) largura = (int32_t)medidas.largura;
    }
    if (este->tempo < UVRIA_AVISO_APARECEU) opacidade = (int32_t)((float)este->tempo / 100.0f * 255.0f);
    else if (este->tempo > UVRIA_AVISO_SOME) opacidade = (int32_t)((float)(este->tempo - UVRIA_AVISO_SOME) / -100.0f * 255.0f + 255.0f);
    const uvria_ParteDaMensagem *primeira = este->mensagens[este->atual].mensagem->partes;
    float x = primeira->x - 8.0f, y = primeira->y - 8.0f;
    uint32_t fundo = uvria_XGSColour_AddPercentileAlpha(0xff0080ff, (float)(opacidade / 3) / 255.0f);
    uvria_FEBU_RoundedBox_coordenadas(x, y, (float)(largura + 16), (float)(altura + 16), fundo, true, 4.0f, 15, 1.0f, false, 0xff000000);
    for (int32_t p = 0; p < 3; p++) {
        const uvria_ParteDaMensagem *partes = este->mensagens[este->atual].mensagem->partes, *parte = partes + p;
        uint32_t cor = (uint32_t)opacidade << 24 | 0xececec;
        if (parte->endereco) cor = uvria_XGSColour_AddPercentileAlpha(0xffffff00, (float)opacidade / 255.0f);
        uvria_XGSFont_SetColour(cor, 0);
        if (segurando && parte->endereco) {
            uint32_t destaque = uvria_XGSColour_AddPercentileAlpha(0xffffff00, 0.3f);
            uvria_FTS2D_DrawRectCol(partes[0].x, parte->y + 2.0f, parte->largura, parte->altura, destaque);
        }
        if (parte->texto) uvria_XGSFont_PrintWrapf(partes[0].x, parte->y, UVRIA_QUEBRA_DO_AVISO, largura_do_aviso(), uvria_CContext_s_fViewportHeight, "%s", parte->texto);
        if (este->tempo < UVRIA_AVISO_ACABOU) { if (!segurando) este->tempo++; }
        else {
            este->tempo = 0;
            if (este->total > 1) este->atual = uvria_XMATH_Wrap(este->atual + 1, 0, este->total);
        }
    }
}

static char *copia_trecho(const char *texto, int32_t tamanho, int32_t cabem)
{
    char *copia = uvria_novo_vetor((uint32_t)cabem, 0, 0);
    memset(copia, 0, (size_t)cabem);
    memcpy(copia, texto, (size_t)tamanho);
    return copia;
}

/* reparte em antes, endereço e depois; o endereço vai até o primeiro espaço */
static uvria_Mensagem *le_mensagem(const char *original)
{
    int32_t tamanho = (int32_t)strlen(original), cabem = tamanho + 1;
    char *texto = uvria_novo_vetor((uint32_t)cabem, 0, 0);
    memcpy(texto, original, (size_t)tamanho);
    texto[tamanho] = 0;
    for (int32_t i = 0; i < tamanho; i++) if (texto[i] == '\n' || texto[i] == '\r') texto[i] = ' ';
    uvria_Mensagem *mensagem = uvria_novo_vetor(sizeof *mensagem, 0, 0);
    memset(mensagem, 0, sizeof *mensagem);
    const char *endereco = strstr(texto, "http://"), *fim = endereco ? strchr(endereco, ' ') : NULL;
    int32_t antes = endereco ? (int32_t)(endereco - texto) : tamanho, ate = fim ? (int32_t)(fim - texto) : tamanho;
    const int32_t cortes[4] = {0, antes, ate, tamanho};
    const bool tem[3] = {endereco != texto, endereco != NULL, fim != NULL};
    for (int32_t p = 0; p < 3; p++) mensagem->partes[p].texto = copia_trecho(texto + cortes[p], tem[p] ? cortes[p + 1] - cortes[p] : 0, cabem);
    for (int32_t p = 0; p < 3; p++) {
        if (tem[p]) continue;
        uvria_apaga_vetor(mensagem->partes[p].texto);
        mensagem->partes[p].texto = NULL;
    }
    uvria_apaga_vetor(texto);
    for (int32_t p = 0; p < 3; p++) mensagem->partes[p].endereco = mensagem->partes[p].texto && strstr(mensagem->partes[p].texto, "http://");
    return mensagem;
}

/* _ZN13CMessagesInfo12LoadMessagesEP17CXGSXmlReaderNode @0018fa64
*/
bool uvria_CMessagesInfo_LoadMessages(uvria_CMessagesInfo *este, const uvria_CXGSXmlReaderNode *raiz)
{
    if (!este->mensagens) {
        char nome[128];
        if (!uvria_CXGSXmlReaderNode_IsValid(raiz)) return false;
        uvria_CXGSXmlReaderNode no = uvria_CXmlUtil_GetChildNode(*raiz, "Messages");
        for (este->total = 0; ; este->total++) {
            sprintf(nome, "Message%i", este->total);
            if (!uvria_CXmlUtil_GetText_filho(no, nome)) break;
        }
        if (!este->total) return true;
        este->mensagens = uvria_novo_vetor((uint32_t)este->total * sizeof *este->mensagens, 0, 0);
        for (int32_t i = 0; ; i++) {
            sprintf(nome, "Message%i", i);
            const char *texto = uvria_CXmlUtil_GetText_filho(no, nome);
            if (!texto) break;
            este->mensagens[i].mensagem = le_mensagem(texto);
        }
    }
    uvria_CMessagesInfo_InitialiseTextMessage(este);
    return true;
}
