#define _GNU_SOURCE // Es obligatoria antes de incluir <sched.h> para que el compilador reconozca clone() y la bandera CLONE_VM
#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <sys/wait.h>
#include <unistd.h>

#define STACK_SIZE (1024 * 1024) // 1 MB para la pila

int variable_compartida = 10;

int funcion_hijo(void *arg)
{
    printf("Hijo: PID = %d, argumento recibido = '%s'\n", getpid(), (char *)arg);
    variable_compartida = 42; 
    return 0;
}

int main()
{
    char *pila = malloc(STACK_SIZE); // Se crea el stack del hijo
    if (!pila)
    {
        perror("Error en malloc");
        exit(EXIT_FAILURE);
    }

    // Normalmente, las pilas empiezan en direcciones bajas y decrecen
    char *tope_pila = pila + STACK_SIZE; // La direccion final de la pila

    char *mensaje = "Hola desde el padre";

    printf("Padre: variable_compartida antes del hilo = %d\n", variable_compartida);

    // CLONE_VM es para compartir el mismo espacio de memoria (para compartir variable_compartida) y SIGCHLD es para enviar esa senial al padre al terminar (para que funcione el waitpid)
    pid_t pid = clone(funcion_hijo, tope_pila, CLONE_VM | SIGCHLD, mensaje);
    if (pid == -1)
    {
        perror("Error en clone");
        free(pila);
        exit(EXIT_FAILURE);
    }

    waitpid(pid, NULL, 0);

    printf("Padre: El hijo terminó. variable_compartida = %d\n", variable_compartida);

    free(pila); // liberamos pila
    return 0;
}
