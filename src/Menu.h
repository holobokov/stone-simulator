#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

class Display;

class Menu {
public:
    explicit Menu(sf::Vector2u windowSize);

    bool initialize(sf::RenderWindow &window);
    void handleEvent(const sf::Event &event, sf::RenderWindow &window, const Display &display);
    void update();
    void render(sf::RenderTarget &target);

private:
    enum class Screen {
        MainMenu,
        PauseMenu,
        VictoryMenu,
        Settings,
        Playing
    };

    enum class MenuAction {
        None,
        ContinueGame,
        StartNewGame,
        Settings,
        Exit,
        ToggleVSync,
        Back
    };

    sf::Vector2u windowSize;
    sf::Vector2f buttonSize{460.f, 76.f};
    float buttonGap = 26.f;

    sf::Font menuFont;
    sf::Font textFont;
    sf::RenderTexture sceneTexture;
    sf::RenderTexture blurTexture;

    bool verticalSyncEnabled = false;
    Screen currentScreen = Screen::MainMenu;
    Screen settingsReturnScreen = Screen::MainMenu;

    std::size_t selectedMainOption = 0;
    std::size_t selectedPauseOption = 0;
    std::size_t selectedVictoryOption = 0;
    std::size_t selectedSettingsOption = 0;

    bool loadFonts();
    bool loadFontFromPaths(sf::Font &targetFont, const std::vector<std::filesystem::path> &fontPaths);
    sf::FloatRect buttonBounds(std::size_t index, std::size_t count) const;
    std::optional<std::size_t> hoveredButton(sf::Vector2i mousePosition, std::size_t count) const;

    void activate(MenuAction action, sf::RenderWindow &window);
    void startNewGame();
    void renderGame(sf::RenderTarget &target);
    void renderHud(sf::RenderTarget &target);
    void renderBlurredGame(sf::RenderTarget &target);
    void drawMenuOverlay(sf::RenderTarget &target, const std::vector<std::string> &items,
                         std::size_t selectedIndex, const std::string &title);
    void drawButton(sf::RenderTarget &target, const std::string &label,
                    const sf::FloatRect &bounds, bool selected);
    void centerText(sf::Text &text, const sf::FloatRect &bounds) const;
};

#endif //MENU_H
