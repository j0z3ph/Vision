#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/syscall.h>

#define STACK_SIZE (1024 * 1024)

int funcion_hilo(void *arg)
{
    printf("Hilo ejecutándose en el núcleo: %d\n", sched_getcpu());
    return 0;
}

int main()
{
    void *stack = malloc(STACK_SIZE);
    void *stack2 = malloc(STACK_SIZE);

    if (!stack || !stack2)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    pid_t tid = clone(funcion_hilo, (char *)stack + STACK_SIZE, CLONE_VM | SIGCHLD, NULL);
    if (tid == -1)
    {
        perror("clone");
        free(stack);
        exit(EXIT_FAILURE);
    }

    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(0, &cpuset);

    // Pasamos el TID específico del nuevo hilo
    // Si el TID es 0, se aplica al proceso actual
    if (sched_setaffinity(tid, sizeof(cpu_set_t), &cpuset) == -1)
    {
        perror("sched_setaffinity desde el padre");
    }

    pid_t tid2 = clone(funcion_hilo, (char *)stack2 + STACK_SIZE, CLONE_VM | SIGCHLD, NULL);
    if (tid2 == -1)
    {
        perror("clone");
        free(stack2);
        exit(EXIT_FAILURE);
    }

    CPU_ZERO(&cpuset);
    CPU_SET(1, &cpuset);

    if (sched_setaffinity(tid2, sizeof(cpu_set_t), &cpuset) == -1)
    {
        perror("sched_setaffinity desde el padre");
    }

    waitpid(tid, NULL, 0);
    waitpid(tid2, NULL, 0);

    free(stack);
    free(stack2);
    return 0;
}
