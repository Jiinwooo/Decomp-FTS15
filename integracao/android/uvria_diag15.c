/* Port dos blocos DPS2, CXP1, FPS1 e SGN1 do BP3
 * (brazukas/Brazukas_fonte/projeto/fonte/prime_diag.c e prime_hud.c).
 * O Java entrega um arquivo privado por processo. O mapeamento compartilhado
 * mantém os registros disponíveis mesmo se o processo morrer antes de fechar.
 * Sem JNI, alocações ou consulta ao carregador dinâmico no tratador. */
#define _GNU_SOURCE
#include <elf.h>
#include <fcntl.h>
#include <link.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/syscall.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

/* Índices em palavras do BP3. Reservamos também as áreas do vigia e GPU
 * sem misturar nelas estados específicos do DLS19. */
enum {
    CR = 16, EV = 64, NEV = 512, PF = EV + 3*NEV,
    CXH = PF + 48, CXA = CXH + 16, NX = 300, TV = CXA + 8*NX,
    FPS = TV + 96, SG = FPS + 32, GPU = SG + 64, TOTAL = (GPU+100)*4
};
_Static_assert(CXH*4 == 6592 && SG*4 == 16768 && TOTAL == 17424, "layout BP3");
static volatile uint32_t *dg;
static uint32_t inicio, ultimo;
static volatile sig_atomic_t quadro, retorno;
static int memoria = -1;
static const int sinais[] = {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT};
static struct sigaction anterior[5];
static uintptr_t base, inicio_codigo, limite;
extern const unsigned char __ehdr_start[] __attribute__((visibility("hidden")));

static uint32_t agora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint32_t)t.tv_sec * 1000u + (uint32_t)t.tv_nsec / 1000000u;
}

static uint32_t endereco(uintptr_t p) {
#ifdef __aarch64__
    if (p >= base && p < limite) return (uint32_t)(p - base);
#endif
    return (uint32_t)p;
}

/* dladdr e o carregador dinâmico não são seguros em um sinal. Copie
 * previamente só o nome (sem caminho) e o intervalo de cada trecho executável. */
typedef struct {
    uintptr_t inicio, fim, carga;
    char nome[52];
} Modulo;
static Modulo modulos[512];
static unsigned nmod;

static int cataloga(struct dl_phdr_info *info, size_t tamanho, void *ignorado) {
    (void)tamanho; (void)ignorado;
    if (!info->dlpi_name || !*info->dlpi_name) return 0;
    const char *p = strrchr(info->dlpi_name, '/');
    p = p ? p + 1 : info->dlpi_name;
    for (unsigned i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr) *h = info->dlpi_phdr + i;
        if (h->p_type != PT_LOAD || !(h->p_flags & PF_X)) continue;
        if (nmod == sizeof modulos / sizeof *modulos) return 1;
        Modulo *m = modulos + nmod++;
        m->carga = info->dlpi_addr;
        m->inicio = m->carga + h->p_vaddr;
        m->fim = m->inicio + h->p_memsz;
        size_t n = strnlen(p, sizeof m->nome - 1);
        memcpy(m->nome, p, n);
        m->nome[n] = 0;
    }
    return 0;
}

static void localiza(uintptr_t p, unsigned k) {
    volatile char *nome = (volatile char *)(dg + SG) + 16 + 64*k;
    nome[0] = 0;
    for (unsigned i = 0; i < nmod; i++) {
        const Modulo *m = modulos + i;
        if (p < m->inicio || p >= m->fim) continue;
        unsigned j = 0;
        while (m->nome[j]) { nome[j] = m->nome[j]; j++; }
        nome[j++] = '+'; nome[j++] = '0'; nome[j++] = 'x';
        uint32_t deslocamento = (uint32_t)(p - m->carga);
        int shift = 28;
        while (shift && !(deslocamento >> shift)) shift -= 4;
        for (; shift >= 0; shift -= 4)
            nome[j++] = "0123456789abcdef"[(deslocamento >> shift) & 15u];
        nome[j] = 0;
        break;
    }
}

