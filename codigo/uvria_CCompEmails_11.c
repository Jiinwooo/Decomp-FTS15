/* Caixa de mensagens da carreira. */
#include <stdarg.h>
#include "uvria_CCompEmails.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CXGSFile.h"
#include "uvria_Contratados_11.h"

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN16TEmailInfoStruct4FreeE10EEmailType) extern void uvria_TEmailInfoStruct_Free(uvria_AnexoEmail_11 **anexo, int32_t tipo);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN7CSeason11GetHasAgentEv) extern uint8_t uvria_CSeason_GetHasAgent(void);
UVRIA_JOGO(_ZN7CSeason11GetCurAgentEv) extern const uvria_Agente_11 *uvria_CSeason_GetCurAgent(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *este);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN9CDateInfo12GetDiffWeeksEPKS_) extern int32_t uvria_CDateInfo_GetDiffWeeks(const uvria_CDateInfo *este, const uvria_CDateInfo *outra);

enum { OFERTA = 5, EMPREGO = 9, TIPOS = 19 };

/* Quanto cada tipo de mensagem traz junto. Vai assim para o arquivo da carreira, igual em 32 e 64 bits. */
static const uint16_t tamanhos[TIPOS] = {
    0, 0x440, 0x274, 0x360, 0x38, 0x10, 0x60, 0x304, 0x304, 0x400, 4, 0x80, 0x14, 0x408, 0x5e4, 0x204, 0xa4, 0x1300, 0x404
};

typedef struct { uint32_t p[0x4 / 4]; } uvria_Anexo4_11;
typedef struct { uint32_t p[0x10 / 4]; } uvria_Anexo10_11;
typedef struct { uint32_t p[0x14 / 4]; } uvria_Anexo14_11;
typedef struct { uint32_t p[0x38 / 4]; } uvria_Anexo38_11;
typedef struct { uint32_t p[0x60 / 4]; } uvria_Anexo60_11;
typedef struct { uint32_t p[0x80 / 4]; } uvria_Anexo80_11;
typedef struct { uint32_t p[0xa4 / 4]; } uvria_Anexoa4_11;
typedef struct { uint32_t p[0x204 / 4]; } uvria_Anexo204_11;
typedef struct { uint32_t p[0x274 / 4]; } uvria_Anexo274_11;
typedef struct { uint32_t p[0x304 / 4]; } uvria_Anexo304_11;
typedef struct { uint32_t p[0x360 / 4]; } uvria_Anexo360_11;
typedef struct { uint32_t p[0x400 / 4]; } uvria_Anexo400_11;
typedef struct { uint32_t p[0x404 / 4]; } uvria_Anexo404_11;
typedef struct { uint32_t p[0x408 / 4]; } uvria_Anexo408_11;
typedef struct { uint32_t p[0x440 / 4]; } uvria_Anexo440_11;
typedef struct { uint32_t p[0x5e4 / 4]; } uvria_Anexo5e4_11;
typedef struct { uint32_t p[0x1300 / 4]; } uvria_Anexo1300_11;
typedef struct { uint32_t tamanho_do_item, quantos; uvria_TEmailInfo itens[6]; } uvria_SeisEmails_11;
typedef struct { int32_t numero; } uvria_NumeroEmail_11;
typedef struct { uint8_t marca; } uvria_MarcaEmail_11;

