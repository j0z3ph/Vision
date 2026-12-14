#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define MAX 100000

atomic_bool flag[2] = {false, false};
atomic_int turno = 0;
int contador = 0;

void *proceso(void *arg)
{
    int id = *(int *)arg;
    int otro = 1 - id;

    for (int i = 0; i < MAX; i++)
    {
        // Seccion de entrada
        atomic_store(&flag[id], true); // Levando la mano
        atomic_store(&turno, otro); // Cedo el turno

        while (atomic_load(&flag[otro]) && atomic_load(&turno) == otro); // Espero

        // Seccion critica
        contador++;
        
        // Seccion de salia
        atomic_store(&flag[id], false);

        // Seccion de lo demas 
        // if(id == 0) {
        //     sleep(1);
        // }
        // printf("Hilo %d en Seccion Critica (contador = %d)\n", id, contador);
    }

    return NULL;
}

int main(void)
{
    pthread_t h0, h1;
    int id0 = 0, id1 = 1;

    pthread_create(&h0, NULL, proceso, &id0);
    pthread_create(&h1, NULL, proceso, &id1);

    pthread_join(h0, NULL);
    pthread_join(h1, NULL);

    printf("Valor final esperado: %d\n", MAX * 2);
    printf("Valor final obtenido: %d\n", contador);

    return 0;
}
