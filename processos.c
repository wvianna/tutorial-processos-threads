/*
 * processos.c
 * -----------------------------------------------------------------------------
 * Demonstração 1 — Criação de processos com fork()
 *
 * Objetivo didático:
 *   1. Mostrar que fork() cria um novo processo (filho) a partir do processo
 *      que chamou a função (pai).
 *   2. Mostrar que pai e filho possuem PIDs distintos e que o PPID do filho
 *      é igual ao PID do pai.
 *   3. Mostrar que os dois processos continuam a execução a partir da
 *      instrução seguinte ao fork(), cada um com sua própria cópia dos dados
 *      (copy-on-write).
 *   4. Mostrar que a ordem de execução não é determinística e que o pai pode
 *      aguardar o término do filho com wait().
 *
 * Compilação:
 *   gcc processos.c -o processos
 *
 * Execução:
 *   ./processos
 * -----------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>      /* fork(), getpid(), getppid(), sleep() */
#include <sys/types.h>   /* pid_t */
#include <sys/wait.h>    /* wait() */
#include <errno.h>
#include <string.h>      /* strerror() */

int main(void)
{
    /* Variável criada ANTES do fork(): ela existe na memória dos dois processos.
     * Depois do fork(), cada processo tem a sua própria cópia. */
    int valor = 10;

    printf("=== DEMONSTRACAO 1: PROCESSOS (fork) ===\n");

    /* Antes do fork() existe apenas UM processo: o pai. */
    printf("[PAI] iniciando: PID=%ld PPID=%ld\n",
           (long)getpid(), (long)getppid());

    /* fflush() garante que a mensagem acima seja escrita agora.
     * Sem isso, o buffer de stdout seria duplicado pelo fork() e o texto
     * poderia aparecer duas vezes. */
    fflush(stdout);

    /* fork() divide a execução em dois processos independentes:
     *   - no processo FILHO,  retorna 0;
     *   - no processo PAI,    retorna o PID do filho;
     *   - em caso de erro,    retorna -1 (nenhum filho é criado).
     */
    pid_t pid = fork();

    if (pid < 0) {
        /* Tratamento de erro: a criação do processo filho falhou. */
        fprintf(stderr, "[ERRO] fork() falhou: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /* ===================== CÓDIGO DO PROCESSO FILHO ===================== */

        /* O filho altera a SUA cópia da variável. O pai não é afetado,
         * pois os espaços de endereçamento são independentes. */
        valor = 99;

        printf("[FILHO] PID=%ld PPID=%ld valor=%d\n",
               (long)getpid(), (long)getppid(), valor);

        /* sleep(1) é apenas didático: dá tempo para o pai chegar ao wait().
         * A ordem real de execução dos dois processos não é garantida. */
        sleep(1);

        printf("[FILHO] terminando.\n");

        /* return 0 encerra SOMENTE o processo filho (não o pai). */
        return EXIT_SUCCESS;
    }

    /* ===================== CÓDIGO DO PROCESSO PAI ===================== */

    /* Aqui o pai continua a execução logo após o fork(). Seu valor da
     * variável permanece 10: a alteração feita pelo filho não é visível. */
    printf("[PAI]   PID=%ld PPID=%ld valor=%d\n",
           (long)getpid(), (long)getppid(), valor);

    /* O valor retornado por fork() no pai é o PID do processo filho. */
    printf("[PAI]   fork() retornou %ld (PID do processo filho)\n", (long)pid);
    fflush(stdout);

    int status = 0;

    /* wait() bloqueia o pai até que o filho termine e devolve o PID do
     * filho que foi coletado. Sem o wait(), o filho poderia terminar depois
     * do pai e ficar temporariamente como processo "zumbi". */
    pid_t encerrado = wait(&status);

    if (encerrado < 0) {
        fprintf(stderr, "[ERRO] wait() falhou: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    printf("[PAI]   wait() retornou %ld (filho encerrado)\n", (long)encerrado);

    /* WIFEXITED / WEXITSTATUS decodificam o estado devolvido pelo filho. */
    if (WIFEXITED(status)) {
        printf("[PAI]   filho terminou normalmente com codigo %d\n",
               WEXITSTATUS(status));
    }

    printf("[PAI]   terminando.\n");
    return EXIT_SUCCESS;
}