static uvria_AnexoEmail_11 *novo_anexo(int32_t tipo)
{
    uvria_AnexoEmail_11 *a = uvria_novo(tamanhos[tipo], 0, 0);
    switch (tipo) {
    case 4: a->desconhecido_8[11] = 0; break;
    case 6: memset(a, 0xff, 0x34); break;
    case 7: case 8: a->primeiro = 0; memset(&a->segundo, 0xff, 0x300); break;
    case EMPREGO: a->segundo = -2; break;
    case 10: a->primeiro = -2; break;
    case 17: memset(a, 0, 0x1100); break;
    }
    return a;
}
static uvria_letra *copia_texto(const uvria_letra *texto, int32_t letras)
{
    uvria_letra *novo = uvria_novo_vetor((uint32_t)(letras + 1) * sizeof(uvria_letra), 0, 0);
    uvria_xstrcpy(novo, texto);
    return novo;
}
static uvria_TEmailInfo *nova_lista(int32_t total)
{
    uint64_t bytes = (uint64_t)(uint32_t)total * sizeof(uvria_TEmailInfo) + sizeof(uvria_ListaDeEmails);
    uvria_ListaDeEmails *lista = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    lista->tamanho_do_item = sizeof(uvria_TEmailInfo);
    lista->quantos = (uint32_t)total;
    for (int32_t i = 0; i < total; i++) {
        uvria_TEmailInfo *e = &lista->itens[i];
        e->remetente = e->assunto = e->texto = NULL;
        e->id = e->tipo = e->prioridade = -1;
        e->lido = false;
        e->anexo = NULL;
    }
    return lista->itens;
}
static void apaga_texto(uvria_letra **texto)
{
    if (!*texto) return;
    uvria_apaga_vetor(*texto);
    *texto = NULL;
}
static void apaga_lista(uvria_TEmailInfo *emails)
{
    uvria_ListaDeEmails *lista = UVRIA_DONO_DE(emails, uvria_ListaDeEmails, itens);
    for (uint32_t i = lista->quantos; i-- > 0;) {
        uvria_TEmailInfo *e = &lista->itens[i];
        apaga_texto(&e->remetente);
        apaga_texto(&e->assunto);
        apaga_texto(&e->texto);
        uvria_TEmailInfoStruct_Free(&e->anexo, e->tipo);
    }
    uvria_apaga_vetor(lista);
}

/* _ZN11CCompEmails13GetEmailCountEv @00342d24 */
int32_t uvria_CCompEmails_GetEmailCount(const uvria_CCompEmails *este) { return este->quantidade; }

/* _ZN11CCompEmailsC2Ev @00340af0 */
uvria_CCompEmails *uvria_CCompEmails_cria(uvria_CCompEmails *este)
{
    este->quantidade = 0;
    este->emails = NULL;
    return este;
}

/* _ZN11CCompEmails12GetEmailInfoEi @00342d88
*/
uvria_TEmailInfo *uvria_CCompEmails_GetEmailInfo(uvria_CCompEmails *este, int32_t indice) { return &este->emails[indice]; }

/* _ZN11CCompEmails11ClearEmailsEv @00340b10
*/
void uvria_CCompEmails_ClearEmails(uvria_CCompEmails *este)
{
    if (este->emails) {
        apaga_lista(este->emails);
        este->emails = NULL;
    }
    este->quantidade = 0;
}

/* _ZN11CCompEmailsD1Ev @00340afc */
uvria_CCompEmails *uvria_CCompEmails_destroi(uvria_CCompEmails *este)
{
    uvria_CCompEmails_ClearEmails(este);
    return este;
}

/* _ZN11CCompEmails19GetUnreadEmailCountEv @00342ce4
*/
int32_t uvria_CCompEmails_GetUnreadEmailCount(const uvria_CCompEmails *este)
{
    int32_t novos = 0;
    for (int32_t i = 0; i < este->quantidade; i++) novos += !este->emails[i].lido;
    return novos;
}

/* _ZN11CCompEmails13GetEmailIndexEi @00342d98
*/
int32_t uvria_CCompEmails_GetEmailIndex(const uvria_CCompEmails *este, int32_t id)
{
    for (int32_t i = 0; i < este->quantidade; i++) if (este->emails[i].id == id) return i;
    return -1;
}

/* _ZN11CCompEmails17PlayerOfferExistsEi @00342d2c
*/
bool uvria_CCompEmails_PlayerOfferExists(const uvria_CCompEmails *este, int32_t jogador)
{
    for (int32_t i = 0; i < este->quantidade; i++)
        if (este->emails[i].tipo == OFERTA && este->emails[i].anexo->segundo == jogador) return true;
    return false;
}

/* _ZN11CCompEmails19GetFirstNewEmailSelEv @00342c68 : a tela mostra da mais nova para a mais velha; proposta de emprego passa na frente
*/
int32_t uvria_CCompEmails_GetFirstNewEmailSel(const uvria_CCompEmails *este)
{
    int32_t total = este->quantidade, escolhida = -1;
    for (int32_t i = 0; i < total; i++) {
        if (escolhida < 0 && !este->emails[i].lido) escolhida = i;
        if (este->emails[i].tipo == EMPREGO) { escolhida = i; break; }
    }
    return escolhida < 0 ? 0 : total - 1 - escolhida;
}

