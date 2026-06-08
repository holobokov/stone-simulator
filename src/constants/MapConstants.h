#ifndef MAPCONSTANTS_H
#define MAPCONSTANTS_H

/**
 * @file MapConstants.h
 * @brief Plik zawierający stałe wymiarów mapy gry
 */

/**
 * @namespace mapdimensions
 * @brief Wymiary siatki mapy
 */
namespace mapdimensions {
    constexpr int GRID_WIDTH = 54;      ///< Szerokość mapy w kafelkach
    constexpr int GRID_HEIGHT = 34;     ///< Wysokość mapy w kafelkach
    constexpr int TILE_SIZE = 32;       ///< Rozmiar pojedynczej płytki w pikselach
}

#endif //MAPCONSTANTS_H
