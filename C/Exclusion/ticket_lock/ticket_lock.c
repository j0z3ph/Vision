#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

#if defined(__x86_64__) || defined(__i386__)
#define cpu_relax() __builtin_ia32_pause()
#elif defined(__aarch64__)
#define cpu_relax() __asm__ __volatile__("yield" ::: "memory")
#else
#define cpu_relax() ((void)0)
#endif

#define NUM_HILOS 4
#define MAX 100000

typedef struct
{
    atomic_uint siguiente_ticket;
    atomic_uint turno_actual;
} ticket_lock_t;


ticket_lock_t candado;
int contador = 0;

void *proceso(void *arg)
{
    for (int i = 0; i < MAX; i++)
    {
        // Seccion de entrada

        // Obtengo un ticket. atomic_fetch_add_explicit devuelve el valor antes del incremento.
        unsigned int mi_ticket = atomic_fetch_add_explicit(&candado.siguiente_ticket, 1, memory_order_relaxed);

        // Esperamos
        while (atomic_load_explicit(&candado.turno_actual, memory_order_acquire) != mi_ticket)
        {
            cpu_relax(); // Espera activa de bajo consumo
        }

        // Seccion critica
        
        contador++;

        // Seccion de salida

        // Siguiente turno
        atomic_fetch_add_explicit(&candado.turno_actual, 1, memory_order_release);
    }
    return NULL;
}

int main(void)
{
    pthread_t hilos[NUM_HILOS];
    atomic_init(&candado.siguiente_ticket, 0);
    atomic_init(&candado.turno_actual, 0);

    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_create(&hilos[i], NULL, proceso, NULL);
    }
    for (int i = 0; i < NUM_HILOS; i++)
    {
        pthread_join(hilos[i], NULL);
    }

    printf("Esperado: %d\n", NUM_HILOS * MAX);
    printf("Obtenido: %d\n", contador);
    return 0;
}
