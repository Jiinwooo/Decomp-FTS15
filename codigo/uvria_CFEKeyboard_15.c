/* Teclado dos menus: desenho das teclas e do campo de texto. */
#include "uvria_CFEKeyboard_15.h"
#include "uvria_pontos.h"
#include "uvria_CFEButton.h"

typedef struct uvria_JNIEnv_15 uvria_JNIEnv_15;
typedef struct {                /* tabela do JNI, só o que se usa aqui */
    void *antes_da_classe[6];
    void *(*FindClass)(uvria_JNIEnv_15 *, const char *);
    void *antes_do_metodo[106];
    void *(*GetStaticMethodID)(uvria_JNIEnv_15 *, void *, const char *, const char *);
    void *antes_do_texto[55];
    const char *(*GetStringUTFChars)(uvria_JNIEnv_15 *, void *, uint8_t *copia);
} uvria_JNI_vt_15;
UVRIA_LAYOUT32(uvria_JNI_vt_15, GetStaticMethodID, 0x1c4);
UVRIA_LAYOUT32(uvria_JNI_vt_15, GetStringUTFChars, 0x2a4);
struct uvria_JNIEnv_15 { const uvria_JNI_vt_15 *vt; };

enum { TECLA_MAIUSCULA, TECLA_PRENDE, TECLA_SIMBOLOS, TECLA_APAGA, TECLA_ESPACO, TECLA_ESCONDE, ESPECIAIS, POR_CONJUNTO = 40, TOTAL_TECLAS = 46, NENHUMA_TECLA = TOTAL_TECLAS };
enum { MINUSCULAS, MAIUSCULAS, SIMBOLOS };       /* conjunto */
UVRIA_JOGO(dado_00606b08) extern const uint8_t uvria_letras_do_teclado[3][POR_CONJUNTO];
UVRIA_JOGO(dado_00606b80) extern const int32_t uvria_textos_das_teclas[ESPECIAIS];
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN11CFEKeyboard10GetKeyRectEhP5TRectb) extern void uvria_CFEKeyboard_GetKeyRect(uvria_CFEKeyboard_15 *este, uint8_t tecla, uvria_TRect *r, bool ampliada);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z13FEBU_PanelBox5TRectjbjb) extern void uvria_FEBU_PanelBox(uvria_TRect caixa, uint32_t cor, bool gradiente, uint32_t borda, bool extra);
UVRIA_JOGO(_Z22FTS2D_DrawUnfilledRectffffjfff) extern void uvria_FTS2D_DrawUnfilledRect(float x, float y, float w, float h, uint32_t cor, float angulo, float px, float py);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern bool uvria_UnicodeToUTF8(char *destino, const uvria_letra *origem, uint32_t capacidade);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float x, float y, const char *formato, ...);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN16CFELoadingDialog9GetActiveEv) extern bool uvria_CFELoadingDialog_GetActive(void);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool gradiente, uint32_t borda, bool extra);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(void *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(void *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void *uvria_CFEButton_cria(void *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(void *este, const uvria_letra *texto, float x, float y, float w, float h, uint32_t cor, bool flag1, bool flag2);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv_15 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(void *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void * uvria__JNIEnv_CallStaticObjectMethod(void *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern int32_t uvria_UTF8ToUnicode(uvria_letra *destino, const char *origem, uint32_t limite);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(void *este);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(void *este);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_ZN11CFEKeyboard21RecalculateRowOffsetsEv) extern void uvria_CFEKeyboard_RecalculateRowOffsets(void *este);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);

static uint32_t com_alfa(uint32_t cor)
{
    return uvria_XGSColour_AddPercentileAlpha(cor, uvria_CFEComponent_s_fAlpha_General);
}

/* _ZN11CFEKeyboard9RenderKeyEhb @001ed6ec : o texto da tecla vai como formato, por isso o '%' entra dobrado
*/
void uvria_CFEKeyboard_RenderKey(uvria_CFEKeyboard_15 *este, uint8_t tecla, bool apertada)
{
    if (tecla <= TECLA_PRENDE && !este->tem_maiusculas) return;
    if (tecla == TECLA_SIMBOLOS && !este->tem_simbolos) return;
    uvria_letra texto[32];
    if (tecla < ESPECIAIS)
        uvria_xsnprintf(texto, 32, u"%s", uvria_FTSstring(tecla == TECLA_SIMBOLOS && este->conjunto == SIMBOLOS ? 0x3c3 : uvria_textos_das_teclas[tecla]));
    else {
        const uint8_t letra = uvria_letras_do_teclado[este->conjunto][tecla - ESPECIAIS];
        if (!letra) return;
        uvria_xsnprintf(texto, 32, u"%c", letra);
        if (texto[0] == '%') uvria_xsnprintf(texto, 32, u"%c%c", letra, letra);
    }
    const bool ampliada = apertada && tecla >= ESPECIAIS, porcento = texto[0] == '%';
    uvria_TRect r;
    uvria_CFEKeyboard_GetKeyRect(este, tecla, &r, ampliada);
    uvria_FEBU_PanelBox(r, 0xff000000, 0, 15, 1);
    uvria_FTS2D_DrawUnfilledRect(r.x, r.y, r.largura, r.altura, UINT32_MAX, 0.0f, -999999.0f, -999999.0f);
    uvria_XGSFont_SetColour(com_alfa(tecla < ESPECIAIS && apertada ? 0xff404040 : UINT32_MAX), 0);
    uvria_CXGSVector32x2 medida = porcento ? uvria_XGSFont_GetUnicodeTextDimensionsf(u"-") : uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    uvria_FESU_SetFontScale(ampliada ? 2.5f : 1.2f, -1.0f);
    if (texto[0] == '%') {
        char simples[16];
        uvria_UnicodeToUTF8(simples, texto, 16);
        if (ampliada) uvria_XGSFont_Printf(r.x + r.largura * 0.25f + 2.0f, r.y - 2.0f, simples);
        else uvria_XGSFont_Printf(r.x + r.largura * 0.5f, r.y + (r.altura - medida.y) * 0.5f, simples);
        return;
    }
    if (medida.x + 4.0f > r.largura) {
        uvria_FESU_SetFontScaleForWidth(texto, (int32_t)r.largura, -1.0f);
        medida = uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    }
    uvria_XGSFont_PrintfUnicode(r.x + r.largura * 0.5f - 1.0f, ampliada ? r.y - 2.0f : r.y + (r.altura - medida.y) * 0.5f + 1.0f, u"%s", texto);
}

/* texto como aparece no campo: senha vira asteriscos menos a última letra; no resto o '%' sai dobrado, porque o texto vai como formato */
static void monta_campo(const uvria_CFEKeyboard_15 *este, uvria_letra campo[1026])
{
    if (!este->senha) {
        uvria_xstrlcpy(campo, u"", 1026);
        const int32_t letras = uvria_xstrlen(este->texto);
        for (int32_t i = 0; i < letras; ++i) {
            int32_t fim = uvria_xstrlen(campo);
            campo[fim++] = este->texto[i];
            if (este->texto[i] == '%') campo[fim++] = '%';
            campo[fim] = 0;
        }
        return;
    }
    if (uvria_xstrlen(este->texto) < 1) campo[0] = 0;
    else if (uvria_xstrlen(este->texto) == 1) uvria_xsnprintf(campo, 1026, u"%s", este->texto);
    else {
        uvria_letra estrelas[512];
        if (uvria_xstrlen(este->texto) != 1) {
            int32_t i = 0;
            do uvria_xsnprintf(&estrelas[i], 512 - i, u"*");
            while ((uint32_t)++i < (uint32_t)uvria_xstrlen(este->texto) - 1);
        }
        uvria_xsnprintf(campo, 1026, u"%s%s", estrelas, &este->texto[uvria_xstrlen(este->texto) - 1]);
    }
}

/* _ZN11CFEKeyboard6RenderEv @001ecfb8

 * ret(uvria_CFEComponent_IsOnScreen)=0,1,1,1,1 este.tecla=0..50 este.componente.vt=! este.componente.vt.Render=! este.componente=0,1,1 ret(uvria_xstrlen)=0..6 */
void uvria_CFEKeyboard_Render(uvria_CFEKeyboard_15 *este)
{
    enum { CABE = 420, PAUSA = 3000 };
    const float meio = uvria_CFEComponent_GetDrawX(&este->peca);
    const float esquerda = meio + uvria_CFEComponent_GetDrawW(&este->peca) * -0.5f;
    const float alto = uvria_CFEComponent_GetDrawY(&este->peca), largura = uvria_CFEComponent_GetDrawW(&este->peca);
    uvria_XMATH_SetupRect(&este->caixa, esquerda, alto, largura, uvria_CFEComponent_GetDrawH(&este->peca));
    if (uvria_CFEComponent_s_fTransitionTime != 0.0f) este->mostra_campo = false;
    else if (este->sempre_mostra || (!uvria_CMessageBoxHandler_GetActive() && !uvria_CFELoadingDialog_GetActive())) este->mostra_campo = true;
    if (este->mostra_campo) uvria_FEBU_PanelBox_coordenadas(este->caixa.x, este->caixa.y, este->caixa.largura, este->caixa.altura, 0xff303030, 0, 15, 1);
    if (!uvria_CFEComponent_IsOnScreen(&este->peca)) return;

    int32_t apertada = -1;
    if (este->mostra_teclado) {
        uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
        const float topo = uvria_CContext_s_fViewportHeight / 5.0f * 4.0f - 136.0f;
        uvria_TRect fundo;
        uvria_XMATH_SetupRect(&fundo, 32.0f, topo - 2.0f, uvria_CContext_s_fViewportWidth - 64.0f, uvria_CContext_s_fViewportHeight - 22.0f - topo - 4.0f);
        uvria_FTS2D_DrawRectCol(fundo.x, fundo.y, fundo.largura, fundo.altura, UINT32_MAX);
        uvria_FESU_SetFont(2);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(UINT32_MAX, 0);
        for (int32_t i = 0; i < TOTAL_TECLAS; ++i) {
            if (i == este->tecla) apertada = i;             /* a apertada fica por cima das outras */
            else uvria_CFEKeyboard_RenderKey(este, i, false);
        }
    }

    uvria_letra campo[1026];
    uvria_FESU_SetFont(3);
    monta_campo(este, campo);
    uvria_xstrlen(campo);
    float ocupa = uvria_XGSFont_GetUnicodeTextDimensionsf(campo).x, espaco = 8.0f;
    if (ocupa >= CABE) {
        uvria_FESU_SetFont(1);
        ocupa = uvria_XGSFont_GetUnicodeTextDimensionsf(campo).x;
        espaco = 4.0f;
    }
    if (!este->senha)                                       /* a medida não conta os espaços do fim */
        for (int32_t i = uvria_xstrlen(este->texto); i > 0 && este->texto[i - 1] == ' '; --i) ocupa += espaco;

    float x;
    if (ocupa > CABE) {                                     /* não cabe: mostra o fim e, depois de uma pausa, passeia pelo texto */
        x = uvria_CContext_s_fViewportWidth - ocupa;
        const uint64_t passou = uvria_SYSCORE_GetTick() - este->tick_inicio;
        if (ocupa > 445.0f && passou > PAUSA) {
            uint64_t t = (passou - PAUSA) % (2 * PAUSA);
            if (t > PAUSA) t = 2 * PAUSA - t;
            x += (ocupa - CABE) * ((float)t / (float)PAUSA);
        }
    } else x = este->caixa.x + este->caixa.largura * 0.5f - ocupa * 0.5f;
    este->y_texto = este->caixa.y + este->caixa.altura * 0.5f - (float)((int32_t)uvria_XGSFont_GetUnicodeTextDimensionsf(u"|").y / 2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(com_alfa(UINT32_MAX), 0);
    uvria_XGSFont_PrintfUnicode(x, este->y_texto, campo);
    if (uvria_SYSCORE_GetTick() - este->tick_cursor > 500) {
        este->tick_cursor = uvria_SYSCORE_GetTick();
        este->cursor = !este->cursor;
    }
    if (este->cursor) {
        uvria_XGSFont_SetAlign(0);
        uvria_XGSFont_SetColour(com_alfa(UINT32_MAX), 0);
        uvria_XGSFont_Printf(x + ocupa, este->y_texto, "|");
    }
    if (apertada >= 0) {
        uvria_XGSFont_SetAlign(2);
        uvria_CFEKeyboard_RenderKey(este, apertada, true);
    }
    if (este->componente) este->componente->vt->Render(este->componente);
}

static bool dentro(const uvria_TRect *r, float x, float y)
{
    return x >= r->x && x <= r->x + r->largura && y >= r->y && y <= r->y + r->altura;
}

/* segurou o dedo no campo: aparece o botão de colar */
static void mostra_colar(uvria_CFEKeyboard_15 *este, float x, float y)
{
    uvria_CFEButton *botao = uvria_novo(sizeof *botao, 0, 0);
    uvria_CFEButton_cria(botao);
    este->componente = &botao->peca;
    uvria_CFEButton_Setup(botao, uvria_FTSstring(0x695), x, y - 40.0f, 76.0f, 19.0f, 0xff1c619f, 0, 0);
    uvria_JNIEnv_15 *jni = uvria_AndroidApp_GetJNI();
    void *classe = jni->vt->FindClass(jni, "com/firsttouchgames/fts15/DeviceManager");
    uvria__JNIEnv_CallStaticVoidMethod(jni, classe, jni->vt->GetStaticMethodID(jni, classe, "Vibrate", "(I)V"), 50);
}

static void cola(uvria_CFEKeyboard_15 *este)
{
    uvria_JNIEnv_15 *jni = uvria_AndroidApp_GetJNI();
    void *classe = jni->vt->FindClass(jni, "com/firsttouchgames/fts15/ClipboardMngr");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "getText", "()Ljava/lang/String;");
    const char *texto = jni->vt->GetStringUTFChars(jni, uvria__JNIEnv_CallStaticObjectMethod(jni, classe, metodo), NULL);
    if (texto) uvria_UTF8ToUnicode(este->texto, texto, 512);
    else __builtin_memset(este->texto, 0, sizeof este->texto);
}

/* a tecla mais perto do dedo, com folga de 8 em volta de cada uma */
static void escolhe_tecla(uvria_CFEKeyboard_15 *este, float x, float y)
{
    float menor = 65535.0f;
    for (int32_t i = 0; i < TOTAL_TECLAS; ++i) {
        if (i <= TECLA_PRENDE && !este->tem_maiusculas) continue;
        if (i == TECLA_SIMBOLOS && !este->tem_simbolos) continue;
        uvria_TRect r;
        uvria_CFEKeyboard_GetKeyRect(este, i, &r, false);
        r.x -= 8.0f;
        r.y -= 8.0f;
        r.largura += 16.0f;
        r.altura += 16.0f;
        if (!dentro(&r, x, y)) continue;
        const float dx = x - (r.x + r.largura * 0.5f), dy = y - (r.y + r.altura * 0.5f), distancia = dx * dx + dy * dy;
        if (!(distancia < menor)) continue;
        if (i >= ESPECIAIS && !uvria_letras_do_teclado[este->conjunto][i - ESPECIAIS]) continue;
        menor = distancia;
        este->tecla = i;
        este->tick_inicio = uvria_SYSCORE_GetTick();
    }
}

static bool escreve(uvria_CFEKeyboard_15 *este, uvria_letra letra)
{
    if (uvria_xstrlen(este->texto) >= este->maximo) return false;
    este->texto[uvria_xstrlen(este->texto)] = letra;
    este->texto[uvria_xstrlen(este->texto) + 1] = 0;
    return true;
}

/* faz o que a tecla pede e devolve o conjunto de letras que fica */
static int32_t aciona(uvria_CFEKeyboard_15 *este)
{
    const int32_t conjunto = este->conjunto;
    switch (este->tecla) {
    case TECLA_MAIUSCULA:
        return conjunto == MAIUSCULAS ? MINUSCULAS : conjunto == MINUSCULAS ? MAIUSCULAS : conjunto;
    case TECLA_PRENDE:
        if (conjunto == SIMBOLOS) return conjunto;
        este->maiusculas_presas = !este->maiusculas_presas;
        return este->maiusculas_presas;
    case TECLA_SIMBOLOS:
        return conjunto == SIMBOLOS ? este->maiusculas_presas : SIMBOLOS;
    case TECLA_APAGA:
        if (uvria_xstrlen(este->texto) > 0) este->texto[uvria_xstrlen(este->texto) - 1] = 0;
        return conjunto;
    case TECLA_ESPACO:
        escreve(este, ' ');
        return conjunto;
    case TECLA_ESCONDE:
        este->mostra_teclado = !este->mostra_teclado;
        return conjunto;
    }
    return escreve(este, uvria_letras_do_teclado[conjunto][este->tecla - ESPECIAIS]) ? este->maiusculas_presas : conjunto;
}

/* _ZN11CFEKeyboard7ProcessEv @001ec3c4 : 0 = fechado, 1 = aberto, 2 = acabou de fechar pela tecla

 * ret(uvria_AndroidApp_GetJNI)=! ret(uvria_AndroidApp_GetJNI.vt)=! FindClass=! GetStaticMethodID=! GetStringUTFChars=! ret(uvria_CFEComponent_IsScrolling)=0,0,0,1 ret(uvria_CFEComponent_IsOnScreen)=0,1,1,1
 * caixa.x=0..10 caixa.y=0..10 caixa.largura=20..60 caixa.altura=20..60 uvria_CFETouchPointer_GetPosition_SoftwareViewport.x=0..60 uvria_CFETouchPointer_GetPosition_SoftwareViewport.y=0..60
 * uvria_CFEKeyboard_GetKeyRect.r.x=0..50 uvria_CFEKeyboard_GetKeyRect.r.y=0..50 uvria_CFEKeyboard_GetKeyRect.r.largura=0..8 uvria_CFEKeyboard_GetKeyRect.r.altura=0..8 */
int32_t uvria_CFEKeyboard_Process(uvria_CFEKeyboard_15 *este)
{
    enum { PARA_COLAR = 20 };
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    if (!uvria_CFEComponent_IsOnScreen(&este->peca) || uvria_CFEComponent_IsScrolling(&este->peca)) return 0;
    const bool soltou = uvria_CFETouchPointer_Released(), segura = uvria_CFETouchPointer_HeldDown();
    bool fechou = false;
    float x = -5.0f, y = -5.0f;
    if (soltou || segura) uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
    if (segura && este->quadros_segurando <= PARA_COLAR && ++este->quadros_segurando == PARA_COLAR && dentro(&este->caixa, x, y)) mostra_colar(este, x, y);

    if (soltou) {
        bool fecha = true;
        if (este->componente && este->componente->vt->Process(este->componente)) cola(este);
        else if (este->quadros_segurando < PARA_COLAR) {
            uvria_TRect acima;                              /* a original calcula a área acima do teclado e não usa */
            uvria_XMATH_SetupRect(&acima, 0.0f, 0.0f, uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight - (uvria_CContext_s_fViewportHeight / 5.0f * 4.0f - 136.0f));
            if (dentro(&este->caixa, x, y)) este->mostra_teclado = !este->mostra_teclado;
        } else fecha = false;                               /* o botão de colar continua na tela */
        if (fecha && este->componente) {
            este->componente->vt->destroi_e_apaga(este->componente);
            este->componente = NULL;
        }
        este->quadros_segurando = 0;
    }
    if (!este->mostra_teclado) return 0;

    if (uvria_CFETouchPointer_HeldDown()) este->tecla = NENHUMA_TECLA;
    escolhe_tecla(este, x, y);
    if (soltou && este->tecla != NENHUMA_TECLA) {
        const int32_t antes = este->conjunto;
        fechou = este->tecla == TECLA_ESCONDE;
        este->conjunto = aciona(este);
        este->tecla = NENHUMA_TECLA;
        if (este->conjunto != antes) uvria_CFEKeyboard_RecalculateRowOffsets(este);
    }
    return fechou ? 2 : 1;
}
