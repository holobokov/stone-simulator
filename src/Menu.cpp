#include "Menu.h"

#include "Display.h"
#include "util/Concepts.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "GameWorld.h"
#include "character/Player.h"

namespace {
const std::vector<std::string> mainMenuItems = {"Start new game", "Settings", "Exit"};
const std::vector<std::string> pauseMenuItems = {"Continue game", "Start new game", "Settings", "Exit"};
const std::vector<std::string> victoryMenuItems = {"Start new game", "Exit"};

// Buduje tekst opcji ustawień zależnie od aktualnego stanu VSync.
std::vector<std::string> settingsItems(bool verticalSyncEnabled) {
    return {
        std::string("VSync: ") + (verticalSyncEnabled ? "On" : "Off"),
        "Back"
    };
}
}

// Zapamiętuje docelowy rozmiar interfejsu menu.
Menu::Menu(sf::Vector2u windowSize) : windowSize(windowSize) {
}

// Inicjalizuje fonty, tekstury pomocnicze i podstawowy stan gry.
bool Menu::initialize(sf::RenderWindow &window) {
    window.setVerticalSyncEnabled(verticalSyncEnabled);

    sceneTexture = sf::RenderTexture(windowSize);
    blurTexture = sf::RenderTexture({windowSize.x / 4, windowSize.y / 4});
    sceneTexture.setSmooth(true);
    blurTexture.setSmooth(true);

    if (!loadFonts()) {
        std::cerr << "Failed to load fonts" << std::endl;
        return false;
    }

    GameWorld::instance().ensureInitialized();
    Player::instance();
    return true;
}

