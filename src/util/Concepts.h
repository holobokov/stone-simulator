#ifndef CONCEPTS_H
#define CONCEPTS_H

#include <SFML/Graphics/Font.hpp>
#include <concepts>
#include <filesystem>

template<typename T>
concept FilePathLike = requires(const T &path, const T &path2) {
    { path.c_str() } -> std::convertible_to<const char *>;
    { path.string() } -> std::convertible_to<std::string>;
    { path / path2 } -> std::same_as<std::filesystem::path>;
};

// Otwiera font z obiektu, który zachowuje się jak ścieżka pliku.
template<FilePathLike Path>
bool tryOpenFontFromPath(sf::Font &font, const Path &path) {
    return font.openFromFile(path);
}

#endif //CONCEPTS_H