/* _ZN11CCompEmails14AssignNewArrayEP10TEmailInfob @00342440 : refaz a lista com uma mensagem a mais ou a menos. Quem chama já mudou a quantidade
 * guarda: ao tirar, a original escreve além da lista se a mensagem não está nela.
*/
void uvria_CCompEmails_AssignNewArray(uvria_CCompEmails *este, const uvria_TEmailInfo *email, bool tira)
{
    if (este->quantidade == 0 && tira) {
        if (este->emails) apaga_lista(este->emails);
        este->emails = NULL;
        return;
    }
    uvria_TEmailInfo *lista = nova_lista(este->quantidade);
    int32_t total = este->quantidade + (tira ? 1 : 0), destino = 0;
    for (int32_t i = 0; i < total; i++) {
        const uvria_TEmailInfo *velho;
        if (tira) {
            velho = &este->emails[i];
            if (velho->id == email->id) continue;
            if (destino >= este->quantidade) break;
        } else velho = i < este->quantidade - 1 ? &este->emails[i] : email;
        uvria_TEmailInfo *novo = &lista[destino++];
        int32_t letras;
        novo->id = velho->id;
        novo->tipo = velho->tipo;
        novo->prioridade = velho->prioridade;
        novo->lido = velho->lido;
        novo->data = velho->data;
        if (velho->remetente && (letras = uvria_xstrlen(velho->remetente)) != 0) novo->remetente = copia_texto(velho->remetente, letras);
        if (velho->assunto && (letras = uvria_xstrlen(velho->assunto)) != 0) novo->assunto = copia_texto(velho->assunto, letras);
        if (novo->tipo == 0) {
            if (velho->texto && (letras = uvria_xstrlen(velho->texto)) != 0) novo->texto = copia_texto(velho->texto, letras);
        } else if (novo->tipo > 0 && novo->tipo < TIPOS && velho->anexo) {
            novo->anexo = novo_anexo(novo->tipo);
            memcpy(novo->anexo, velho->anexo, tamanhos[novo->tipo]);
        }
    }
    if (este->emails) apaga_lista(este->emails);
    este->emails = lista;
}

/* _ZN11CCompEmails11DeleteEmailEib @00341980
 * guarda: a original lê endereço nulo se a mensagem não existe.
*/
void uvria_CCompEmails_DeleteEmail(uvria_CCompEmails *este, int32_t id, bool sem_salvar)
{
    int32_t i = uvria_CCompEmails_GetEmailIndex(este, id);
    if (i < 0) return;
    int32_t tipo = este->emails[i].tipo;
    este->quantidade--;
    uvria_CCompEmails_AssignNewArray(este, &este->emails[i], true);
    if (!sem_salvar && (tipo == OFERTA || tipo == EMPREGO)) uvria_CSeason_Save(false, NULL);
}

/* _ZN11CCompEmails11ProcessWeekE9CDateInfo @00341894 : some com as mensagens de oito semanas ou mais
 * Defeito original: depois de apagar uma, a seguinte só é vista na outra semana; e só a última apagada decide se a carreira é salva.
*/
void uvria_CCompEmails_ProcessWeek(uvria_CCompEmails *este, uvria_CDateInfo hoje)
{
    bool salva = false;
    for (int32_t i = 0; i < este->quantidade; i++) {
        uvria_TEmailInfo *e = &este->emails[i];
        if (uvria_CDateInfo_GetDiffWeeks(&e->data, &hoje) < 8) continue;
        salva = e->tipo == OFERTA || e->tipo == EMPREGO;
        uvria_CCompEmails_DeleteEmail(este, e->id, true);
    }
    if (salva) uvria_CSeason_Save(false, NULL);
}