// Obsługuje klawiaturę i mysz dla aktywnego ekranu menu.
void Menu::handleEvent(const sf::Event &event, sf::RenderWindow &window, const Display &display) {
    const std::vector<std::string> currentSettingsItems = settingsItems(verticalSyncEnabled);

    if (const auto *keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (currentScreen == Screen::Playing && keyPressed->code == sf::Keyboard::Key::Escape) {
            currentScreen = Screen::PauseMenu;
            selectedPauseOption = 0;
            return;
        }

        if (currentScreen == Screen::MainMenu || currentScreen == Screen::PauseMenu ||
            currentScreen == Screen::VictoryMenu || currentScreen == Screen::Settings) {
            std::size_t &selectedOption = currentScreen == Screen::MainMenu
                                              ? selectedMainOption
                                              : currentScreen == Screen::PauseMenu
                                                    ? selectedPauseOption
                                                    : currentScreen == Screen::VictoryMenu
                                                          ? selectedVictoryOption
                                                          : selectedSettingsOption;
            const std::size_t optionCount = currentScreen == Screen::MainMenu
                                                ? mainMenuItems.size()
                                                : currentScreen == Screen::PauseMenu
                                                      ? pauseMenuItems.size()
                                                      : currentScreen == Screen::VictoryMenu
                                                            ? victoryMenuItems.size()
                                                            : currentSettingsItems.size();

            if (keyPressed->code == sf::Keyboard::Key::Up || keyPressed->code == sf::Keyboard::Key::W) {
                selectedOption = (selectedOption + optionCount - 1) % optionCount;
            } else if (keyPressed->code == sf::Keyboard::Key::Down || keyPressed->code == sf::Keyboard::Key::S) {
                selectedOption = (selectedOption + 1) % optionCount;
            } else if (keyPressed->code == sf::Keyboard::Key::Enter || keyPressed->code == sf::Keyboard::Key::Space) {
                if (currentScreen == Screen::MainMenu) {
                    const std::array<MenuAction, 3> actions = {
                        MenuAction::StartNewGame,
                        MenuAction::Settings,
                        MenuAction::Exit
                    };
                    activate(actions[selectedMainOption], window);
                } else if (currentScreen == Screen::PauseMenu) {
                    const std::array<MenuAction, 4> actions = {
                        MenuAction::ContinueGame,
                        MenuAction::StartNewGame,
                        MenuAction::Settings,
                        MenuAction::Exit
                    };
                    activate(actions[selectedPauseOption], window);
                } else if (currentScreen == Screen::VictoryMenu) {
                    const std::array<MenuAction, 2> actions = {
                        MenuAction::StartNewGame,
                        MenuAction::Exit
                    };
                    activate(actions[selectedVictoryOption], window);
                } else {
                    const std::array<MenuAction, 2> actions = {
                        MenuAction::ToggleVSync,
                        MenuAction::Back
                    };
                    activate(actions[selectedSettingsOption], window);
                }
            } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                if (currentScreen == Screen::PauseMenu) {
                    activate(MenuAction::ContinueGame, window);
                } else {
                    activate(currentScreen == Screen::Settings ? MenuAction::Back : MenuAction::Exit, window);
                }
            }
        }
    }

    if (currentScreen == Screen::MainMenu || currentScreen == Screen::PauseMenu ||
        currentScreen == Screen::VictoryMenu || currentScreen == Screen::Settings) {
        const std::size_t optionCount = currentScreen == Screen::MainMenu
                                            ? mainMenuItems.size()
                                            : currentScreen == Screen::PauseMenu
                                                  ? pauseMenuItems.size()
                                                  : currentScreen == Screen::VictoryMenu
                                                        ? victoryMenuItems.size()
                                                        : currentSettingsItems.size();

        std::size_t &selectedOption = currentScreen == Screen::MainMenu
                                          ? selectedMainOption
                                          : currentScreen == Screen::PauseMenu
                                                ? selectedPauseOption
                                                : currentScreen == Screen::VictoryMenu
                                                      ? selectedVictoryOption
                                                      : selectedSettingsOption;

        if (const auto *mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
            if (const std::optional designMouse =
                    display.mapWindowToDesign(mouseMoved->position, window.getSize())) {
                if (const std::optional hovered = hoveredButton(*designMouse, optionCount)) {
                    selectedOption = *hovered;
                }
            }
        }

        if (const auto *mouseButton = event.getIf<sf::Event::MouseButtonPressed>();
            mouseButton && mouseButton->button == sf::Mouse::Button::Left) {
            const std::optional designMouse =
                display.mapWindowToDesign(mouseButton->position, window.getSize());
            if (const auto clicked = designMouse ? hoveredButton(*designMouse, optionCount) : std::nullopt) {
                selectedOption = *clicked;
                if (currentScreen == Screen::MainMenu) {
                    const std::array<MenuAction, 3> actions = {
                        MenuAction::StartNewGame,
                        MenuAction::Settings,
                        MenuAction::Exit
                    };
                    activate(actions[selectedMainOption], window);
                } else if (currentScreen == Screen::PauseMenu) {
                    const std::array<MenuAction, 4> actions = {
                        MenuAction::ContinueGame,
                        MenuAction::StartNewGame,
                        MenuAction::Settings,
                        MenuAction::Exit
                    };
                    activate(actions[selectedPauseOption], window);
                } else if (currentScreen == Screen::VictoryMenu) {
                    const std::array<MenuAction, 2> actions = {
                        MenuAction::StartNewGame,
                        MenuAction::Exit
                    };
                    activate(actions[selectedVictoryOption], window);
                } else {
                    const std::array<MenuAction, 2> actions = {
                        MenuAction::ToggleVSync,
                        MenuAction::Back
                    };
                    activate(actions[selectedSettingsOption], window);
                }
            }
        }
    }
}

// Aktualizuje grę tylko wtedy, gdy aktywny jest ekran rozgrywki.
void Menu::update() {
    if (currentScreen != Screen::Playing) {
        return;
    }

    GameWorld &world = GameWorld::instance();
    world.moveCharacters();
    if (world.isGameOver()) {
        currentScreen = world.hasWon() ? Screen::VictoryMenu : Screen::MainMenu;
        selectedVictoryOption = 0;
    }
}

