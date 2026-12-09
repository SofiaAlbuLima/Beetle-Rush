# Manual do Beetle Rush

## Objetivo

Estacione cada New Beetle em uma vaga do mesmo tipo antes que o motorista perca a paciência. Administre as vagas ocupadas enquanto os carros aguardam o fim do tempo de permanência.

## Instalação e execução

1. Instale as ferramentas de compilação e a biblioteca ncurses (Debian, Ubuntu, Linux Mint e derivados):

   ```bash
   sudo apt update
   sudo apt install build-essential libncurses-dev
   ```

2. Abra o terminal na pasta principal do projeto.
3. Execute `make` para compilar.
4. Execute `make run` para iniciar.
5. Escolha a dificuldade com as setas e confirme com Enter.
6. Bom jogo!

Para remover o executável gerado, execute `make clean`.

## Dificuldades

Cada dificuldade define quantas vagas de cada tipo existem e quanto tempo de paciência cada veículo tem:

| Dificuldade | Comum | Táxi | Elétrico | PCD | Paciência |
|---|---:|---:|---:|---:|---:|
| Fácil | 4 | 2 | 1 | 1 | 25 s |
| Médio | 2 | 2 | 2 | 2 | 18 s |
| Difícil | 1 | 2 | 3 | 2 | 12 s |

## Regras

- O jogador inicia com três vidas.
- Há oito vagas, em duas linhas de quatro, com tipos definidos pela dificuldade escolhida.
- A tela mostra o veículo atual, com sua paciência restante, e o próximo veículo.
- O veículo atual pode ser estacionado em qualquer vaga livre.
- Estacionar em uma vaga do mesmo tipo do veículo soma 10 pontos, mais um bônus igual aos segundos de paciência que restavam ao veículo.
- Estacionar em uma vaga de tipo diferente custa uma vida e não gera pontos. O veículo ocupa a vaga mesmo assim.
- O veículo estacionado ocupa a vaga por um tempo aleatório entre 8 e 15 segundos.
- Quando o tempo de permanência termina, a vaga é liberada automaticamente e o jogador recebe 5 pontos. Isso vale também para veículos estacionados em vaga errada.
- Se a paciência do veículo atual chegar a zero, o jogador perde uma vida e o próximo veículo passa a ser o atual.
- A troca entre o veículo atual e o próximo pode ser feita uma vez por turno. Os veículos apenas trocam de posição, nenhum deles é descartado. Um novo turno começa sempre que o veículo atual é estacionado ou perde a paciência.
- A partida termina quando o jogador perde as três vidas, por falta de paciência ou por estacionamentos em vagas erradas.

## Controles

- Setas: selecionar uma vaga na grade.
- Enter: estacionar o veículo atual na vaga selecionada.
- T: trocar o veículo atual pelo próximo, uma vez por turno.

## Concorrência: threads

A execução possui a thread principal, que recebe os comandos e desenha a interface, e duas threads de trabalho criadas com `pthread_create()`.

### Thread de paciência

A função `controlar_paciencia()` espera um segundo entre atualizações e reduz a paciência do veículo atual. Quando o contador chega a zero, ela reduz as vidas e avança a fila de veículos. Se as vidas chegarem a zero, marca o fim da partida.

### Thread de saída

A função `controlar_saida()` percorre as vagas ocupadas e reduz o tempo restante de cada uma. Ao chegar a zero, libera a vaga e soma 5 pontos à pontuação.

As duas threads executam em paralelo com a thread principal. Elas não chamam funções do ncurses, somente a thread principal desenha a tela. Isso evita que diferentes threads tentem controlar a interface ao mesmo tempo.

## Sincronização: semáforo

O estado do jogo é compartilhado entre as três threads. Por exemplo, a thread de paciência altera vidas e veículos, a thread de saída altera vagas e pontuação, e a thread principal também altera esses dados quando o jogador estaciona ou troca um veículo.

Para evitar condições de corrida, `Jogo` possui um semáforo POSIX chamado `semaforo_jogo`, inicializado com valor 1 por `sem_init()`.

Antes de acessar o estado compartilhado, cada fluxo chama `sem_wait()`. Como o valor inicial é 1, apenas um fluxo consegue entrar na região crítica por vez. Os demais ficam bloqueados até a liberação. Ao terminar, o fluxo chama `sem_post()` para liberar o acesso. A interface mantém o semáforo durante a leitura dos dados usados para desenhar a tela e durante o processamento de cada comando.

Ao terminar a partida, a thread principal sinaliza a parada das threads e espera seu encerramento com `pthread_join()`. Somente depois disso o semáforo é destruído com `sem_destroy()`.

## Onde encontrar a implementação

- `src/interface.cpp`: criação, execução e encerramento das threads; funções de sincronização; interface e regras do turno.
- `include/interface.hpp`: estrutura `Jogo`, que contém os dados compartilhados, o semáforo e os identificadores das threads.
- `src/estacionamento.cpp`: criação do estacionamento e ocupação das vagas.
- `src/vaga.cpp`: criação e verificação de compatibilidade das vagas.
- `src/veiculo.cpp`: criação aleatória dos veículos e conversão do tipo para texto.

## Encerramento

A partida termina quando as três vidas são perdidas. A tela final apresenta a pontuação final, as vidas restantes e o motivo do fim da partida. Pressione qualquer tecla para fechar o jogo.
