#include <errno.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t mutex_A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_B = PTHREAD_MUTEX_INITIALIZER;

void *hilo_1(void *arg) {
    unsigned int semilla = (unsigned int)(uintptr_t)pthread_self();

    while (true) {
        pthread_mutex_lock(&mutex_A);

        usleep(100000);

        if (pthread_mutex_trylock(&mutex_B) == 0) {
            printf("[Hilo 1] Ambos mutex adquiridos correctamente.\n");
            break;
        }

        printf("[Hilo 1] mutex_B ocupado. Soltando mutex_A y reintentando...\n");
        pthread_mutex_unlock(&mutex_A);
        usleep((rand_r(&semilla) % 10 + 1) * 1000);
    }

    // Seccion critica
    printf("[Hilo 1] Ejecutando trabajo critico...\n");

    // Seccion de salida
    pthread_mutex_unlock(&mutex_B);
    pthread_mutex_unlock(&mutex_A);
    return NULL;
}

void *hilo_2(void *arg) {
    (void)arg;
    unsigned int semilla = (unsigned int)(uintptr_t)pthread_self();

    while (true) {
        pthread_mutex_lock(&mutex_B);

        usleep(100000);

        if (pthread_mutex_trylock(&mutex_A) == 0) {
            printf("[Hilo 2] Ambos mutex adquiridos correctamente.\n");
            break;
        }

        printf("[Hilo 2] mutex_A ocupado. Soltando mutex_B y reintentando...\n");
        pthread_mutex_unlock(&mutex_B);
        usleep((rand_r(&semilla) % 10 + 1) * 1000);
    }

    printf("[Hilo 2] Ejecutando trabajo critico...\n");

    pthread_mutex_unlock(&mutex_A);
    pthread_mutex_unlock(&mutex_B);
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, hilo_1, NULL);
    pthread_create(&t2, NULL, hilo_2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&mutex_A);
    pthread_mutex_destroy(&mutex_B);

    printf("Programa terminado con exito.\n");
    return 0;
}
