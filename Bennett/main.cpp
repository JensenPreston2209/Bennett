#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <string>
#include <chrono>

#include "world.h"
#include "pokemon.h"

struct BattleState {
    Creature enemy;
    bool inBattle = false;
    bool playerTurn = true;
};

static float randFloat(float a, float b) {
    return a + (b - a) * (std::rand() / (float)RAND_MAX);
}

static int calcDamage(const Creature& attacker, const Creature& defender, const Move& move) {
    if (move.power <= 0) return 0;

    float atkStat = move.isSpecial ? (float)attacker.elem : (float)attacker.atk;
    float defStat = (float)defender.def;
    if (defStat < 1.0f) defStat = 1.0f;

    float base = (float)move.power * (atkStat / defStat);

    float randMult = randFloat(0.85f, 1.0f);
    float typeMult = 1.0f; // placeholder for future type chart
    float critMult = (std::rand() % 16 == 0) ? 1.5f : 1.0f; // ~6.25% crit

    float dmg = base * randMult * typeMult * critMult;
    int idmg = (int)dmg;
    if (idmg < 1) idmg = 1;
    return idmg;
}

static bool tryHit(const Move& move) {
    float r = randFloat(0.0f, 1.0f);
    return r <= move.accuracy;
}

// choose starter
static Creature chooseStarter() {
    system("cls");
    std::cout << "Choose your starter:\n";
    std::cout << "1. Raccoon\n";
    std::cout << "2. Opossum\n";
    std::cout << "3. Skunk\n";

    char c;
    while (true) {
        c = _getch();
        if (c == '1' || c == '2' || c == '3') break;
    }

    int choice = (c - '0');
    const Species& s = getStarterSpecies(choice);
    system("cls");
    std::cout << "You chose " << s.name << "!\n";
    std::cout << "Press any key to begin your adventure.\n";
    _getch();
    return makeCreature(s);
}

