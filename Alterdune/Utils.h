#ifndef UTILS_H
#define UTILS_H

#include <random>

// Classe utilitaire pour gérer le hasard façon "Undertale" (RNG God)
class Utils {
public:
    // Retourne un entier entre min et max (inclus)
    static int randomInt(int min, int max) {
        static std::random_device rd;  // Graine
        static std::mt19937 gen(rd()); // Générateur Mersenne Twister
        std::uniform_int_distribution<> distrib(min, max);
        return distrib(gen);
    }
};

#endif