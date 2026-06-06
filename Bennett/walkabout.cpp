#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <string>

// Spawn a Pokémon on a random empty tile
void spawnPokemon(std::vector<std::vector<char>>& world, int worldWidth, int worldHeight) {
    int x, y;
    do {
        x = std::rand() % worldWidth;
        y = std::rand() % worldHeight;
    } while (world[y][x] != '.'); // must be empty

    world[y][x] = 'O';
}

int main() {
    const int worldWidth = 500;
    const int worldHeight = 500;

    const int viewWidth = 35;   // waiting for your console size to scale this
    const int viewHeight = 20;

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Create world
    std::vector<std::vector<char>> world(worldHeight, std::vector<char>(worldWidth, '.'));

    // Scatter walls
    for (int i = 0; i < 2000; i++) {
        int wx = std::rand() % worldWidth;
        int wy = std::rand() % worldHeight;
        world[wy][wx] = '#';
    }

    // Place 5 Pokémon
    for (int i = 0; i < 25; i++) {
        spawnPokemon(world, worldWidth, worldHeight);
    }

    int playerX = 250;
    int playerY = 250;

    bool showMenu = false;
    std::string foundPokemon = "";

    system("cls");

    while (true) {

        if (_kbhit()) {
            char input = _getch();

            if (input == 'q' || input == 'Q')
                break;

            int newX = playerX;
            int newY = playerY;

            if (input == 'w' || input == 'W') newY--;
            if (input == 's' || input == 'S') newY++;
            if (input == 'a' || input == 'A') newX--;
            if (input == 'd' || input == 'D') newX++;

            // Bounds check
            if (newX >= 0 && newX < worldWidth &&
                newY >= 0 && newY < worldHeight) {

                // If stepping on a Pokémon
                if (world[newY][newX] == 'O') {
                    showMenu = true;

                    int roll = std::rand() % 4;
                    if (roll == 0) foundPokemon = "Bear";
                    else if (roll == 1) foundPokemon = "Deer";
                    else if (roll == 2) foundPokemon = "Skunk";
                    else foundPokemon = "Opossum";

                    // Remove found Pokémon
                    world[newY][newX] = '.';

                    // Respawn a new one
                    spawnPokemon(world, worldWidth, worldHeight);
                }

                // If not a wall, move
                if (world[newY][newX] != '#') {
                    playerX = newX;
                    playerY = newY;
                }
            }

            // Redraw screen
            system("cls");

            int camX = playerX - viewWidth / 2;
            int camY = playerY - viewHeight / 2;

            if (camX < 0) camX = 0;
            if (camY < 0) camY = 0;
            if (camX > worldWidth - viewWidth) camX = worldWidth - viewWidth;
            if (camY > worldHeight - viewHeight) camY = worldHeight - viewHeight;

            // Draw camera + menu
            for (int y = 0; y < viewHeight; y++) {
                for (int x = 0; x < viewWidth; x++) {
                    int worldX = camX + x;
                    int worldY = camY + y;

                    if (worldX == playerX && worldY == playerY)
                        std::cout << "X";
                    else
                        std::cout << world[worldY][worldX];
                }

                if (y == 0 && showMenu) std::cout << "   You found a " << foundPokemon << "!";
                std::cout << "\n";
            }

            std::cout << "\nMove with WASD. Press Q to quit.\n";
        }
    }

    return 0;
}
