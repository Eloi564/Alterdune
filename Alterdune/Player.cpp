#include "Player.h"
#include "Utils.h"
#include "ConsoleUtils.h"
#include <iostream>

Player::Player(std::string name)
    : Entity(name, 20, 4, 0), // HP initial 20 
    _monstersKilled(0), _monstersSpared(0), _victories(0) {
}

// --- Inventaire ---
void Player::addItem(std::string itemName, int quantity) {
    _inventory[itemName] += quantity;
}

bool Player::useItem(std::string itemName, int healAmount) {
    if (_inventory[itemName] > 0) {
        _inventory[itemName]--;
        heal(healAmount);
        //std::cout << "> Vous mangez " << itemName << ". PV recuperes." << std::endl;

        // Nettoyage si quantité tombe à 0
        if (_inventory[itemName] == 0) {
            _inventory.erase(itemName);
        }
        return true;
    }
    return false;
}

const std::map<std::string, int>& Player::getInventory() const {
    return _inventory;
}

bool Player::hasItem(std::string itemName) const {
    auto it = _inventory.find(itemName);
    if (it != _inventory.end()) {
        return it->second > 0;
    }
    return false;
}

// --- Stats ---
void Player::incrementKilled() {
    _monstersKilled++;
    _victories++;
}

void Player::incrementSpared() {
    _monstersSpared++;
    _victories++;
}

void Player::boostAtk(int amount) {
    _atk += amount;
    std::cout << "> Votre ATTAQUE augmente de " << amount << " !" << std::endl;
}

void Player::boostMaxHp(int amount) {
    _maxHp += amount;
    _currentHp += amount; // On soigne aussi du montant gagné
    std::cout << "> Vos PV MAX augmentent de " << amount << " !" << std::endl;
}

void Player::healFull() {
    _currentHp = _maxHp;
}

int Player::getVictories() const { return _victories; }
int Player::getKilled() const { return _monstersKilled; }
int Player::getSpared() const { return _monstersSpared; }

// --- Combat ---
void Player::attack(Entity& target) {
    // 1. Calcul des dégâts basés sur l'atk des stats
    //la formule est : coup normal : atk +/- 2 - def
    //   coup critique (20% chance): akt * 1.5 +/-2
    int damage = 0;

    // 3. Gestion du COUP CRITIQUE (20% de chance)
    // On lance un dé de 1 à 100. Si on fait <= 20, c'est un critique.
    bool isCritical = (Utils::randomInt(1, 100) <= 20);

    if (isCritical) {
        // Un critique inflige 50% de dégâts en plus et ignore la def
        damage = (int)(_atk * 1.5);
    }
    else {
        int defense = target.getDef();
        damage = _atk - defense;
    }

    damage += Utils::randomInt(-2, 2);

    if (damage > 0) {
        target.takeDamage(damage);

        if (isCritical) {
            Console::setColor(BRIGHT_YELLOW);
            std::cout << ">>> COUP CRITIQUE ! (Defense ignoree) <<<" << std::endl;
            std::cout << ">>> Vous infligez " << damage << " points de degats !" << std::endl;
            Console::setColor(WHITE);
        }
        else {
            // Affichage normal
            Console::setColor(CYAN);
            std::cout << "> Bam ! " << target.getName() << " perd " << damage << " HP." << std::endl;
            Console::setColor(WHITE);
        }
    }
    else {
        // Si la défense est trop haute (ex: ATK 10 vs DEF 20)
        Console::setColor(GRAY);
        std::cout << "> Votre coup rebondit sur l'armure... (0 degats)" << std::endl;
        Console::setColor(WHITE);
    }
}