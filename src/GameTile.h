#ifndef GAMETILE_H
#define GAMETILE_H

#include <SFML/Graphics.hpp>
#include "SFML/Audio/Listener.hpp"

class GameTile {
private:
    bool isPassible;
    bool isAllowed;
    sf::Vector2f pos;
    sf::Sprite sprite;
    int tileLength;
    int tileWidth;

public:
    // Tworzy kafelek z podanej tekstury i ustawia jego właściwości kolizji.
    GameTile(const sf::Texture &texture, float x, float y, bool passable, const sf::IntRect &intRect,
             bool allowed = true): sprite(texture), tileLength(intRect.size.x), tileWidth(intRect.size.y) {
        sprite.setTextureRect(intRect);

        setPos(sf::Vector2f(x, y));
        sprite.setPosition(pos);
        isPassible = passable;
        isAllowed = allowed;
    }

    // Ustawia pozycję kafelka na mapie.
    void setPos(sf::Vector2f position) {
        pos = position;
    }
    // Zwraca pozycję kafelka.
    sf::Vector2f getPos() const {
        return pos;
    }
    // Zwraca rozmiar kafelka.
    sf::Vector2f getTileSize() const {
        return sf::Vector2f(tileLength, tileWidth);
    }
    // Zwraca sprite kafelka do rysowania.
    sf::Sprite &getSprite() {
        return sprite;
    }
    // Ustawia, czy przez kafelek można przejść.
    void setPassible(bool isPass) {
        isPassible = isPass;
    }
    // Informuje, czy kafelek przepuszcza gracza.
    bool getIsPassible() const {
        return isPassible;
    }

    // Ustawia, czy kafelek jest dozwolony przy wykrywaniu przez strażnika.
    void setAllowed(bool allowed) {
        isAllowed = allowed;
    }

    // Informuje, czy kafelek jest dozwolonym obszarem.
    bool getIsAllowed() const {
        return isAllowed;
    }
};

#endif
