#include "Button.hpp"

// Konstruktor przycisku – ustawia rozmiar, kolor i tekst
Button::Button(const sf::Vector2f& size, const sf::Font& font, const std::string& text) {
    shape.setSize(size);
    shape.setFillColor(sf::Color(100, 100, 250));
    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(20);
    label.setFillColor(sf::Color::White);
}

// Ustawienie pozycji dla przycisku i tekstu
void Button::setPosition(float x, float y) {
    shape.setPosition(x, y);
    label.setPosition(x + 10, y + 10);
}

// Zmiana tekstu wewnątrz przycisku
void Button::setText(const sf::String& text) {
    label.setString(text);
}

// Ustawienie funkcji wykonywanej po kliknięciu
void Button::setCallback(std::function<void()> callback) {
    onClick = callback;
}

// Rysowanie przycisku i tekstu
void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(label);
}

// Obsługa zdarzenia kliknięcia
void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
        if (shape.getGlobalBounds().contains(mousePos) && onClick)
            onClick();
    }
}