// Rysuje aktualny ekran: rozgrywkę, menu, pauzę, ustawienia lub zwycięstwo.
void Menu::render(sf::RenderTarget &target) {
    if (currentScreen == Screen::Playing) {
        renderGame(target);
        renderHud(target);
    } else if (currentScreen == Screen::MainMenu) {
        renderBlurredGame(target);
        drawMenuOverlay(target, mainMenuItems, selectedMainOption, "Stone simulator");
    } else if (currentScreen == Screen::PauseMenu) {
        renderBlurredGame(target);
        drawMenuOverlay(target, pauseMenuItems, selectedPauseOption, "Paused");
    } else if (currentScreen == Screen::VictoryMenu) {
        renderBlurredGame(target);
        drawMenuOverlay(target, victoryMenuItems, selectedVictoryOption, "You won!");
    } else if (currentScreen == Screen::Settings) {
        renderBlurredGame(target);
        drawMenuOverlay(target, settingsItems(verticalSyncEnabled), selectedSettingsOption, "Settings");
    }
}

// Ładuje pierwszy dostępny zestaw fontów dla menu i tekstu gry.
bool Menu::loadFonts() {
    const std::filesystem::path supplemental = "/System/Library/Fonts/Supplemental";
    const std::filesystem::path fonts = "/System/Library/Fonts";
    const std::filesystem::path dejaVu = "/usr/share/fonts/truetype/dejavu";

    const std::vector<std::filesystem::path> menuFontPaths = {
        supplemental / "Luminari.ttf",
        supplemental / "Trattatello.ttf",
        supplemental / "Georgia.ttf",
        "cmake-build-debug/_deps/sfml-src/examples/keyboard/resources/Tuffy.ttf",
        dejaVu / "DejaVuSerif.ttf",
    };

    const std::vector<std::filesystem::path> textFontPaths = {
        fonts / "SFNSMono.ttf",
        fonts / "SFNS.ttf",
        supplemental / "Arial.ttf",
        dejaVu / "DejaVuSansMono.ttf",
        dejaVu / "DejaVuSans.ttf",
    };

    return loadFontFromPaths(menuFont, menuFontPaths) && loadFontFromPaths(textFont, textFontPaths);
}

// Próbuje otworzyć font z listy możliwych ścieżek.
bool Menu::loadFontFromPaths(sf::Font &targetFont, const std::vector<std::filesystem::path> &fontPaths) {
    for (const std::filesystem::path &path : fontPaths) {
        if (tryOpenFontFromPath(targetFont, path)) {
            return true;
        }
    }
    return false;
}

// Wylicza położenie i rozmiar przycisku o podanym indeksie.
sf::FloatRect Menu::buttonBounds(std::size_t index, std::size_t count) const {
    const float totalHeight = static_cast<float>(count) * buttonSize.y + static_cast<float>(count - 1) * buttonGap;
    const float startY = (static_cast<float>(windowSize.y) - totalHeight) / 2.f + 70.f;
    return {{(static_cast<float>(windowSize.x) - buttonSize.x) / 2.f,
             startY + static_cast<float>(index) * (buttonSize.y + buttonGap)},
            buttonSize};
}

// Zwraca indeks przycisku znajdującego się pod kursorem.
std::optional<std::size_t> Menu::hoveredButton(sf::Vector2i mousePosition, std::size_t count) const {
    const sf::Vector2f point(static_cast<float>(mousePosition.x), static_cast<float>(mousePosition.y));
    for (std::size_t i = 0; i < count; ++i) {
        if (buttonBounds(i, count).contains(point)) {
            return i;
        }
    }
    return std::nullopt;
}

// Wykonuje akcję wybraną w menu.
void Menu::activate(MenuAction action, sf::RenderWindow &window) {
    switch (action) {
        case MenuAction::ContinueGame:
            currentScreen = Screen::Playing;
            break;
        case MenuAction::StartNewGame:
            startNewGame();
            currentScreen = Screen::Playing;
            break;
        case MenuAction::Settings:
            settingsReturnScreen = currentScreen;
            currentScreen = Screen::Settings;
            selectedSettingsOption = 0;
            break;
        case MenuAction::Exit:
            window.close();
            break;
        case MenuAction::ToggleVSync:
            verticalSyncEnabled = !verticalSyncEnabled;
            window.setVerticalSyncEnabled(verticalSyncEnabled);
            break;
        case MenuAction::Back:
            currentScreen = settingsReturnScreen;
            break;
        case MenuAction::None:
            break;
    }
}

// Resetuje świat i gracza do stanu nowej gry.
void Menu::startNewGame() {
    Player::destroy();
    GameWorld::destroy();
    GameWorld::instance().ensureInitialized();
    Player::instance();
    Player::instance().resetStoneCount();
}

