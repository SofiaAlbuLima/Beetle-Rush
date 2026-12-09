# Beetle Rush

**Um jogo de gerenciamento de estacionamento inspirado no Volkswagen New Beetle.**

Beetle Rush é um jogo de gerenciamento em que o jogador precisa estacionar New Beetles nas vagas corretas, administrar o tempo de paciência dos motoristas e liberar espaço para os próximos veículos.

O manual completo do jogo está em [`docs/MANUAL.md`](docs/MANUAL.md).

## Como funciona o jogo

- O estacionamento possui oito vagas, distribuídas em duas linhas.
- Cada vaga é destinada a um tipo de veículo: comum, táxi, elétrico ou PCD.
- O jogador começa com três vidas.
- A tela mostra o veículo atual e o próximo veículo.
- O jogador pode trocar o veículo atual pelo próximo uma vez por turno. A troca não descarta nenhum veículo: os dois apenas mudam de posição.
- O veículo atual possui um tempo de paciência. Se esse tempo acabar antes de ele ser estacionado, o jogador perde uma vida e o próximo veículo passa a ser o atual.
- O jogador pode estacionar o veículo em qualquer vaga livre. Se o tipo da vaga for diferente do tipo do veículo, o jogador perde uma vida, mas o veículo ocupa a vaga mesmo assim.
- Um veículo estacionado ocupa a vaga durante um período aleatório entre 8 e 15 segundos. Quando esse período termina, uma thread libera a vaga automaticamente.
- Cada estacionamento correto vale 10 pontos, mais um bônus igual aos segundos de paciência que restavam ao veículo. Estacionar em vaga errada não gera pontos.
- Cada saída concluída vale mais 5 pontos, inclusive a de um veículo estacionado em vaga errada.
- A partida termina quando as três vidas são perdidas, seja por falta de paciência, seja por estacionamentos em vagas erradas.

## Dificuldades

As três dificuldades mantêm as distribuições de vagas definidas no projeto:

| Dificuldade | Comum | Táxi | Elétrico | PCD |
|---|---:|---:|---:|---:|
| Fácil | 4 | 2 | 1 | 1 |
| Médio | 2 | 2 | 2 | 2 |
| Difícil | 1 | 2 | 3 | 2 |

O tempo inicial de paciência também varia conforme a dificuldade: 25 segundos no fácil, 18 no médio e 12 no difícil.

## Controles

| Tecla | Ação |
|---|---|
| Setas | Movimentar a seleção pelas vagas |
| Enter | Estacionar o veículo atual na vaga selecionada |
| T | Trocar o veículo atual pelo próximo (uma vez por turno) |

## Tecnologias utilizadas

- C++17
- POSIX Threads (`pthread`)
- Semáforos POSIX (`semaphore.h`)
- ncurses

## Threads e semáforos

O jogo utiliza a thread principal para receber os comandos do jogador e atualizar a interface. Além dela, são criadas duas threads de trabalho:

### Thread de paciência

A thread de paciência executa em paralelo à interface. A cada segundo, ela reduz o tempo de paciência do veículo atual. Quando o tempo chega a zero, o jogador perde uma vida e a fila de veículos avança. Se as vidas acabarem, a partida é encerrada.

### Thread de saída dos veículos

A thread de saída também executa em paralelo. A cada segundo, ela reduz o tempo de permanência dos veículos estacionados. Quando o tempo de um veículo termina, a thread libera a vaga e acrescenta cinco pontos à pontuação.

### Semáforo de exclusão mútua

As duas threads e a thread principal acessam informações compartilhadas, como vidas, pontuação, veículos e vagas. Para evitar condições de corrida, o projeto utiliza um semáforo POSIX inicializado com valor 1.

Antes de consultar ou modificar o estado compartilhado, cada fluxo executa `sem_wait()`. Ao terminar, executa `sem_post()`. Assim, somente um fluxo por vez acessa a região protegida. A interface também mantém o semáforo durante a leitura dos dados que serão desenhados, evitando que os valores mudem no meio da atualização da tela.

As threads são criadas com `pthread_create()` e encerradas com `pthread_join()`. O semáforo é destruído com `sem_destroy()` depois que as threads terminam.

## Como instalar e executar

No Linux Mint ou em outra distribuição baseada em Debian/Ubuntu, instale as ferramentas de compilação e a biblioteca ncurses:

```bash
sudo apt update
sudo apt install build-essential libncurses-dev
```

Na pasta do projeto, compile:

```bash
make
```

Execute:

```bash
make run
```

Para remover o executável gerado:

```bash
make clean
```

## Estrutura do projeto

```text
Beetle-Rush/
├── docs/
│   └── MANUAL.md
├── include/
│   ├── estacionamento.hpp
│   ├── interface.hpp
│   ├── vaga.hpp
│   └── veiculo.hpp
├── src/
│   ├── estacionamento.cpp
│   ├── interface.cpp
│   ├── main.cpp
│   ├── vaga.cpp
│   └── veiculo.cpp
├── Makefile
└── README.md
```

## Contexto acadêmico

Projeto desenvolvido para a disciplina SSC0140 — Sistemas Operacionais I, do Instituto de Ciências Matemáticas e de Computação (ICMC), Universidade de São Paulo (USP), feito por Lorena Moreira Borges  e Sofia Albuquerque Lima. O objetivo é demonstrar o uso de threads e semáforos em um jogo, como especificado no trabalho prático.

Este projeto é independente e não possui vínculo com a Volkswagen.