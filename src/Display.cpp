#include "Display.h"

#include <algorithm>

#include "constants/DisplayConstants.h"

namespace {
// Tworzy widok w pikselach dla podanego rozmiaru renderowania.
sf::View makePixelView(const sf::Vector2u size) {
    return sf::View(sf::FloatRect({0.f, 0.f},
                                  {static_cast<float>(size.x), static_cast<float>(size.y)}));
}

// Wylicza skalę rysowania z zachowaniem proporcji projektu.
float computeDrawScale(const sf::Vector2u windowSize, const sf::Vector2u designSize) {
    const float scaleX = static_cast<float>(windowSize.x) / static_cast<float>(designSize.x);
    const float scaleY = static_cast<float>(windowSize.y) / static_cast<float>(designSize.y);
    const float fitScale = std::min(scaleX, scaleY);

    if (fitScale >= 1.f) {
        return static_cast<float>(static_cast<unsigned>(fitScale));
    }
    return fitScale;
}
}

// Przygotowuje teksturę, na której renderowana jest pojedyncza klatka gry.
bool Display::initialize() {
    const sf::Vector2u size = display::designSize();
    if (!frame_.resize(size)) {
        return false;
    }
    frame_.setSmooth(false);
    return true;
}

// Dobiera początkowy rozmiar okna do rozdzielczości pulpitu.
sf::Vector2u Display::computeLaunchWindowSize() const {
    const sf::Vector2u design = display::designSize();
    const sf::Vector2u desktop = sf::VideoMode::getDesktopMode().size;

    const unsigned maxScale = std::max(1u, std::min(desktop.x / design.x, desktop.y / design.y));
    return {design.x * maxScale, design.y * maxScale};
}

// Koryguje rozmiar okna tak, aby zachować proporcje planszy.
void Display::handleWindowResized(sf::RenderWindow &window, const sf::Vector2u newSize) {
    constexpr unsigned minWidth = display::DESIGN_WIDTH / 4;
    constexpr unsigned minHeight = display::DESIGN_HEIGHT / 4;

    sf::Vector2u corrected = newSize;
    corrected.x = std::max(corrected.x, minWidth);
    corrected.y = std::max(corrected.y, minHeight);

    const float designAspect = display::designAspectRatio();
    const float windowAspect = static_cast<float>(corrected.x) / static_cast<float>(corrected.y);

    if (windowAspect > designAspect) {
        corrected.x = static_cast<unsigned>(std::lround(static_cast<float>(corrected.y) * designAspect));
    } else if (windowAspect < designAspect) {
        corrected.y = static_cast<unsigned>(std::lround(static_cast<float>(corrected.x) / designAspect));
    }

    corrected.x = std::max(corrected.x, minWidth);
    corrected.y = std::max(corrected.y, minHeight);

    if (corrected != newSize) {
        window.setSize(corrected);
    }

    window.setView(makePixelView(window.getSize()));
}

// Czyści bufor i zwraca teksturę, do której ma zostać narysowana scena.
sf::RenderTexture &Display::beginFrame() {
    const sf::Vector2u size = frame_.getSize();
    frame_.setView(makePixelView(size));
    frame_.clear(sf::Color::Black);
    return frame_;
}

// Skaluje gotową klatkę i wyświetla ją w oknie.
void Display::present(sf::RenderWindow &window) {
    frame_.display();

    const sf::Vector2u design = display::designSize();
    const sf::Vector2u windowSize = window.getSize();
    const float drawScale = computeDrawScale(windowSize, design);

    const sf::Vector2f displaySize(static_cast<float>(design.x) * drawScale,
                                   static_cast<float>(design.y) * drawScale);
    const sf::Vector2f offset((static_cast<float>(windowSize.x) - displaySize.x) / 2.f,
                              (static_cast<float>(windowSize.y) - displaySize.y) / 2.f);

    window.setView(makePixelView(windowSize));
    window.clear(sf::Color::Black);

    const sf::Vector2u frameSize = frame_.getSize();
    sf::Sprite sprite(frame_.getTexture(),
                      sf::IntRect({0, 0}, {static_cast<int>(frameSize.x), static_cast<int>(frameSize.y)}));
    sprite.setPosition(offset);
    sprite.setScale({drawScale, drawScale});

    window.draw(sprite);
    window.display();
}

// Przelicza pozycję myszy z okna na współrzędne projektu.
std::optional<sf::Vector2i> Display::mapWindowToDesign(const sf::Vector2i windowPixel,
                                                       const sf::Vector2u windowPixelSize) const {
    const sf::Vector2u design = display::designSize();
    const float scale = computeDrawScale(windowPixelSize, design);

    const float displayWidth = static_cast<float>(design.x) * scale;
    const float displayHeight = static_cast<float>(design.y) * scale;
    const float offsetX = (static_cast<float>(windowPixelSize.x) - displayWidth) / 2.f;
    const float offsetY = (static_cast<float>(windowPixelSize.y) - displayHeight) / 2.f;

    const float localX = static_cast<float>(windowPixel.x) - offsetX;
    const float localY = static_cast<float>(windowPixel.y) - offsetY;
    if (localX < 0.f || localY < 0.f || localX >= displayWidth || localY >= displayHeight) {
        return std::nullopt;
    }

    return sf::Vector2i{
        static_cast<int>(localX / scale),
        static_cast<int>(localY / scale)
    };
}
