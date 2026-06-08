#ifndef STRUCTS_H
#define STRUCTS_H

#include <SFML/Graphics.hpp>
#include "GameTile.h"
#include "GameWorld.h"
#include "constants/TilesConstants.h"

/**
 * @enum Direction
 * @brief Enum definiujący kierunki ruchu
 */
enum class Direction {
    NONE,
    HOR,
    VER
};

/**
 * @namespace tiles
 * @brief Namespace zawierający struktury elementów mapy
 */
namespace tiles {
    /**
     * @struct Bridge
     * @brief Struktura reprezentująca most na mapie
     */
    struct Bridge {
        sf::Vector2f pos;
        bool isHorizontal;

        // Tworzy pusty most bez pozycji na mapie.
        Bridge(): pos(sf::Vector2f(0, 0)), isHorizontal(false) {
        }

        // Dodaje kafelki mostu do przekazanej warstwy mapy.
        Bridge(std::vector<std::unique_ptr<GameTile> > &vec, sf::Texture &worldTexture, float x, float y,
               bool horizontal = true) {
            pos = sf::Vector2f(x, y);
            isHorizontal = horizontal;

            if (isHorizontal) {
                vec.push_back(std::make_unique<GameTile>(worldTexture, x, y, true, tiles::constants::bridgeHorizontalIntRect));
                vec.push_back(std::make_unique<GameTile>(worldTexture, x + 27, y, true, tiles::constants::bridgeHorizontalIntRect));
            } else {
                vec.push_back(std::make_unique<GameTile>(worldTexture, x, y, true, tiles::constants::bridgeVerticalIntRect));
                vec.push_back(std::make_unique<GameTile>(worldTexture, x, y + 26, true, tiles::constants::bridgeVerticalIntRect));
            }
        }
    };

    /**
     * @struct Fence
     * @brief Struktura reprezentująca ogrodzenie na mapie
     */
    struct Fence {
        sf::Vector2f pos;
        bool isHorizontal;

        // Dodaje odcinek ogrodzenia do przekazanej warstwy mapy.
        Fence(int length, std::vector<std::unique_ptr<GameTile> > &vec, sf::Texture &worldTexture, float x, float y,
              bool horizontal = true) {
            pos = sf::Vector2f(x, y);
            isHorizontal = horizontal;

            if (isHorizontal) {
                for (int i = 0; i < length; i++) {
                    vec.push_back(std::make_unique<GameTile>(worldTexture, x + static_cast<float>(i * 16), y, false,
                                                             tiles::constants::fenceHorizontalIntRect));
                }
            } else {
                for (int i = 0; i < length; i++) {
                    vec.push_back(std::make_unique<GameTile>(worldTexture, x, y + static_cast<float>(i * 18), false,
                                                             tiles::constants::fenceVerticalIntRect));
                }
            }
        }
    };
}


#endif //STRUCTS_H