// switch to next alive team member
static int nextAliveIndex(const std::vector<Creature>& team, int current) {
    if (team.empty()) return -1;
    int n = (int)team.size();
    for (int i = 1; i <= n; ++i) {
        int idx = (current + i) % n;
        if (team[idx].currentHP > 0) return idx;
    }
    return -1;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Creature starter = chooseStarter();
    std::vector<Creature> team;
    team.push_back(starter);
    int activeIndex = 0;

    const int worldWidth = 500;
    const int worldHeight = 500;
    const int viewWidth = 30;
    const int viewHeight = 10;

    std::vector<std::vector<char>> world;
    generateWorld(world, worldWidth, worldHeight);

    for (int i = 0; i < 20; i++) {
        spawnPokemon(world, worldWidth, worldHeight);
    }

    int playerX = worldWidth / 2;
    int playerY = worldHeight / 2;

    bool showMenu = false;
    bool faintMessageActive = false;
    bool showInventory = false; // now "inventory" is just caught names
    char lastDirection = 'S';

    std::vector<std::string> inventory; // names of caught creatures

    auto faintStartTime = std::chrono::steady_clock::now();
    bool needsRedraw = true;

    BattleState battle;

    while (true) {

        if (faintMessageActive) {
            auto now = std::chrono::steady_clock::now();
            long elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - faintStartTime).count();
            if (elapsed >= 2000) {
                faintMessageActive = false;
                showMenu = false;
                needsRedraw = true;
            }
        }

        if (needsRedraw) {
            system("cls");

            int camX = playerX - viewWidth / 2;
            int camY = playerY - viewHeight / 2;

            if (camX < 0) camX = 0;
            if (camY < 0) camY = 0;
            if (camX > worldWidth - viewWidth) camX = worldWidth - viewWidth;
            if (camY > worldHeight - viewHeight) camY = worldHeight - viewHeight;

            for (int y = 0; y < viewHeight; y++) {

                for (int x = 0; x < viewWidth; x++) {
                    int worldX = camX + x;
                    int worldY = camY + y;

                    if (worldX == playerX && worldY == playerY)
                        std::cout << "X";
                    else
                        std::cout << world[worldY][worldX];
                }

                if (battle.inBattle && !showInventory) {
                    Creature& active = team[activeIndex];
                    if (y == 0) std::cout << "   Battle!";
                    if (y == 1) std::cout << "   Your: " << active.species->name << " HP: " << active.currentHP << "/" << active.hp;
                    if (y == 2) std::cout << "   Enemy: " << battle.enemy.species->name << " HP: " << battle.enemy.currentHP << "/" << battle.enemy.hp;
                    if (y == 3) std::cout << "   Moves:";
                    if (y == 4) std::cout << "   1. " << active.species->moves[0].name;
                    if (y == 5) std::cout << "   2. " << active.species->moves[1].name;
                    if (y == 6) std::cout << "   3. " << active.species->moves[2].name;
                    if (y == 7) std::cout << "   4. " << active.species->moves[3].name;
                    if (y == 8) std::cout << "   T: switch, L: auto-kill";
                }

                if (faintMessageActive && y == 6 && !showInventory) {
                    std::cout << "   The animal fainted!";
                }

                if (showInventory) {
                    if (y == 0) std::cout << "   TEAM:";
                    if (team.empty() && y == 1) std::cout << "   (none)";
                    if (!team.empty()) {
                        int idx = y - 1;
                        if (idx >= 0 && idx < (int)team.size()) {
                            std::cout << "   " << (idx == activeIndex ? "*> " : "   ")
                                << team[idx].species->name
                                << " HP: " << team[idx].currentHP << "/" << team[idx].hp;
                        }
                    }
                }

                std::cout << "\n";
            }

            std::cout << "\nMove with WASD. X: spawn, Z: wall, E: team view, Q: quit.\n";
            if (battle.inBattle) {
                std::cout << "In battle: 1-4 moves, T switch, L auto-kill.\n";
            }

            needsRedraw = false;
        }

        if (_kbhit()) {
            char input = _getch();
            needsRedraw = true;

            if (input == 'q' || input == 'Q')
                break;

            if (input == 'e' || input == 'E') {
                showInventory = !showInventory;
                continue;
            }

            // BATTLE LOGIC
            if (battle.inBattle) {
                Creature& active = team[activeIndex];

                // auto-kill
                if (input == 'l' || input == 'L') {
                    battle.enemy.currentHP = 0;
                }

                // switch team member
                if (input == 't' || input == 'T') {
                    int nextIdx = nextAliveIndex(team, activeIndex);
                    if (nextIdx != -1 && nextIdx != activeIndex) {
                        activeIndex = nextIdx;
                    }
                    continue;
                }

                if (battle.enemy.currentHP <= 0) {
                    // catch enemy
                    team.push_back(makeCreature(*battle.enemy.species));
                    inventory.push_back(battle.enemy.species->name);

                    faintMessageActive = true;
                    faintStartTime = std::chrono::steady_clock::now();

                    battle.inBattle = false;
                    showMenu = false;
                    continue;
                }

                if (active.currentHP <= 0) {
                    int nextIdx = nextAliveIndex(team, activeIndex);
                    if (nextIdx == -1) {
                        system("cls");
                        std::cout << "All your creatures fainted! Game Over.\n";
                        _getch();
                        return 0;
                    }
                    else {
                        activeIndex = nextIdx;
                    }
                }

                if (battle.playerTurn) {
                    int moveIndex = -1;
                    if (input == '1') moveIndex = 0;
                    if (input == '2') moveIndex = 1;
                    if (input == '3') moveIndex = 2;
                    if (input == '4') moveIndex = 3;

                    if (moveIndex != -1) {
                        const Move& mv = active.species->moves[moveIndex];
                        if (tryHit(mv)) {
                            int dmg = calcDamage(active, battle.enemy, mv);
                            battle.enemy.currentHP -= dmg;
                            if (battle.enemy.currentHP < 0) battle.enemy.currentHP = 0;
                        }
                        battle.playerTurn = false;
                    }

                    continue;
                }
                else {
                    // enemy turn
                    if (battle.enemy.currentHP > 0) {
                        int mi = std::rand() % 4;
                        const Move& mv = battle.enemy.species->moves[mi];
                        if (tryHit(mv)) {
                            int dmg = calcDamage(battle.enemy, active, mv);
                            active.currentHP -= dmg;
                            if (active.currentHP < 0) active.currentHP = 0;
                        }
                    }
                    battle.playerTurn = true;
                    continue;
                }
            }

            // NOT IN BATTLE: movement / world interaction
            int newX = playerX;
            int newY = playerY;

            if (input == 'w' || input == 'W') { newY--; lastDirection = 'W'; }
            if (input == 's' || input == 'S') { newY++; lastDirection = 'S'; }
            if (input == 'a' || input == 'A') { newX--; lastDirection = 'A'; }
            if (input == 'd' || input == 'D') { newX++; lastDirection = 'D'; }

            if (input == 'x' || input == 'X') {
                int spawnX = playerX;
                int spawnY = playerY;

                if (lastDirection == 'W') spawnY--;
                if (lastDirection == 'S') spawnY++;
                if (lastDirection == 'A') spawnX--;
                if (lastDirection == 'D') spawnX++;

                if (spawnX >= 0 && spawnX < worldWidth &&
                    spawnY >= 0 && spawnY < worldHeight &&
                    world[spawnY][spawnX] == '.') {
                    world[spawnY][spawnX] = 'O';
                }
            }

            if (input == 'z' || input == 'Z') {
                int wallX = playerX;
                int wallY = playerY;

                if (lastDirection == 'W') wallY--;
                if (lastDirection == 'S') wallY++;
                if (lastDirection == 'A') wallX--;
                if (lastDirection == 'D') wallX++;

                if (wallX >= 0 && wallX < worldWidth &&
                    wallY >= 0 && wallY < worldHeight &&
                    world[wallY][wallX] == '.') {
                    world[wallY][wallX] = '#';
                }
            }

            if (newX >= 0 && newX < worldWidth &&
                newY >= 0 && newY < worldHeight) {

                if (world[newY][newX] == 'O') {
                    showMenu = true;
                    faintMessageActive = false;

                    const Species& wild = getRandomSpecies();
                    battle.enemy = makeCreature(wild);
                    battle.inBattle = true;
                    battle.playerTurn = true;

                    world[newY][newX] = '.';
                    spawnPokemon(world, worldWidth, worldHeight);
                }

                if (world[newY][newX] != '#') {
                    playerX = newX;
                    playerY = newY;
                }
            }
        }
    }

    return 0;
}