static void captura(int sig, siginfo_t *info, void *ctx) {
    retorno = 0;
    const mcontext_t *c = &((ucontext_t *)ctx)->uc_mcontext;
    volatile uint32_t *r = dg + CR;
#ifdef __aarch64__
    uintptr_t pc = c->pc, lr = c->regs[30], sp = c->sp;
    r[7] = (uint32_t)c->pstate;
    for (int i = 0; i < 13; i++) r[8+i] = endereco(c->regs[i]);
#else
    uintptr_t pc = c->arm_pc, lr = c->arm_lr, sp = c->arm_sp;
    r[7] = c->arm_cpsr;
    r[8] = c->arm_r0; r[9] = c->arm_r1; r[10] = c->arm_r2; r[11] = c->arm_r3;
    r[12] = c->arm_r4; r[13] = c->arm_r5; r[14] = c->arm_r6; r[15] = c->arm_r7;
    r[16] = c->arm_r8; r[17] = c->arm_r9; r[18] = c->arm_r10;
    r[19] = c->arm_fp; r[20] = c->arm_ip;
#endif
    r[1] = sig; r[2] = info->si_code; r[3] = endereco((uintptr_t)info->si_addr);
    r[4] = endereco(pc); r[5] = endereco(lr); r[6] = (uint32_t)sp;
    r[21] = (uint32_t)syscall(SYS_gettid); r[22] = agora() - inicio;
    r[23] = 0;
    r[44] = quadro;
    r[45] = (pc >= inicio_codigo && pc < limite) | ((lr >= inicio_codigo && lr < limite) << 1);
    r[0] = 0x4e495347u;
    dg[4] |= 2;
    dg[SG] = 0x314e4753u; dg[SG+1] = r[21];
    localiza(pc, 0);
    localiza(lr, 1);
    volatile char *thread = (volatile char *)(dg + SG) + 144;
    thread[0] = 0;
    syscall(SYS_prctl, PR_GET_NAME, thread, 0, 0, 0);
    /* O kernel copia da própria pilha ou retorna erro. Um SP inválido não
     * pode causar outra queda. Só guardamos endereços do código do jogo. */
    if (memoria >= 0) {
        uintptr_t pilha[256];
        ssize_t n = pread64(memoria, pilha, sizeof pilha, (int64_t)sp);
        for (int i = 0; n > 0 && i < (int)(n / sizeof(uintptr_t)) && r[23] < 20; i++) {
            uintptr_t p = pilha[i];
            if (p >= inicio_codigo && p < limite) {
                r[24+r[23]] = endereco(p);
                r[23]++;
            }
        }
    }
    /* Mantém o tratador do Android e o tombstone. Se o ART resolver o
     * sinal e retornar, ele não conta como encerramento (como no BP3). */
    int i = 0;
    while (sinais[i] != sig) i++;
    const struct sigaction *old = &anterior[i];
    if (old->sa_handler == SIG_DFL) {
        sigaction(sig, old, NULL);
        if (info->si_code <= 0 || sig == SIGABRT) raise(sig);
        return;
    }
    if (old->sa_handler != SIG_IGN) {
        if (old->sa_flags & SA_SIGINFO) old->sa_sigaction(sig, info, ctx);
        else old->sa_handler(sig);
    }
    /* O debuggerd pode retornar com o sinal fatal pendente. Só a
     * continuação da mesma thread confirma que ela sobreviveu. */
    retorno = (sig_atomic_t)r[21];
}

static void evento(unsigned tipo, unsigned a, unsigned b) {
    unsigned h = dg[6] % NEV;
    volatile uint32_t *e = dg + EV + 3*h;
    e[0] = agora() - inicio;
    e[1] = tipo | (b << 16);
    e[2] = a;
    dg[6] = h + 1; dg[5]++; dg[3] = e[0];
}

