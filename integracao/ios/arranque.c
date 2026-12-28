typedef int pthread_mutexattr_t;
#define PTHREAD_MUTEX_RECURSIVE 1
typedef void pthread_mutex_t;
extern int uvria_pthread_mutexattr_init(int *);
extern int uvria_pthread_mutexattr_settype(int *,int);
extern int uvria_pthread_mutex_init(void *, const int *);
extern char uvria_d_0070ca88[];
extern char uvria_d_0070e930[];
extern char uvria_d_00713fac[];
extern char uvria_d_00737a5c[];
extern char uvria_d_007dbbc8[];
extern char uvria_d_00891ac4[];
extern char uvria_d_0093216c[];
extern char uvria_d_009321d4[];
extern char uvria_d_00932320[];
extern char uvria_d_00932994[];
extern char uvria_d_009329b8[];
extern void uvria_CXGSFile_AsyncQueue_prepara_reserva(void);
extern void uvria_CXGSHttpDownload_cria(void *);
extern void uvria_CXGSMem_prepara_reserva(void);
extern void uvria_TTournamentRoundInfo_cria_vazia(void *);

void uvria_arranque(void)
{
    pthread_mutexattr_t a;
    uvria_pthread_mutexattr_init(&a);
    uvria_pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_t *travas[] = {(void *)(uvria_d_0070ca88 + 0), (void *)(uvria_d_00713fac + 0), (void *)(uvria_d_00737a5c + 0), (void *)(uvria_d_00891ac4 + 0), (void *)(uvria_d_0093216c + 0), (void *)(uvria_d_009321d4 + 0), (void *)(uvria_d_00932320 + 0), (void *)(uvria_d_00932994 + 0), (void *)(uvria_d_009329b8 + 0)};
    for (unsigned i = 0; i < sizeof travas / sizeof *travas; i++) uvria_pthread_mutex_init(travas[i], &a);
    uvria_CXGSMem_prepara_reserva();
    uvria_CXGSFile_AsyncQueue_prepara_reserva();
    uvria_TTournamentRoundInfo_cria_vazia(uvria_d_007dbbc8 + 0);
    uvria_CXGSHttpDownload_cria(uvria_d_0070e930 + 0);
}
