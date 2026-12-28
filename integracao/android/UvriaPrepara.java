package ouroboros.uvriafts15;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.SharedPreferences;
import android.os.Build;
import android.os.Process;
import android.content.Context;
import android.content.Intent;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.TextView;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import android.widget.Toast;
import org.json.JSONException;

public final class UvriaPrepara extends Activity {
    private TextView mensagem;

    // Um marcador local sobrevive à morte do processo mesmo sem exceção Java.
    // Só gravamos durante a abertura. Sair do app nessa fase também deixa a marca.
    private static SharedPreferences diagnostico;
    private static int quadros;

    private static String sistema() {
        String abi = Build.VERSION.SDK_INT >= 23 ? (Process.is64Bit() ? "64 bits" : "32 bits") : "ARM";
        return "Teste 2 · Android " + Build.VERSION.RELEASE + " · " + abi;
    }

    private static void marca(String etapa) {
        if (diagnostico != null)
            diagnostico.edit().putString("etapa", sistema() + "\n" + etapa).commit();
    }

    public static void iniciaTela() {
        marca("JNI e expansão configurados. Criando a tela.");
    }

    public static void aposQuadro() {
        UvriaDiag.fimDoQuadro();
        if (quadros >= 300) return;
        int n = ++quadros;
        if (n == 300) {
            if (diagnostico != null) diagnostico.edit().remove("etapa").commit();
        } else if (n == 1 || n == 10 || n == 15 || n == 30 || n == 60 || n == 120) {
            marca("Último marco atingido pelo motor: quadro " + n + ".");
        }
    }

    public static File expansao(Context contexto) {
        return new File(contexto.getFilesDir(), "uvria-main59.obb");
    }

    private void copia(String nome, File destino, long tamanho) throws IOException {
        if (destino.isFile() && destino.length() > 0 && (tamanho == 0 || destino.length() == tamanho)) return;
        File parcial = File.createTempFile("uvria", ".tmp", destino.getParentFile());
        try {
            try (InputStream entrada = getAssets().open("uvria/" + nome);
                 FileOutputStream saida = new FileOutputStream(parcial)) {
                byte[] bloco = new byte[131072];
                int n;
                while ((n = entrada.read(bloco)) != -1) saida.write(bloco, 0, n);
                saida.getFD().sync();
            }
            if (parcial.length() == 0 || (tamanho != 0 && parcial.length() != tamanho)
                    || !parcial.renameTo(destino)) throw new IOException("Falha ao copiar " + nome);
        } finally {
            parcial.delete();
        }
    }

    private void prepara() {
        try {
            copia("main.obb", expansao(this), 115616867L);
            // O motor usa esta mesma pasta em MainActivity.onStart.
            File pasta = getExternalFilesDir(null);
            if (pasta == null) pasta = getFilesDir();
            String[] dados = getAssets().list("uvria/dados");
            if (dados == null || dados.length != 6) throw new IOException("Dados iniciais incompletos");
            for (String nome : dados)
                copia("dados/" + nome, new File(pasta, nome), 0);
            runOnUiThread(() -> {
                if (isFinishing() || isDestroyed()) return;
                quadros = 0;
                marca("Arquivos prontos. Abrindo a atividade do jogo.");
                startActivity(new Intent().setClassName(this, "com.firsttouchgames.fts15.MainActivity"));
                finish();
            });
        } catch (IOException | SecurityException erro) {
            runOnUiThread(() -> mensagem.setText("Não foi possível preparar o jogo. Verifique o espaço livre e reabra o aplicativo.\n" + erro.getMessage()));
        }
    }

    @Override public void onCreate(Bundle estado) {
        super.onCreate(estado);
        mensagem = new TextView(this);
        mensagem.setGravity(Gravity.CENTER);
        mensagem.setTextSize(20);
        setContentView(mensagem);
        diagnostico = getSharedPreferences("abertura", MODE_PRIVATE);
        relatorio = UvriaDiag.anterior(this, diagnostico);
        if (!relatorio.temAviso()) {
            iniciar();
            return;
        }
        aviso = relatorio.resumo();
        mostraAviso();
    }

    private UvriaDiag relatorio;
    private String aviso;

    private void mostraAviso() {
        AlertDialog.Builder janela = new AlertDialog.Builder(this)
                .setTitle("Uvria FTS15 · Diagnóstico")
                .setMessage(aviso + "\nSe o jogo fechou sozinho, salve o diagnóstico ou faça uma captura.")
                .setPositiveButton("Tentar novamente", (dialogo, botao) -> iniciar())
                .setOnCancelListener(dialogo -> finish());
        janela.setNeutralButton("Salvar diagnóstico", (dialogo, botao) -> {
            Intent salvar = new Intent(Intent.ACTION_CREATE_DOCUMENT)
                    .addCategory(Intent.CATEGORY_OPENABLE).setType("application/json")
                    .putExtra(Intent.EXTRA_TITLE, relatorio.nome());
            if (salvar.resolveActivity(getPackageManager()) != null) startActivityForResult(salvar, 15);
            else {
                Toast.makeText(this, "Não há seletor de arquivos. Faça uma captura.", Toast.LENGTH_LONG).show();
                mostraAviso();
            }
        });
        janela.show();
    }

    @Override protected void onActivityResult(int codigo, int resultado, Intent dados) {
        super.onActivityResult(codigo, resultado, dados);
        if (codigo != 15 || relatorio == null) return;
        if (resultado == RESULT_OK && dados != null && dados.getData() != null) {
            try {
                try (OutputStream out = getContentResolver().openOutputStream(dados.getData())) {
                    if (out == null) throw new IOException();
                    out.write(relatorio.json().getBytes("UTF-8"));
                }
                Toast.makeText(this, "Diagnóstico salvo", Toast.LENGTH_SHORT).show();
            } catch (IOException | JSONException | SecurityException e) {
                Toast.makeText(this, "Não foi possível salvar. Faça uma captura.", Toast.LENGTH_LONG).show();
            }
        }
        mostraAviso();
    }

    private void iniciar() {
        UvriaDiag.preparar();
        mensagem.setText(sistema() + "\nPreparando os arquivos do jogo…");
        marca("Preparando os arquivos do jogo.");
        new Thread(this::prepara, "uvria-prepara").start();
    }
}
