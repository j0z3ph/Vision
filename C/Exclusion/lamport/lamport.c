#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_HILOS 4
#define MAX 100000

atomic_bool eligiendo[NUM_HILOS];
atomic_int numero[NUM_HILOS];
int contador = 0;

void *proceso(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < MAX; i++)
    {
        // Seccion de entrada
        // Paso 1. Elegir turno
        atomic_store(&eligiendo[id], true);
        int max_turno = 0;
        for (int i = 0; i < NUM_HILOS; i++)
        {
            int n = atomic_load(&numero[i]);
            if (n > max_turno)
                max_turno = n;
        }
        atomic_store(&numero[id], max_turno + 1);
        atomic_store(&eligiendo[id], false);

        // Paso 2. Esperar mi turno (preguntar a todos por su turno)
        for (int j = 0; j < NUM_HILOS; j++)
        {
            if (j == id)
                continue; // Me excluyo

            while (atomic_load(&eligiendo[j]));

            int turno_j;
            while ((turno_j = atomic_load(&numero[j])) != 0 &&
                   (turno_j < atomic_load(&numero[id]) ||
                   (turno_j == atomic_load(&numero[id]) && j < id)));
        }

        // Seccion critica
        contador++;
        
        // Seccion de salida
        atomic_store(&numero[id], 0);
    }
    return NULL;
}

int main(void)
{
    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];

    for (int i = 0; i < NUM_HILOS; i++)
    {
        atomic_init(&eligiendo[i], false);
        atomic_init(&numero[i], 0);
        ids[i] = i;
    }

    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_create(&hilos[i], NULL, proceso, &ids[i]);
    }
    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_join(hilos[i], NULL);
    }

    printf("Esperado: %d\n", NUM_HILOS * MAX);
    printf("Obtenido: %d\n", contador);
    return 0;
}
