#ifndef DISPLAY_H
#define DISPLAY_H

#include <SFML/Graphics.hpp>
#include <optional>

class Display {
public:
    bool initialize();

    [[nodiscard]] sf::Vector2u computeLaunchWindowSize() const;

    void handleWindowResized(sf::RenderWindow &window, sf::Vector2u newSize);

    sf::RenderTexture &beginFrame();

    void present(sf::RenderWindow &window);

    [[nodiscard]] std::optional<sf::Vector2i> mapWindowToDesign(sf::Vector2i windowPixel,
                                                                sf::Vector2u windowPixelSize) const;

private:
    sf::RenderTexture frame_;
};

#endif //DISPLAY_H
