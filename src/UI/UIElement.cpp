#include "UI/UIElement.h"
#include <SFML/System/Vector2.hpp>
#include <algorithm>
#include <execution>

UIElement::UIElement(
    std::string text,
    sf::Vector2f relativeScale,
    sf::RectangleShape background,
    sf::RectangleShape backgroundHover
    )
    :text(text), background(background), backgroundHover(backgroundHover)
{
    this->relativeScale = {std::max(relativeScale.x, 0.f), std::max(relativeScale.y, 0.f)};
}

void UIElement::processEvents(sf::RenderWindow &window, std::optional<sf::Event> &e)
{
    if(parent == nullptr)
    {
        background.setSize({window.getSize().x * relativeScale.x, window.getSize().y * relativeScale.y});
        backgroundHover.setSize(background.getSize());
        background.setPosition({window.getSize().x * relativePosition.x, window.getSize().y * relativePosition.y});
        backgroundHover.setPosition(background.getPosition());
    }
    else
    {
        background.setSize({parent->getSize().x * relativeScale.x, parent->getSize().y * relativeScale.y});
        backgroundHover.setSize(background.getSize());
        background.setPosition({parent->getSize().x * relativePosition.x, parent->getSize().y * relativePosition.y});
        backgroundHover.setPosition(background.getPosition());
    }
    for(UIElement* element : children)
    {
        element->processEvents(window, e);
    }
}

sf::Vector2f UIElement::getSize()
{
    return background.getSize();
}

void UIElement::draw(sf::RenderWindow& window)
{

}
