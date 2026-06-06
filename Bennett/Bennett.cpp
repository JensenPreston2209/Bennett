#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>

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
    const int worldWidth = 200;
    const int worldHeight = 200;

    const int viewWidth = 35;
    const int viewHeight = 20;

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Create world
    std::vector<std::vector<char>> world(worldHeight, std::vector<char>(worldWidth, '.'));

    // Scatter walls
    for (int i = 0; i < 500; i++) {
        int wx = std::rand() % worldWidth;
        int wy = std::rand() % worldHeight;
        world[wy][wx] = '#';
    }

    // Place 5 Pokémon
    for (int i = 0; i < 10; i++) {
        spawnPokemon(world, worldWidth, worldHeight);
    }

    int playerX = 50;
    int playerY = 50;

    bool showMenu = false;
    int menuValue = 0;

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
                    menuValue = (std::rand() % 100) + 1;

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

                if (y == 0 && showMenu) std::cout << "   Pokémon Found!";
                if (y == 1 && showMenu) std::cout << "   Value: " << menuValue;

                std::cout << "\n";
            }

            std::cout << "\nMove with WASD. Press Q to quit.\n";
        }
    }

    return 0;
}
