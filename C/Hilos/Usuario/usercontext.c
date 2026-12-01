#include <stdio.h>
#include <ucontext.h>

#define STACK_SIZE 8192

static ucontext_t ctx_main, ctx_t1, ctx_t2;
static char stack1[STACK_SIZE], stack2[STACK_SIZE];

void hilo1(void)
{
    for (int i = 0; i < 3; i++)
    {
        printf("Hilo 1 - iteracion %d\n", i);
        swapcontext(&ctx_t1, &ctx_t2);
    }
    swapcontext(&ctx_t1, &ctx_main);
}

void hilo2(void)
{
    for (int i = 0; i < 3; i++)
    {
        printf("Hilo 2 - iteracion %d\n", i);
        swapcontext(&ctx_t2, &ctx_t1);
    }
    swapcontext(&ctx_t2, &ctx_main);
}

int main(void)
{
    getcontext(&ctx_t1);
    ctx_t1.uc_stack.ss_sp = stack1;
    ctx_t1.uc_stack.ss_size = STACK_SIZE;
    ctx_t1.uc_link = &ctx_main;
    makecontext(&ctx_t1, hilo1, 0);

    getcontext(&ctx_t2);
    ctx_t2.uc_stack.ss_sp = stack2;
    ctx_t2.uc_stack.ss_size = STACK_SIZE;
    ctx_t2.uc_link = &ctx_main;
    makecontext(&ctx_t2, hilo2, 0);

    swapcontext(&ctx_main, &ctx_t1);
    printf("Fin\n");
    return 0;
}
