#include <SFML/Graphics.hpp>
#include <optional>

#include "Display.h"
#include "GameWorld.h"
#include "Menu.h"
#include "character/Player.h"
#include "constants/DisplayConstants.h"

// Uruchamia okno gry i główną pętlę zdarzeń.
int main() {
    Display display;
    if (!display.initialize()) {
        return 1;
    }

    const sf::Vector2u launchSize = display.computeLaunchWindowSize();

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    sf::RenderWindow window(sf::VideoMode(launchSize), "Stone simulator", sf::Style::Default, sf::State::Windowed,
                            settings);

    Menu menu(display::designSize());
    if (!menu.initialize(window)) {
        return 1;
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }

            if (const auto *resized = event->getIf<sf::Event::Resized>()) {
                display.handleWindowResized(window, resized->size);
                continue;
            }

            menu.handleEvent(*event, window, display);
        }

        menu.update();

        sf::RenderTexture &frame = display.beginFrame();
        menu.render(frame);
        display.present(window);
    }

    Player::destroy();
    GameWorld::destroy();

    return 0;
}
