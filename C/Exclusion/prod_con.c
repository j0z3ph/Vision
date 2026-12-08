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

void *productor(void *arg)
{
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        while (contador == TAM_BUFFER)
        {
            // Búfer lleno, espera...
        }

        buffer[in] = i;
        printf("[Productor] Escribió %d en pos %d | Contador antes: %d\n", i, in, contador);
        in = (in + 1) % TAM_BUFFER; // Evita salir del buffer

        int temp = contador;
        usleep(10000); // Fuerza un cambio de contexto 
        contador = temp + 1;
    }
    return NULL;
}

void *consumidor(void *arg)
{
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        while (contador == 0)
        {
            // Búfer vacío, espera...
        }

        int item = buffer[out];
        printf("\t[Consumidor] Leyó %d de pos %d | Contador antes: %d\n", item, out, contador);
        out = (out + 1) % TAM_BUFFER;

        int temp = contador;
        usleep(15000); // Fuerza un cambio de contexto
        contador = temp - 1;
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

    printf("\nValor final del contador: %d (debería ser 0)\n", contador);
    return 0;
}
