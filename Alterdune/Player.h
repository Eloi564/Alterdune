#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include <map>
#include <string>

class Player : public Entity {
private:
    // Inventaire : Nom de l'item -> Quantité
    std::map<std::string, int> _inventory;

    // Statistiques de fin de jeu
    int _monstersKilled;
    int _monstersSpared;
    int _victories;

public:
    Player(std::string name);

    // --- Gestion Inventaire ---
    void addItem(std::string itemName, int quantity);
    bool useItem(std::string itemName, int healAmount); // Retourne faux si item indisponible
    const std::map<std::string, int>& getInventory() const;
    bool hasItem(std::string itemName) const;

    // --- Gestion Stats de Fin ---
    void incrementKilled();
    void incrementSpared();
    void boostAtk(int amount);
    void boostMaxHp(int amount);
    int getVictories() const;
    int getKilled() const;
    int getSpared() const;

    // --- Actions de Combat ---
    void attack(Entity& target) override;
    void healFull();
};

#endif