#ifndef GUARD_H
#define GUARD_H

#include <SFML/Graphics.hpp>
#include "NPC.h"

/**
 * @class Guard
 * @brief Klasa reprezentująca strażnika z polem widzenia
 * 
 * Dziedziczy po NPC i dodaje możliwość definicji strefy widzenia.
 * Strażnik porusza się po ścieżce i ma wizualną reprezentację pola widzenia.
 */
class Guard : public NPC {
    sf::ConvexShape vision = sf::ConvexShape();
    sf::Vector2f visionZoneSize;
    sf::Vector2f lastPlayerPos;
    bool hasLastPlayerPos = false;

    void updateVision();
    void evaluatePlayerDetection();

public:
    Guard(const std::filesystem::path &texturePath, sf::Vector2f startPathPos, sf::Vector2f endPathPos,
          Direction direction, float speed, sf::Vector2f visionZoneSize);

    void makePath() override;

    const sf::ConvexShape &getVision() const;
};


#endif //GUARD_H
