#ifndef CHARACTERCONSTANTS_H
#define CHARACTERCONSTANTS_H

/**
 * @file CharacterConstants.h
 * @brief Plik zawierający stałe związane z postaciami (prędkość, pozycja, animacja)
 */

/**
 * @namespace character::speed
 * @brief Prędkości postaci
 */
namespace character::speed {
    constexpr float SLOW = 0.1;
    constexpr float MEDIUM = 0.2;
    constexpr float FAST = 0.4;
}

/**
 * @namespace character::pos
 * @brief Pozycje początkowe postaci
 */
namespace character::pos {
    constexpr sf::Vector2f START = sf::Vector2f(20, 20);
}

/**
 * @namespace character::sprite
 * @brief Parametry sprite'ów postaci (kierunki i skalowanie)
 */
namespace character::sprite {
    constexpr sf::IntRect FACING_BACK = sf::IntRect({33,19}, {13, 16});
    constexpr sf::IntRect FACING_FRONT = sf::IntRect({2,18}, {13, 16});
    constexpr sf::IntRect FACING_LEFT = sf::IntRect({50,18}, {13, 16});
    constexpr sf::IntRect FACING_RIGHT = sf::IntRect({17,18}, {13, 16});

    constexpr sf::Vector2f SCALE = sf::Vector2f(2, 2);
}

#endif //CHARACTERCONSTANTS_H
