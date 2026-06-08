#include "Player.h"

#include "../GameTile.h"
#include "../GameWorld.h"
#include "../constants/CharacterConstants.h"
#include "../constants/Paths.h"
#include "NPC.h"

std::atomic<Player*> Player::instPtr{nullptr};
std::mutex Player::initMutex;

// Tworzy gracza w pozycji startowej.
Player::Player(): Character(
                      paths::PLAYER_PATH,
                      character::pos::START, character::speed::MEDIUM), stoneCount(0) {
    initializePlayer();
}

// Zwraca jedyną instancję gracza.
Player& Player::instance() {
    // Singleton jest tworzony leniwie przy pierwszym odwołaniu.
    Player* tmp = instPtr.load(std::memory_order_acquire);

    if (tmp == nullptr) {
        std::lock_guard<std::mutex> lock(initMutex);

        tmp = instPtr.load(std::memory_order_relaxed);
        if (tmp == nullptr) {
            tmp = new Player();
            instPtr.store(tmp, std::memory_order_release);
        }
    }
    return *tmp;
}

// Usuwa instancję gracza.
void Player::destroy() {
    std::lock_guard<std::mutex> lock(initMutex);

    Player* tmp = instPtr.load(std::memory_order_relaxed);
    if (tmp != nullptr) {
        delete tmp;
        instPtr.store(nullptr, std::memory_order_relaxed);
    }
}

// Przesuwa gracza o podany wektor.
void Player::move(sf::Vector2f direction) {
    setPos(getPos() + direction);
    setSpritePos(getPos());
}

// Zwiększa licznik zebranych kamieni.
void Player::collectStone() {
    ++stoneCount;
}

// Zeruje licznik kamieni przy starcie nowej gry.
void Player::resetStoneCount() {
    stoneCount = 0;
}

// Zwraca liczbę zebranych kamieni.
int Player::getStoneCount() const {
    return stoneCount;
}

// Obsługuje ruch gracza, zmianę prędkości i kolizje.
void Player::makePath() {
    sf::Vector2f playerPosition = getSprite().getPosition();
    sf::FloatRect b = getSprite().getGlobalBounds();

    // Gracz nie może wyjść poza widoczny obszar planszy.
    if (playerPosition.x < 0.f) setPos(sf::Vector2f(0.f, getPos().y));

    if (playerPosition.x + b.size.x > 1710.f) setPos(sf::Vector2f(1710.f - b.size.x, getPos().y));

    if (playerPosition.y < 0.f) setPos(sf::Vector2f(getPos().x, 0.f));

    if (playerPosition.y + b.size.y > 964.f) setPos(sf::Vector2f(getPos().x, 964.f - b.size.y));

    sf::Vector2f futurePosition = playerPosition;
    sf::Vector2f dir;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        futurePosition = playerPosition + sf::Vector2f(0.f, -getSpeed());
        dir = sf::Vector2f(0.f, -getSpeed());
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        futurePosition = playerPosition + sf::Vector2f(0.f, getSpeed());
        dir = sf::Vector2f(0.f, getSpeed());
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        futurePosition = playerPosition + sf::Vector2f(getSpeed(), 0.f);
        dir = sf::Vector2f(getSpeed(), 0.f);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        futurePosition = playerPosition + sf::Vector2f(-getSpeed(), 0.f);
        dir = sf::Vector2f(-getSpeed(), 0.f);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) {
        setSpeed(character::speed::FAST);
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)) {
        setSpeed(character::speed::SLOW);
    }
    if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)) {
        setSpeed(character::speed::MEDIUM);
    }

    const sf::Vector2f boundsOffset = b.position - playerPosition;
    const sf::FloatRect futureBounds(futurePosition + boundsOffset, b.size);

    bool collision = false;

    // Sprawdzamy kolizję z dekoracjami, zanim wykonamy faktyczny ruch.
    for (auto &tile: GameWorld::instance().getTiles()[34]) {
        if (tile->getIsPassible()) {
            continue;
        }

        const sf::FloatRect tileBounds(tile->getPos(), tile->getTileSize());
        if (futureBounds.findIntersection(tileBounds)) {
            collision = true;
            break;
        }
    }

    // Ruchome postacie blokują całą swoją trasę, a nie tylko aktualną pozycję.
    if (!collision) {
        for (const std::unique_ptr<Character> &character: GameWorld::instance().getCharacters()) {
            const auto *npc = dynamic_cast<const NPC *>(character.get());
            if (!npc || !npc->doesBlockPath()) {
                continue;
            }

            if (futureBounds.findIntersection(npc->getPathBlockBounds())) {
                collision = true;
                break;
            }
        }
    }

    if (!collision && futurePosition != playerPosition) {
        move(dir);
    }
}
