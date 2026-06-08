#include "NPC.h"

#include <algorithm>
#include <memory>


// Tworzy postać poruszającą się między dwoma punktami.
NPC::NPC(const std::filesystem::path &texturePath, sf::Vector2f startPathPos, sf::Vector2f endPathPos,
         Direction direction, float speed, const bool blocksPath): Character(texturePath, startPathPos, speed),
    path(std::make_pair(startPathPos, endPathPos)),
    dir(direction),
    goingForward(true),
    blocksPath(blocksPath) {
    initializeNPC();
}

// Informuje, czy trasa NPC blokuje ruch gracza.
bool NPC::doesBlockPath() const {
    return blocksPath;
}

// Zwraca prostokąt obejmujący całą trasę blokującą.
sf::FloatRect NPC::getPathBlockBounds() const {
    const sf::FloatRect spriteBounds = getSprite().getGlobalBounds();
    const sf::Vector2f spriteOffset = spriteBounds.position - getPos();

    const float pathMinX = std::min(path.first.x, path.second.x);
    const float pathMaxX = std::max(path.first.x, path.second.x);
    const float pathMinY = std::min(path.first.y, path.second.y);
    const float pathMaxY = std::max(path.first.y, path.second.y);

    return {
        {pathMinX + spriteOffset.x, pathMinY + spriteOffset.y},
        {pathMaxX - pathMinX + spriteBounds.size.x, pathMaxY - pathMinY + spriteBounds.size.y}
    };
}

// Przesuwa NPC po zaplanowanej trasie patrolu.
void NPC::makePath() {
    float speed = getSpeed();
    switch (dir) {
        case Direction::NONE:
            break;
        case Direction::HOR: {
            if (getPos().x < path.second.x && goingForward) {
                move(sf::Vector2f(speed, 0));
                if (getPos().x >= path.second.x && getPos().x < path.second.x + speed) goingForward = false;
            } else if (getPos().x > path.first.x && !goingForward) {
                move(sf::Vector2f(-speed, 0));
                if (getPos().x >= path.first.x && getPos().x < path.first.x + speed) goingForward = true;
            }
        }
        break;
        case Direction::VER: {
            if (getPos().y < path.second.y && goingForward) {
                move(sf::Vector2f(0, speed));
                if (getPos().y >= path.second.y && getPos().y < path.second.y + speed) goingForward = false;
            } else if (getPos().y > path.first.y && !goingForward) {
                move(sf::Vector2f(0, -speed));
                if (getPos().y >= path.first.y && getPos().y < path.first.y + speed) goingForward = true;
            }
        }
        break;
        default: break;
    }
}

// Informuje, czy NPC porusza się od początku trasy do końca.
bool NPC::isGoingForward() const {
    return goingForward;
}

// Zwraca kierunek ruchu NPC.
Direction NPC::getDirection() const {
    return dir;
}
