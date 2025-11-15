#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

// Klasa obsługująca przycisk w SFML
class Button {
public:
    Button(const sf::Vector2f& size, const sf::Font& font, const std::string& text);

    void setPosition(float x, float y);               // Ustaw pozycję przycisku
    void setText(const sf::String& text);             // Zmień tekst przycisku
    void setCallback(std::function<void()> onClick);  // Ustaw akcję po kliknięciu

    void draw(sf::RenderWindow& window);              // Narysuj przycisk
    void handleEvent(const sf::Event& event,
                     const sf::RenderWindow& window); // Obsłuż kliknięcie

private:
    sf::RectangleShape shape;    // Grafika przycisku
    sf::Text label;              // Tekst wewnątrz przycisku
    std::function<void()> onClick; // Funkcja wywoływana po kliknięciu
};
