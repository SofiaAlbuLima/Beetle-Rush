# Manual do Beetle Rush

## Objetivo

Estacione cada New Beetle em uma vaga do mesmo tipo antes que o motorista perca a paciencia. Administre as vagas ocupadas enquanto os carros aguardam o fim do tempo de permanencia.

## Iniciando

1. Instale `build-essential` e `libncurses-dev`.
2. Abra o terminal na pasta principal do projeto.
3. Execute `make` para compilar.
4. Execute `make run` para iniciar.
5. Escolha a dificuldade com as setas e confirme com Enter.

## Regras

- O jogador inicia com tres vidas.
- Ha oito vagas, com tipos definidos pela dificuldade escolhida.
- O veiculo atual precisa ser estacionado em uma vaga livre do mesmo tipo.
- Um estacionamento correto soma 10 pontos.
- O veiculo estacionado ocupa a vaga por um tempo aleatorio entre 8 e 15 segundos.
- Quando o tempo de permanencia termina, a vaga e liberada automaticamente e o jogador recebe 5 pontos.
- O veiculo atual tem 25 segundos de paciencia no facil, 18 no medio e 12 no dificil.
- Se a paciencia chegar a zero, o jogador perde uma vida e o proximo veiculo passa a ser o atual.
- A troca entre o veiculo atual e o proximo pode ser feita uma vez por turno. Os veiculos apenas trocam de posicao; nenhum deles e descartado.
- A partida termina quando o jogador perde as tres vidas.

## Controles

- Setas: selecionar uma vaga na grade.
- Enter: tentar estacionar o veiculo atual.
- T: trocar o veiculo atual pelo proximo, uma vez no turno.

## Concorrencia: threads

A execucao possui a thread principal, que recebe os comandos e desenha a interface, e duas threads de trabalho criadas com `pthread_create()`.

### Thread de paciencia

A funcao `controlar_paciencia()` espera um segundo entre atualizacoes e reduz a paciencia do veiculo atual. Quando o contador chega a zero, ela reduz as vidas e avanca a fila de veiculos. Se as vidas chegarem a zero, marca o fim da partida.

### Thread de saida

A funcao `controlar_saida()` percorre as vagas ocupadas e reduz o tempo restante de cada uma. Ao chegar a zero, libera a vaga e atualiza a pontuacao.

As duas threads executam em paralelo com a thread principal. Elas nao chamam funcoes do ncurses; somente a thread principal desenha a tela. Isso evita que diferentes threads tentem controlar a interface ao mesmo tempo.

## Sincronizacao: semaforo

O estado do jogo e compartilhado entre as tres threads. Por exemplo, a thread de paciencia altera vidas e veiculos, a thread de saida altera vagas e pontuacao, e a thread principal tambem altera esses dados quando o jogador estaciona ou troca um veiculo.

Para evitar condicoes de corrida, `Jogo` possui um semaforo POSIX chamado `semaforo_jogo`, inicializado com valor 1 por `sem_init()`.

Antes de acessar o estado compartilhado, cada fluxo chama `sem_wait()`. Isso faz com que apenas um fluxo entre na regiao critica por vez. Ao terminar, chama `sem_post()` para liberar o acesso. A interface mantem o semaforo durante a leitura dos dados usados para desenhar a tela e durante o processamento de cada comando.

Ao terminar a partida, a thread principal sinaliza a parada das threads e espera seu encerramento com `pthread_join()`. Somente depois disso o semaforo e destruido com `sem_destroy()`.

## Onde encontrar a implementacao

- `src/interface.cpp`: criacao, execucao e encerramento das threads; funcoes de sincronizacao; interface e regras do turno.
- `include/interface.hpp`: estrutura `Jogo`, que contem os dados compartilhados, o semaforo e os identificadores das threads.
- `src/estacionamento.cpp`: criacao do estacionamento e ocupacao das vagas.
- `src/vaga.cpp`: criacao e verificacao de compatibilidade das vagas.
- `src/veiculo.cpp`: criacao aleatoria dos veiculos e conversao do tipo para texto.

## Encerramento

A partida termina quando as tres vidas sao perdidas. A tela final apresenta a pontuacao. Pressione qualquer tecla para fechar o jogo.
