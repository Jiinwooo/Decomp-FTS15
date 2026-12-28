package ouroboros.uvriafts15;

import android.content.Context;
import android.content.SharedPreferences;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.os.ParcelFileDescriptor;
import java.io.DataInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.charset.StandardCharsets;
import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

/** Sessões DPS2 do BP3. Só o usuário escolhe se e onde exportar o JSON. */
public final class UvriaDiag {
    // Mesmos offsets dos leitores corpoCaixaPreta e corpoDiagNativo do BP3.
    private static final int DPS2 = 6592, CXH = DPS2/4, CXA = CXH+16, NX = 300;
    private static final int FPS = 16640/4, SG = 16768, TAM = 17424;
    private static boolean instalado;
    private String etapa, erro, thread;
    private int travamento;
    private static volatile long inicioQuadro;
    private static volatile boolean alerta;
    private static Handler principal;
    private static File pasta;
    private static SharedPreferences prefs;
    private static volatile boolean ativo;
    private static native boolean inicia(int fd, int numero);
    private static native void passo();

    private static File arquivo(int numero) {
        return new File(pasta, "s" + numero + ".bin");
    }

    static UvriaDiag anterior(Context app, SharedPreferences p) {
        prefs = p;
        pasta = new File(app.getFilesDir(), "diag");
        int n = p.getInt("sessao", 0);
        UvriaDiag d = null;
        if (!ativo && n > 0 && p.getBoolean("nativo", false)) {
            File arq = arquivo(n);
            try (DataInputStream f = new DataInputStream(new FileInputStream(arq))) {
                byte[] dados = new byte[arq.length() == DPS2 ? DPS2 : TAM];
                f.readFully(dados);
                UvriaDiag lido = new UvriaDiag(dados);
                if (lido.w[0] == 0x32535044 && lido.w[1] == n) d = lido;
            } catch (IOException e) {
                // Um arquivo incompleto não impede a abertura.
            }
        }
        if (d == null) {
            d = new UvriaDiag(new byte[DPS2]);
            d.w[2] = p.getInt("inicio", 0);
        }
        d.etapa = p.getString("etapa", null);
        d.erro = p.getString("excecao", null);
        d.travamento = p.getInt("travamento", 0);
        return d;
    }

    // Guarda só classes e pontos de chamada. Mensagens podem conter dados pessoais.
    static void preparar() {
        prefs.edit().remove("excecao").remove("travamento").putBoolean("nativo", false)
                .putInt("inicio", (int)(System.currentTimeMillis()/1000)).commit();
        Thread.UncaughtExceptionHandler padrao = Thread.getDefaultUncaughtExceptionHandler();
        if (instalado || padrao == null) return;
        Thread.setDefaultUncaughtExceptionHandler((thread, erro) -> {
            try {
                StringBuilder pilha = new StringBuilder();
                Throwable e = erro;
                for (int n = 0; n < 4 && e != null; n++, e = e.getCause()) {
                    if (n > 0) pilha.append("\nCausa: ");
                    pilha.append(e.getClass().getName());
                    StackTraceElement[] itens = e.getStackTrace();
                    for (int i = 0; i < Math.min(8, itens.length); i++)
                        pilha.append("\n").append(itens[i]);
                }
                prefs.edit().putString("excecao", pilha.toString()).commit();
            } finally {
                padrao.uncaughtException(thread, erro);
            }
        });
        instalado = true;
    }

    // Chamado logo após System.loadLibrary, antes de criar a thread OpenGL.
    public static void abrir() {
        if (ativo || pasta == null || (!pasta.isDirectory() && !pasta.mkdirs())) return;
        int n = prefs.getInt("sessao", 0) + 1;
        int modo = ParcelFileDescriptor.MODE_CREATE | ParcelFileDescriptor.MODE_READ_WRITE
                | ParcelFileDescriptor.MODE_TRUNCATE;
        try (ParcelFileDescriptor f = ParcelFileDescriptor.open(arquivo(n), modo)) {
            ativo = inicia(f.detachFd(), n);
            if (ativo) {
                prefs.edit().putInt("sessao", n).putBoolean("nativo", true).commit();
                if (n > 10) arquivo(n - 10).delete();
            }
        } catch (IOException e) {
            // Sem espaço para o DPS2, o marcador da atividade ainda funciona.
        }
    }

