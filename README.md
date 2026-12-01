# Demonstração de Processos e Threads em C no Linux

Projeto didático com dois programas curtos em linguagem C que mostram, na prática, a diferença entre **processos** (criados com `fork()`) e **threads** (criadas com POSIX Threads/`pthread`). O foco é a clareza: o estudante executa, observa a saída e entende o que aconteceu.

---

## 1. Objetivo

Demonstrar por meio de código comentado e executável:

- como o `fork()` cria um processo filho independente;
- como `pthread_create()` cria threads dentro de um mesmo processo;
- quais identificadores aparecem na saída (`PID`, `PPID`, identificador da thread);
- o que se compartilha e o que não se compartilha entre processos e entre threads.

| Arquivo | Demonstração |
|---|---|
| `processos.c` | Criação de processos com `fork()`, `getpid()`, `getppid()`, `wait()` |
| `threads.c` | Criação de threads com `pthread_create()`, `pthread_self()`, `pthread_join()` |

---

## 2. Conceitos resumidos

**Processo** é um programa em execução, com o seu próprio espaço de endereçamento, PID e recursos. Quando um processo chama `fork()`, o sistema cria um novo processo (filho) que é uma cópia do pai. Os dois passam a executar a partir da instrução seguinte ao `fork()`, de forma independente. A cópia da memória usa *copy-on-write*: só é duplicada de fato quando um dos processos escreve nela.

**Thread** é uma linha de execução dentro de um processo. Todas as threads de um processo compartilham o mesmo PID, o mesmo espaço de endereçamento e os mesmos recursos; cada uma tem apenas sua própria pilha e contexto de execução. Por isso a comunicação entre threads é feita simplesmente acessando variáveis em comum, enquanto processos precisam de mecanismos de IPC.

---

## 3. Requisitos do ambiente

- Linux;
- compilador `gcc` instalado;
- suporte a POSIX Threads (`libpthread`, fornecida pelo sistema).

Não é necessário instalar bibliotecas externas.

---

## 4. Compilação

### Programa de processos

```bash
gcc processos.c -o processos
```

### Programa de threads

```bash
gcc threads.c -o threads -pthread
```

**O que faz a opção `-pthread`?**

Ela informa ao compilador e ao *linker* que o programa usa POSIX Threads. Na prática ela:

1. liga o programa à biblioteca `pthread` (para que `pthread_create`, `pthread_join` e `pthread_self` existam em tempo de execução);
2. habilita as macros e a compilação adequadas para código *thread-safe* (equivalente a definir `_REENTRANT`).

Sem `-pthread`, a compilação pode falhar na ligação (`undefined reference to pthread_create`) ou gerar um binário com comportamento incorreto.

---

## 5. Execução

```bash
./processos
./threads
```

Os dois programas terminam sozinhos; não é preciso interromper nada.

---

## 6. Saídas esperadas

Os números de PID e os identificadores de thread **mudam a cada execução** — isso é normal. Os exemplos abaixo foram obtidos em uma execução real.

### 6.1 `./processos`

```text
=== DEMONSTRACAO 1: PROCESSOS (fork) ===
[PAI] iniciando: PID=145058 PPID=144557
[PAI]   PID=145058 PPID=144557 valor=10
[PAI]   fork() retornou 145059 (PID do processo filho)
[FILHO] PID=145059 PPID=145058 valor=99
[FILHO] terminando.
[PAI]   wait() retornou 145059 (filho encerrado)
[PAI]   filho terminou normalmente com codigo 0
[PAI]   terminando.
```

### 6.2 `./threads`

```text
=== DEMONSTRACAO 2: THREADS (pthread) ===
[MAIN] PID=145074 (este PID e o do processo, nao da thread)
[MAIN] THREAD-A criada (id=130917427340992)
[MAIN] THREAD-B criada (id=130917418948288)
[THREAD-B] id_thread=130917418948288 PID=145074 rodada=1/3 contador=0
[THREAD-A] id_thread=130917427340992 PID=145074 rodada=1/3 contador=0
[THREAD-B] id_thread=130917418948288 PID=145074 rodada=2/3 contador=2
[THREAD-A] id_thread=130917427340992 PID=145074 rodada=2/3 contador=3
[THREAD-B] id_thread=130917418948288 PID=145074 rodada=3/3 contador=4
[THREAD-A] id_thread=130917427340992 PID=145074 rodada=3/3 contador=4
[MAIN] THREAD-A finalizada (id=130917427340992)
[MAIN] THREAD-B finalizada (id=130917418948288)
[MAIN] contador compartilhado = 6 (esperado: 6)
[MAIN] terminando.
```

