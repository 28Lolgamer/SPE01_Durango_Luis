#include <stdio.h>
#include <windows.h>

HANDLE hEventoDespertar;

VOID CALLBACK despertador(PVOID lpParam, BOOLEAN TimerOrWaitFired) {
    printf("RIIING. Temporizador disparado (equivalente a SIGALRM)\n");
    SetEvent(hEventoDespertar); // Despierta al hilo principal
}

int main() {
    HANDLE hTimer = NULL;
    hEventoDespertar = CreateEvent(NULL, FALSE, FALSE, NULL);

    printf("1. Entrando en estado Dormido...\n");
    CreateTimerQueueTimer(&hTimer, NULL, despertador, NULL, 3000, 0, 0);
    
    WaitForSingleObject(hEventoDespertar, INFINITE); // Espera hasta recibir la notificacion
    
    printf("2. La espera ha terminado. Saliendo del programa.\n");
    DeleteTimerQueueTimer(NULL, hTimer, NULL);
    CloseHandle(hEventoDespertar);
    return 0;
}