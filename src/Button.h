#pragma once
#include <SFML/Graphics.hpp>

class Button {
public:
    Button(
        const sf::Vector2f& pos,
        const sf::Vector2f& size,
        const sf::Font& font,
        const std::string& text);

    bool isClicked(
        const sf::Vector2f& mousePos) const;

    void draw(sf::RenderWindow& window);

private:
    sf::RectangleShape rect{};
    sf::Text label;
};