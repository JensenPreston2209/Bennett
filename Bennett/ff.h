#include <iostream>

int main() {
    int x = 0;  // player position left/right
    int y = 0;  // player position up/down
    char input = ' ';

    std::cout << "Use W A S D to move. Press Q to quit.\n";

    while (true) {
        std::cout << "Player position: (" << x << ", " << y << ")\n";
        std::cout << "Move: ";
        std::cin >> input;

        if (!std::cin) {
            std::cout << "Input error. Exiting.\n";
            break;
        }

        if (input == 'q' || input == 'Q') {
            break;
        }
        else if (input == 'w' || input == 'W') {
            y -= 1;  // move up
        }
        else if (input == 's' || input == 'S') {
            y += 1;  // move down
        }
        else if (input == 'a' || input == 'A') {
            x -= 1;  // move left
        }
        else if (input == 'd' || input == 'D') {
            x += 1;  // move right
        }
        else {
            std::cout << "Invalid input.\n";
        }
    }

    std::cout << "Game ended.\n";
    return 0;
}
