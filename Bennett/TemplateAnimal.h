#include <string>
#include <vector>

class TemplateAnimal {
public:
    // Basic identity
    std::string species;   // Example: "Flametail"
    std::string name;      // Example: "Blaze"
    int level;             // Example: 12

    // Types (1 or 2)
    std::vector<std::string> types;
    // Example: {"Fire"} or {"Water", "Ice"}

    // Mobility (1 to 3 kinds)
    std::vector<std::string> mobility;
    // Example: {"Walk", "Swim"} or {"Fly", "Run", "Climb"}

    // Moves (up to 4)
    std::vector<std::string> moves;
    // Example: {"Scratch", "Flame Burst", "Roar"}

    // Sprite (file path or ID)
    std::string sprite;
    // Example: "sprites/flametail.png"

    // Constructor
    TemplateAnimal(
        const std::string& species,
        const std::string& name,
        int level,
        const std::vector<std::string>& types,
        const std::vector<std::string>& mobility,
        const std::vector<std::string>& moves,
        const std::string& sprite
    )
        : species(species),
        name(name),
        level(level),
        types(types),
        mobility(mobility),
        moves(moves),
        sprite(sprite)
    {
    }
};