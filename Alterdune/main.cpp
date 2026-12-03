#include <iostream>
#include "Game.h"
#include "Player.h"
#include "Monster.h"
#include "Utils.h"
#include <windows.h>

void displayStatus(const Entity& e) {
    std::cout << " [STATUS] " << e.getName()
        << " | HP: " << e.getCurrentHp() << "/" << e.getMaxHp()
        << (e.isAlive() ? " (VIVANT)" : " (MORT)")
        << std::endl;
}

#include "Game.h"

int main() {
    SetConsoleOutputCP(1252);
    Game game;
    game.run();
    return 0;
}