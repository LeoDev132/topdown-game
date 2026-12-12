#ifndef UIELEMENT_H
#define UIELEMENT_H
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <optional>
#include <string>
#include <vector>
class UIElement
{
    public:
        UIElement(
            std::string text = "",
            sf::Vector2f relativeScale = sf::Vector2f(0, 0),
            sf::RectangleShape background = sf::RectangleShape(),
            sf::RectangleShape backgroundHover = sf::RectangleShape()
            );
        //Is called recusively on all children. Should only be called on root
        void processEvents(sf::RenderWindow& window, std::optional<sf::Event>& e);
        sf::Vector2f getSize();
        //Is called recusively on all children. Should only be called on root
        void draw(sf::RenderWindow& window);
        virtual void update() = 0;
    private:
        std::string text;
        /*
            Normalized value.
            Size of element = parentSize * relativeScale.
            If 0, it will occupy all of the parent's space.
        */
        sf::Vector2f relativeScale;
        /*
            Normalized value.
            Position of element = parentSize * relativePosition.
        */
        sf::Vector2f relativePosition;
        sf::RectangleShape background;
        sf::RectangleShape backgroundHover;
        UIElement* parent;
        std::vector<UIElement*> children;
};
#endif
