#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int suma;

void *mi_hilo(void *valor);

int main()
{
    pthread_t tid;
    pthread_attr_t attr;
    int numero;

    printf("Ingresa un entero: ");
    scanf("%d", &numero);

    pthread_attr_init(&attr); // Att predeterminados.

    // Crear el nuevo hilo.
    if (pthread_create(&tid, &attr, mi_hilo, &numero) != 0)
    {
        perror("Error al crear el hilo");
        return 1;
    }

    pthread_join(tid, NULL); // Esperar finalización.

    printf("Suma total: %d.\n", suma);

    return 0;
}

void *mi_hilo(void *valor)
{
    int i, numero;
    numero = *(int *)valor;
    i = 0, suma = 0;

    while (i <= numero) suma += (i++);

    pthread_exit(0);
}