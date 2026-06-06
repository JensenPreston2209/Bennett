#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main() {
    const int worldWidth = 100;
    const int worldHeight = 100;

    const int viewWidth = 10;
    const int viewHeight = 10;

    // Create the world filled with dots
    std::vector<std::vector<char>> world(worldHeight, std::vector<char>(worldWidth, '.'));

    // Seed random generator
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Scatter random walls (#)
    for (int i = 0; i < 500; i++) {  // 500 walls scattered around
        int wx = std::rand() % worldWidth;
        int wy = std::rand() % worldHeight;
        world[wy][wx] = '#';
    }

    // Player starts near the center
    int playerX = 50;
    int playerY = 50;

    char input;

    while (true) {
        system("cls");

        // Camera top-left corner
        int camX = playerX - viewWidth / 2;
        int camY = playerY - viewHeight / 2;

        // Clamp camera to world bounds
        if (camX < 0) camX = 0;
        if (camY < 0) camY = 0;
        if (camX > worldWidth - viewWidth) camX = worldWidth - viewWidth;
        if (camY > worldHeight - viewHeight) camY = worldHeight - viewHeight;

        // Draw the 10x10 camera view
        for (int y = 0; y < viewHeight; y++) {
            for (int x = 0; x < viewWidth; x++) {
                int worldX = camX + x;
                int worldY = camY + y;

                if (worldX == playerX && worldY == playerY) {
                    std::cout << "X";  // player
                }
                else {
                    std::cout << world[worldY][worldX];  // tile
                }
            }
            std::cout << "\n";
        }

        std::cout << "\nUse W A S D to move. Q to quit.\n";
        std::cin >> input;

        if (input == 'q' || input == 'Q') break;

        // Movement with collision detection
        int newX = playerX;
        int newY = playerY;

        if (input == 'w' || input == 'W') newY--;
        else if (input == 's' || input == 'S') newY++;
        else if (input == 'a' || input == 'A') newX--;
        else if (input == 'd' || input == 'D') newX++;

        // Check boundaries AND walls
        if (newX >= 0 && newX < worldWidth &&
            newY >= 0 && newY < worldHeight &&
            world[newY][newX] != '#') {

            playerX = newX;
            playerY = newY;
        }
    }

    return 0;
}
