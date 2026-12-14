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

void *productor(void *arg)
{
    usleep(500); // Le damos ventaja al consumidor, que llegue antes de que empiece a vender
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        pthread_mutex_lock(&mtx);

        buffer[in] = i;
        printf("[Productor] Escribio %d en pos %d | Contador antes: %d\n", i, in, contador);
        in = (in + 1) % TAM_BUFFER; 
        contador++;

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
            // Búfer vacío, espera...
        }

        int item = buffer[out];
        printf("[Consumidor] Leyo %d de pos %d | Contador antes: %d\n", item, out, contador);
        out = (out + 1) % TAM_BUFFER;
        contador--;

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
    return 0;
}
