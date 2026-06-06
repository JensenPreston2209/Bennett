#include "pokemon.h"
#include <cstdlib>
#include <vector>

static Move makeMove(const std::string& n, int p, float acc, bool special) {
    Move m;
    m.name = n;
    m.power = p;
    m.accuracy = acc;
    m.isSpecial = special;
    return m;
}

// 40 species, simple but distinct-ish stats and moves
static Species speciesList[] = {
    {"Raccoon", 80, 12, 8, 10, 6, {
        makeMove("Scratch", 10, 0.95f, false),
        makeMove("Bite", 14, 0.90f, false),
        makeMove("Tail Swipe", 12, 0.95f, false),
        makeMove("Night Prowl", 16, 0.85f, true)
    }},
    {"Opossum", 85, 11, 9, 8, 7, {
        makeMove("Scratch", 9, 0.95f, false),
        makeMove("Play Dead", 0, 1.0f, true),
        makeMove("Bite", 13, 0.90f, false),
        makeMove("Tail Slap", 15, 0.85f, false)
    }},
    {"Skunk", 80, 10, 9, 9, 10, {
        makeMove("Scratch", 9, 0.95f, false),
        makeMove("Stink Spray", 14, 0.90f, true),
        makeMove("Toxic Puff", 16, 0.85f, true),
        makeMove("Spray Blast", 18, 0.80f, true)
    }},
    {"Butterfly", 60, 7, 6, 14, 11, {
        makeMove("Wing Flap", 8, 0.95f, false),
        makeMove("Gust", 12, 0.90f, true),
        makeMove("Powder Dust", 10, 0.90f, true),
        makeMove("Flutter Strike", 14, 0.85f, false)
    }},
    {"Robin", 65, 9, 7, 13, 9, {
        makeMove("Peck", 10, 0.95f, false),
        makeMove("Quick Peck", 12, 0.90f, false),
        makeMove("Sky Dash", 15, 0.85f, false),
        makeMove("Song Cry", 10, 0.95f, true)
    }},
    {"Canadian goose", 80, 11, 10, 9, 8, {
        makeMove("Wing Slam", 12, 0.90f, false),
        makeMove("Honk", 8, 0.95f, true),
        makeMove("Charge Peck", 16, 0.85f, false),
        makeMove("Water Glide", 14, 0.90f, true)
    }},
    {"Cardinal", 60, 9, 6, 14, 9, {
        makeMove("Peck", 10, 0.95f, false),
        makeMove("Crimson Dash", 14, 0.90f, false),
        makeMove("Feather Shot", 12, 0.90f, false),
        makeMove("Song Burst", 10, 0.95f, true)
    }},
    {"Fox", 75, 13, 8, 13, 7, {
        makeMove("Quick Bite", 12, 0.95f, false),
        makeMove("Pounce", 15, 0.90f, false),
        makeMove("Shadow Dash", 16, 0.85f, true),
        makeMove("Howl", 0, 1.0f, true)
    }},
    {"Wolf", 90, 15, 11, 12, 8, {
        makeMove("Bite", 16, 0.90f, false),
        makeMove("Claw Slash", 14, 0.95f, false),
        makeMove("Pack Howl", 0, 1.0f, true),
        makeMove("Lunge", 18, 0.85f, false)
    }},
    {"Cow", 100, 12, 14, 6, 5, {
        makeMove("Headbutt", 14, 0.95f, false),
        makeMove("Body Slam", 16, 0.90f, false),
        makeMove("Stomp", 15, 0.90f, false),
        makeMove("Moo Roar", 10, 0.95f, true)
    }},
    {"Chipmunk", 55, 8, 6, 15, 6, {
        makeMove("Nibble", 8, 0.95f, false),
        makeMove("Quick Dash", 10, 0.95f, false),
        makeMove("Nut Toss", 12, 0.90f, false),
        makeMove("Chatter", 8, 0.95f, true)
    }},
    {"Gray squirrel", 60, 9, 7, 14, 6, {
        makeMove("Scratch", 9, 0.95f, false),
        makeMove("Nut Barrage", 13, 0.90f, false),
        makeMove("Tree Leap", 12, 0.90f, false),
        makeMove("Tail Flick", 10, 0.95f, false)
    }},
    {"Coyote", 80, 13, 9, 13, 7, {
        makeMove("Bite", 14, 0.90f, false),
        makeMove("Prowl", 0, 1.0f, true),
        makeMove("Ambush", 17, 0.85f, false),
        makeMove("Howl", 0, 1.0f, true)
    }},
    {"Deer", 85, 11, 10, 12, 7, {
        makeMove("Kick", 13, 0.95f, false),
        makeMove("Antler Jab", 15, 0.90f, false),
        makeMove("Forest Dash", 14, 0.90f, false),
        makeMove("Graceful Step", 0, 1.0f, true)
    }},
    {"Moose", 110, 15, 14, 7, 6, {
        makeMove("Antler Smash", 18, 0.90f, false),
        makeMove("Stomp", 16, 0.90f, false),
        makeMove("Charge", 20, 0.85f, false),
        makeMove("River Wade", 12, 0.95f, true)
    }},
    {"Garder snake", 55, 9, 6, 13, 10, {
        makeMove("Bite", 10, 0.95f, false),
        makeMove("Coil", 0, 1.0f, true),
        makeMove("Venom Strike", 15, 0.85f, true),
        makeMove("Slither Dash", 12, 0.90f, false)
    }},
    {"Frog", 60, 8, 7, 12, 11, {
        makeMove("Tongue Whip", 11, 0.95f, false),
        makeMove("Splash Shot", 13, 0.90f, true),
        makeMove("Swamp Kick", 12, 0.90f, false),
        makeMove("Croak Pulse", 10, 0.95f, true)
    }},
    {"Mouse", 50, 8, 5, 15, 7, {
        makeMove("Nibble", 8, 0.95f, false),
        makeMove("Quick Scamper", 10, 0.95f, false),
        makeMove("Chew", 11, 0.90f, false),
        makeMove("Squeak", 6, 0.95f, true)
    }},
    {"Lamprey", 65, 10, 8, 9, 11, {
        makeMove("Suction Bite", 13, 0.90f, false),
        makeMove("Water Coil", 12, 0.90f, true),
        makeMove("Drain Clamp", 14, 0.85f, true),
        makeMove("Deep Lurk", 0, 1.0f, true)
    }},
    {"Starger", 70, 11, 9, 10, 10, {
        makeMove("Fin Slash", 12, 0.90f, false),
        makeMove("Wave Rush", 14, 0.90f, true),
        makeMove("Scale Bash", 13, 0.90f, false),
        makeMove("River Surge", 15, 0.85f, true)
    }},
    {"Pike", 75, 13, 9, 11, 10, {
        makeMove("Bite", 14, 0.90f, false),
        makeMove("Water Lunge", 15, 0.90f, true),
        makeMove("Fin Charge", 13, 0.90f, false),
        makeMove("Deep Strike", 16, 0.85f, true)
    }},
    {"Walleye", 80, 12, 10, 10, 10, {
        makeMove("Bite", 13, 0.90f, false),
        makeMove("Glare", 0, 1.0f, true),
        makeMove("Current Dash", 14, 0.90f, true),
        makeMove("Fin Slam", 13, 0.90f, false)
    }},
    {"Bass", 80, 12, 10, 9, 10, {
        makeMove("Bite", 13, 0.90f, false),
        makeMove("Splash Slam", 14, 0.90f, true),
        makeMove("Wave Crash", 15, 0.85f, true),
        makeMove("Tail Smash", 14, 0.90f, false)
    }},
    {"Black bear", 120, 16, 15, 7, 7, {
        makeMove("Claw Swipe", 18, 0.90f, false),
        makeMove("Maul", 20, 0.85f, false),
        makeMove("Roar", 0, 1.0f, true),
        makeMove("Forest Slam", 17, 0.90f, false)
    }},
    {"Lady bug", 45, 6, 6, 14, 9, {
        makeMove("Tiny Tackle", 7, 0.95f, false),
        makeMove("Wing Buzz", 9, 0.95f, true),
        makeMove("Spotted Dash", 8, 0.95f, false),
        makeMove("Glint", 6, 0.95f, true)
    }},
    {"Crone fly", 50, 7, 6, 14, 9, {
        makeMove("Buzz Bite", 8, 0.95f, false),
        makeMove("Wing Slash", 9, 0.95f, false),
        makeMove("Swarm", 11, 0.90f, true),
        makeMove("Irritate", 6, 0.95f, true)
    }},
    {"Duck", 70, 9, 9, 10, 10, {
        makeMove("Peck", 10, 0.95f, false),
        makeMove("Paddle Splash", 12, 0.90f, true),
        makeMove("Wing Slap", 11, 0.90f, false),
        makeMove("Quack Echo", 9, 0.95f, true)
    }},
    {"Dragon fly", 60, 9, 7, 15, 11, {
        makeMove("Wing Slice", 11, 0.95f, false),
        makeMove("Air Cutter", 13, 0.90f, true),
        makeMove("Dart Strike", 12, 0.90f, false),
        makeMove("Glide Burst", 14, 0.85f, true)
    }},
    {"Pig", 85, 12, 10, 9, 7, {
        makeMove("Tackle", 12, 0.95f, false),
        makeMove("Mud Toss", 13, 0.90f, true),
        makeMove("Snout Jab", 14, 0.90f, false),
        makeMove("Oink Roar", 10, 0.95f, true)
    }},
    {"Rabbit", 65, 10, 7, 15, 7, {
        makeMove("Kick", 11, 0.95f, false),
        makeMove("Quick Hop", 12, 0.95f, false),
        makeMove("Burrow Strike", 13, 0.90f, false),
        makeMove("Ear Flick", 9, 0.95f, false)
    }},
    {"Cat", 70, 11, 8, 14, 8, {
        makeMove("Scratch", 11, 0.95f, false),
        makeMove("Pounce", 13, 0.90f, false),
        makeMove("Claw Flurry", 15, 0.85f, false),
        makeMove("Meow Echo", 9, 0.95f, true)
    }},
    {"Dog", 80, 12, 9, 13, 8, {
        makeMove("Bite", 13, 0.95f, false),
        makeMove("Tackle", 12, 0.95f, false),
        makeMove("Guard Bark", 0, 1.0f, true),
        makeMove("Lunge", 15, 0.90f, false)
    }},
    {"Snail", 55, 6, 11, 3, 9, {
        makeMove("Shell Bash", 10, 0.95f, false),
        makeMove("Slime Trail", 9, 0.95f, true),
        makeMove("Slow Crush", 12, 0.90f, false),
        makeMove("Shell Guard", 0, 1.0f, true)
    }},
    {"Spider", 55, 9, 7, 12, 11, {
        makeMove("Bite", 11, 0.95f, false),
        makeMove("Web Shot", 12, 0.90f, true),
        makeMove("Venom Fang", 15, 0.85f, true),
        makeMove("Crawl Strike", 11, 0.90f, false)
    }},
    {"Blue jay", 60, 9, 7, 14, 9, {
        makeMove("Peck", 10, 0.95f, false),
        makeMove("Sky Peck", 13, 0.90f, false),
        makeMove("Feather Flurry", 12, 0.90f, false),
        makeMove("Call Echo", 9, 0.95f, true)
    }},
    {"Beaver", 90, 11, 12, 8, 8, {
        makeMove("Tail Slap", 14, 0.95f, false),
        makeMove("Log Bash", 16, 0.90f, false),
        makeMove("Dam Splash", 14, 0.90f, true),
        makeMove("Gnaw", 13, 0.95f, false)
    }},
    {"Tick", 40, 7, 7, 10, 10, {
        makeMove("Tiny Bite", 7, 0.95f, false),
        makeMove("Latch", 9, 0.90f, true),
        makeMove("Irritate", 8, 0.95f, true),
        makeMove("Creep", 0, 1.0f, true)
    }},
    {"Wood pecker", 60, 10, 7, 13, 8, {
        makeMove("Peck", 11, 0.95f, false),
        makeMove("Drill Peck", 15, 0.90f, false),
        makeMove("Tree Tap", 12, 0.90f, false),
        makeMove("Echo Tap", 9, 0.95f, true)
    }},
    {"Owl", 70, 10, 9, 11, 11, {
        makeMove("Beak Jab", 11, 0.95f, false),
        makeMove("Silent Glide", 13, 0.90f, false),
        makeMove("Night Gaze", 14, 0.90f, true),
        makeMove("Feather Storm", 15, 0.85f, true)
    }},
    {"Wasp", 55, 11, 6, 15, 11, {
        makeMove("Sting", 12, 0.95f, false),
        makeMove("Poison Jab", 15, 0.90f, true),
        makeMove("Buzz Slash", 11, 0.95f, false),
        makeMove("Swarm Rush", 16, 0.85f, true)
    }}
};

static const int SPECIES_COUNT = sizeof(speciesList) / sizeof(Species);

const Species& getStarterSpecies(int choice) {
    // 1: Raccoon, 2: Opossum, 3: Skunk
    if (choice == 2) return speciesList[1];
    if (choice == 3) return speciesList[2];
    return speciesList[0];
}

const Species& getRandomSpecies() {
    int idx = std::rand() % SPECIES_COUNT;
    return speciesList[idx];
}

Creature makeCreature(const Species& s) {
    Creature c;
    c.species = &s;
    c.hp = s.baseHP;
    c.atk = s.baseAtk;
    c.def = s.baseDef;
    c.spd = s.baseSpd;
    c.elem = s.baseElem;
    c.currentHP = c.hp;
    return c;
}

// world spawn (unchanged from earlier logic)
void spawnPokemon(std::vector<std::vector<char>>& world, int worldWidth, int worldHeight) {
    int x, y;
    do {
        x = std::rand() % worldWidth;
        y = std::rand() % worldHeight;
    } while (world[y][x] != '.');

    world[y][x] = 'O';
}

// kept for compatibility if needed
std::string getRandomPokemonName() {
    const Species& s = getRandomSpecies();
    return s.name;
}
