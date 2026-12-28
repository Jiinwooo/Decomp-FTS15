/* Calendário da carreira: o ano fornecido está no registro de saída. */
#include "uvria_CSeasonSchedule.h"
static int uvria_dias_mes_get_3(int mes,int ano){
    switch(mes){case 1:return (ano&3)?28:29;case 3:case 5:case 8:case 10:return 30;default:return 31;}
}
static void uvria_avanca_data_get_3(uvria_CDateInfo *d,int *cap){
    if(d->dia<*cap){d->dia++;return;}d->dia=1;d->mes++;if(d->mes==12){d->mes=0;d->ano=(unsigned)d->ano+1;}*cap=uvria_dias_mes_get_3(d->mes,d->ano);
}
static void uvria_recua_data_get_3(uvria_CDateInfo *d){
    if(d->dia>1){d->dia--;return;}if(d->mes==0){d->mes=11;d->ano=(unsigned)d->ano-1;}else d->mes--;d->dia=uvria_dias_mes_get_3(d->mes,d->ano);
}
/* _Z22GetDateFromYearWeekDayi4EDayR9CDateInfo @0034839c
 * Os seis defaults dos switches desenrolados (0x348700, 0x348814, 0x348940, 0x348a6c, 0x348ba4 e 0x348c88; duas instruções cada) exigem mês fora de 0..12. Começa em janeiro, o avanço converte 12 imediatamente em 0 e o recuo de janeiro retorna dezembro. Nenhuma das seis entradas pode ocorrer.
*/
void uvria_GetDateFromYearWeekDay(int semana,int dia,uvria_CDateInfo *data){
    int ano=data->ano;unsigned base=(unsigned)ano-1899;
    for(int y=1900;y<ano;y++)if(((y&3)==0&&y%100!=0)||y%400==0)base++;
    int dow=(int)base%7,cap=31;data->mes=0;data->dia=1;
    while(semana>0){for(int i=0;i<7;i++)uvria_avanca_data_get_3(data,&cap);semana--;}
    /* Ao recuar por semanas, a original não atualiza a capacidade usada no acerto final do dia da semana. */
    while(semana<0){for(int i=0;i<7;i++)uvria_recua_data_get_3(data);semana++;}
    while(dow!=dia){dow++;if(dow==7)dow=0;uvria_avanca_data_get_3(data,&cap);}
}
