#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "../constants/CharacterConstants.h"

/**
 * @class Character
 * @brief Klasa bazowa reprezentująca postać w grze
 * 
 * Zawiera wspólne funkcjonalności dla wszystkich postaci takie jak:
 * - zarządzanie pozycją i teksturą
 * - poruszanie się
 * - kontrola prędkości
 */
class Character {
private:
    sf::Vector2f pos;
    sf::Texture texture;
    sf::Sprite sprite;
    float speed;

protected:
    // Inicjalizuje wspólne dane postaci i ładuje jej teksturę.
    Character(const std::filesystem::path &texturePath, sf::Vector2f position, float speed): sprite(texture) {
        if (position.x < 0 || position.y < 0) {
            throw std::invalid_argument("Character position is invalid");
        }
        if (speed < 0) {
            throw std::invalid_argument("Character speed is invalid");
        }
        if (!texture.loadFromFile(texturePath)) {
            throw std::runtime_error("Failed to load character texture from file");
        }
        pos = position;
        this->speed = speed;

        sprite.setTexture(texture, true);
        sprite.setPosition(pos);
    }

    // Ustawia wygląd sprite'a używany przez NPC.
    void initializeNPC() {
        sprite.setTextureRect(character::sprite::FACING_FRONT);
        sprite.setScale(character::sprite::SCALE);
    }

    // Ustawia wygląd sprite'a używany przez gracza.
    void initializePlayer() {
        sprite.setScale(sf::Vector2f(1, 1));
    }

public:

    // Przesuwa postać i dobiera kierunek sprite'a do ruchu.
    virtual void move(sf::Vector2f direction) {
        pos += direction;
        sprite.setPosition(pos);

        if (direction.y < 0) sprite.setTextureRect(character::sprite::FACING_BACK);
        else if (direction.y > 0) sprite.setTextureRect(character::sprite::FACING_FRONT);
        else if (direction.x > 0) sprite.setTextureRect(character::sprite::FACING_RIGHT);
        else if (direction.x < 0) sprite.setTextureRect(character::sprite::FACING_LEFT);
    }

    // Wymusza własną logikę ruchu w każdej konkretnej postaci.
    virtual void makePath() = 0;

    // Zwraca aktualną pozycję postaci.
    sf::Vector2f getPos() const {
        return pos;
    }

    // Ustawia pozycję postaci i sprite'a.
    void setPos(const sf::Vector2f &pos) {
        this->pos = pos;
        sprite.setPosition(pos);
    }

    // Zwraca aktualną prędkość postaci.
    float getSpeed() const {
        return speed;
    }

    // Ustawia prędkość postaci.
    void setSpeed(float speed) {
        this->speed = speed;
    }

    // Zwraca kopię tekstury postaci.
    sf::Texture getTexture() const {
        return texture;
    }

    // Zwraca kopię sprite'a postaci.
    sf::Sprite getSprite() const {
        return sprite;
    }

    // Podmienia sprite postaci.
    void setSprite(const sf::Sprite &sprite) {
        this->sprite = sprite;
    }

    // Ustawia pozycję samego sprite'a.
    void setSpritePos(sf::Vector2f pos) {
        sprite.setPosition(pos);
    }

    // Ustawia fragment tekstury używany przez sprite.
    void setSpriteTextureRect(const sf::IntRect& rect) {
        sprite.setTextureRect(rect);
    }

    // Ustawia skalę sprite'a.
    void setSpriteScale(sf::Vector2f scale) {
        sprite.setScale(scale);
    }

    // Ustawia fragment tekstury na podstawie współrzędnych i rozmiaru.
    void setIntRect(int xRectPos, int yRectPos, int xRectSize, int yRectSize) {
        sprite.setTextureRect(sf::IntRect({xRectPos, yRectPos}, {xRectSize, yRectSize}));
    }

    virtual ~Character() = default;
};


#endif //CHARACTER_H
