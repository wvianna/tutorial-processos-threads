/*
 * threads.c
 * -----------------------------------------------------------------------------
 * Demonstração 2 — Criação de threads com POSIX Threads (pthread)
 *
 * Objetivo didático:
 *   1. Mostrar que pthread_create() cria uma nova linha de execução DENTRO do
 *      mesmo processo (não cria um novo processo).
 *   2. Mostrar que as threads compartilham o mesmo PID, pois pertencem ao
 *      mesmo processo.
 *   3. Mostrar que cada thread possui seu próprio identificador
 *      (pthread_self()) e executa concorrentemente.
 *   4. Mostrar que a memória é compartilhada: as duas threads alteram a mesma
 *      variável.
 *   5. Mostrar que pthread_join() permite ao processo principal aguardar o
 *      término de cada thread.
 *
 * Compilação:
 *   gcc threads.c -o threads -pthread
 *
 * Execução:
 *   ./threads
 * -----------------------------------------------------------------------------
 */

/* Expõe usleep() do glibc mesmo quando o código é compilado com um padrão
 * estrito (ex.: -std=c11), onde as extensões POSIX ficam ocultas. */
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     /* getpid(), usleep() */
#include <pthread.h>    /* pthread_create(), pthread_join(), pthread_self() */
#include <string.h>     /* strerror() */

/* Variável global do processo: TODAS as threads acessam a MESMA memória.
 * É isso que caracteriza a memória compartilhada entre threads. */
static int contador_compartilhado = 0;

/* Parâmetros entregues a cada thread. Como a mesma função é usada pelas duas
 * threads, cada uma recebe o seu próprio conjunto de dados. */
typedef struct {
    const char *nome; /* identificação textual da thread */
    int repeticoes;   /* quantas vezes a thread deve trabalhar */
} Tarefa;

/* Função executada por cada thread. A assinatura é definida pela POSIX:
 * recebe um void* e devolve um void*. */
static void *funcao_thread(void *argumento)
{
    Tarefa *tarefa = (Tarefa *)argumento;

    for (int i = 0; i < tarefa->repeticoes; i++) {
        /* pthread_self() devolve o identificador da thread atual.
         * getpid() devolve o PID do PROCESSO — igual para todas as threads. */
        printf("[%s] id_thread=%lu PID=%ld rodada=%d/%d contador=%d\n",
               tarefa->nome,
               (unsigned long)pthread_self(),
               (long)getpid(),
               i + 1,
               tarefa->repeticoes,
               contador_compartilhado);

        /* Incremento em memória compartilhada: as duas threads alteram a
         * MESMA variável do processo (não há cópia por thread).
         * Observação: este exemplo é didático; sem um mutex, incrementos
         * simultâneos podem competir (condição de corrida). */
        contador_compartilhado++;

        fflush(stdout); /* evita que as linhas de threads diferentes se misturem */

        /* Pausa curta para tornar visível a alternância entre as threads. */
        usleep(200000); /* 200 ms */
    }

    return NULL;
}

int main(void)
{
    printf("=== DEMONSTRACAO 2: THREADS (pthread) ===\n");
    printf("[MAIN] PID=%ld (este PID e o do processo, nao da thread)\n",
           (long)getpid());
    fflush(stdout);

    /* Duas tarefas com dados diferentes para a mesma função. */
    Tarefa tarefas[2] = {
        { "THREAD-A", 3 },
        { "THREAD-B", 3 }
    };

    pthread_t threads[2]; /* identificadores das threads criadas */
    int criadas = 0;      /* quantas threads foram criadas com sucesso */
    int rc = 0;           /* código de erro devolvido pelas funções pthread */

    /* Criação das duas threads. A partir daqui elas executam em paralelo
     * com o processo principal (main). */
    for (int i = 0; i < 2; i++) {
        /* pthread_create() retorna 0 em caso de sucesso ou um código de erro.
         * Atenção: ela NÃO usa errno — o valor devolvido já é o código. */
        rc = pthread_create(&threads[i],   /* onde guardar o identificador */
                            NULL,          /* atributos padrão            */
                            funcao_thread, /* função que a thread executa */
                            &tarefas[i]);  /* argumento da função         */

        if (rc != 0) {
            fprintf(stderr, "[ERRO] pthread_create() falhou para %s: %s\n",
                    tarefas[i].nome, strerror(rc));
            break; /* interrompe a criação e finaliza o que já existe */
        }

        criadas++;
        printf("[MAIN] %s criada (id=%lu)\n",
               tarefas[i].nome, (unsigned long)threads[i]);
    }

    fflush(stdout);

    /* pthread_join() bloqueia o processo principal até a thread indicada
     * terminar. É o equivalente ao wait() para threads. */
    for (int i = 0; i < criadas; i++) {
        int rc_join = pthread_join(threads[i], NULL);

        if (rc_join != 0) {
            fprintf(stderr, "[ERRO] pthread_join() falhou para %s: %s\n",
                    tarefas[i].nome, strerror(rc_join));
            rc = rc_join; /* registra a falha para o código de saída */
            continue;
        }

        printf("[MAIN] %s finalizada (id=%lu)\n",
               tarefas[i].nome, (unsigned long)threads[i]);
    }

    /* Se todas as threads rodaram 3 vezes, o contador deve valer 6.
     * Isso comprova que a memória é compartilhada entre elas. */
    printf("[MAIN] contador compartilhado = %d (esperado: %d)\n",
           contador_compartilhado, 3 * criadas);
    printf("[MAIN] terminando.\n");

    return (rc == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
