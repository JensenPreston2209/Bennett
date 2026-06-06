#pragma once
#include <string>
#include <vector>

struct Move {
    std::string name;
    int power;          // base power
    float accuracy;     // 0.0–1.0
    bool isSpecial;     // false = physical, true = elemental
};

struct Species {
    std::string name;
    int baseHP;
    int baseAtk;
    int baseDef;
    int baseSpd;
    int baseElem;       // elemental power
    Move moves[4];
};

struct Creature {
    const Species* species;
    int hp;
    int atk;
    int def;
    int spd;
    int elem;
    int currentHP;
};

const Species& getStarterSpecies(int choice);      // 1,2,3
const Species& getRandomSpecies();
Creature makeCreature(const Species& s);

// world spawn
void spawnPokemon(std::vector<std::vector<char>>& world, int worldWidth, int worldHeight);
std::string getRandomPokemonName(); // kept for compatibility if needed
