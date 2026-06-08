#include "Guard.h"
#include "../GameTile.h"
#include "../GameWorld.h"
#include "../constants/MapConstants.h"
#include "Player.h"
#include <cmath>

namespace {
    // Sprawdza, czy punkt znajduje się wewnątrz trójkąta widzenia.
    bool isPointInTriangle(const sf::Vector2f &point, const sf::Vector2f &a, const sf::Vector2f &b,
                           const sf::Vector2f &c) {
        const float d1 = (point.x - b.x) * (a.y - b.y) - (a.x - b.x) * (point.y - b.y);
        const float d2 = (point.x - c.x) * (b.y - c.y) - (b.x - c.x) * (point.y - c.y);
        const float d3 = (point.x - a.x) * (c.y - a.y) - (c.x - a.x) * (point.y - a.y);

        const bool hasNegative = (d1 < 0) || (d2 < 0) || (d3 < 0);
        const bool hasPositive = (d1 > 0) || (d2 > 0) || (d3 > 0);
        return !(hasNegative && hasPositive);
    }

    // Porównuje aktualną i poprzednią pozycję gracza z małą tolerancją.
    bool hasPlayerMoved(const sf::Vector2f &current, const sf::Vector2f &last) {
        constexpr float epsilon = 0.01f;
        return std::abs(current.x - last.x) > epsilon || std::abs(current.y - last.y) > epsilon;
    }

    // Szuka dekoracyjnego kafelka znajdującego się pod wskazanym punktem.
    const GameTile *findDecorationTile(const std::vector<std::unique_ptr<GameTile> > &tiles,
                                       const sf::Vector2f &point) {
        for (const auto &tile : tiles) {
            const sf::FloatRect bounds(tile->getPos(), tile->getTileSize());
            if (bounds.contains(point)) {
                return tile.get();
            }
        }
        return nullptr;
    }

    // Zwraca kafelek mapy znajdujący się pod podanym punktem.
    const GameTile *findTileUnderPoint(const std::vector<std::vector<std::unique_ptr<GameTile> > > &tiles,
                                       const sf::Vector2f &point) {
        constexpr int decorationLayerIndex = mapdimensions::GRID_HEIGHT;
        if (tiles.size() > static_cast<size_t>(decorationLayerIndex)) {
            const auto &decorations = tiles[decorationLayerIndex];
            if (const GameTile *decorTile = findDecorationTile(decorations, point)) {
                return decorTile;
            }
        }

        const int column = static_cast<int>(point.x / mapdimensions::TILE_SIZE);
        const int row = static_cast<int>(point.y / mapdimensions::TILE_SIZE);
        if (row < 0 || row >= mapdimensions::GRID_HEIGHT || column < 0 || column >= mapdimensions::GRID_WIDTH) {
            return nullptr;
        }

        return tiles[row][column].get();
    }
}

// Tworzy strażnika z trójkątną strefą widzenia.
Guard::Guard(const std::filesystem::path &texturePath, sf::Vector2f startPathPos, sf::Vector2f endPathPos,
             Direction direction, float speed, sf::Vector2f visionZoneSize): NPC(
    texturePath, startPathPos, endPathPos, direction, speed) {
    if (visionZoneSize.x < 0 || visionZoneSize.y < 0) {
        throw std::invalid_argument("Guard vision size is invalid");
    }

    this->visionZoneSize = visionZoneSize;
    vision.setPointCount(3);
    vision.setFillColor(sf::Color(255, 255, 255, 128));
    updateVision();
    lastPlayerPos = Player::instance().getPos();
    hasLastPlayerPos = true;
}

// Przesuwa strażnika i odświeża wykrywanie gracza.
void Guard::makePath() {
    NPC::makePath();
    updateVision();
    evaluatePlayerDetection();
}

// Aktualizuje kształt pola widzenia zgodnie z kierunkiem ruchu.
void Guard::updateVision() {
    const sf::FloatRect bounds = getSprite().getGlobalBounds();
    const float length = visionZoneSize.x;
    const float width = visionZoneSize.y;
    const bool forward = isGoingForward();

    vision.setPoint(0, sf::Vector2f(0.f, 0.f));

    switch (getDirection()) {
        case Direction::HOR: {
            const float directionMultiplier = forward ? 1.f : -1.f;
            const sf::Vector2f apex(
                forward ? bounds.position.x + bounds.size.x : bounds.position.x,
                bounds.position.y + bounds.size.y / 2.f);
            vision.setPosition(apex);
            vision.setPoint(1, sf::Vector2f(directionMultiplier * length, -width / 2.f));
            vision.setPoint(2, sf::Vector2f(directionMultiplier * length, width / 2.f));
        }
        break;
        case Direction::VER:
        case Direction::NONE: {
            const float directionMultiplier = forward ? 1.f : -1.f;
            const sf::Vector2f apex(
                bounds.position.x + bounds.size.x / 2.f,
                forward ? bounds.position.y + bounds.size.y : bounds.position.y);
            vision.setPosition(apex);
            vision.setPoint(1, sf::Vector2f(-width / 2.f, directionMultiplier * length));
            vision.setPoint(2, sf::Vector2f(width / 2.f, directionMultiplier * length));
        }
        break;
        default: break;
    }
}

// Sprawdza, czy gracz powinien zostać wykryty.
void Guard::evaluatePlayerDetection() {
    Player &player = Player::instance();
    const sf::FloatRect playerBounds = player.getSprite().getGlobalBounds();
    const sf::Vector2f playerCenter(
        playerBounds.position.x + playerBounds.size.x / 2.f,
        playerBounds.position.y + playerBounds.size.y / 2.f);

    const sf::Transform transform = vision.getTransform();
    const sf::Vector2f a = transform.transformPoint(vision.getPoint(0));
    const sf::Vector2f b = transform.transformPoint(vision.getPoint(1));
    const sf::Vector2f c = transform.transformPoint(vision.getPoint(2));

    const bool playerInside = isPointInTriangle(playerCenter, a, b, c);
    const bool playerMoved = hasLastPlayerPos && hasPlayerMoved(player.getPos(), lastPlayerPos);

    lastPlayerPos = player.getPos();
    hasLastPlayerPos = true;

    if (!playerInside) {
        return;
    }

    const auto &tiles = GameWorld::instance().getTiles();
    const GameTile *tileUnderPlayer = findTileUnderPoint(tiles, playerCenter);

    // Na zakazanym dywanie samo wejście w pole widzenia kończy grę.
    if (tileUnderPlayer && !tileUnderPlayer->getIsAllowed()) {
        GameWorld::instance().setGameOver("Player spotted on forbidden carpet.");
        return;
    }

    // Poza dywanem strażnik reaguje dopiero na ruch gracza.
    if (playerMoved) {
        GameWorld::instance().setGameOver("Player detected by guard.");
    }
}

// Udostępnia kształt pola widzenia do rysowania.
const sf::ConvexShape &Guard::getVision() const {
    return vision;
}