> A ordem das linhas entre `THREAD-A` e `THREAD-B` pode variar de uma execução para outra. O valor do `contador` mostrado em cada linha é lido antes do incremento daquela rodada, por isso a sequência impressa não é 1, 2, 3, 4, 5, 6.

---

## 7. Explicação dos resultados

### 7.1 Processos (`fork()`)

- `[PAI] iniciando` mostra que o programa começa com **um único processo**.
- `fork()` devolve **0 no filho** e o **PID do filho no pai**. É esse valor que o pai imprime na linha `fork() retornou 145059`.
- O filho tem `PID=145059` e `PPID=145058`. O PPID do filho é exatamente o PID do pai: é assim que se comprova a relação pai/filho.
- `valor=10` no pai e `valor=99` no filho: o filho alterou apenas a **sua cópia** da variável. Memórias são independentes (copy-on-write).
- `wait()` fez o pai esperar o filho terminar e devolveu o PID do filho. Depois disso, `WIFEXITED`/`WEXITSTATUS` mostram que o filho encerrou normalmente com código 0.
- A ordem entre as linhas do pai e do filho **não é garantida**: quem executa primeiro depende do escalonador. O `sleep(1)` no filho só existe para deixar o pai chegar ao `wait()` primeiro e tornar o exemplo estável.

### 7.2 Threads (`pthread`)

- O `PID` impresso por `THREAD-A`, `THREAD-B` e `MAIN` é **o mesmo**: todas pertencem ao mesmo processo.
- Cada thread tem um `id_thread` diferente, obtido com `pthread_self()`. Esse identificador é da thread, não do processo.
- As linhas aparecem alternadas (`THREAD-A`/`THREAD-B`), mostrando a execução concorrente. As pausas de 200 ms (`usleep`) tornam a alternância visível.
- O `contador_compartilhado` é uma variável global do processo: as duas threads leem e escrevem **a mesma memória**. Ao final vale 6 (2 threads × 3 rodadas), comprovando a memória compartilhada. Um processo separado não teria acesso a essa variável.
- `pthread_join()` é o equivalente ao `wait()`: o `main` bloqueia até cada thread terminar, e só então imprime o total.

> Observação sobre concorrência: o incremento `contador_compartilhado++` não é atômico. Neste exemplo não há disputa prática por causa das pausas longas, mas em um programa real o acesso concorrente a um contador compartilhado exigiria um `pthread_mutex_t`.

---

## 8. Comparação entre processos e threads

| Característica | Processos | Threads |
|---|---|---|
| Criação | `fork()` | `pthread_create()` |
| Identificação | PID (`getpid()`) | Identificador da thread (`pthread_self()`) |
| Relação com o processo pai | PPID (`getppid()`) | Pertence ao processo (mesmo PID) |
| Espaço de memória | Independente (cópia com copy-on-write) | Compartilhado no mesmo processo |
| Comunicação | IPC (pipes, sockets, memória compartilhada, sinais...) | Memória compartilhada (variáveis em comum) |
| Finalização/espera | `wait()` / `waitpid()` | `pthread_join()` |
| Custo de criação | Maior | Menor |
| Isolamento de falhas | Alto (um processo não derruba o outro) | Baixo (uma thread pode comprometer o processo) |

---

## 9. Estrutura do projeto

```text
demonstracao-processos-threads/
├── README.md
├── processos.c
└── threads.c
```

---

## 10. Sugestões de experimentos

- Execute `./processos` várias vezes e observe que os PIDs mudam e que a ordem de impressão pode variar entre pai e filho.
- Comente o `wait()` em `processos.c`, recompile e execute várias vezes: o filho pode terminar depois do pai.
- Em `threads.c`, aumente as repetições ou reduza o `usleep` e observe a alternância entre as threads mudar.
- Rode `ps -L -p <PID>` enquanto o programa de threads está em execução para ver as threads do processo no sistema operacional.
