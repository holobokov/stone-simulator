#include <SFML/Graphics.hpp>
#include "Character.h"
#include "../GameWorld.h"
#include <mutex>
#include <atomic>

#ifndef PLAYER_H
#define PLAYER_H

/**
 * @class Player
 * @brief Klasa reprezentująca gracza kontrolowanego przez użytkownika
 * 
 * Implementuje pattern singleton do zapewnienia jedynej instancji gracza.
 * Dziedziczy po Character i dodaje obsługę wejścia z klawiatury oraz licznik kamieni.
 */
class Player : public Character {
private:
    int stoneCount;
    static std::atomic<Player*> instPtr;

    static std::mutex initMutex;

    Player();
    ~Player() override = default;

public:
    void move(sf::Vector2f direction) override;

    void makePath() override;
    void collectStone();
    void resetStoneCount();
    int getStoneCount() const;

    static Player& instance();

    static void destroy();

    Player(const Player &) = delete;
    Player &operator=(const Player &) = delete;
};


#endif //PLAYER_H
