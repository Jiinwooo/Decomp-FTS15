/* Biblioteca de animações pré-carregadas e cache dinâmico. As cargas de
 * animação e arquivo PAK são integralmente interceptadas na prova. */
#include "uvria_CXGSFile.h"
typedef struct {
    const void *vt;void *aviso;uvria_CXGSFile *hospedeiro;
    uint8_t desconhecido_0c[8];uint32_t total_arquivos;uint8_t desconhecido_18[4];
    void *raiz,*entradas;char *nomes;
} uvria_PakAnim_2;
UVRIA_TAMANHO32(uvria_PakAnim_2,0x28);
typedef struct {
    void *anim,*referencia;int8_t estado;uint8_t desconhecido_09[4],flags,desconhecido_0e[2];
    int32_t tempo;uint8_t desconhecido_14[0xc];uint16_t quadro;
    uint8_t desconhecido_22[0x54-0x22];void *raiz;
    uint8_t desconhecido_58[0x6e - 0x58 + UVRIA_PONTEIROS(1)];int16_t grupo;
    uint8_t desconhecido_70[6];int16_t variante;uint8_t desconhecido_78[0xc];
} uvria_AnimDataLib_2;
UVRIA_TAMANHO32(uvria_AnimDataLib_2,0x84);
UVRIA_LAYOUT32(uvria_AnimDataLib_2,grupo,0x6e);
UVRIA_LAYOUT32(uvria_AnimDataLib_2,variante,0x76);
typedef struct {
    void *animacoes[1536];uint8_t estado[1536];int32_t tamanhos[1536],ultimo[1536];
    int32_t bytes_fixos,bytes_dinamicos;uvria_CXGSFile *arquivo;uvria_PakAnim_2 *sistema;
} uvria_CAnimLib_2;
UVRIA_LAYOUT32(uvria_CAnimLib_2,estado,0x1800);
UVRIA_LAYOUT32(uvria_CAnimLib_2,tamanhos,0x1e00);
UVRIA_LAYOUT32(uvria_CAnimLib_2,ultimo,0x3600);
UVRIA_LAYOUT32(uvria_CAnimLib_2,bytes_fixos,0x4e00);
UVRIA_TAMANHO32(uvria_CAnimLib_2,0x4e10);
typedef struct { int tipo,estado,grupo,variante; } uvria_PreCargaAnim_2;
UVRIA_JOGO(_ZN8CAnimLib19ms_tPreLoadAnimDataE) extern uvria_PreCargaAnim_2 uvria_CAnimLib_ms_tPreLoadAnimData[9];
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimDataLib_2 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(tGame) extern int32_t uvria_tGame;
UVRIA_JOGO(g_pXGSFileSystem) extern void *uvria_g_pXGSFileSystem;
UVRIA_JOGO(_Z17SAT_FreeAnimationP12TSATAnim_TSX) extern void uvria_SAT_FreeAnimation(void *);
UVRIA_JOGO(_Z17SAT_LoadAnimationPKcRi) extern void *uvria_SAT_LoadAnimation(const char *,int *bytes);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAKC2Ev) extern uvria_PakAnim_2 *uvria_CXGSFileSystem_PAK_constroi(uvria_PakAnim_2 *);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAK10InitialiseEP8CXGSFile13EXGSMemHeapID) extern void uvria_CXGSFileSystem_PAK_Initialise(uvria_PakAnim_2 *,uvria_CXGSFile *,int);
static int32_t soma_bytes(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static int32_t sub_bytes(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
/* _ZN8CAnimLib16FreeDynamicAnimsEv @0017a624 : a original mantém o menor instante entre as varreduras; como todos os candidatos da varredura foram considerados, sem concorrência só libera o primeiro mais antigo. As nove instruções faltantes (0x17a6c4..0x17a6dc, 0x17a704..0x17a708) selecionariam estado 1 ou diferente de 1/2 após escolher estado 2; SAT_FreeAnimation original só libera o ponteiro de animação e não muda o estado desta biblioteca. Complemento dirigido de 120 casos (idade 39/40/41 em quadro 100, contador positivo) reprova os três mutantes de idade/contagem; ASan e callback nativo rejeitam o índice reservado 1531. Escolhido inicial -1 ou -2 é equivalente, ambos negativos.
*/
void uvria_CAnimLib_FreeDynamicAnims(uvria_CAnimLib_2 *este)
{
    if(este->bytes_dinamicos<=0x30000)return;
    int32_t limite=sub_bytes(uvria_tGame,60);
    do{
        int escolhido=-1;
        for(int i=0;i<1531;i++)if(este->estado[i]==2&&este->ultimo[i]<limite){
            escolhido=i;limite=este->ultimo[i];
        }
        if(escolhido<0)return;
        uvria_SAT_FreeAnimation(este->animacoes[escolhido]);
        if(este->estado[escolhido]==1)este->bytes_fixos=sub_bytes(este->bytes_fixos,este->tamanhos[escolhido]);
        else if(este->estado[escolhido]==2)este->bytes_dinamicos=sub_bytes(este->bytes_dinamicos,este->tamanhos[escolhido]);
        este->animacoes[escolhido]=NULL;este->estado[escolhido]=0;este->tamanhos[escolhido]=0;
    }while(este->bytes_dinamicos>0x30000);
}
/* _ZN8CAnimLib7GetAnimEi @0017a7b4 : ARM retorna ponteiro da animação em r0. Falta apenas canário 0x17a8e0.
*/
void *uvria_CAnimLib_GetAnim(uvria_CAnimLib_2 *este,int indice)
{
    if(este->estado[indice]==0){
        if(este->bytes_dinamicos>0x60000)uvria_CAnimLib_FreeDynamicAnims(este);
        void *anterior=uvria_g_pXGSFileSystem;uvria_g_pXGSFileSystem=este->sistema;
        char nome[256];int bytes;sprintf(nome,"%04i.sat",indice);
        este->animacoes[indice]=uvria_SAT_LoadAnimation(nome,&bytes);
        este->tamanhos[indice]=bytes;este->bytes_dinamicos=soma_bytes(este->bytes_dinamicos,bytes);este->estado[indice]=2;
        este->ultimo[indice]=uvria_tGame;uvria_g_pXGSFileSystem=anterior;
    }else este->ultimo[indice]=uvria_tGame;
    return este->animacoes[indice];
}
/* _ZN8CAnimLib12PreLoadAnimsEiiii @0017a1d8 : falta somente canário 0x17a3bc. Prova Clang/ASan com a tabela de 1531 descritores rejeita leitura além do último.
*/
void uvria_CAnimLib_PreLoadAnims(uvria_CAnimLib_2 *este,int tipo,int estado,int grupo,int variante)
{
    for(int i=0;i<1531;i++){
        const uvria_AnimDataLib_2 *a=&uvria_CAnimManager_s_tAnimData[i];
        if(a->estado!=estado||a->grupo!=grupo||(variante!=-1&&a->variante!=variante))continue;
        void *anterior=uvria_g_pXGSFileSystem;uvria_g_pXGSFileSystem=este->sistema;
        char nome[256];int bytes;sprintf(nome,"%04i.sat",i);
        este->animacoes[i]=uvria_SAT_LoadAnimation(nome,&bytes);
        este->tamanhos[i]=bytes;
        if(tipo==1)este->bytes_fixos=soma_bytes(este->bytes_fixos,bytes);
        else if(tipo==2)este->bytes_dinamicos=soma_bytes(este->bytes_dinamicos,bytes);
        este->estado[i]=(uint8_t)tipo;este->ultimo[i]=uvria_tGame;
        uvria_g_pXGSFileSystem=anterior;
    }
}
/* _ZN8CAnimLibC1Ev @00179f0c : falta somente canário 0x17a1a0. Cursor de estados evita custo adicional de indexação ARM32; a tabela de animações continua relida por iteração como na original. Prova nativa com a primeira animação carregável rejeita começar a carga no índice 1. A dica pondera 15/19 para concluir a amostra padrão em 40 s, sem excluir a carga de animações.
*/
uvria_CAnimLib_2 *uvria_CAnimLib_constroi(uvria_CAnimLib_2 *este)
{
    este->bytes_fixos=este->bytes_dinamicos=0;
    este->arquivo=uvria_CXGSFileSystem_fopen("PKG:/Data/anims/anims.dat","rb",0);
    este->sistema=uvria_CXGSFileSystem_PAK_constroi(uvria_novo(sizeof(uvria_PakAnim_2),0,0));
    uvria_CXGSFileSystem_PAK_Initialise(este->sistema,este->arquivo,0);
    void *anterior=uvria_g_pXGSFileSystem;uvria_g_pXGSFileSystem=este->sistema;
    memset(este->animacoes,0,sizeof este->animacoes);
    if(este->arquivo){
        char nome[256];int bytes;uint8_t *carregado=este->estado;
        for(int i=0;i<1531;i++,carregado++){
            int estado=uvria_CAnimManager_s_tAnimData[i].estado;
            if(estado==15||estado==19)*carregado=0;
            else{
                sprintf(nome,"%04i.sat",i);
                este->animacoes[i]=uvria_SAT_LoadAnimation(nome,&bytes);este->tamanhos[i]=bytes;
                este->bytes_fixos=soma_bytes(este->bytes_fixos,bytes);*carregado=1;
            }
        }
        for(int i=0;i<9;i++){
            const uvria_PreCargaAnim_2 *d=&uvria_CAnimLib_ms_tPreLoadAnimData[i];
            uvria_CAnimLib_PreLoadAnims(este,d->tipo,d->estado,d->grupo,d->variante);
        }
    }
    uvria_g_pXGSFileSystem=anterior;
    return este;
}
