#include "TextureManager.h"
#include <iostream>

void TextureManager::load(const std::string& id, const std::string& filepath) {
    sf::Texture texture;
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "ERROR: Failed to load texture: " << filepath << std::endl;
        throw std::runtime_error("Failed to load texture: " + filepath);
    }
    m_textures[id] = std::move(texture);
}

sf::Texture& TextureManager::get(const std::string& id) {
    auto it = m_textures.find(id);
    if (it == m_textures.end()) {
        throw std::runtime_error("Texture not found: " + id);
    }
    return it->second;
}

const sf::Texture& TextureManager::get(const std::string& id) const {
    auto it = m_textures.find(id);
    if (it == m_textures.end()) {
        throw std::runtime_error("Texture not found: " + id);
    }
    return it->second;
}
