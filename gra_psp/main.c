#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <stdlib.h>

PSP_MODULE_INFO("UnikajPrzeszkod", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define printf pspDebugScreenPrintf

int exit_callback(int arg1, int arg2, void *common) {
    sceKernelExitGame();
    return 0;
}

int CallbackThread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int SetupCallbacks(void) {
    int thid = sceKernelCreateThread("update_thread", CallbackThread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main() {
    pspDebugScreenInit();
    SetupCallbacks();

    SceCtrlData pad;
    int playerY = 15;
    int obsX = 60, obsY = 15;
    int score = 0;

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        
        // Sterowanie gora/dol
        if (pad.Buttons & PSP_CTRL_UP && playerY > 2) playerY--;
        if (pad.Buttons & PSP_CTRL_DOWN && playerY < 30) playerY++;

        // Ruch przeszkody
        obsX -= 2;
        if (obsX < 2) {
            obsX = 60;
            obsY = (rand() % 28) + 2;
            score++;
        }

        // Wykrywanie kolizji
        if (obsX <= 6 && obsX >= 4 && obsY == playerY) {
            pspDebugScreenClear();
            pspDebugScreenSetXY(20, 15);
            printf("KONIEC GRY! Wynik: %d", score);
            pspDebugScreenSetXY(15, 17);
            printf("Wcisnij X, aby zagrac ponownie");
            
            while (1) {
                sceCtrlReadBufferPositive(&pad, 1);
                if (pad.Buttons & PSP_CTRL_CROSS) {
                    score = 0;
                    obsX = 60;
                    break;
                }
                sceKernelDelayThread(10000);
            }
        }

        // Rysowanie ekranu
        pspDebugScreenClear();
        pspDebugScreenSetXY(2, 0);
        printf("WYNIK: %d", score);

        pspDebugScreenSetXY(5, playerY);
        printf("[P]"); // Gracz

        pspDebugScreenSetXY(obsX, obsY);
        printf("<#>"); // Przeszkoda

        sceKernelDelayThread(30000); // Kontrola predkosci gry
    }

    sceKernelExitGame();
    return 0;
}