    // No FTS15 o vigia observa step pela thread da interface. Uma pausa
    // ou um intervalo sem pedidos de desenho não dispara o aviso. Não
    // injeta sinais na GLThread nem muda a cadência do jogo.
    private static final Runnable vigia = new Runnable() {
        @Override public void run() {
            long inicio = inicioQuadro;
            long atraso = SystemClock.uptimeMillis() - inicio;
            if (inicio != 0 && atraso >= 6000 && !alerta) {
                alerta = true;
                prefs.edit().putInt("travamento", (int)atraso).commit();
                if (inicioQuadro != inicio) limparAlerta();
            }
            principal.postDelayed(this, 2000);
        }
    };

    private static void limparAlerta() {
        if (alerta) {
            prefs.edit().remove("travamento").commit();
            alerta = false;
        }
    }

    public static void retoma() {
        if (!ativo) return;
        if (principal == null) principal = new Handler(Looper.getMainLooper());
        principal.removeCallbacks(vigia);
        principal.postDelayed(vigia, 2000);
    }

    public static void pausa() {
        if (principal != null) principal.removeCallbacks(vigia);
        fimDoQuadro();
    }

    public static void antesDoQuadro() {
        if (!ativo) return;
        inicioQuadro = SystemClock.uptimeMillis();
        passo();
    }

    static void fimDoQuadro() {
        inicioQuadro = 0;
        limparAlerta();
    }

    private static String texto(byte[] dados, int pos, int limite) {
        int n = 0;
        while (n < limite && dados[pos+n] != 0) n++;
        return n == 0 ? null : new String(dados, pos, n, StandardCharsets.UTF_8);
    }

    private final int[] w = new int[TAM/4];
    private final String[] modulos = new String[2];
    UvriaDiag(byte[] dados) {
        ByteBuffer.wrap(dados).order(ByteOrder.LITTLE_ENDIAN).asIntBuffer()
                .get(w, 0, Math.min(w.length, dados.length / 4));
        if (w[SG/4] == 0x314e4753) {
            modulos[0] = texto(dados, SG+16, 64);
            modulos[1] = texto(dados, SG+80, 64);
            thread = texto(dados, SG+144, 32);
        }
    }

    boolean queda() { return (w[4] & 2) != 0 && w[16] == 0x4e495347; }
    boolean temAviso() { return queda() || erro != null || etapa != null || travamento > 0; }
    String nome() { return "uvria_fts15_diag_" + w[2] + "_" + w[1] + ".json"; }
    private static String hex(int v) { return "0x" + Integer.toHexString(v); }
    private String sinal() {
        switch (w[17]) {
            case 11: return "SIGSEGV";
            case 7: return "SIGBUS";
            case 6: return "SIGABRT";
            case 4: return "SIGILL";
            case 8: return "SIGFPE";
            default: return "SIG" + w[17];
        }
    }
    private String local(int indice) {
        int i = indice - 20;
        if ((w[61] & (1 << i)) != 0) return "libFTS15.so+" + hex(w[indice] - w[13]);
        return modulos[i] != null ? modulos[i] : "fora da libFTS15";
    }
    String resumo() {
        String resumo = etapa == null ? "" : "\n" + etapa;
        if (queda()) resumo += "\n" + sinal() + " · quadro " + w[60] + "\nPC " + local(20) + "\nLR " + local(21);
        if (erro != null) resumo += "\n" + erro.split("\n", 2)[0];
        if (travamento > 0) resumo += "\nQuadro sem resposta por pelo menos " + (travamento/1000) + " s.";
        return resumo.trim();
    }

    private JSONArray historico() throws JSONException {
        JSONArray lista = new JSONArray();
        if (w[CXH] != 0x31505843 || w[CXH+1] < 1 || w[CXH+1] > NX) return lista;
        int fim = queda() ? w[38] : w[CXA + 8*(w[CXH+1]-1)];
        for (int i=Math.min(NX, w[CXH+2]); i>0; i--) {
            int a = CXA + 8*((w[CXH+1]-i+NX)%NX);
            if (fim - w[a] > 30000) continue;
            lista.put(new JSONObject().put("at_ms", w[a]).put("frame", w[a+2])
                    .put("fps_x10", w[a+6] & 65535).put("frame_ms", w[a+6] >>> 16));
        }
        return lista;
    }

