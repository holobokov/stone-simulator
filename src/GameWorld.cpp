#include <iostream>
#include <mutex>
#include <atomic>
#include "GameWorld.h"

#include <ranges>
#include <SFML/Graphics.hpp>
#include "Structs.h"
#include "constants/TilesConstants.h"
#include "constants/Paths.h"
#include "character/NPC.h"
#include "character/Player.h"
#include "character/Guard.h"
#include "constants/MapConstants.h"

namespace {
    const sf::Vector2f exitTilePosition(1630.f, 888.f);
    const sf::Vector2f exitTileSize(64.f, 64.f);
}

std::atomic<GameWorld *> GameWorld::instPtr{nullptr};
std::mutex GameWorld::initMutex;

// Ustawia początkowy stan świata przed załadowaniem zasobów.
GameWorld::GameWorld() : initialized(false) {
}

// Zwraca jedyną instancję świata gry.
GameWorld &GameWorld::instance() {
    // Szybka ścieżka singletona bez blokowania, jeśli obiekt już istnieje.
    GameWorld *tmp = instPtr.load(std::memory_order_acquire);

    if (tmp == nullptr) {
        std::lock_guard<std::mutex> lock(initMutex);

        // Drugie sprawdzenie chroni przed utworzeniem dwóch instancji naraz.
        tmp = instPtr.load(std::memory_order_relaxed);
        if (tmp == nullptr) {
            tmp = new GameWorld();
            instPtr.store(tmp, std::memory_order_release);
        }
    }
    return *tmp;
}

// Usuwa instancję świata i zwalnia jej zasoby.
void GameWorld::destroy() {
    // Usuwanie singletona blokujemy tym samym mutexem co inicjalizację.
    std::lock_guard<std::mutex> lock(initMutex);

    GameWorld *tmp = instPtr.load(std::memory_order_relaxed);
    if (tmp != nullptr) {
        delete tmp;
        instPtr.store(nullptr, std::memory_order_relaxed);
    }
}

// Ładuje świat tylko raz, przed pierwszym użyciem.
void GameWorld::ensureInitialized() {
    if (!initialized) {
        loadTextures();
    }
}

// Wczytuje tekstury i przygotowuje początkowy stan mapy.
void GameWorld::loadTextures() {
    if (initialized) return;

    if (worldTexture.getSize().x == 0) {
        if (!worldTexture.loadFromFile(
            paths::OVERWORLD_TEXTURE)) {
            std::cerr << "Failed to load overworld texture" << std::endl;
            return;
        }
    }

    if (!riverTexture.loadFromFile(paths::RIVER_TEXTURE)) {
        std::cerr << "Failed to load overworld texture" << std::endl;
        return;
    }

    if (!carpetTexture.loadFromFile(paths::CARPET_TEXTURE)) {
        std::cerr << "Failed to load carpet texture" << std::endl;
        return;
    }

    setUpInitialState();
    initialized = true;
}

// Ustawia elementy wymagane na starcie gry.
void GameWorld::setUpInitialState() {
    setUpMap();
}

// Rysuje bazową warstwę kafelków mapy.
void GameWorld::renderBaseLayer(sf::RenderTarget &target) const {
    for (int i = 0; i < mapdimensions::GRID_HEIGHT; i++) {
        for (int j = 0; j < mapdimensions::GRID_WIDTH; j++) {
            target.draw(getTiles()[i][j]->getSprite());
        }
    }
}

// Rysuje dekoracje i obiekty leżące nad trawą.
void GameWorld::renderDecorationLayer(sf::RenderTarget &target) const {
    for (auto &val: getTiles()[34]) {
        target.draw(val->getSprite());
    }
}

// Rysuje pole końcowe, na które trzeba wejść po zebraniu kamieni.
void GameWorld::renderExitTile(sf::RenderTarget &target) const {
    sf::RectangleShape glow(exitTileSize);
    glow.setPosition(exitTilePosition);
    glow.setFillColor(sf::Color(80, 210, 120, 80));
    glow.setOutlineColor(stones.empty() ? sf::Color(120, 255, 150) : sf::Color(255, 220, 90));
    glow.setOutlineThickness(4.f);
    target.draw(glow);

    sf::RectangleShape inner({exitTileSize.x - 18.f, exitTileSize.y - 18.f});
    inner.setPosition({exitTilePosition.x + 9.f, exitTilePosition.y + 9.f});
    inner.setFillColor(sf::Color(255, 255, 255, 35));
    inner.setOutlineColor(sf::Color(255, 255, 255, 120));
    inner.setOutlineThickness(2.f);
    target.draw(inner);
}