static bool no_elenco(int32_t jogador)
{
    uvria_CTeamManagement *equipe = uvria_CSeason_GetTeamManagement();
    if (!equipe) return false;
    uvria_CTeamLineup *lista = uvria_CTeamManagement_GetLineup(equipe);
    for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(lista); i++)
        if (uvria_CTeamLineup_GetID(lista, i) == jogador) return true;
    return false;
}
/* _ZN11CCompEmails8ValidateEb @00343420 : tira as mensagens sobre jogador que não está mais no clube
 * Defeito original: depois de apagar uma, pula a seguinte.
*/
void uvria_CCompEmails_Validate(uvria_CCompEmails *este, bool sobra)
{
    (void)sobra;
    for (int32_t i = 0; i < este->quantidade; i++)
        if (este->emails[i].tipo == -1) { uvria_CCompEmails_ClearEmails(este); return; }
    for (int32_t i = 0; i < este->quantidade; i++) {
        uvria_TEmailInfo *e = &este->emails[i];
        if (e->tipo == 11) {
            if (uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), (uint16_t)e->anexo->primeiro)) continue;
        } else if (e->tipo != OFERTA || no_elenco(e->anexo->segundo)) continue;
        uvria_CCompEmails_DeleteEmail(este, e->id, false);
    }
}

static bool grava(uvria_CXGSFile *arquivo, const void *dados, int64_t bytes) { return arquivo->vt->Write(arquivo, dados, bytes) == bytes; }
static bool grava_texto(uvria_CXGSFile *arquivo, const uvria_letra *texto, int32_t letras)
{
    bool certo = grava(arquivo, &letras, 4);
    return grava(arquivo, texto, letras * 2) & certo;
}
/* _ZN11CCompEmails4SaveEP8CXGSFile @00340bc8
*/
bool uvria_CCompEmails_Save(uvria_CCompEmails *este, uvria_CXGSFile *arquivo)
{
    bool certo = grava(arquivo, &este->quantidade, 4);
    for (int32_t i = 0; i < este->quantidade; i++) {
        uvria_TEmailInfo *e = &este->emails[i];
        certo &= grava(arquivo, &e->id, 4);
        certo &= grava(arquivo, &e->tipo, 4);
        certo &= grava(arquivo, &e->prioridade, 4);
        certo &= grava(arquivo, &e->lido, 1);
        certo &= grava(arquivo, &e->data, 0x10);
        certo &= grava_texto(arquivo, e->remetente, e->remetente ? uvria_xstrlen(e->remetente) : 0);
        certo &= grava_texto(arquivo, e->assunto, e->assunto ? uvria_xstrlen(e->assunto) : 0);
        if (e->tipo == 0) certo &= grava_texto(arquivo, e->texto, uvria_xstrlen(e->texto));
        else if (e->tipo > 0 && e->tipo < TIPOS) certo &= grava(arquivo, e->anexo, tamanhos[e->tipo]);
    }
    return certo;
}

static uvria_letra *le_texto(uvria_CXGSFile *arquivo, uvria_letra **guarda, uint32_t letras)
{
    uvria_letra *texto = uvria_novo_vetor((letras + 1) * sizeof(uvria_letra), 0, 0);
    *guarda = texto;
    arquivo->vt->Read(arquivo, texto, letras * 2);
    texto[letras] = 0;
    return texto;
}
/* _ZN11CCompEmails4LoadEP8CXGSFile @003411d4
*/
void uvria_CCompEmails_Load(uvria_CCompEmails *este, uvria_CXGSFile *arquivo)
{
    uvria_CCompEmails_ClearEmails(este);
    arquivo->vt->Read(arquivo, &este->quantidade, 4);
    if (este->quantidade <= 0) { este->quantidade = 0; return; }
    este->emails = nova_lista(este->quantidade);
    for (int32_t i = 0; i < este->quantidade; i++) {
        uvria_TEmailInfo *e = &este->emails[i];
        uint32_t letras = 0;
        arquivo->vt->Read(arquivo, &e->id, 4);
        arquivo->vt->Read(arquivo, &e->tipo, 4);
        arquivo->vt->Read(arquivo, &e->prioridade, 4);
        arquivo->vt->Read(arquivo, &e->lido, 1);
        arquivo->vt->Read(arquivo, &e->data, 0x10);
        arquivo->vt->Read(arquivo, &letras, 4);
        if (letras) le_texto(arquivo, &e->remetente, letras);
        arquivo->vt->Read(arquivo, &letras, 4);
        le_texto(arquivo, &e->assunto, letras);
        if (e->tipo == 0) {
            arquivo->vt->Read(arquivo, &letras, 4);
            le_texto(arquivo, &e->texto, letras);
        } else if (e->tipo > 0 && e->tipo < TIPOS) {
            e->anexo = novo_anexo(e->tipo);
            arquivo->vt->Read(arquivo, e->anexo, tamanhos[e->tipo]);
        }
    }
}