static int inicia(int fd, unsigned numero) {
    if (dg) { close(fd); return 1; }
    void *p = MAP_FAILED;
    if (ftruncate(fd, TOTAL) == 0)
        p = mmap(NULL, TOTAL, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (p == MAP_FAILED) return 0;
    memset(p, 0, TOTAL);
    dg = p;
    inicio = agora();
    dg[0] = 0x32535044; dg[1] = numero; dg[2] = (uint32_t)time(NULL);
    memcpy((char *)p + 36, "2.09-uvria.2", sizeof "2.09-uvria.2");
    base = (uintptr_t)__ehdr_start;
#ifdef __aarch64__
    const Elf64_Ehdr *elf = (const void *)base;
    const Elf64_Phdr *ph = (const void *)(base + elf->e_phoff);
#else
    dg[13] = base;
    const Elf32_Ehdr *elf = (const void *)base;
    const Elf32_Phdr *ph = (const void *)(base + elf->e_phoff);
#endif
    for (int i = 0; i < elf->e_phnum; i++)
        if (ph[i].p_type == PT_LOAD && (ph[i].p_flags & PF_X)) {
            inicio_codigo = base + ph[i].p_vaddr;
            limite = inicio_codigo + ph[i].p_memsz;
        }
    dg[CXH] = 0x31505843u;
    dg[CXH+3] = (uint32_t)base; dg[CXH+4] = (uint32_t)((uint64_t)base >> 32);
    dg[CXH+5] = 100;
    dg[FPS] = 0x31535046u; dg[FPS+16] = UINT32_MAX;
    dl_iterate_phdr(cataloga, NULL);
    dg[14] = (uint32_t)(limite - base);
    memoria = open("/proc/self/mem", O_RDONLY | O_CLOEXEC);
    evento(1, 0, sizeof(void *) * 8);
    struct sigaction sa = {0};
    sa.sa_sigaction = captura;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    for (int i = 0; i < 5; i++) sigaddset(&sa.sa_mask, sinais[i]);
    for (int i = 0; i < 5; i++)
        if (sigaction(sinais[i], &sa, &anterior[i])) evento(103, sinais[i], 0);
    return 1;
}

/* No FTS15 cada chamada de step vem da GLThread. Medimos a cadência
 * dessa chamada, inclusive nos menus. Não inferimos a física a partir
 * dela nem alteramos o relógio do jogo. Os campos da bola ficam vazios. */
static uint32_t amostra, segundo, contagem, fps10;
static void ritmo(uint32_t t, uint32_t dt) {
    volatile uint32_t *f = dg + FPS;
    if (!ultimo || dt >= 1000) {
        segundo = t; contagem = fps10 = 0;
    } else {
        f[2]++; f[3] += dt * 100;
        if (dt * 1000 > f[4]) f[4] = dt * 1000;
        f[dt <= 17 ? 5 : dt <= 22 ? 6 : dt <= 28 ? 7 : dt <= 34 ? 8 :
          dt <= 50 ? 9 : dt <= 100 ? 10 : 11]++;
        contagem++;
        if (t - segundo >= 1000) {
            fps10 = contagem * 10000u / (t - segundo);
            f[13]++; f[19] += fps10;
            if (fps10 < 300) f[14]++;
            if (fps10 < 450) f[15]++;
            if (fps10 < f[16]) f[16] = fps10;
            if (fps10 > f[17]) f[17] = fps10;
            f[20]++;
            contagem = 0; segundo = t;
        }
    }
    if (!ultimo || t - amostra >= 100) {
        volatile uint32_t *h = dg + CXH;
        unsigned k = h[1] % NX;
        volatile uint32_t *a = dg + CXA + k*8;
        a[0] = t - inicio; a[2] = (unsigned)quadro;
        a[6] = (fps10 & 65535u) | ((ultimo && dt < 65536 ? dt : 0) << 16);
        h[1] = k + 1; h[2]++;
        amostra = t;
    }
}

static void passo(void) {
    if (!dg) return;
    if (retorno && retorno == (sig_atomic_t)syscall(SYS_gettid)) {
        retorno = 0;
        dg[4] &= ~2u;
        dg[CR] = 0;
        dg[CR+47]++;
    }
    uint32_t t = agora(), dt = t - ultimo;
    volatile uint32_t *pf = dg + PF;
    if (ultimo && dt < 1500) {
        pf[0]++; pf[1] += dt;
        if (dt > 50) pf[2]++;
        if (dt > 100) pf[3]++;
        if (dt > 250) pf[4]++;
        if (dt > pf[5]) { pf[5] = dt; pf[7] = t - inicio; }
        if (dt >= 150) evento(9, dt, 0);
    }
    quadro++;
    ritmo(t, dt);
    ultimo = t;
    if (quadro <= 60 || quadro % 45 == 0) evento(102, quadro, 0);
}

#ifndef UVRIA_TESTE_DIAG
#include <jni.h>
JNIEXPORT jboolean JNICALL Java_ouroboros_uvriafts15_UvriaDiag_inicia(JNIEnv *env, jclass cls, jint fd, jint numero) {
    (void)env; (void)cls;
    return inicia(fd, numero);
}
JNIEXPORT void JNICALL Java_ouroboros_uvriafts15_UvriaDiag_passo(JNIEnv *env, jclass cls) {
    (void)env; (void)cls;
    passo();
}
#endif
