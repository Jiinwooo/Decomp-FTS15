/* Tipos de CCompFinance (FTS15). */
#ifndef UVRIA_CCOMPFINANCE_H
#define UVRIA_CCOMPFINANCE_H
#include "uvria_CSeasonSchedule.h"
#include "uvria_CTeam.h"

typedef struct {
    int32_t valor;
    uvria_CDateInfo data;
    int32_t receita, despesa;           /* EIncomeType ou EExpenseType; a outra fica em -1 */
} uvria_TTransacao;
UVRIA_TAMANHO_FIXO(uvria_TTransacao, 0x1c);
enum { UVRIA_PAISES_COM_LIGA = 9, UVRIA_NIVEIS_DE_TORCIDA = 5, UVRIA_FASES_CONTINENTAIS = 7, UVRIA_FASES_NACIONAIS = 5 };
enum { UVRIA_RECEITAS = 7, UVRIA_DESPESAS = 6 };
typedef struct { int32_t primeiro, ultimo; } uvria_PremioDaLiga;
typedef struct { int32_t minimo, maximo; } uvria_FaixaDeRenda;
typedef struct { int32_t receitas[UVRIA_RECEITAS], despesas[UVRIA_DESPESAS]; } uvria_Balanco;

typedef struct {
    int32_t cota_tv[UVRIA_PAISES_COM_LIGA];                         /* por temporada (ESeasonID) */
    uvria_PremioDaLiga premio_liga[UVRIA_PAISES_COM_LIGA][2];       /* 0x24, por divisão */
    int32_t premio_continental1[UVRIA_FASES_CONTINENTAIS]; /* 0xb4, por fase alcançada (ECupFinish) */
    int32_t premio_continental2[UVRIA_FASES_CONTINENTAIS]; /* 0xd0 */
    int32_t premio_supercopa_continental[2]; /* 0xec */
    int32_t premio_supercopa_nacional[2];    /* 0xf4 */
    int32_t premio_copa_nacional[UVRIA_FASES_NACIONAIS];            /* 0xfc */
    uvria_FaixaDeRenda loja[UVRIA_NIVEIS_DE_TORCIDA];               /* 0x110, por semana, da maior torcida para a menor */
    uvria_PremioDaLiga cota_semanal[2];                             /* 0x138, por divisão */
    int32_t cota_tv_continental;    /* 0x148 */
    uvria_FaixaDeRenda patrocinio;
    uvria_Balanco ano;              /* 0x154, por EIncomeType e EExpenseType */
    uvria_Balanco mes;              /* 0x188 */
    int32_t saldo;                  /* 0x1bc */
    int32_t saldo_na_tela[2];       /* 0x1c0, de onde saem as moedas */
    int32_t total_transacoes;       /* 0x1c8 */
    uvria_TTransacao *transacoes;   /* 0x1cc */
} uvria_CCompFinance;
UVRIA_LAYOUT32(uvria_CCompFinance, premio_continental1, 0xb4);
UVRIA_LAYOUT32(uvria_CCompFinance, cota_tv_continental, 0x148);
UVRIA_LAYOUT32(uvria_CCompFinance, ano, 0x154);
UVRIA_LAYOUT32(uvria_CCompFinance, mes, 0x188);
UVRIA_LAYOUT32(uvria_CCompFinance, transacoes, 0x1cc);

typedef struct {
    uint8_t anos;
    uint8_t desconhecido_1[3];
    int32_t salario;
} uvria_TPlayerContractStatus;

typedef struct uvria_CMessageBox uvria_CMessageBox;
typedef bool uvria_retorno_caixa(int32_t opcao, void *dado);
#endif