    String json() throws JSONException {
        JSONObject j = new JSONObject().put("schema_version", 1);
        j.put("mod", new JSONObject().put("name", "Uvria FTS15").put("version", "2.09-uvria.2")
                .put("build_id", 61).put("base_lib", "libFTS15.so"));
        j.put("device", new JSONObject().put("model", Build.MODEL)
                .put("android_version", Build.VERSION.RELEASE).put("api_level", Build.VERSION.SDK_INT)
                .put("process_abi", w[0] == 0 ? JSONObject.NULL : w[13] == 0 ? "arm64-v8a" : "armeabi-v7a"));
        j.put("session", new JSONObject().put("number", w[1]).put("started_at_unix", w[2])
                .put("uptime_ms", queda() ? w[38] : w[3]).put("current", false));
        if (etapa != null) j.put("startup_stage", etapa);
        if (queda()) {
            JSONArray pilha = new JSONArray();
            pilha.put("pc " + local(20)).put("lr " + local(21));
            for (int i=0; i<20 && i<w[39]; i++) pilha.put("stack libFTS15.so+" + hex(w[40+i]-w[13]));
            JSONObject regs = new JSONObject().put("pc", hex(w[20])).put("lr", hex(w[21]))
                    .put("sp", hex(w[22])).put("cpsr", hex(w[23]));
            for (int i=0; i<13; i++) regs.put("r" + i, hex(w[24+i]));
            j.put("incident", new JSONObject().put("kind", "native_crash").put("confirmed", true)
                    .put("evidence_source", "signal_handler").put("signal", sinal()).put("si_code", w[18])
                    .put("fault_addr", hex(w[19])).put("lib_base", hex(w[13])).put("registers", regs)
                    .put("stack_trace", pilha).put("thread_id", w[37]).put("thread", thread)
                    .put("at_ms", w[38]).put("frame", w[60]));
        } else if (erro != null) {
            j.put("incident", new JSONObject().put("kind", "java_crash").put("confirmed", true)
                    .put("evidence_source", "uncaught_exception_handler")
                    .put("exception_type", erro.split("\n", 2)[0]).put("stack_trace", new JSONArray(erro.split("\n"))));
        } else if (travamento > 0) {
            j.put("incident", new JSONObject().put("kind", "possible_hang").put("confirmed", false)
                    .put("evidence_source", "frame_watchdog").put("duration_ms", travamento));
        } else if (etapa != null) {
            j.put("incident", new JSONObject().put("kind", "unexpected_exit").put("confirmed", false)
                    .put("evidence_source", "session_marker"));
        } else j.put("incident", JSONObject.NULL);
        JSONArray eventos = new JSONArray();
        for (int i=Math.min(512, w[5]); i>0; i--) {
            int k = 64 + 3*((w[6]-i) & 511);
            int tipo = w[k+1] & 65535;
            String nome = tipo == 102 ? "quadro" : tipo == 9 ? "quadro_lento" :
                    tipo == 103 ? "falha_captador" : "inicio";
            eventos.put(new JSONObject().put("at_ms", w[k]).put("type", nome).put("a", w[k+2]).put("b", w[k+1] >>> 16));
        }
        JSONObject desempenho = new JSONObject().put("frames", w[1600]).put("total_ms", w[1601])
                .put("worst_frame_ms", w[1605]).put("over_100_ms", w[1603]);
        if (w[FPS] == 0x31535046 && w[FPS+13] > 0) {
            desempenho.put("min_fps_x10", w[FPS+16]).put("max_fps_x10", w[FPS+17])
                    .put("mean_fps_x10", w[FPS+19] / w[FPS+13]);
        }
        j.put("events", eventos).put("performance", desempenho).put("last_30s", historico());
        j.put("notes", "DPS2. Em ARM64 os endereços da lib são relativos e os demais valores têm os 32 bits baixos. A pilha contém endereços candidatos.");
        return j.toString(2);
    }
}
