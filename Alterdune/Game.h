#pragma once
#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Monster.h"
#include <vector>
#include <map>
#include <string>

// Structure pour stocker les infos d'une action ACT (Texte + Impact Mercy)
struct ActionEffect {
    std::string text;
    int mercyImpact;
};

struct Location {
    std::string name;
    std::string description;
    std::vector<std::string> connectedLocations; // Noms des lieux voisins
    std::vector<std::string> monstersHere;       // Noms des monstres présents (ex: "Froggit")
    std::vector<std::string> itemsHere;          // Noms des items au sol (ex: "Monster Candy")
    std::map<std::string, std::string> lockedPaths;
};

struct ItemData {
    std::string type;  // HEAL, ATK, HPMAX, MERCY
    int value;         // La puissance de l'effet
};

class Game {
private:
    Player* _player;
    bool _gameOver;

    // Bases de données chargées
    std::vector<Monster*> _monsterDatabase; // Tous les monstres possibles
    std::vector<Monster*> _bestiary;        // Monstres vaincus (Historique)
    std::map<std::string, ActionEffect> _actCatalogue;
    std::map<std::string, Location> _world; // La carte du monde (Nom -> Lieu)
    std::string _currentLocationName;       // Où est le joueur
    std::map<std::string, ItemData> _itemLibrary;
    bool isMonsterDefeated(std::string name);
    bool _peaceMode;
    void interactNPC();
    void showGuide();

    // --- Méthodes internes ---
    void loadCatalogs(); // Initialise les textes des actions (JOKE, etc.)
    void loadFiles();    // Lit items.csv et monsters.csv
    void initWorld();
    void drawAsciiFromFile(std::string filename, int startX, int startY);

    // --- Menus ---
    void displayLocation(); // Remplace displayMainMenu
    void travel();          // Changer de lieu
    void searchItem();      // Ramasser un item
    void hunt();            // Lancer un combat (spécifique à la zone)
    Monster* findMonsterInDB(std::string name); // Trouve un monstre par son nom
    void displayStats();
    void displayBestiary();
    bool displayInventory(Monster* target = nullptr);
    void drawWorldMap(std::string currentLoc);

    // --- Combat ---
    void startCombat(); // Lance un combat aléatoire
    bool combatLoop(Monster& currentMonster);

public:
    Game();
    ~Game();

    // Lance le jeu (appelé par le main)
    void run();
};

#endif