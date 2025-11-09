#include <iostream>
#include <windows.h>

volatile int positions[10] = { 0 };
volatile bool finished[10] = { false };
volatile int winner = -1;
volatile bool end = false;

DWORD WINAPI Move(LPVOID num) {
    int turtleId = (int)num;
    srand(GetTickCount() * (turtleId + 1));
    int index = 0;

    while (!end) {
        int step = rand() % 3;
        int sleep = 1000 + rand() % 2001; 

        index += step;
        if (index > 49) 
            index = 49;

        positions[turtleId] = index;

        if (index >= 49 && !finished[turtleId]) {
            finished[turtleId] = true;
            if (winner == -1) {
                winner = turtleId;
                std::cout << "\nЧерепашка " << winner << " победила!" << std::endl;
            }

            bool allFinished = true;
            for (int i = 0; i < 10; i++) {
                if (!finished[i]) {
                    allFinished = false;
                    break;
                }
            }
            if (allFinished)
                end = true;
        }
        Sleep(sleep);
    }
    return 0;
}

void DrawRoad() {
    char road[50];

    while (!end) {
        for (int i = 0; i < 50; i++)
            road[i] = '-';

        for (int i = 0; i < 10; i++) {
            if (positions[i] < 50)
                road[positions[i]] = '0' + i;
        }

        system("cls");
        std::cout << "Гонка черепашек" << std::endl;
        std::cout << "[";
        for (int i = 0; i < 50; i++)
            std::cout << road[i];
        std::cout << "]" << std::endl;

        std::cout << "\nТабло" << std::endl;
        for (int i = 0; i < 10; i++) {
            std::cout << "Черепаха " << i << ": " << positions[i] + 1 << "/50";
            if (finished[i])
                std::cout << " ФИНИШ";
            std::cout << std::endl;
        }

        if (winner != -1)
            std::cout << "\nЧерепашка № " << winner << " победила!" << std::endl;

        Sleep(100);
    }
}

int main()
{
    setlocale(0, "rus");

    std::cout << "Гонка черепашек" << std::endl;
    std::cout << "На старт" << std::endl;
    Sleep(1000);
    std::cout << "Внимание" << std::endl;
    Sleep(1000);
    std::cout << "Марш!" << std::endl;

    HANDLE hThread[10];
    DWORD IDThread[10];

    for (int i = 0; i < 10; i++) {
        hThread[i] = CreateThread(NULL, 0, Move, (LPVOID)i, 0, &IDThread[i]);
        if (hThread[i] == NULL)
            return GetLastError();
    }

    DrawRoad();
    WaitForMultipleObjects(10, hThread, TRUE, INFINITE);

    for (int i = 0; i < 10; i++) 
        CloseHandle(hThread[i]);

    return 0;
}