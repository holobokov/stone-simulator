#ifndef GAMEWORLD_H
#define GAMEWORLD_H

#include <SFML/Graphics.hpp>
#include "GameTile.h"
#include "character/Character.h"
#include <vector>
#include <cmath>
#include <string>

class GameWorld {
private:
    static std::atomic<GameWorld*> instPtr;
    static std::mutex initMutex;
    sf::Texture worldTexture;
    sf::Texture riverTexture;
    sf::Texture carpetTexture;
    std::vector<std::vector<std::unique_ptr<GameTile >>> tiles;
    std::vector<sf::Sprite> stones;

    bool initialized = false;
    bool gameOver = false;
    bool gameWon = false;
    int totalStoneCount = 0;

    void setUpInitialState();

    void setUpMap();

    void spawn();
    void spawnStones();
    void collectStones();
    void checkWinCondition();
    sf::FloatRect getExitTileBounds() const;

    void loadTextures();

    std::vector<std::unique_ptr<Character>> characters;

    GameWorld();
    ~GameWorld() = default;

public:
    const std::vector<std::vector<std::unique_ptr<GameTile>>> &getTiles() const;
    std::vector<std::vector<std::unique_ptr<GameTile>>> &getTilesForModification();

    const std::vector<std::unique_ptr<Character>> &getCharacters() const;
    std::vector<std::unique_ptr<Character>> &getCharactersForModification();

    void ensureInitialized();

    void createBaseLayer();
    void createRiverTiles(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createBridgeTiles(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createCemeteryTiles(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createGardenTiles(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createNotAllowedTiles(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createDecorations(std::vector<std::unique_ptr<GameTile>> &currentRow);
    void createBuildings(std::vector<std::unique_ptr<GameTile>> &currentRow);

    void renderBaseLayer(sf::RenderTarget &target) const;
    void renderDecorationLayer(sf::RenderTarget &target) const;
    void renderExitTile(sf::RenderTarget &target) const;
    void renderStones(sf::RenderTarget &target) const;
    void renderCharacters(sf::RenderTarget &target) const;
    void moveCharacters();

    bool isGameOver() const;
    bool hasWon() const;
    int getTotalStoneCount() const;
    void setGameOver(const std::string &reason = "");
    void setGameWon();

    static GameWorld& instance();

    static void destroy();

    GameWorld(const GameWorld&) = delete;
    GameWorld &operator=(const GameWorld&) = delete;

};

#endif
