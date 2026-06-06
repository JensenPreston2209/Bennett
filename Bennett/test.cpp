#include <iostream>

int main() {
    int x = 0;
    int y = 0;
    char input = ' ';

    std::cout << "Use W A S D to move. Press Q to quit.\n";

    while (true) {
        std::cout << "Player position: (" << x << ", " << y << ")\n";
        std::cout << "Move: ";
        std::cin >> input;

        if (input == 'q' || input == 'Q') {
            break;
        }
        else if (input == 'w' || input == 'W') {
            y -= 1;
        }
        else if (input == 's' || input == 'S') {
            y += 1;
        }
        else if (input == 'a' || input == 'A') {
            x -= 1;
        }
        else if (input == 'd' || input == 'D') {
            x += 1;
        }
        else {
            std::cout << "Invalid input.\n";
        }
    }

    std::cout << "Game ended.\n";
    return 0;
}
