#include "world1.h"
#pragma once
#include <vector>

void generateWorld(std::vector<std::vector<char>>& world, int width, int height);
#include "world.h"
#include <cstdlib>

void generateWorld(std::vector<std::vector<char>>& world, int width, int height) {
    world.assign(height, std::vector<char>(width, '.'));

    for (int i = 0; i < 2000; i++) {
        int wx = std::rand() % width;
        int wy = std::rand() % height;
        world[wy][wx] = '#';
    }
}
