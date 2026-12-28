/* Função da original que ficou de fora (anúncio, placar em rede, multijogador, teste): devolve zero e avisa uma vez no registro. */
extern int __android_log_print(int nivel, const char *quem, const char *formato, ...);
#define UVRIA_VAZIA(nome, original) \
    long nome(void) { static char ja; if (!ja) { ja = 1; __android_log_print(4, "UVRIA", "desligada: %s", original); } return 0; }
/* construtor e destruidor devolvem o próprio objeto */
#define UVRIA_VAZIA_OBJETO(nome, original) \
    void *nome(void *este) { static char ja; if (!ja) { ja = 1; __android_log_print(4, "UVRIA", "desligada: %s", original); } return este; }