// Rysuje wszystkie niezebrane kamienie.
void GameWorld::renderStones(sf::RenderTarget &target) const {
    std::ranges::for_each(stones, [&](const sf::Sprite &stone) {
        target.draw(stone);
    });
}

// Rysuje postacie oraz pola widzenia strażników.
void GameWorld::renderCharacters(sf::RenderTarget &target) const {
    for (int i = getCharacters().size() - 1; i >= 0; i--) {
        target.draw(getCharacters()[i]->getSprite());
        if (auto guard = dynamic_cast<Guard *>(getCharacters()[i].get())) {
            target.draw(guard->getVision());
        }
    }

    target.draw(Player::instance().getSprite());
}

// Aktualizuje ruch gracza, NPC i strażników.
void GameWorld::moveCharacters() {
    Player::instance().makePath();
    collectStones();
    checkWinCondition();

    for (const std::unique_ptr<Character> &inst: getCharacters()) {
        if (auto npc = dynamic_cast<NPC *>(inst.get())) {
            npc->makePath();
        } else if (auto guard = dynamic_cast<Guard *>(inst.get())) {
            guard->makePath();
        }
    }
}

// Informuje, czy rozgrywka została zakończona.
bool GameWorld::isGameOver() const {
    return gameOver;
}

// Informuje, czy zakończenie gry było zwycięstwem.
bool GameWorld::hasWon() const {
    return gameWon;
}

// Zwraca liczbę kamieni umieszczonych na mapie.
int GameWorld::getTotalStoneCount() const {
    return totalStoneCount;
}

// Ustawia stan przegranej i wypisuje powód zakończenia gry.
void GameWorld::setGameOver(const std::string &reason) {
    if (gameOver) {
        return;
    }

    gameOver = true;
    if (reason.empty()) {
        std::cout << "Game over!" << std::endl;
        return;
    }

    std::cout << "Game over: " << reason << std::endl;
}

// Ustawia stan zwycięstwa po spełnieniu celu gry.
void GameWorld::setGameWon() {
    if (gameOver) {
        return;
    }

    gameWon = true;
    gameOver = true;
    std::cout << "You won!" << std::endl;
}

// Tworzy bazową warstwę trawy dla całej planszy.
void GameWorld::createBaseLayer() {
    // Rezerwujemy miejsce na bazę mapy i jedną warstwę dekoracji.
    tiles.reserve(mapdimensions::GRID_HEIGHT + 1);

    // ================== DEFINIUJEMY PODSTAWE MAPY - TRAWE ====================
    for (int r = 0; r < mapdimensions::GRID_HEIGHT; r++) {
        std::vector<std::unique_ptr<GameTile> > currentRow;
        currentRow.reserve(mapdimensions::GRID_WIDTH);
        for (int c = 0; c < mapdimensions::GRID_WIDTH; c++) {
            currentRow.push_back(
                std::make_unique<GameTile>(worldTexture, (float) c * mapdimensions::TILE_SIZE,
                                           (float) r * mapdimensions::TILE_SIZE, true, tiles::constants::grassIntRect));
        }
        tiles.push_back(std::move(currentRow));
    }
    // ================================================================================
}

