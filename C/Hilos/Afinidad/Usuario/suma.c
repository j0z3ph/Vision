#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>

void *tarea_hilo(void *arg)
{
    int cpu = sched_getcpu();
    printf("Hilo ejecutándose en el núcleo: %d\n", cpu);
    return NULL;
}

int main()
{
    pthread_t hilo1, hilo2;
    cpu_set_t cpuset;

    if (pthread_create(&hilo1, NULL, tarea_hilo, NULL) != 0)
    {
        perror("Error al crear el hilo");
        return 1;
    }

    CPU_ZERO(&cpuset);   // Limpia el conjunto de CPUs
    CPU_SET(0, &cpuset); // El primer parametro es el CPU (empieza en 0)
    // Asignar la afinidad al hilo
    int resultado = pthread_setaffinity_np(hilo1, sizeof(cpu_set_t), &cpuset);
    if (resultado != 0)
    {
        perror("Error al establecer la afinidad");
        return 1;
    }

    if (pthread_create(&hilo2, NULL, tarea_hilo, NULL) != 0)
    {
        perror("Error al crear el hilo");
        return 1;
    }
    CPU_ZERO(&cpuset);
    CPU_SET(1, &cpuset);
    resultado = pthread_setaffinity_np(hilo2, sizeof(cpu_set_t), &cpuset);
    if (resultado != 0)
    {
        perror("Error al establecer la afinidad");
        return 1;
    }

    pthread_join(hilo1, NULL);
    pthread_join(hilo2, NULL);
    return 0;
}
