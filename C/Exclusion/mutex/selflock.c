#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
int saldoA = 1000;
int saldoB = 1000;

void depositarB(int monto) {
    pthread_mutex_lock(&mtx);
    saldoB += monto;
    pthread_mutex_unlock(&mtx);
}

void *transferirAB(void *arg) {
    int monto = *(int *)arg;
    pthread_mutex_lock(&mtx);
    saldoA -= monto;
    depositarB(monto);
    pthread_mutex_unlock(&mtx);
    return NULL;
}


int main(void) {
    pthread_t t1;
    int monto = 200;

    pthread_create(&t1, NULL, transferirAB, &monto);

    pthread_join(t1, NULL);

    printf("Saldo A final: %d.\nSaldo B final: %d.\n", saldoA, saldoB);
    pthread_mutex_destroy(&mtx);
    return 0;
}