// Dodaje kafelki rzeki do warstwy dekoracji.
void GameWorld::createRiverTiles(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    // --- RZEKA ---
    // 1. Start w lewym górnym rogu (idzie w dół)
    for (int i = 0; i < 9; i++) {
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, 64, i * 16, false, tiles::constants::riverIntRect));
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, 80, i * 16, false, tiles::constants::riverIntRect));
    }

    // 2. Łagodny skos w prawo i dół
    for (int i = 0; i < 16; i++) {
        float x = 64 + (i * 16);
        float y = 128 + (i * 8);
        currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, false, tiles::constants::riverIntRect));
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, x, y + 16, false, tiles::constants::riverIntRect));
    }

    // 3. Pionowo w dół
    for (int i = 0; i < 11; i++) {
        if (i == 4 || i == 5 || i == 6) {
            // przejście na moście
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, 304, 256 + (i * 16), true, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, 320, 256 + (i * 16), true, tiles::constants::riverIntRect));
        } else {
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, 304, 256 + (i * 16), false, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, 320, 256 + (i * 16), false, tiles::constants::riverIntRect));
        }
    }

    // 4. Skos w prawo-dół
    for (int i = 0; i < 12; i++) {
        float x = 304 + (i * 16);
        float y = 416 + (i * 8);
        currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, false, tiles::constants::riverIntRect));
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, x, y + 16, false, tiles::constants::riverIntRect));
    }

    // 5. Poziomy odcinek na środku mapy
    for (int i = 0; i < 18; i++) {
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, 496 + (i * 16), 512, false, tiles::constants::riverIntRect));
        currentRow.push_back(
            std::make_unique<GameTile>(riverTexture, 496 + (i * 16), 528, false, tiles::constants::riverIntRect));
    }

    // ROZGAŁĘZIENIA
    // Odnoga 1: Odbija w dół
    for (int i = 0; i < 35; i++) {
        float x = 600 + (i * 4);
        float y = 528 + (i * 16);

        if (i == 13 || i == 14 || i == 15) {
            // przejscie przez most
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, true, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x + 16, y, true, tiles::constants::riverIntRect));
        } else {
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, false, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x + 16, y, false, tiles::constants::riverIntRect));
        }
    }

    // Odnoga 2: Odbija w prawo-dół
    for (int i = 0; i < 40; i++) {
        float x = 704 + (i * 12);
        float y = 528 + (i * 16);
        if (i == 19 || i == 20 || i == 21) {
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, true, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x + 16, y, true, tiles::constants::riverIntRect));
        } else {
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, false, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x + 16, y, false, tiles::constants::riverIntRect));
        }
    }

    // Odnoga 3: Ciągnie w prawą stronę
    for (int i = 0; i < 60; i++) {
        float x = 784 + (i * 16);
        float y = 512 + (i * 4);
        if (i == 32 || i == 33 || i == 34) {
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, true, tiles::constants::riverIntRect));
            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x, y + 16, true, tiles::constants::riverIntRect));
        } else {
            currentRow.push_back(std::make_unique<GameTile>(riverTexture, x, y, false, tiles::constants::riverIntRect));

            currentRow.push_back(
                std::make_unique<GameTile>(riverTexture, x, y + 16, false, tiles::constants::riverIntRect));
        }
    }
}

// Dodaje mosty w miejscach przejść przez rzekę.
void GameWorld::createBridgeTiles(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    // --- MOSTY ---
    //górny
    tiles::Bridge bridge1(currentRow, worldTexture, 288, 330);

    //delta1
    tiles::Bridge bridge2(currentRow, worldTexture, 640, 750);

    //delta2
    tiles::Bridge bridge3(currentRow, worldTexture, 935, 850);

    //delta3 - pionowy
    tiles::Bridge bridge4(currentRow, worldTexture, 1307, 629, false);
}

// Dodaje cmentarz wraz z ogrodzeniem i dekoracjami.
void GameWorld::createCemeteryTiles(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    // --- CMENTARZ ---
    //ogrodzenie
    tiles::Fence fence(20, currentRow, worldTexture, 1300, 64);
    tiles::Fence fence1(10, currentRow, worldTexture, 1300, 64, false);
    tiles::Fence fence2(8, currentRow, worldTexture, 1300, 244);
    tiles::Fence fence3(10, currentRow, worldTexture, 1620, 64, false);
    tiles::Fence fence2_2(8, currentRow, worldTexture, 1491, 244);

    //nadgrobki
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1310 + 2 * 25, 74, true, tiles::constants::headstoneIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310 + 5 * 25, 74 + 5 * 25, true,
                                                    tiles::constants::headstoneIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310 + 11 * 25, 74 + 6 * 25, true,
                                                    tiles::constants::headstoneIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310 + 11 * 25, 74 + 3 * 25, true,
                                                    tiles::constants::headstoneIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310 + 7 * 25, 74 + 1 * 25, true,
                                                    tiles::constants::headstoneIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310 + 2 * 25, 74 + 3 * 25, true,
                                                    tiles::constants::headstoneIntRect));

    //kwiatki w doniczkach
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1310, 56, true, tiles::constants::flowerInPotIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1610, 56, true, tiles::constants::flowerInPotIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1310, 216, true, tiles::constants::flowerInPotIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1610, 216, true, tiles::constants::flowerInPotIntRect1));

    //kwiatki w doniczkach 2
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 2 * 25, 80, true,
                                                    tiles::constants::flowerInPotIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 5 * 25, 80 + 5 * 25, true,
                                                    tiles::constants::flowerInPotIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 11 * 25, 80 + 6 * 25, true,
                                                    tiles::constants::flowerInPotIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 11 * 25, 80 + 3 * 25, true,
                                                    tiles::constants::flowerInPotIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 7 * 25, 80 + 1 * 25, true,
                                                    tiles::constants::flowerInPotIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1300 + 2 * 25, 80 + 3 * 25, true,
                                                    tiles::constants::flowerInPotIntRect2));

    //krzaki
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310, 80 + 2 * 25, false,
                                                    tiles::constants::bushIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1610, 80 + 1 * 25, false,
                                                    tiles::constants::bushIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1310, 80 + 3 * 25, false,
                                                    tiles::constants::bushIntRect2));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1450, 150, false, tiles::constants::bushIntRect1));

    //dekoracje
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1530, 100, true, tiles::constants::decorationIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1510, 200, true, tiles::constants::decorationIntRect2));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1400, 110, true, tiles::constants::decorationIntRect3));
}

