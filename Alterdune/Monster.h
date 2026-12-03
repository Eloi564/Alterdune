#pragma once
#include "Entity.h"
#include <vector>
#include <string>

enum class MonsterCategory { NORMAL, MINIBOSS, BOSS };

class Monster : public Entity {
protected:
    int _mercyGoal;
    int _mercyValue;
    MonsterCategory _category;
    std::string _lore;
    std::vector<std::string> _availableActions;

public:
    Monster(std::string name, int hp, int atk, int def, int mercyGoal, MonsterCategory cat, std::string lore);

    void modifyMercy(int amount);
    bool canBeSpared() const;
    int getMercy() const;
    int getMercyGoal() const;
    MonsterCategory getCategory() const;
    std::string getLore() const;
    void addAction(std::string actionId);

    void attack(Entity& target) override;

    // --- LE CŒUR DU POLYMORPHISME ---
    virtual int getMaxActions() const = 0;
    virtual Monster* clone() const = 0; // Obligatoire pour instancier des pointeurs correctement

    // On modifie cette méthode pour qu'elle utilise le polymorphisme
    std::vector<std::string> getAvailableActions() const;
};

// ==========================================
// CLASSES DÉRIVÉES (NORMAL, MINIBOSS, BOSS)
// ==========================================

class NormalMonster : public Monster {
public:
    NormalMonster(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore);
    int getMaxActions() const override;
    Monster* clone() const override;
};

class Miniboss : public Monster {
public:
    Miniboss(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore);
    int getMaxActions() const override;
    Monster* clone() const override;
};

class Boss : public Monster {
public:
    Boss(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore);
    int getMaxActions() const override;
    Monster* clone() const override;
};