#ifndef PATHS_H
#define PATHS_H

/**
 * @file Paths.h
 * @brief Plik zawierający ścieżki do zasobów gry (tekstur, grafik)
 */

/**
 * @namespace paths
 * @brief Ścieżki do zasobów graficznych
 */
namespace paths {
    const std::filesystem::path BASE_IMAGE_PATH = "images";
    const std::filesystem::path OVERWORLD_TEXTURE = "images/gfx/Overworld.png";        ///< Tekstura mapy
    const std::filesystem::path RIVER_TEXTURE = "images/1sttileset.png";               ///< Tekstura rzeki
    const std::filesystem::path CARPET_TEXTURE = "images/carpet.png";               ///< Tekstura dywana
    const std::filesystem::path CHARACTER_PATH = "images/32_Characters/Males";
    const std::filesystem::path PLAYER_PATH = BASE_IMAGE_PATH / "stone.png";                ///< Tekstura player
    const std::filesystem::path NPC1_PATH = CHARACTER_PATH / "M_01.png";                ///< Tekstura NPC 1
    const std::filesystem::path NPC2_PATH = CHARACTER_PATH / "M_02.png";                ///< Tekstura NPC 2
    const std::filesystem::path NPC3_PATH = CHARACTER_PATH / "M_03.png";                ///< Tekstura NPC 3
    const std::filesystem::path GUARD_PATH = CHARACTER_PATH / "M_05.png";
}

#endif //PATHS_H
