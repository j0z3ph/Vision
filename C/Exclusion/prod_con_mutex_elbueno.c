#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define TAM_BUFFER 5
#define TOTAL_ITEMS 15

int buffer[TAM_BUFFER];
int contador = 0;
int in = 0;
int out = 0;

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t no_lleno = PTHREAD_COND_INITIALIZER;
pthread_cond_t no_vacio = PTHREAD_COND_INITIALIZER;

void *productor(void *arg)
{
    usleep(50000); // Le damos ventaja al consumidor, que llegue antes de que empiece a vender
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        pthread_mutex_lock(&mtx);

        while (contador == TAM_BUFFER)
        {
            printf("[Productor] Buffer lleno, a mimir...\n");
            pthread_cond_wait(&no_lleno, &mtx);
        }

        buffer[in] = i;
        printf("[Productor] Escribio %d en pos %d | Contador antes: %d\n", i, in, contador);
        in = (in + 1) % TAM_BUFFER;
        usleep(10000);
        contador++;

        pthread_cond_signal(&no_vacio);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

void *consumidor(void *arg)
{
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        pthread_mutex_lock(&mtx);
        while (contador == 0)
        {
            printf("[Consumidor] Buffer vacio, a mimir...\n");
            pthread_cond_wait(&no_vacio, &mtx);
        }

        int item = buffer[out];
        printf("[Consumidor] Leyo %d de pos %d | Contador antes: %d\n", item, out, contador);
        out = (out + 1) % TAM_BUFFER;
        usleep(15000);
        contador--;

        pthread_cond_signal(&no_lleno);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

int main()
{
    pthread_t prod, cons;

    pthread_create(&prod, NULL, productor, NULL);
    pthread_create(&cons, NULL, consumidor, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    printf("\nValor final del contador: %d (deberia ser 0)\n", contador);

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&no_lleno);
    pthread_cond_destroy(&no_vacio);
    return 0;
}
