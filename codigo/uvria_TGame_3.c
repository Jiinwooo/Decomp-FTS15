/* Atribuição de estado da partida, preservando as lacunas de alinhamento que
 * o operador original não copia. As áreas opacas inteiras são palavras de 32 bits;
 * ponteiros conhecidos têm tamanho nativo e os três operadores chamados mantêm sua própria semântica. */
#include "uvria_TGame.h"
#include "uvria_pontos.h"
typedef struct uvria_AtletaAtrib_3 uvria_AtletaAtrib_3;
typedef struct uvria_FichaAtrib_3 uvria_FichaAtrib_3;
typedef struct uvria_TecnicoAtrib_3 uvria_TecnicoAtrib_3;
typedef struct uvria_DadoAtletaAtrib_3 uvria_DadoAtletaAtrib_3;
typedef struct {
    uint32_t dados[0x10ec/4];uvria_FichaAtrib_3 *fichas;void *extra;uvria_TecnicoAtrib_3 *tecnico;
} uvria_TimeAtrib_3;
UVRIA_TAMANHO32(uvria_TimeAtrib_3,0x10f8);
typedef struct {
    uint32_t quadro,quantidade;uvria_AtletaAtrib_3 *inscritos[35];
    uint32_t tabelas[(0x2840-0x94)/4];uvria_TimeAtrib_3 times[2];
} uvria_InicioGameAtrib_3;
UVRIA_TAMANHO32(uvria_InicioGameAtrib_3,0x4a30);
struct uvria_AtletaAtrib_3 {
    uint32_t dados_0[0x54/4];uint16_t dado_54,lacuna_56;
    uint32_t dados_58[(0x74-0x58)/4];uint16_t dado_74,lacuna_76;
    uint32_t dados_78[(0xf4-0x78)/4];uvria_DadoAtletaAtrib_3 *situacao;
    uint32_t dados_f8[(0x110-0xf8)/4];uint8_t dados_110[3],lacuna_113;
    uint32_t dados_114[(0x128-0x114)/4];uint16_t dado_128,lacuna_12a;
    uint32_t dados_12c[(0x174-0x12c)/4];
};
UVRIA_LAYOUT32(uvria_AtletaAtrib_3,situacao,0xf4);
UVRIA_TAMANHO32(uvria_AtletaAtrib_3,0x174);
typedef struct {uint32_t dados[0x608/4];} uvria_CpuAtrib_3;
typedef struct {
    uint32_t dados_0[3];uvria_AtletaAtrib_3 *jogador;
    uint8_t dados_10[5],lacuna_15[3];uint32_t dados_18[(0x90-0x18)/4];
    uint16_t dado_90;uint8_t dado_92,lacuna_93;
} uvria_ControleAtrib_3;
UVRIA_LAYOUT32(uvria_ControleAtrib_3,jogador,0xc);
UVRIA_TAMANHO32(uvria_ControleAtrib_3,0x94);
typedef struct {uint8_t manual,total,extras[2];uvria_ControleAtrib_3 *lista[5],*cpu;int individual;} uvria_GrupoAtrib_3;
UVRIA_TAMANHO32(uvria_GrupoAtrib_3,0x20);
typedef struct {
    uint32_t dados_89fc[(0x8a74-0x89fc)/4];uint8_t dados_8a74[0x4d],lacuna_8ac1[3];
    uint32_t dados_8ac4[2];uint8_t dado_8acc,lacuna_8acd[3];
    uint32_t dado_8ad0;uint8_t dado_8ad4,lacuna_8ad5[3];
    uint32_t dados_8ad8[4 + UVRIA_PONTEIROS(2) / 4];uint8_t dado_8ae8,lacuna_8ae9[3];
    uint32_t dados_8aec[3];uint8_t dado_8af8,lacuna_8af9[3];
    uint32_t dados_8afc[6];uint8_t dado_8b14,lacuna_8b15[3];
} uvria_EstadoGameAtrib_3;
UVRIA_TAMANHO32(uvria_EstadoGameAtrib_3,0x8b18-0x89fc);
typedef struct {
    uint32_t dados_0[0x124/4];uvria_AtletaAtrib_3 *jogadores[3][2];
    uint32_t dados_13c[(0x390-0x13c)/4];uvria_AtletaAtrib_3 *jogador_da_falta;
    uint32_t dados_394[(0x3b4-0x394)/4];
} uvria_MathAtrib_3;
UVRIA_LAYOUT32(uvria_MathAtrib_3,jogadores,0x124);
UVRIA_TAMANHO32(uvria_MathAtrib_3,0x3b4);
typedef struct {
    uint32_t dado_8ecc;uint16_t dado_8ed0,lacuna_8ed2;
    uint8_t dado_8ed4,lacuna_8ed5[3];uint32_t dados_8ed8[9 + UVRIA_PONTEIROS(1) / 4];
    uint8_t dado_8efc,lacuna_8efd[3];uint32_t dados_8f00[8 + UVRIA_PONTEIROS(1) / 4];
    uint8_t dados_8f20[3],lacuna_8f23;
} uvria_DepoisMathAtrib_3;
UVRIA_TAMANHO32(uvria_DepoisMathAtrib_3,0x8f24-0x8ecc);
typedef struct {
    uint32_t dados_9144[5];uvria_AtletaAtrib_3 *jogador_bola;
    uint32_t dados_915c[(0x9210-0x915c)/4];
} uvria_PosCamerasAtrib_3;
UVRIA_TAMANHO32(uvria_PosCamerasAtrib_3,0x9210-0x9144);
typedef struct {uint32_t dados[0x140/4];} uvria_OffsideAtrib_3;
typedef struct {
    uint32_t dados_9498[5];void (*avisa_gol)(bool lado,uint16_t autor,bool contra);
    uint32_t dados_94b0[(0x952c-0x94b0)/4 + UVRIA_PONTEIROS(2) / 4];
} uvria_FimGameAtrib_3;
typedef struct {
    uvria_InicioGameAtrib_3 inicio;uvria_AtletaAtrib_3 jogadores[33];
    uint32_t dado_7a24;uint8_t dado_7a28,lacuna_7a29[3];
    uvria_CpuAtrib_3 cpu[2];uint32_t dado_863c;uvria_ControleAtrib_3 *controle,controles[6];
    uvria_GrupoAtrib_3 grupos[2];uvria_EstadoGameAtrib_3 estado;uvria_MathAtrib_3 calculos;
    uvria_DepoisMathAtrib_3 depois;uint32_t cameras[0x200/4];uvria_TPoint alvos[4];
    uvria_PosCamerasAtrib_3 pos_cameras;uvria_OffsideAtrib_3 impedimento;
    uint32_t penaltis[0x108/4];uint8_t dados_9458[3],lacuna_945b;
    uint32_t dados_945c[(0x9498-0x945c)/4];uvria_FimGameAtrib_3 final;
} uvria_TGame_3;
UVRIA_LAYOUT32(uvria_TGame_3,jogadores,0x4a30);
UVRIA_LAYOUT32(uvria_TGame_3,cpu,0x7a2c);
UVRIA_LAYOUT32(uvria_TGame_3,controles,0x8644);
UVRIA_LAYOUT32(uvria_TGame_3,grupos,0x89bc);
UVRIA_LAYOUT32(uvria_TGame_3,calculos,0x8b18);
UVRIA_LAYOUT32(uvria_TGame_3,cameras,0x8f24);
UVRIA_LAYOUT32(uvria_TGame_3,pos_cameras,0x9144);
UVRIA_LAYOUT32(uvria_TGame_3,impedimento,0x9210);
UVRIA_LAYOUT32(uvria_TGame_3,final,0x9498);
UVRIA_TAMANHO32(uvria_TGame_3,0x952c);
UVRIA_JOGO(_ZN6TCPUAIaSERKS_) extern uvria_CpuAtrib_3 *uvria_TCPUAI_Atribuir(uvria_CpuAtrib_3 *este,const uvria_CpuAtrib_3 *origem);
UVRIA_JOGO(_ZN5TMathaSERKS_) extern uvria_MathAtrib_3 *uvria_TMath_Atribuir(uvria_MathAtrib_3 *este,const uvria_MathAtrib_3 *origem);
UVRIA_JOGO(_ZN8TOffsideaSERKS_) extern uvria_OffsideAtrib_3 *uvria_TOffside_Atribuir(uvria_OffsideAtrib_3 *este,const uvria_OffsideAtrib_3 *origem);
#define COPIA_ARRAY_3(d,o,c) memcpy((d)->c,(o)->c,sizeof((d)->c))
static void atribui_atleta_game_3(uvria_AtletaAtrib_3 *d,const uvria_AtletaAtrib_3 *o){
    COPIA_ARRAY_3(d,o,dados_0);d->dado_54=o->dado_54;
    COPIA_ARRAY_3(d,o,dados_58);d->dado_74=o->dado_74;
    COPIA_ARRAY_3(d,o,dados_78);d->situacao=o->situacao;
    COPIA_ARRAY_3(d,o,dados_f8);COPIA_ARRAY_3(d,o,dados_110);
    COPIA_ARRAY_3(d,o,dados_114);d->dado_128=o->dado_128;COPIA_ARRAY_3(d,o,dados_12c);
}
static void atribui_controle_game_3(uvria_ControleAtrib_3 *d,const uvria_ControleAtrib_3 *o){
    COPIA_ARRAY_3(d,o,dados_0);d->jogador=o->jogador;COPIA_ARRAY_3(d,o,dados_10);
    COPIA_ARRAY_3(d,o,dados_18);d->dado_90=o->dado_90;d->dado_92=o->dado_92;
}
static void atribui_estado_game_3(uvria_EstadoGameAtrib_3 *d,const uvria_EstadoGameAtrib_3 *o){
    COPIA_ARRAY_3(d,o,dados_89fc);COPIA_ARRAY_3(d,o,dados_8a74);COPIA_ARRAY_3(d,o,dados_8ac4);
    d->dado_8acc=o->dado_8acc;d->dado_8ad0=o->dado_8ad0;d->dado_8ad4=o->dado_8ad4;
    COPIA_ARRAY_3(d,o,dados_8ad8);d->dado_8ae8=o->dado_8ae8;COPIA_ARRAY_3(d,o,dados_8aec);
    d->dado_8af8=o->dado_8af8;COPIA_ARRAY_3(d,o,dados_8afc);d->dado_8b14=o->dado_8b14;
}
static void atribui_depois_math_3(uvria_DepoisMathAtrib_3 *d,const uvria_DepoisMathAtrib_3 *o){
    d->dado_8ecc=o->dado_8ecc;d->dado_8ed0=o->dado_8ed0;d->dado_8ed4=o->dado_8ed4;
    COPIA_ARRAY_3(d,o,dados_8ed8);d->dado_8efc=o->dado_8efc;
    COPIA_ARRAY_3(d,o,dados_8f00);COPIA_ARRAY_3(d,o,dados_8f20);
}
/* _ZN5TGameaSERKS_ @003196e8
 * A autoatribuição conserva dados, mas chama os operadores de IA, matemática
 * e impedimento, como no ARM. As lacunas entre campos não são copiadas.
 * Mutante 6->7 no laço de controles: o sétimo ocuparia os grupos e início
 * do estado; esses bytes são copiados novamente logo depois. O ARM limita a
 * seis controles (0x378/0x94); mantido o limite verdadeiro.
*/
uvria_TGame_3 *uvria_TGame_atribui(uvria_TGame_3 *este,const uvria_TGame_3 *origem){
    bool diferente=este!=origem;
    if(diferente){
        este->inicio=origem->inicio;
        for(int i=0;i<33;i++)atribui_atleta_game_3(&este->jogadores[i],&origem->jogadores[i]);
        este->dado_7a24=origem->dado_7a24;este->dado_7a28=origem->dado_7a28;
    }
    for(int i=0;i<2;i++)uvria_TCPUAI_Atribuir(&este->cpu[i],&origem->cpu[i]);
    if(diferente){
        este->dado_863c=origem->dado_863c;este->controle=origem->controle;
        for(int i=0;i<6;i++)atribui_controle_game_3(&este->controles[i],&origem->controles[i]);
        COPIA_ARRAY_3(este,origem,grupos);
        atribui_estado_game_3(&este->estado,&origem->estado);
    }
    uvria_TMath_Atribuir(&este->calculos,&origem->calculos);
    if(diferente){
        atribui_depois_math_3(&este->depois,&origem->depois);
        COPIA_ARRAY_3(este,origem,cameras);COPIA_ARRAY_3(este,origem,alvos);
        este->pos_cameras=origem->pos_cameras;
    }
    uvria_TOffside_Atribuir(&este->impedimento,&origem->impedimento);
    if(diferente){
        COPIA_ARRAY_3(este,origem,penaltis);COPIA_ARRAY_3(este,origem,dados_9458);
        COPIA_ARRAY_3(este,origem,dados_945c);este->final=origem->final;
    }
    return este;
}
#undef COPIA_ARRAY_3
