#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <stdatomic.h>

#define MAX 10000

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
        atomic_store(&flag[id], true);

        while (atomic_load(&flag[otro]))
        {
            if (atomic_load(&turno) != id)
            {
                atomic_store(&flag[id], false);
                while (atomic_load(&turno) != id); // Espera a que le toque su turno
                atomic_store(&flag[id], true);
            }
        }

        // Seccion critica
        contador++;
        
        // Seccion de salida
        atomic_store(&turno, otro);
        atomic_store(&flag[id], false);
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
    printf("V5 - Esperado: %d, Obtenido: %d\n", MAX * 2, contador);
    return 0;
}
