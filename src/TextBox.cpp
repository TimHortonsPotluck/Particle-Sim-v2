#include "TextBox.h"

TextBox::TextBox(
    const sf::Vector2f& pos,
    const sf::Vector2f& size,
    const sf::Font& font)
    : text(font) {
    rect.setPosition(pos);
    rect.setSize(size);

    rect.setFillColor(sf::Color(50, 50, 50));
    rect.setOutlineThickness(2.f);
    rect.setOutlineColor(sf::Color::White);

    text.setCharacterSize(24);
    text.setFillColor(sf::Color::White);

    text.setPosition({
        pos.x + 5.f,
        pos.y + 3.f
        });
}

void TextBox::processEvent(
    const sf::Event& event,
    const sf::RenderWindow& window) {
    if (const auto* mousePressed =
        event.getIf<sf::Event::MouseButtonPressed>()) {
        sf::Vector2f mousePos{
            static_cast<float>(mousePressed->position.x),
            static_cast<float>(mousePressed->position.y)
        };

        selected =
            rect.getGlobalBounds().contains(mousePos);

        rect.setOutlineColor(
            selected
            ? sf::Color::Green
            : sf::Color::White);
    }

    if (!selected) {
        return;
    }

    if (const auto* textEntered =
        event.getIf<sf::Event::TextEntered>()) {
        const char32_t unicode =
            textEntered->unicode;

        if (unicode == '\b') {
            if (!contents.empty()) {
                contents.pop_back();
            }
        } else if (
            unicode >= 32 &&
            unicode < 127) {
            contents += static_cast<char>(unicode);
        }

        text.setString(contents);
    }
}

void TextBox::draw(
    sf::RenderWindow& window) const {
    window.draw(rect);
    window.draw(text);
}

std::string TextBox::getText() const {
    return contents;
}

int TextBox::getInt() const {
    return std::stoi(contents);
}

double TextBox::getDouble() const {
    return std::stod(contents);
}

void TextBox::setText(
    const std::string& str) {
    contents = str;
    text.setString(contents);
}