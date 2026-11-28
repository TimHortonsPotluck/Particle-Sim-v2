#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class TextBox {
public:
    TextBox(
        const sf::Vector2f& pos,
        const sf::Vector2f& size,
        const sf::Font& font);

    void processEvent(
        const sf::Event& event,
        const sf::RenderWindow& window);

    void draw(sf::RenderWindow& window) const;

    std::string getText() const;

    int getInt() const;

    double getDouble() const;

    void setText(const std::string& str);

private:
    sf::RectangleShape rect{};
    sf::Text text;

    bool selected{ false };

    std::string contents;
};