#ifndef DISPLAYCONSTANTS_H
#define DISPLAYCONSTANTS_H

#include <SFML/System/Vector2.hpp>

namespace display {
constexpr unsigned DESIGN_WIDTH = 1710;
constexpr unsigned DESIGN_HEIGHT = 968;

// Zwraca stały rozmiar logiczny planszy.
inline sf::Vector2u designSize() {
    return {DESIGN_WIDTH, DESIGN_HEIGHT};
}

// Zwraca proporcje logicznego rozmiaru planszy.
inline float designAspectRatio() {
    return static_cast<float>(DESIGN_WIDTH) / static_cast<float>(DESIGN_HEIGHT);
}
}

#endif //DISPLAYCONSTANTS_H
