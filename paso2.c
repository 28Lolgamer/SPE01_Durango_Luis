#include <stdio.h>
#include <windows.h>

VOID CALLBACK matar_proceso(PVOID lpParam, BOOLEAN TimerOrWaitFired) {
    ExitProcess(0); // Simula la terminacion por defecto de SIGALRM
}

int main() {
    HANDLE hTimer = NULL;
    printf("1. Entrando en estado Dormido por 3 segundos...\n");
    CreateTimerQueueTimer(&hTimer, NULL, matar_proceso, NULL, 3000, 0, 0);
    Sleep(INFINITE);
    printf("2. Desperte. El Sleep ha terminado.\n");
    return 0;
}