// Dodaje kamienny plac z ławkami.
void GameWorld::createGardenTiles(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    // ------- ŁAWECZKI --------
    //kafelki
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            currentRow.push_back(
                std::make_unique<GameTile>(worldTexture, 1380 + j * 23, 380 + i * 23, true,
                                           tiles::constants::stoneTileIntRect));
        }
    }
    //laweczki
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1450, 430, false, tiles::constants::benchFrontIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 1453, 450, false, tiles::constants::tableIntRect));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1450, 485, false, tiles::constants::benchBackIntRect));
    //armata
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1300, 485, false, tiles::constants::cannonRightIntRect));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1600, 485, false, tiles::constants::cannonLeftIntRect));
}

// Dodaje obszary zakazane wykorzystywane przez mechanikę strażników.
void GameWorld::createNotAllowedTiles(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    const auto forbiddenCarpet = [&](const float x, const float y, const sf::IntRect &rect) {
        currentRow.push_back(std::make_unique<GameTile>(carpetTexture, x, y, true, rect, false));
    };
    forbiddenCarpet(660.f, 395.f, tiles::constants::bigCarpetIntRect);

    forbiddenCarpet(250.f, 520.f, tiles::constants::bigCarpetIntRect);

    //pod ławką
    forbiddenCarpet(640.f, 560.f, tiles::constants::bigCarpetIntRect);
    //pod zamkiem
    forbiddenCarpet(305.f, 50.f, tiles::constants::bigCarpetIntRect);
    //pod wieza
    forbiddenCarpet(475.f, 110.f, tiles::constants::bigCarpetIntRect);
    //przy cmentarzu
    forbiddenCarpet(1420.f, 230.f, tiles::constants::bigCarpetIntRect);
    //przy ogrodzie
    forbiddenCarpet(200.f, 770.f, tiles::constants::bigCarpetIntRect);
    //na gorze
    forbiddenCarpet(1015.f, 50.f, tiles::constants::bigCarpetIntRect);
}

// Dodaje drobne dekoracje rozmieszczone po mapie.
void GameWorld::createDecorations(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    //czaszki 1
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 700, 200, true, tiles::constants::decorationIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1500, 800, true, tiles::constants::decorationIntRect1));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 900, 500, true, tiles::constants::decorationIntRect1));
    //czaszki 2
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 200, 700, true, tiles::constants::decorationIntRect2));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 800, 900, true, tiles::constants::decorationIntRect2));
    //kwiatki
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1400, 700, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1300, 800, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 200, 300, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 50, 500, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 150, 900, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(
        std::make_unique<GameTile>(worldTexture, 1000, 50, true, tiles::constants::decorationIntRect3));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 500, 20, true, tiles::constants::decorationIntRect3));

    //ziemia, ogród
    int i = 0;
    int j = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            currentRow.push_back(std::make_unique<GameTile>(worldTexture, 300 + j * 32, 750 + i * 32, true,
                                                            tiles::constants::dirtIntRect));
        }
    }

    tiles::Fence fence(12, currentRow, worldTexture, 295, 740);
    tiles::Fence fence1(7, currentRow, worldTexture, 295 + j * 32, 740, false);
    tiles::Fence fence2(12, currentRow, worldTexture, 295, 740 + i * 32);
    tiles::Fence fence3(2, currentRow, worldTexture, 295, 740, false);
    tiles::Fence fence2_2(2, currentRow, worldTexture, 295, 740 + j / 2 * 32, false);
}

