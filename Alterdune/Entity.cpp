#include "Entity.h"

// Constructeur : Initialise les stats et remplit les HP au max
Entity::Entity(std::string name, int hp, int atk, int def)
    : _name(name), _maxHp(hp), _currentHp(hp), _atk(atk), _def(def) {
}

// Accesseurs simples
std::string Entity::getName() const { return _name; }
int Entity::getCurrentHp() const { return _currentHp; }
int Entity::getMaxHp() const { return _maxHp; }
int Entity::getAtk() const { return _atk; }
int Entity::getDef() const { return _def; }

// Gestion des dégâts
void Entity::takeDamage(int amount) {
    if (amount < 0) return; // Pas de dégâts négatifs

    _currentHp -= amount;

    // Les HP ne peuvent pas descendre sous 0 
    if (_currentHp < 0) {
        _currentHp = 0;
    }

    // std::cout << "* " << _name << " prend " << amount << " points de degats." << std::endl;
}

// Gestion du soin
void Entity::heal(int amount) {
    if (amount < 0) return;

    _currentHp += amount;

    // Les HP ne peuvent pas dépasser le Max
    if (_currentHp > _maxHp) {
        _currentHp = _maxHp;
    }
}

// Est-ce que l'âme brisée refuse de mourir ?
bool Entity::isAlive() const {
    return _currentHp > 0;
}