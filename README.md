<p align="center">
  <img src=".github/uvria.svg" width="320" height="81" alt="Uvria">
</p>

<h1 align="center">First Touch Soccer 15</h1>

<p align="center">
  <img src=".github/fts15.svg" width="460" alt="FTS 15">
</p>

<p align="center">
  <strong>Uvria Development</strong> · Android e iOS<br>
  <a href="codigo/">Motor</a> &nbsp;·&nbsp;
  <a href="integracao/android/">Android</a> &nbsp;·&nbsp;
  <a href="integracao/ios/">iPhone</a>
  <br>Português · <a href="README.en.md">English</a>
</p>

## Decomp-FTS15

A Uvria Development mantém aqui a reescrita de First Touch Soccer 15, baseada na edição 2.09 para Android. O motor em C reúne a simulação das partidas, a carreira e as interfaces do jogo. Cada plataforma tem sua própria camada de integração com o dispositivo.

| Plataforma | Arquiteturas | Integração nativa |
| --- | --- | --- |
| Android | ARM 32 (`armeabi-v7a`) e ARM 64 (`arm64-v8a`) | [Java e JNI](integracao/android/) |
| iPhone | ARM 64 (`arm64`) | [C e Objective-C](integracao/ios/) · Uvria 15 [0.3.4, build 8](integracao/ios/identidade.h) |

## Organização do código

| Diretório | Conteúdo |
| --- | --- |
| [codigo/](codigo/) | Lógica das partidas, física, animação, renderização, áudio, menus, carreira e persistência dos dados. |
| [tipos/](tipos/) | Cabeçalhos com estruturas, assinaturas de funções, constantes e regras de alinhamento em memória. |
| [integracao/comum/](integracao/comum/) | Interfaces com bibliotecas externas e respostas locais para serviços indisponíveis. |
| [integracao/android/](integracao/android/) | Inicialização, arquivo de expansão, diagnóstico nativo e exportação de símbolos JNI. |
| [integracao/ios/](integracao/ios/) | Ciclo de vida do aplicativo, tela, entrada por toque, áudio, arquivos e comunicação com o motor. |
| [integracao/ios/motor/](integracao/ios/motor/) | Variantes do motor específicas do iPhone. |

### Como identificar a implementação de cada plataforma

O Android usa os 1.208 arquivos C de [codigo/](codigo/). No iPhone, 1.175 desses arquivos são compartilhados e 33 têm uma variante em [integracao/ios/motor/](integracao/ios/motor/). Cada variante substitui o arquivo de mesmo nome apenas no iOS.

Por exemplo, o painel da partida tem uma implementação para [Android](codigo/uvria_CGraphicsHUD_14.c) e outra para [iPhone](integracao/ios/motor/uvria_CGraphicsHUD_14.c). Já a [física da bola](codigo/uvria_CBall.c) é comum às duas plataformas.

## Guia de leitura

Os nomes dos arquivos seguem o componente do jogo. Um mesmo componente pode estar dividido entre vários arquivos com sufixos numéricos. Esses sufixos não indicam a arquitetura.

| Área | Ponto de entrada | O que consultar |
| --- | --- | --- |
| Partida | [CBall](codigo/uvria_CBall.c) | Movimento da bola, contato com os atletas e colisões. |
| Carreira | [CSeasonSchedule](codigo/uvria_CSeasonSchedule_gera.c) | Distribuição dos torneios no calendário da temporada. |
| Elencos | [CDataBase](codigo/uvria_CDataBase.c) | Relações entre times, jogadores e dados do modo de edição. |
| Perfil | [CMyProfile](codigo/uvria_CMyProfile.c) | Leitura do perfil, estatísticas e recuperação de dados salvos. |
| Interface | [CFEPanelScreen](codigo/uvria_CFEPanelScreen.c) | Organização dos painéis de uma tela. |
| Campo | [CGfxPitch](codigo/uvria_CGfxPitch.c) | Texturas e desenho do gramado. |
| Android | [UvriaPrepara](integracao/android/UvriaPrepara.java) | Inicialização da tela e localização do arquivo de expansão. |
| iPhone | [iphone.m](integracao/ios/iphone.m) | Eventos do UIKit, toques e apresentação dos quadros. |
| iPhone | [visor.c](integracao/ios/visor.c) | Ajustes de proporção e coordenadas da tela. |

## Compatibilidade entre arquiteturas

A principal diferença entre ARM 32 e ARM 64 está no tamanho dos ponteiros. Uma estrutura com ponteiros pode ocupar mais espaço em memória na versão de 64 bits, mesmo quando os dados gravados em disco têm tamanho fixo.

O cabeçalho [uvria_fts15_tipos.h](tipos/uvria_fts15_tipos.h) define as regras de alinhamento e as verificações de tamanho. O arquivo [uvria_disco.h](tipos/uvria_disco.h) trata da leitura e da gravação de blocos que contêm ponteiros. Ao alterar um campo usado em perfis ou partidas salvas, confira tanto a estrutura em memória quanto a representação em disco.

## Ressalvas da Uvria Development

- **Escopo da entrega.** O repositório contém os fontes da reescrita. Recursos do jogo, dependências externas e pacotes APK e IPA ficam fora do repositório. No iOS, [dados.s](integracao/ios/dados.s) referencia o bloco externo `dados.rodata`. Os fontes isolados são insuficientes para gerar os aplicativos completos.
- **Serviços online.** As rotinas em [uvria_semrede.c](integracao/comum/uvria_semrede.c) reproduzem as respostas necessárias ao modo individual sem conexão. A presença de uma função para multijogador, compras ou anúncios não indica que o serviço esteja ativo.
- **Compatibilidade.** A versão ARM 64 é uma adaptação da Uvria Development. Alterações em estruturas compartilhadas podem afetar as duas arquiteturas e a leitura de arquivos salvos em versões anteriores.
- **Direitos e distribuição.** Este é um projeto independente da Uvria Development. Consulte a [licença de consulta](LICENSE.md) e os [avisos de terceiros](THIRD_PARTY_NOTICES.md) antes de reutilizar o conteúdo.
