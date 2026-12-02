#include <stdio.h>
#include <windows.h>

int main() {
    printf("1. Entrando en estado Dormido (Asleep)...\n");
    Sleep(INFINITE); // Suspende el hilo indefinidamente (equivale a pause())
    printf("Este mensaje nunca se mostrara.\n");
    return 0;
}