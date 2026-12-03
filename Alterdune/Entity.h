#pragma once
#include <string>

class Entity {
protected:
    std::string _name;
    int _maxHp;
    int _currentHp;
    int _atk;
    int _def;

public:
    Entity(std::string name, int hp, int atk, int def);
    virtual ~Entity() = default; // Destructeur virtuel obligatoire pour une classe de base !

    // Accesseurs
    std::string getName() const;
    int getCurrentHp() const;
    int getMaxHp() const;
    int getAtk() const;
    int getDef() const;

    // Méthodes communes
    virtual void takeDamage(int amount);
    virtual void heal(int amount);
    bool isAlive() const;

    virtual void attack(Entity& target) = 0; 
};