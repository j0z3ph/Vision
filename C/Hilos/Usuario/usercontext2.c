#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include <signal.h>

static ucontext_t ctx_tarea, ctx_main;

static void tarea(int a, int b)
{
    printf("Suma en contexto: %d\n", a + b);
}

int main(void)
{
    char *pila = malloc(SIGSTKSZ);
    if (!pila)
        return 1;

    getcontext(&ctx_tarea);
    ctx_tarea.uc_stack.ss_sp = pila;
    ctx_tarea.uc_stack.ss_size = SIGSTKSZ;
    ctx_tarea.uc_link = &ctx_main;

    makecontext(&ctx_tarea, (void (*)(void))tarea, 2, 4, 5);

    swapcontext(&ctx_main, &ctx_tarea);
    printf("De vuelta en main\n");

    free(pila);
    return 0;
}
