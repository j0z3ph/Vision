#include <pthread.h>
#include <stdio.h>

#define ITERACIONES 100000

int contador = 0;

void *incrementar(void *arg) {
    for (int i = 0; i < ITERACIONES; i++) {
        contador++;
    }
    return NULL;
}

int main(void) {
    pthread_t h1, h2;

    pthread_create(&h1, NULL, incrementar, NULL);
    pthread_create(&h2, NULL, incrementar, NULL);

    pthread_join(h1, NULL);
    pthread_join(h2, NULL);

    printf("Valor final: %d (esperado: %d)\n", contador, ITERACIONES * 2);
    return 0;
}
