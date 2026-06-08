#ifndef TILESCONSTANTS_H
#define TILESCONSTANTS_H

#include <SFML/Graphics.hpp>

/**
 * @file TilesConstants.h
 * @brief Plik zawierający stałe dla tekstur płytek mapy (IntRect dla każdego elementu)
 */

namespace tiles::constants {

    // Każdy prostokąt wskazuje fragment tekstury używany przez dany kafelek.
    /// Trawa
    constexpr sf::IntRect grassIntRect({272, 464}, {32, 32});
    /// Most w orientacji poziomej
    constexpr sf::IntRect bridgeHorizontalIntRect({133, 103}, {37, 30});
    /// Most w orientacji pionowej
    constexpr sf::IntRect bridgeVerticalIntRect({89, 101}, {30, 37});
    /// Ogrodzenie w orientacji poziomej
    constexpr sf::IntRect fenceHorizontalIntRect({0, 306}, {28, 14});
    /// Ogrodzenie w orientacji pionowej
    constexpr sf::IntRect fenceVerticalIntRect({0, 273}, {12, 32});
    /// Rzeka
    constexpr sf::IntRect riverIntRect({0, 0}, {16, 16});
    /// Wieża
    constexpr sf::IntRect towerIntRect({0, 337}, {48, 126});
    /// Mały dom
    constexpr sf::IntRect smallHouseIntRect({210, 80}, {30, 53});
    /// Nadgrobek
    constexpr sf::IntRect headstoneIntRect({564, 81}, {25, 25});
    /// Kwiat w doniczce typ 1
    constexpr sf::IntRect flowerInPotIntRect1({512, 17}, {16, 31});
    /// Kwiat w doniczce typ 2
    constexpr sf::IntRect flowerInPotIntRect2({560, 14}, {15, 17});
    /// Krzak typ 1
    constexpr sf::IntRect bushIntRect1({80, 256}, {32, 32});
    /// Krzak typ 2
    constexpr sf::IntRect bushIntRect2({0, 224}, {16, 32});
    /// Dekoracja typ 1
    constexpr sf::IntRect decorationIntRect1({429, 33}, {34, 30});
    /// Dekoracja typ 2
    constexpr sf::IntRect decorationIntRect2({448, 33}, {32, 30});
    /// Dekoracja typ 3
    constexpr sf::IntRect decorationIntRect3({48, 176}, {16, 33});
    /// Kamienna płytka
    constexpr sf::IntRect stoneTileIntRect({252, 188}, {23, 23});
    /// Ławka - przód
    constexpr sf::IntRect benchFrontIntRect({451, 64}, {42, 32});
    /// Ławka - tył
    constexpr sf::IntRect benchBackIntRect({452, 104}, {42, 23});
    /// Stół
    constexpr sf::IntRect tableIntRect({566, 168}, {34, 37});
    /// Armata - prawo
    constexpr sf::IntRect cannonRightIntRect({224, 441}, {22, 22});
    /// Armata - lewo
    constexpr sf::IntRect cannonLeftIntRect({266, 441}, {22, 22});
    /// Maly dywan
    constexpr sf::IntRect smallCarpetIntRect({0, 0}, {32, 32});
    /// Duzy dywan
    constexpr sf::IntRect bigCarpetIntRect({32, 0}, {96, 94});
    /// Fontanna
    constexpr sf::IntRect fountainIntRect({349, 143}, {50, 47});
    /// Sklep / ławka
    constexpr sf::IntRect shopIntRect({288, 359}, {80, 83});
    /// Ziemia ogrodowa
    constexpr sf::IntRect dirtIntRect({0, 544}, {32, 32});
    /// Zamek
    constexpr sf::IntRect castleIntRect({407, 358}, {68, 104});
    /// Chatka
    constexpr sf::IntRect chataIntRect({100, 0}, {76, 80});
    /// Drewniany dom (większy)
    constexpr sf::IntRect woodenHouseIntRect({98, 0}, {80, 80});
    /// Duże drzewo
    constexpr sf::IntRect largeTreeIntRect({16, 96}, {48, 80});
    /// Beczka
    constexpr sf::IntRect barrelIntRect({304, 224}, {24, 28});
    /// Skrzynia
    constexpr sf::IntRect crateIntRect({328, 224}, {32, 28});
    /// Worek
    constexpr sf::IntRect sackIntRect({368, 224}, {24, 24});
    /// Pień
    constexpr sf::IntRect stumpIntRect({48, 280}, {32, 28});
    /// Leżący konar
    constexpr sf::IntRect fallenLogIntRect({80, 288}, {48, 20});
    /// Sztandar
    constexpr sf::IntRect bannerIntRect({192, 400}, {32, 48});
    /// Posąg
    constexpr sf::IntRect statueIntRect({528, 96}, {32, 48});
    /// Studnia
    constexpr sf::IntRect wellIntRect({368, 160}, {32, 40});
    /// Słupek drogowskazowy
    constexpr sf::IntRect signpostIntRect({272, 208}, {20, 32});
    /// Wejście do jaskini
    constexpr sf::IntRect caveEntranceIntRect({560, 336}, {48, 48});
    /// Krzew / krzak ozdobny
    constexpr sf::IntRect shrubClusterIntRect({350, 145}, {50, 45});
    /// Fontanna (wariant)
    constexpr sf::IntRect fountainAltIntRect({400, 143}, {50, 47});

}


#endif //TILESCONSTANTS_H
