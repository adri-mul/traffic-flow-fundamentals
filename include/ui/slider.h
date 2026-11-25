#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>

// UI made with AI
class Slider {
private:
    sf::RectangleShape track;
    sf::RectangleShape thumb;
    float minValue;
    float maxValue;
    float currentValue;
    bool isDragging;

public:
    Slider(float x, float y, float width, float height, float minVal, float maxVal) {
        minValue = minVal;
        maxValue = maxVal;
        currentValue = minVal;
        isDragging = false;

        // Setup track
        track.setSize(sf::Vector2f(width, height));
        track.setFillColor(sf::Color(150, 150, 150));
        track.setPosition({x, y});

        // Setup thumb (handle)
        thumb.setSize(sf::Vector2f(10.f, height * 2.f));
        thumb.setFillColor(sf::Color(200, 200, 200));
        thumb.setOrigin({thumb.getSize().x / 2.f, thumb.getSize().y / 2.f});
        
        // Center thumb vertically on the track and set initial position
        thumb.setPosition({x, y + track.getSize().y / 2.f});
    }

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
        if (const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePress->button == sf::Mouse::Button::Left) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mousePress->position.x, mousePress->position.y));
                
                // Check if user clicked on the thumb or track
                if (thumb.getGlobalBounds().contains(mousePos) || track.getGlobalBounds().contains(mousePos)) {
                    isDragging = true;
                    updateValue(mousePos.x);
                }
            }
        }
        else if (const auto* mouseRelease = event.getIf<sf::Event::MouseButtonReleased>()) {
            if (mouseRelease->button == sf::Mouse::Button::Left) {
                isDragging = false;
            }
        }
        else if (const auto* mouseMove = event.getIf<sf::Event::MouseMoved>()) {
            if (isDragging) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseMove->position.x, mouseMove->position.y));
                updateValue(mousePos.x);
            }
        }
    }

    void updateValue(float mouseX) {
        float trackLeft = track.getPosition().x;
        float trackRight = trackLeft + track.getSize().x;

        // Clamp mouse position within track bounds
        mouseX = std::clamp(mouseX, trackLeft, trackRight);

        // Move thumb to mouse X position
        thumb.setPosition({mouseX, thumb.getPosition().y});

        // Calculate mapped value based on position
        float ratio = (mouseX - trackLeft) / track.getSize().x;
        currentValue = minValue + ratio * (maxValue - minValue);
    }

    float getValue() const {
        return currentValue;
    }

    void draw(sf::RenderWindow& window) {
        window.draw(track);
        window.draw(thumb);
    }
};