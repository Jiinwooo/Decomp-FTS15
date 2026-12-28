/* Temporada: financas. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

UVRIA_JOGO(_ZN12CCompFinance8GetStatsEv) extern int32_t *uvria_CCompFinance_GetStats(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompFinance21CalculateGateReceiptsEi) extern int32_t uvria_CCompFinance_CalculateGateReceipts(uvria_CCompFinance *este, int32_t publico);

/* _ZN7CSeason18SetCurGateReceiptsEi @0033a068 */
void uvria_CSeason_SetCurGateReceipts(int32_t valor)
{
    uvria_temporada->bilheteria = valor;
}

/* _ZN7CSeason18GetCurGateReceiptsEv @0033a090 */
int32_t uvria_CSeason_GetCurGateReceipts(void)
{
    return uvria_temporada->bilheteria;
}

/* _ZN7CSeason15GetFinanceStatsEv @00334dcc */
int32_t * uvria_CSeason_GetFinanceStats(void)
{
    return uvria_CCompFinance_GetStats(uvria_temporada->financas);
}

/* _ZN7CSeason21CalculateGateReceiptsEi @00334afc */
int32_t uvria_CSeason_CalculateGateReceipts(int32_t publico)
{
    return uvria_CCompFinance_CalculateGateReceipts(uvria_temporada->financas, publico);
}

UVRIA_JOGO(_ZN12CCompFinance19GetTransactionCountEv) extern int32_t uvria_CCompFinance_GetTransactionCount(const uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompFinance15GetTransactionsEv) extern uvria_TTransacao * uvria_CCompFinance_GetTransactions(const uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompFinance16GetCurrentIncomeE11EIncomeType) extern int32_t uvria_CCompFinance_GetCurrentIncome(const uvria_CCompFinance *este, int32_t tipo);
UVRIA_JOGO(_ZN12CCompFinance18GetCurrentExpensesE12EExpenseType) extern int32_t uvria_CCompFinance_GetCurrentExpenses(const uvria_CCompFinance *este, int32_t tipo);

/* _ZN7CSeason19GetTransactionCountEv @00334d7c */
int32_t uvria_CSeason_GetTransactionCount(void)
{
    return uvria_CCompFinance_GetTransactionCount(uvria_temporada->financas);
}

/* _ZN7CSeason15GetTransactionsEv @00334da4 */
uvria_TTransacao * uvria_CSeason_GetTransactions(void)
{
    return uvria_CCompFinance_GetTransactions(uvria_temporada->financas);
}

/* _ZN7CSeason16GetCurrentIncomeE11EIncomeType @00334d24 */
int32_t uvria_CSeason_GetCurrentIncome(int32_t tipo)
{
    return uvria_CCompFinance_GetCurrentIncome(uvria_temporada->financas, tipo);
}

/* _ZN7CSeason17GetCurrentExpenseE12EExpenseType @00334d50 */
int32_t uvria_CSeason_GetCurrentExpense(int32_t tipo)
{
    return uvria_CCompFinance_GetCurrentExpenses(uvria_temporada->financas, tipo);
}

/* _ZN7CSeason10GetFinanceEv @00339390
*/
uvria_CCompFinance * uvria_CSeason_GetFinance(void)
{
    return uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->financas : NULL;
}