/* o primeiro número que nenhuma mensagem usa */
static int32_t numero_livre(const uvria_CCompEmails *este)
{
    for (int32_t id = 0; id != INT32_MAX; id++) if (uvria_CCompEmails_GetEmailIndex(este, id) < 0) return id;
    return -1;
}
/* _ZN11CCompEmails8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwSt9__va_list @00341a68 : cria a mensagem e põe no fim da caixa
 * guarda: remetente fora da lista fica sem nome; a original usa texto que nunca foi preenchido.
*/
void uvria_CCompEmails_NewEmail(uvria_CCompEmails *este, int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, va_list extras)
{
    int32_t id = numero_livre(este);
    uvria_TEmailInfo *e = nova_lista(1);
    uvria_letra nome[512];
    e->tipo = tipo;
    e->id = id;
    e->prioridade = prioridade;
    e->assunto = copia_texto(assunto, uvria_xstrlen(assunto));
    e->data = uvria_CSeason_GetCurrentDate();
    if (tipo == 0) {
        const uvria_letra *texto = va_arg(extras, const uvria_letra *);
        e->texto = copia_texto(texto, uvria_xstrlen(texto));
    } else if (tipo > 0 && tipo < TIPOS) {
        const uvria_AnexoEmail_11 *dados = va_arg(extras, const uvria_AnexoEmail_11 *);
        e->anexo = novo_anexo(tipo);
        if (tipo == 7 || tipo == 8) {               /* só os itens preenchidos */
            e->anexo->primeiro = dados->primeiro;
            memcpy(&e->anexo->segundo, &dados->segundo, (uint32_t)dados->primeiro * 0x18u);
        } else memcpy(e->anexo, dados, tamanhos[tipo]);
    }
    nome[0] = 0;
    if (remetente == 0) {
        if (tipo == 13 && uvria_xstrlen(e->anexo->titulo)) uvria_xsprintf(nome, e->anexo->titulo);
    } else if (remetente >= 1 && remetente <= 14) {
        const uvria_letra *formato = uvria_FTSstring(0x7b5);
        uvria_xsprintf(nome, formato, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(remetente - 1)), false));
    } else if (remetente == 16) {
        const uvria_letra *formato = uvria_FTSstring(0x7b7);
        uvria_xsprintf(nome, formato, uvria_CDataBase_GetTeamName(uvria_CSeason_GetUserTeamID(), 2, true, -1));
    } else if (remetente >= 17 && remetente <= 19) {
        uvria_xsprintf_c(nome, "%s", uvria_FTSstring(remetente == 17 ? 0x796 : remetente == 18 ? 0x870 : 0x874));
    } else if (remetente == 20 && uvria_CSeason_GetHasAgent() == 1) {
        uvria_xsprintf_c(nome, "%s", uvria_CSeason_GetCurAgent()->nome);
    } else if (remetente == 15 || remetente == 20) {
        int32_t time = remetente == 20 ? e->anexo->segundo : tipo == 10 ? e->anexo->primeiro : uvria_CSeason_GetUserTeamID();
        const uvria_letra *formato = uvria_FTSstring(0x7b6);
        uvria_xsprintf(nome, formato, uvria_CDataBase_GetTeamName(time, 2, true, -1));
    }
    int32_t letras = uvria_xstrlen(nome);
    e->remetente = letras ? copia_texto(nome, letras) : NULL;
    este->quantidade++;
    if (este->emails) {
        uvria_CCompEmails_AssignNewArray(este, e, false);
        apaga_lista(e);
    } else este->emails = e;
    if (tipo == OFERTA || tipo == EMPREGO) uvria_CSeason_Save(false, NULL);
}
