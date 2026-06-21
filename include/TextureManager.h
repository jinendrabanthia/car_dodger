#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
#include <stdexcept>

class TextureManager {
public:
    void load(const std::string& id, const std::string& filepath);
    sf::Texture& get(const std::string& id);
    const sf::Texture& get(const std::string& id) const;

private:
    std::unordered_map<std::string, sf::Texture> m_textures;
};