// Rysuje wszystkie warstwy świata gry.
void Menu::renderGame(sf::RenderTarget &target) {
    GameWorld &world = GameWorld::instance();
    world.renderBaseLayer(target);
    world.renderDecorationLayer(target);
    world.renderExitTile(target);
    world.renderStones(target);
    world.renderCharacters(target);
}

// Rysuje licznik zebranych kamieni.
void Menu::renderHud(sf::RenderTarget &target) {
    GameWorld &world = GameWorld::instance();
    sf::Text counter(textFont,
                    "Stones: " + std::to_string(Player::instance().getStoneCount()) + "/" +
                    std::to_string(world.getTotalStoneCount()),
                    30);
    counter.setFillColor(sf::Color(236, 237, 220));
    counter.setOutlineColor(sf::Color(18, 28, 24));
    counter.setOutlineThickness(3.f);

    const sf::FloatRect bounds = counter.getLocalBounds();
    counter.setPosition({
        static_cast<float>(windowSize.x) - bounds.size.x - 28.f,
        22.f
    });

    target.draw(counter);
}

// Rysuje pomniejszoną scenę gry jako rozmyte tło menu.
void Menu::renderBlurredGame(sf::RenderTarget &target) {
    sceneTexture.clear();
    renderGame(sceneTexture);
    sceneTexture.display();

    sf::Sprite sceneSprite(sceneTexture.getTexture());
    sceneSprite.setScale({
        static_cast<float>(blurTexture.getSize().x) / static_cast<float>(windowSize.x),
        static_cast<float>(blurTexture.getSize().y) / static_cast<float>(windowSize.y)
    });

    blurTexture.clear();
    blurTexture.draw(sceneSprite);
    blurTexture.display();

    sf::Sprite blurredSprite(blurTexture.getTexture());
    blurredSprite.setScale({
        static_cast<float>(windowSize.x) / static_cast<float>(blurTexture.getSize().x),
        static_cast<float>(windowSize.y) / static_cast<float>(blurTexture.getSize().y)
    });
    target.draw(blurredSprite);
}

// Rysuje półprzezroczystą nakładkę menu z listą przycisków.
void Menu::drawMenuOverlay(sf::RenderTarget &target, const std::vector<std::string> &items,
                           std::size_t selectedIndex, const std::string &title) {
    sf::RectangleShape background({static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)});
    background.setFillColor(sf::Color(18, 28, 24, 145));
    target.draw(background);

    sf::Text titleText(menuFont, title, 72);
    titleText.setFillColor(sf::Color(236, 237, 220));
    const sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f,
                         titleBounds.position.y + titleBounds.size.y / 2.f});
    titleText.setPosition({static_cast<float>(windowSize.x) / 2.f, 190.f});
    target.draw(titleText);

    for (std::size_t i = 0; i < items.size(); ++i) {
        drawButton(target, items[i], buttonBounds(i, items.size()), i == selectedIndex);
    }
}

// Rysuje pojedynczy przycisk menu.
void Menu::drawButton(sf::RenderTarget &target, const std::string &label,
                      const sf::FloatRect &bounds, bool selected) {
    sf::RectangleShape button(bounds.size);
    button.setPosition(bounds.position);
    button.setFillColor(selected ? sf::Color(214, 194, 128) : sf::Color(34, 42, 38, 230));
    button.setOutlineColor(selected ? sf::Color(255, 236, 170) : sf::Color(102, 121, 98));
    button.setOutlineThickness(3.f);

    sf::Text text(menuFont, label, 34);
    text.setFillColor(selected ? sf::Color(24, 28, 25) : sf::Color(236, 237, 220));
    centerText(text, bounds);

    target.draw(button);
    target.draw(text);
}

// Ustawia tekst dokładnie na środku wskazanego prostokąta.
void Menu::centerText(sf::Text &text, const sf::FloatRect &bounds) const {
    const sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin({textBounds.position.x + textBounds.size.x / 2.f,
                    textBounds.position.y + textBounds.size.y / 2.f});
    text.setPosition({bounds.position.x + bounds.size.x / 2.f,
                      bounds.position.y + bounds.size.y / 2.f});
}
