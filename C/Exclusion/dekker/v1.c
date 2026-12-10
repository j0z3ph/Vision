#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>
#include <unistd.h>

#define MAX 100000

atomic_int turno = 0;
int contador = 0;

void *proceso(void *arg)
{
    int id = *(int *)arg;
    int otro = 1 - id;

    for (int i = 0; i < MAX; i++)
    {
        // Seccion de entrada
        while (atomic_load(&turno) != id);

        // Seccion critica
        contador++;
        printf("V1 - Hilo %d en Seccion Critica (contador = %d)\n", id, contador);

        // Seccion de salida
        atomic_store(&turno, otro);

        // Seccion de lo demas 
        // if(id == 0) {
        //     sleep(1);
        // }
    }
    return NULL;
}

int main(void)
{
    pthread_t t0, t1;
    int id0 = 0, id1 = 1;
    pthread_create(&t0, NULL, proceso, &id0);
    pthread_create(&t1, NULL, proceso, &id1);
    pthread_join(t0, NULL);
    pthread_join(t1, NULL);

    printf("\nContador final: %d\n", contador);
    return 0;
}
