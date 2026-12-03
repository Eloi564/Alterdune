#include "Monster.h"
#include "Utils.h" 
#include "ConsoleUtils.h"
#include <iostream>

// Constructeur : on initialise la partie "Entity" (Mère) et la partie "Monster" (Fille)
Monster::Monster(std::string name, int hp, int atk, int def, int mercyGoal, MonsterCategory cat, std::string lore)
    : Entity(name, hp, atk, def), _mercyGoal(mercyGoal), _category(cat), _lore(lore) {
    _mercyValue = 0; 
}

// Modifie la jauge Mercy en respectant les bornes (0 et MercyGoal)
void Monster::modifyMercy(int amount) {
    _mercyValue += amount;

    // On s'assure que Mercy ne descend pas sous 0
    if (_mercyValue < 0) {
        _mercyValue = 0;
    }

    // On s'assure que Mercy ne dépasse pas l'objectif
    if (_mercyValue > _mercyGoal) {
        _mercyValue = _mercyGoal;
    }
}

// Vérifie si le monstre peut être épargné
bool Monster::canBeSpared() const {
    int chance = (_mercyValue * 100) / _mercyGoal;
    int roll = Utils::randomInt(1, 100);
    return roll <= chance;
}

// Accesseurs
int Monster::getMercy() const { return _mercyValue; }
int Monster::getMercyGoal() const { return _mercyGoal; }
MonsterCategory Monster::getCategory() const { return _category; }

// Ajoute une action disponible (ex: JOKE, PET)
void Monster::addAction(std::string actionId) {
    _availableActions.push_back(actionId);
}

// On bride la liste retournée en fonction du polymorphisme
std::vector<std::string> Monster::getAvailableActions() const {
    std::vector<std::string> limitedActions;
    int limit = getMaxActions(); // Appel polymorphique selon la classe fille !

    for (size_t i = 0; i < limit && i < _availableActions.size(); ++i) {
        limitedActions.push_back(_availableActions[i]);
    }
    return limitedActions;
}

//Classes derives

// --- NORMAL MONSTER ---
NormalMonster::NormalMonster(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore)
    : Monster(name, hp, atk, def, mercyGoal, MonsterCategory::NORMAL, lore) {}

int NormalMonster::getMaxActions() const { return 2; } // 2 Actions max 
Monster* NormalMonster::clone() const { return new NormalMonster(*this); }

// --- MINIBOSS ---
Miniboss::Miniboss(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore)
    : Monster(name, hp, atk, def, mercyGoal, MonsterCategory::MINIBOSS, lore) {}

int Miniboss::getMaxActions() const { return 3; } // 3 Actions max 
Monster* Miniboss::clone() const { return new Miniboss(*this); }

// --- BOSS ---
Boss::Boss(std::string name, int hp, int atk, int def, int mercyGoal, std::string lore)
    : Monster(name, hp, atk, def, mercyGoal, MonsterCategory::BOSS, lore) {}

int Boss::getMaxActions() const { return 4; } // 4 Actions max 
Monster* Boss::clone() const { return new Boss(*this); }

std::string Monster::getLore() const {
    return _lore;
}

void Monster::attack(Entity& target) {
    int baseDamage = getAtk();
    int targetDefense = target.getDef();
    //formule de degats : damage = atk.monstre +/- 2 - def.player
    int variance = Utils::randomInt(-2, 2);
    int actualDamage = baseDamage + variance - targetDefense;

    if (actualDamage < 0) actualDamage = 0;

    std::cout << "\n> " << _name << " attaque !" << std::endl;

    if (actualDamage > 0) {
        target.takeDamage(actualDamage);

        Console::setColor(RED);
        std::cout << "> Bam ! Vous prenez " << actualDamage << " degats." << std::endl;
        Console::setColor(WHITE);
    }
    else {
        Console::setColor(GRAY);
        std::cout << "> L'attaque vous a efleure (0 degats) !" << std::endl;
        Console::setColor(WHITE);
    }
}