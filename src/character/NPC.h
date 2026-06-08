#ifndef NPC_H
#define NPC_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdexcept>
#include "Character.h"
#include "../Structs.h"

/**
 * @class NPC
 * @brief Klasa reprezentująca postacie niezależne (Non-Player Characters)
 * 
 * NPC porusza się automatycznie po wyznaczonej ścieżce w określonym kierunku.
 * Dziedziczy po Character i dodaje logikę do chodzenia między dwoma punktami.
 */
class NPC: public Character {
private:
    std::pair<sf::Vector2f, sf::Vector2f> path;
    Direction dir;
    bool goingForward;
    bool blocksPath;

public:

    NPC(const std::filesystem::path &texturePath, sf::Vector2f startPathPos, sf::Vector2f endPathPos, Direction direction,
        float speed, bool blocksPath = false);

    void makePath() override;

    [[nodiscard]] bool doesBlockPath() const;

    [[nodiscard]] sf::FloatRect getPathBlockBounds() const;

    bool isGoingForward() const;

    Direction getDirection() const;
};


#endif //NPC_H
