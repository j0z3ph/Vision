#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t mutex_A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_B = PTHREAD_MUTEX_INITIALIZER;

void *hilo_1(void *arg) {
    printf("[Hilo 1] Intentando bloquear mutex_A...\n");
    pthread_mutex_lock(&mutex_A);
    printf("[Hilo 1] mutex_A adquirido.\n");

    // pausa
    usleep(100000);

    printf("[Hilo 1] Intentando bloquear mutex_B...\n");
    pthread_mutex_lock(&mutex_B);

    printf("[Hilo 1] Ambos mutex adquiridos.\n");
    pthread_mutex_unlock(&mutex_B);
    pthread_mutex_unlock(&mutex_A);
    return NULL;
}

void *hilo_2(void *arg) {
    printf("[Hilo 2] Intentando bloquear mutex_B...\n");
    pthread_mutex_lock(&mutex_B);
    printf("[Hilo 2] mutex_B adquirido.\n");

    usleep(100000);

    printf("[Hilo 2] Intentando bloquear mutex_A...\n");
    pthread_mutex_lock(&mutex_A);

    printf("[Hilo 2] Ambos mutex adquiridos.\n");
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

    printf("Programa terminado.\n");
    return 0;
}