// Dodaje większe budynki i punkty orientacyjne.
void GameWorld::createBuildings(std::vector<std::unique_ptr<GameTile> > &currentRow) {
    //fontana
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 760, 530, false, tiles::constants::fountainIntRect));
    //ławka
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 640, 500, false, tiles::constants::shopIntRect));
    //zamek
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 320, 20, false, tiles::constants::castleIntRect));
    //chaty
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 900, 550, false, tiles::constants::chataIntRect));
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 100, 780, false, tiles::constants::chataIntRect));
    //wieza
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 500, 64, false, tiles::constants::towerIntRect));
    //maly domek
    currentRow.push_back(std::make_unique<GameTile>(worldTexture, 600, 64, false, tiles::constants::smallHouseIntRect));
}


// Czyści poprzedni stan i buduje mapę od początku.
void GameWorld::setUpMap() {
    gameOver = false;
    gameWon = false;

    characters.clear();
    spawn();
    spawnStones();

    tiles.clear();

    createBaseLayer();

    // Druga warstwa zawiera wszystkie obiekty rysowane nad trawą.
    std::vector<std::unique_ptr<GameTile> > currentRow;

    createNotAllowedTiles(currentRow);

    createRiverTiles(currentRow);

    createDecorations(currentRow);

    createBridgeTiles(currentRow);

    createCemeteryTiles(currentRow);

    createBuildings(currentRow);

    createGardenTiles(currentRow);

    tiles.push_back(std::move(currentRow));
}

// Tworzy NPC oraz strażników patrolujących planszę.
void GameWorld::spawn() {
    try {
        auto npc4 = std::make_unique<NPC>(
            paths::NPC1_PATH,
            sf::Vector2f(400.f, 350.f), sf::Vector2f(560.f, 350.f), Direction::HOR,
            character::speed::MEDIUM, true);

        auto npc5 = std::make_unique<NPC>(
            paths::NPC2_PATH,
            sf::Vector2f(900.f, 200.f), sf::Vector2f(900.f, 340.f), Direction::VER,
            character::speed::SLOW, true);

        auto npc8 = std::make_unique<NPC>(
            paths::NPC2_PATH,
            sf::Vector2f(50.f, 850.f), sf::Vector2f(200.f, 850.f), Direction::HOR,
            character::speed::SLOW, true);

        auto npc9 = std::make_unique<NPC>(
            paths::NPC3_PATH,
            sf::Vector2f(1600.f, 250.f), sf::Vector2f(1700.f, 250.f), Direction::HOR,
            character::speed::FAST, true);

        auto guard1 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(100.f, 50.f), sf::Vector2f(150.f, 50.f), Direction::HOR,
            character::speed::FAST, sf::Vector2f(100.f, 40.f));

        auto guard2 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(50.f, 200.f), sf::Vector2f(150.f, 200.f), Direction::HOR,
            character::speed::SLOW, sf::Vector2f(100.f, 40.f));

        auto guard3 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(700.f, 400.f), sf::Vector2f(700.f, 490.f), Direction::VER,
            character::speed::MEDIUM, sf::Vector2f(150.f, 60.f));

        auto guard4 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(255.f, 700.f), sf::Vector2f(255.f, 850.f), Direction::VER,
            character::speed::FAST, sf::Vector2f(100.f, 40.f));

        auto guard5 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(1370.f, 250.f), sf::Vector2f(1530.f, 250.f), Direction::HOR,
            character::speed::SLOW, sf::Vector2f(100.f, 40.f));

        auto guard6 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(620.f, 750.f), sf::Vector2f(780.f, 750.f), Direction::HOR,
            character::speed::MEDIUM, sf::Vector2f(120.f, 45.f));

        auto guard7 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(1500.f, 380.f), sf::Vector2f(1500.f, 500.f), Direction::VER,
            character::speed::SLOW, sf::Vector2f(130.f, 50.f));

        auto guard8 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(330.f, 150.f), sf::Vector2f(330.f, 250.f), Direction::VER,
            character::speed::FAST, sf::Vector2f(90.f, 60.f));

        auto guard9 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(880.f, 850.f), sf::Vector2f(1040.f, 850.f), Direction::HOR,
            character::speed::MEDIUM, sf::Vector2f(110.f, 70.f));

        auto guard10 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(500.f, 580.f), sf::Vector2f(600.f, 580.f), Direction::HOR,
            character::speed::MEDIUM, sf::Vector2f(100.f, 60.f));

        auto guard11 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(1050.f, 120.f), sf::Vector2f(1050.f, 240.f), Direction::VER,
            character::speed::MEDIUM, sf::Vector2f(140.f, 80.f));

        auto guard12 = std::make_unique<Guard>(
            paths::GUARD_PATH,
            sf::Vector2f(800.f, 700.f), sf::Vector2f(800.f, 750.f), Direction::VER,
            character::speed::MEDIUM, sf::Vector2f(150.f, 80.f));

        characters.push_back(std::move(npc4));
        characters.push_back(std::move(npc5));
        characters.push_back(std::move(npc8));
        characters.push_back(std::move(npc9));
        characters.push_back(std::move(guard1));
        characters.push_back(std::move(guard2));
        characters.push_back(std::move(guard3));
        characters.push_back(std::move(guard4));
        characters.push_back(std::move(guard5));
        characters.push_back(std::move(guard6));
        characters.push_back(std::move(guard7));
        characters.push_back(std::move(guard8));
        characters.push_back(std::move(guard9));
        characters.push_back(std::move(guard10));
        characters.push_back(std::move(guard11));
        characters.push_back(std::move(guard12));
    } catch (const std::exception &e) {
        std::cerr << "Spawn method in GameWordl, error in initializing NPC and Guard instances: " << e.what() <<
                std::endl;
        return;
    }
}

