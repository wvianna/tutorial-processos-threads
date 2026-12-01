# Projeto: Demonstração de Processos e Threads em C no Linux

## 1. Objetivo geral

Desenvolver um conjunto de exemplos didáticos em linguagem C para demonstrar os conceitos fundamentais de processos e threads em sistemas operacionais Linux.

O projeto deverá apresentar, por meio de códigos simples, comentados e executáveis, como criar processos independentes utilizando a chamada de sistema `fork()` e como criar e gerenciar threads utilizando a biblioteca POSIX Threads (`pthread`).

O objetivo principal é permitir que estudantes compreendam as diferenças entre processos e threads, observando na execução dos programas informações como identificadores de processos (PID), identificadores dos processos pais (PPID), criação de processos filhos e execução concorrente de threads.

## 2. Ambiente de desenvolvimento

Considerar as seguintes condições:

- Sistema operacional: Linux.
- Linguagem de programação: C.
- Compilador: GCC já instalado e funcional.
- Ferramentas básicas de desenvolvimento: já disponíveis.
- Não instalar ferramentas adicionais, salvo se estritamente necessário.
- Utilizar exclusivamente recursos nativos do Linux e bibliotecas padrão ou POSIX disponíveis no ambiente.

## 3. Demonstração 1 — Criação de processos utilizando fork()

Criar um programa em C que demonstre a criação de um processo filho utilizando a chamada de sistema `fork()`.

### Requisitos funcionais

1. O programa deverá iniciar com um único processo, denominado processo pai.
2. Utilizar a função `fork()` para criar um segundo processo, denominado processo filho.
3. Os dois processos deverão executar instruções independentes após a chamada de `fork()`.
4. Apresentar na saída do terminal:
   - PID do processo em execução, utilizando `getpid()`;
   - PPID (Parent Process ID), utilizando `getppid()`;
   - Identificação textual indicando se a execução pertence ao processo pai ou ao processo filho.
5. O processo pai deverá apresentar também o PID retornado por `fork()`, que corresponde ao PID do processo filho.
6. Utilizar `wait()` ou `waitpid()` para demonstrar que o processo pai pode aguardar o término do processo filho.
7. Tratar adequadamente possíveis erros na criação do processo.

### Objetivo didático

Demonstrar que:

- `fork()` cria um novo processo a partir de um processo existente.
- O processo filho recebe uma cópia do espaço de endereçamento do processo pai, com comportamento de cópia sob demanda (copy-on-write).
- Pai e filho possuem PIDs distintos.
- O PPID do processo filho corresponde ao PID do processo pai.
- Ambos continuam a execução a partir da instrução seguinte ao `fork()`.
- A ordem de execução dos processos não é necessariamente determinística.

O código deverá conter comentários explicativos diretamente nas instruções relevantes.

## 4. Demonstração 2 — Criação de múltiplas threads utilizando pthread

Criar um segundo programa em C demonstrando a criação e execução de threads utilizando a biblioteca POSIX Threads.

### Requisitos funcionais

1. O programa deverá iniciar com um único processo.
2. Criar duas threads utilizando `pthread_create()`.
3. Cada thread deverá executar uma função própria ou a mesma função recebendo parâmetros diferentes.
4. Cada thread deverá imprimir:
   - Uma identificação textual da thread;
   - Seu identificador de thread, utilizando `pthread_self()`;
   - O PID do processo ao qual pertence, utilizando `getpid()`.
5. Demonstrar que as duas threads pertencem ao mesmo processo.
6. Utilizar `pthread_join()` para aguardar a conclusão das duas threads.
7. Inserir pequenas pausas com `sleep()` ou `usleep()`, quando necessário, para facilitar a observação da execução concorrente.
8. Tratar possíveis erros na criação das threads.

### Objetivo didático

Demonstrar que:

- Threads são unidades de execução dentro de um mesmo processo.
- Duas ou mais threads podem executar concorrentemente.
- As threads de um mesmo processo compartilham o espaço de endereçamento e os recursos do processo.
- Cada thread possui sua própria pilha e contexto de execução.
- O PID apresentado pelas threads será o mesmo, pois pertencem ao mesmo processo.
- `pthread_join()` permite aguardar a finalização de uma thread.

## 5. Requisitos de simplicidade e didática

Os programas deverão priorizar a compreensão dos conceitos, evitando estruturas complexas ou abstrações desnecessárias.

Adotar os seguintes critérios:

- Códigos curtos e objetivos.
- Comentários explicativos em português.
- Nomes de variáveis intuitivos.
- Funções simples.
- Mensagens de terminal claras e organizadas.
- Evitar o uso de recursos avançados da linguagem C.
- Não utilizar frameworks ou bibliotecas externas.

O código deverá ser compreensível para estudantes que estejam tendo o primeiro contato com programação concorrente e conceitos de sistemas operacionais.

## 6. Compilação e execução

Fornecer instruções para compilar e executar os dois programas diretamente no terminal Linux.

Exemplo para processos:

```bash
gcc processos.c -o processos
./processos
```

Exemplo para threads:

```bash
gcc threads.c -o threads -pthread
./threads
```

Explicar brevemente a finalidade da opção `-pthread` na compilação do programa de threads.

## 7. Comparação entre processos e threads

Além dos dois programas, elaborar uma comparação didática entre os conceitos apresentados.

A comparação deverá abordar:

| Característica | Processos | Threads |
|---|---|---|
| Criação | `fork()` | `pthread_create()` |
| Identificação | PID | Identificador da thread |
| Relação com o processo pai | PPID | Pertence ao processo |
| Espaço de memória | Independente logicamente | Compartilhado no mesmo processo |
| Comunicação | IPC ou mecanismos próprios | Memória compartilhada |
| Finalização/espera | `wait()` / `waitpid()` | `pthread_join()` |

## 8. Organização dos arquivos

Organizar o projeto da seguinte maneira:

```text
demonstracao-processos-threads/
├── README.md
├── processos.c
└── threads.c
```

O arquivo README.md deverá conter:

- Apresentação dos objetivos do projeto.
- Explicação resumida dos conceitos de processos e threads.
- Instruções de compilação.
- Instruções de execução.
- Exemplos de saídas esperadas no terminal.
- Explicação dos resultados observados.
- Comparação entre os dois mecanismos.

## 9. Resultado esperado

Ao final, deverão existir dois programas independentes e funcionais:

**Programa 1 — Processos:** demonstrar que a chamada `fork()` permite criar um processo filho, apresentando os PIDs e PPIDs do processo pai e do processo filho.

**Programa 2 — Threads:** demonstrar que é possível criar duas threads dentro de um mesmo processo, apresentando seus identificadores e evidenciando que ambas compartilham o mesmo PID.

Os exemplos deverão funcionar em um ambiente Linux convencional com GCC e suporte a POSIX Threads.

A prioridade absoluta é a clareza didática: o estudante deverá conseguir executar os programas, observar as saídas e compreender a diferença entre criar um novo processo e criar uma nova thread.