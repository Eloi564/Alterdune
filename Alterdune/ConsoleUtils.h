#pragma once
#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <windows.h>
#include <iostream>
#include <string>

enum Color {
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    YELLOW = 6,
    WHITE = 7,
    GRAY = 8,
    BRIGHT_RED = 12,
    BRIGHT_YELLOW = 14,
    BRIGHT_WHITE = 15
};

class Console {
public:
    static void setColor(int colorCode) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, colorCode);
    }

    // Déplace le curseur à la position X, Y
    static void gotoXY(int x, int y) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD pos;
        pos.X = x;
        pos.Y = y;
        SetConsoleCursorPosition(hConsole, pos);
    }

    // Efface l'écran
    static void clear() {
        system("cls");
    }

    // Dessine un cadre
    static void drawBox(int x, int y, int width, int height) {
        setColor(WHITE);

        // Haut
        gotoXY(x, y);
        std::cout << "+";
        for (int i = 0; i < width - 2; i++) std::cout << "-";
        std::cout << "+";

        // Côtés
        for (int i = 1; i < height - 1; i++) {
            gotoXY(x, y + i); std::cout << "|";
            gotoXY(x + width - 1, y + i); std::cout << "|";
        }

        // Bas
        gotoXY(x, y + height - 1);
        std::cout << "+";
        for (int i = 0; i < width - 2; i++) std::cout << "-";
        std::cout << "+";
    }

    // Dessine une barre de vie [======....]
    static void drawHealthBar(int current, int max, int width = 10) {
        float ratio = (float)current / max;
        int barLen = (int)(ratio * width);

        std::cout << "[";
        setColor(BRIGHT_YELLOW); // Vie en jaune
        for (int i = 0; i < barLen; i++) std::cout << "=";
        setColor(GRAY);
        for (int i = barLen; i < width; i++) std::cout << ".";
        setColor(WHITE);
        std::cout << "]";
    }
};

#endif