// Rozstawia kamienie do zebrania.
void GameWorld::spawnStones() {
    stones.clear();

    const std::vector<sf::Vector2f> stonePositions = {
        {700.f, 290.f},
        {1120.f, 430.f},
        {260.f, 690.f},
        {1420.f, 720.f},
        // w cmentarzu
        {1400.f, 150.f},
        //za cmentarzem
        {1680.f, 200.f},
        //obok zamka
        {300.f, 100.f},
        //obok wierzy
        {450.f, 150.f},
        //obok fontanny
        {800.f, 580.f},
        //obok lawki
        {670.f, 600.f},
        //na ogrodzie
        {400.f, 820.f},
        //u góry
        {1050.f, 100.f},
    };

    totalStoneCount = static_cast<int>(stonePositions.size());

    for (const sf::Vector2f &position: stonePositions) {
        sf::Sprite stone(worldTexture);
        stone.setTextureRect(sf::IntRect({112, 80}, {18, 16}));
        stone.setPosition(position);
        stones.push_back(stone);
    }
}

// Sprawdza, czy gracz zebrał kamień znajdujący się pod nim.
void GameWorld::collectStones() {
    sf::Sprite playerSprite = Player::instance().getSprite();
    const sf::FloatRect playerBounds = playerSprite.getGlobalBounds();

    for (auto stone = stones.begin(); stone != stones.end();) {
        if (playerBounds.findIntersection(stone->getGlobalBounds())) {
            Player::instance().collectStone();
            stone = stones.erase(stone);
        } else {
            ++stone;
        }
    }
}

// Sprawdza, czy gracz zebrał wszystko i wszedł na pole końcowe.
void GameWorld::checkWinCondition() {
    if (!stones.empty()) {
        return;
    }

    const sf::FloatRect playerBounds = Player::instance().getSprite().getGlobalBounds();
    if (playerBounds.findIntersection(getExitTileBounds())) {
        setGameWon();
    }
}

// Zwraca prostokąt kolizji pola końcowego.
sf::FloatRect GameWorld::getExitTileBounds() const {
    return {exitTilePosition, exitTileSize};
}

// Udostępnia listę postaci tylko do odczytu.
const std::vector<std::unique_ptr<Character> > &GameWorld::getCharacters() const {
    return characters;
}

// Udostępnia listę postaci do modyfikacji.
std::vector<std::unique_ptr<Character> > &GameWorld::getCharactersForModification() {
    return characters;
}

// Udostępnia kafelki mapy tylko do odczytu.
const std::vector<std::vector<std::unique_ptr<GameTile> > > &GameWorld::getTiles() const {
    return tiles;
}

// Udostępnia kafelki mapy do modyfikacji.
std::vector<std::vector<std::unique_ptr<GameTile> > > &GameWorld::getTilesForModification() {
    return tiles;
}
