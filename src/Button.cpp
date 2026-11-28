#include "Button.h"

Button::Button(
    const sf::Vector2f& pos,
    const sf::Vector2f& size,
    const sf::Font& font,
    const std::string& text) : label(font) {
    rect.setPosition(pos);
    rect.setSize(size);
    rect.setFillColor(sf::Color(100, 100, 100));
    rect.setOutlineThickness(2.f);
    rect.setOutlineColor(sf::Color::White);

    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(24);
    label.setFillColor(sf::Color::White);

    sf::FloatRect bounds = label.getLocalBounds();

    label.setPosition(
        { pos.x + (size.x - bounds.size.x) / 2.f,
        pos.y + (size.y - bounds.size.y) / 2.f - 5.f});
}

bool Button::isClicked(const sf::Vector2f& mousePos) const {
    return rect.getGlobalBounds().contains(mousePos);
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(rect);
    window.draw(label);
}