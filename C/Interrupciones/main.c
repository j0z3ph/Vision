#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void alarm_handler(int sig) {
    printf("\nTiempo agotado. Señal recibida: %d\n", sig);
    //fclose(stdin); // Manda EOF a scanf
}

int main() {
    int numero;
    struct sigaction sa;
    sa.sa_handler = alarm_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; // CRITICAL: Do NOT set SA_RESTART

    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("Tienes 5 segundos para ingresar un número: ");
    //fflush(stdout); // Asegura que el texto se imprima antes del scanf (funcion bloqueante)

    alarm(5);

    int res = scanf("%d", &numero);
    printf("%d\n", res);

    if ( res == 1) {
        alarm(0); // Cancela la alarma
        printf("Ingresaste el número: %d\n", numero);
    } else
    clearerr(stdin);

    printf("Adios\n");
    res = scanf("%d", &numero);

    return 0;
}
