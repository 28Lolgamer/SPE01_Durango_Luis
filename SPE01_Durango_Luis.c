#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

volatile LONG tiempo = 0;
HANDLE hEventoFin = NULL;

VOID CALLBACK manejar_alarma(PVOID lpParam, BOOLEAN TimerOrWaitFired) {
    if (tiempo > 0) {
        printf("Faltan %ld segundos...\n", tiempo);
        tiempo--;
    } else {
        printf("BOOM\n");
        SetEvent(hEventoFin);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <segundos>\n", argv[0]);
        return 1;
    }

    tiempo = atoi(argv[1]);
    if (tiempo < 0) {
        printf("Ingrese un numero mayor o igual a 0.\n");
        return 1;
    }

    hEventoFin = CreateEvent(NULL, TRUE, FALSE, NULL);
    HANDLE hTimer = NULL;

    // Dispara cada 1000 ms (1 segundo) tras un primer retardo de 1000 ms
    CreateTimerQueueTimer(&hTimer, NULL, manejar_alarma, NULL, 1000, 1000, 0);

    WaitForSingleObject(hEventoFin, INFINITE);

    DeleteTimerQueueTimer(NULL, hTimer, NULL);
    CloseHandle(hEventoFin);
    return 0;
}