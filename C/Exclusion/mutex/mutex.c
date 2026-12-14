#include <pthread.h>
#include <stdio.h>

#define NUM_HILOS 4
#define MAX 100000

pthread_mutex_t candado = PTHREAD_MUTEX_INITIALIZER;
int contador = 0;

void *proceso(void *arg)
{
    for (int i = 0; i < MAX; i++)
    {
        // Seccion de entrada
        // Bloquea el candado (bloque pasivo si esta ocupado)
        pthread_mutex_lock(&candado);

        // Seccion critica
        contador++;

        // Seccion de salida
        // Desbloquea el candado
        pthread_mutex_unlock(&candado);
    }

    return NULL;
}

int main(void)
{
    pthread_t hilos[NUM_HILOS];

    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_create(&hilos[i], NULL, proceso, NULL);
    }

    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_join(hilos[i], NULL);
    }

    // Libera los recursos del mutex
    pthread_mutex_destroy(&candado);

    printf("Valor final esperado: %d\n", NUM_HILOS * MAX);
    printf("Valor final obtenido: %d\n", contador);

    return 0;
}
